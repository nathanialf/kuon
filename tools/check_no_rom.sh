#!/usr/bin/env bash
# =============================================================================
# check_no_rom.sh
#
# IP-safety scan. Refuses to let disc data, extracted assets, or other
# IP-tainted files slip into a commit. Run before pushing; the pre-commit
# hook runs it on staged files.
#
# Heuristics (intentionally conservative: false positives are fine, false
# negatives are not):
#
#   1. File extensions associated with PS2 disc dumps and extracted assets.
#   2. PS2 boot-ELF naming patterns (SLUS-/SLES-/SLPS-/SLKA-/SCAJ-/...), the
#      disc's SYSTEM.CNF, which docs/LEGAL.md keeps out of the tree, and the
#      names the tools give the user's disc images (Kuon_Aug2.*, Kuon_USA.*,
#      Kuon_PAL.*, Kuon_JPN.*, Kuon_KOR.*) or a Korean dump carries (Guwon*.*)
#      and the ELF read from them (baserom/<slug>/baseelf.elf), whatever the
#      extension.
#   3. Any tracked file > 256 KiB (C sources under Seimei/ and src/: 8 MiB), except the
#      named text files below.
#   4. ELF magic (\x7fELF) sniff regardless of extension.
#   5. Raw byte-array initializers in tracked C.
#   6. Any file whose path matches our gitignore patterns but is somehow
#      tracked anyway.
#   7. Base-ELF bytes typed into a tracked file as assembler data: a run of
#      four or more hex .word/.half/.byte lines. (The stubs themselves are
#      objects under build/<slug>/stubs/, caught by 1, 4 and 6.)
#   8. An initialiser file (.inc): the build writes them from the user's ELF
#      under build/<slug>/inc/ (tools/gen_data_inc.py); none is ever tracked,
#      under any name.
#   9. GCC's text, which tools/setup.sh fetches into tools/cc/ for libgcc's
#      _eh.o: any path under tools/cc/, and any file with the notice of GCC or of
#      the Free Software Foundation, wherever it lies (docs/LEGAL.md).
#
# Exit non-zero on any hit.
# =============================================================================
set -euo pipefail

# Files to inspect: staged ones if running pre-commit, otherwise everything
# tracked by git. Override with FILES env var for ad-hoc scans.
if [[ -n "${FILES:-}" ]]; then
    mapfile -t files < <(printf "%s\n" "$FILES" | tr ' ' '\n')
elif git diff --cached --name-only --quiet 2>/dev/null; then
    mapfile -t files < <(git ls-files)
else
    mapfile -t files < <(git diff --cached --name-only --diff-filter=ACMR)
fi

bad=0
note() { echo "check_no_rom: $*" >&2; bad=1; }

# --- 1. extension blocklist ---
ext_block_re='\.(bin|iso|cue|chd|mdf|mds|nrg|elf|irx|aifc|aiff|wav|adp|vag|vab|mid|seq|tm2|rgba16|rgba32|sym\.bak)$'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "$f" =~ $ext_block_re ]]; then
        note "blocked extension: $f"
    fi
done

# --- 2. PS2 boot-ELF naming patterns ---
ps2_boot_re='(^|/)(SLUS|SLES|SLPS|SLPM|SLKA|SCUS|SCES|SCPS|SCAJ|SCKA|PBPX)[-_][0-9A-Za-z._]+'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "$f" =~ $ps2_boot_re ]]; then
        note "PS2 boot-ELF naming: $f"
    fi
done
disc_file_re='(^|/)(SYSTEM\.CNF)$'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "${f^^}" =~ $disc_file_re ]]; then
        note "disc reference file: $f"
    fi
done
# The extension rule above already refuses .iso, .bin and .cue; this one
# also refuses a renamed copy or a cooked cache under another extension.
disc_image_re='(^|/)(KUON_(AUG2|USA|JPN|PAL|KOR)\.[^/]*|(KUON|GUWON) \([^/]*)$'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "${f^^}" =~ $disc_image_re ]]; then
        note "disc image name: $f"
    fi
done
base_elf_re='(^|/)BASEELF[^/]*$'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "${f^^}" =~ $base_elf_re ]]; then
        note "base ELF name: $f"
    fi
done

