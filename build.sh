#!/usr/bin/env bash
# ./build.sh: from a clone and your own disc image to a gated build.
#
#   1. tools/setup.sh when the venv or any tool the target's flags file names
#      is missing (tools/build.sh missing). It stops here, naming the tool,
#      when one still is.
#   2. tools/extract_elf.py when baserom/<slug>/baseelf.elf is missing: it
#      reads the boot ELF from your own disc image and checks its SHA-1. The
#      image (a symlink is fine) is baserom/Kuon_Aug2.bin for aug2, the
#      preview build of 2004-08-02, baserom/Kuon_USA.iso for usa, the USA retail
#      disc, baserom/Kuon_PAL.iso for pal, the European disc,
#      baserom/Kuon_JPN.iso for jpn, the Japanese disc, and
#      baserom/Kuon_KOR.iso for kor, the Korean disc.
#   3. tools/build.sh gate: build.ninja, compile, link, gate.
#
# VERSION=<slug> picks the target, by default the first configured one. A
# target is configured when config/sha1sums.<slug>.txt exists and nothing
# holds it in tools/kuon_version.py: aug2, usa, pal and kor on main, jpn is held.
# usa, pal and kor are stripped and take the types of their content
# tables from aug2's ELF, so each needs aug2's disc too (docs/TARGETS.md).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"

missing() {
    if [[ ! -x .venv/bin/python || ! -x .venv/bin/ninja ]]; then echo ".venv"; else tools/build.sh missing; fi
}
lacking="$(missing)"
if [[ -n "$lacking" ]]; then
    echo "==> build.sh: missing:" $lacking
    echo "==> build.sh: running tools/setup.sh"
    tools/setup.sh
    lacking="$(missing)"
    if [[ -n "$lacking" ]]; then
        echo "build.sh: still missing after tools/setup.sh:" $lacking >&2
        echo "build.sh: run tools/setup.sh and read what it says about them" >&2
        exit 1
    fi
fi
PY=".venv/bin/python -I"
for v in $($PY tools/kuon_version.py needs); do
    if [[ ! -f "$(VERSION="$v" $PY tools/kuon_version.py baseelf)" ]]; then
        echo "==> build.sh: extracting the boot ELF of $v"
        VERSION="$v" $PY tools/extract_elf.py
    fi
done
tools/build.sh gate