# --- 3. size cap ---
# Non-source files keep a 256 KiB cap (catches a stray binary or asset
# dump). Tracked C under Seimei/ and src/ gets 8 MiB; its content is still read by rule 5.
src_large_re='^(Seimei|src)/.*\.(c|h|inc)$'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    [[ ! -f "$f" ]] && continue
    # The function table is rows of addresses written by our tools, a branch's
    # claimed ranges and symbol addresses too; docs/<slug>/progress.json is
    # the dashboard's data (names, addresses, integer counts). No byte data in
    # any of them; rules 5 and 7 still read them.
    case "$f" in config/functions.*.txt|config/matched.*.txt|config/symbol_addrs.*.txt|docs/*/progress.json) continue ;; esac
    size=$(wc -c < "$f")
    if [[ "$f" =~ $src_large_re ]]; then
        if (( size > 8388608 )); then
            note "tracked source >8MiB (suspicious): $f ($size bytes)"
        fi
    elif (( size > 262144 )); then
        note "tracked file >256KiB (suspicious): $f ($size bytes)"
    fi
done

# --- 4. ELF magic sniff ---
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    [[ ! -f "$f" ]] && continue
    head4=$(head -c 4 "$f" 2>/dev/null | od -An -tx1 -N4 | tr -d ' \n' || true)
    if [[ "$head4" == "7f454c46" ]]; then
        note "file starts with ELF magic: $f"
    fi
done

# --- 5. raw byte-array initializers in tracked C ---
# An `unsigned char D_<addr>[N] = { 0x.., ... }` initializer is raw bytes of
# the original ELF, not a developer's source. Tracked C uses typed forms
# (strings, ints, floats, struct literals); the game's content tables are
# never committed in any form (docs/LEGAL.md). The shape needs a byte type, a
# hex first element and a comma, so `{ 0 }`, strings and word arrays pass.
byte_type_re='(unsigned[[:space:]]+char|signed[[:space:]]+char|char|uint8_t|int8_t|u8|s8)'
attr_opt_re='(__attribute__[[:space:]]*\(\([[:space:]]*section[[:space:]]*\([[:space:]]*"\.\w+\.0x[0-9A-Fa-f]+"[[:space:]]*\)[[:space:]]*\)\)[[:space:]]+)?'
raw_byte_re="^[[:space:]]*${attr_opt_re}(const[[:space:]]+)?${byte_type_re}[[:space:]]+D_[0-9A-Fa-f]{8}[[:space:]]*\[[0-9]+\][[:space:]]*=[[:space:]]*\{[[:space:]]*0x[0-9A-Fa-f]{1,2}[[:space:]]*,[^}]*\}"
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    [[ ! -f "$f" ]] && continue
    case "$f" in
        Seimei/*.c|Seimei/*.h|Seimei/*.inc|src/*.c|src/*.h|src/*.inc) ;;
        *) continue ;;
    esac
    if grep -nE "${raw_byte_re}" "$f" >/dev/null 2>&1; then
        note "raw byte-array initializer in tracked source: $f"
        note "  data must be typed (string literal / int / float /"
        note "  named pointer array / struct), not raw bytes. See docs/LEGAL.md."
        grep -nE "${raw_byte_re}" "$f" 2>&1 | head -3 >&2
    fi
done

# --- 6. gitignore-tracked anomalies ---
while IFS= read -r f; do
    [[ -z "$f" ]] && continue
    if git check-ignore -q "$f" 2>/dev/null; then
        note "tracked file matches .gitignore: $f"
    fi
done < <(printf "%s\n" "${files[@]}")

# --- 7. base-ELF bytes as assembler data ---
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    [[ ! -f "$f" ]] && continue
    case "$f" in *.s|*.S|*.dsm|*.vsm|*.c|*.h|*.inc|config/*.txt) ;; *) continue ;; esac
    if awk '/^[[:space:]]*\.(word|half|byte)[[:space:]]+0x/{if(++c>=4)hit=1;next}{c=0}END{exit !hit}' "$f"; then
        note "run of hex .word/.half/.byte lines (bytes of the base ELF?): $f"
    fi
done

# --- 8. generated initialisers ---
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "${f,,}" == *.inc ]]; then
        note "initialiser file (values are written at build time): $f"
    elif [[ -f "$f" ]] && grep -q '^/\* Written by tools/gen_data_inc\.py' "$f"; then
        note "output of tools/gen_data_inc.py: $f"
    fi
done

# --- 9. text fetched into tools/cc/ ---
fsf_re='(This file is part of|and this file is part of) GNU C|Copyright.*Free Software[ ]Foundation'
for f in "${files[@]}"; do
    [[ -z "$f" ]] && continue
    if [[ "$f" == tools/cc || "$f" == tools/cc/* ]]; then
        note "under tools/cc/ (fetched by tools/setup.sh, never committed): $f"
    elif [[ -f "$f" ]] && grep -qE "$fsf_re" "$f"; then
        note "GCC's or the FSF's text (fetched by tools/setup.sh, never committed): $f"
    fi
done

if (( bad )); then
    echo "" >&2
    echo "IP-safety scan FAILED. See messages above." >&2
    echo "If a hit is a false positive, document why and consider tightening" >&2
    echo "allowlists in tools/check_no_rom.sh rather than removing the check." >&2
    exit 1
fi

echo "check_no_rom: OK (${#files[@]} files scanned)"
