#!/usr/bin/env bash
# tools/build.sh <command>: the build's entry points.
#
#   setup         write build.ninja for the target (tools/gen_ninja.py)
#   regen         the same; run after adding a source file or a row
#   gate          setup, ninja, and the gate (ninja's last step)
#   gate-all      gate for every configured target, from a clean build/<slug>/
#   progress      docs/<slug>/progress.json and PROGRESS.md (tools/progress.py)
#   progress-all  progress for every configured target
#   survey        config/functions.<slug>.txt and docs/SURVEY.md (docs/<slug>/SURVEY.md for another than aug2)
#   debug         baserom/<slug>/debug/ from the base's debug sections (never tracked)
#   lines [FILE]  build/<slug>/line_check.txt: our line tables against the base's (a report)
#   layout FILE   put the statements of a game source on the base's lines (tools/layout_lines.py)
#   counters [FILE]  build/<slug>/counter_check.txt: the numbers in local symbol names (a report)
#   textcost [HEADER] what each header costs the compiler's counter and heap, and how the base's records fit it; --lost: the places in the sources (a report)
#   losttext [FILE]  where text that left no byte shows: the order of the type records and the numbers (a report)
#   fidelity      lines and counters over every landed game file: one table per directory (a report)
#   report        docs/<slug>/WHOLE_FILE.md: the whole file against the base, part by part and per source file
#   tools         every file of tools/cc/ the target's build runs or compiles, one a line
#   missing       those of them that are not there (tools/setup.sh fetches them)
#   clean         remove build/<slug>/ and build.ninja
#
# The target is VERSION=<slug>, or the first configured one.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
PY=".venv/bin/python -I"
slug() { $PY tools/kuon_version.py; }
versions() { $PY -c 'import sys; sys.path.insert(0, "tools"); import kuon_version; print(" ".join(kuon_version.configured_versions()))'; }

need_base() {
    local v elf
    for v in $($PY tools/kuon_version.py needs); do
        elf="$(VERSION="$v" $PY tools/kuon_version.py baseelf)"
        if [[ ! -f "$elf" ]]; then
            echo "build: $elf is missing; run ./build.sh (it extracts it from your disc image)" >&2
            exit 1
        fi
    done
}
# From the compiler words of config/flags.<slug>.txt and what tools/kuon_version.py
# and tools/gen_ninja.py say each word runs: the one list, which setup.sh reads too.
list_tools() {
    $PY - <<'EOF'
import re, sys
sys.path.insert(0, "tools")
import gen_ninja, kuon_version
p = kuon_version.paths()
need = [str(p[k].relative_to(kuon_version.ROOT)) for k in ("wibo", "mwcc", "mwld")]
for word in sorted({compiler for _, (compiler, _) in gen_ninja.read_flags(p["flags"])}):
    if word in kuon_version.MWCC:
        need.append(f"tools/cc/{kuon_version.MWCC[word]}/mwccps2.exe")
    else:  # a -B names a directory: the assembler in it
        need += [t + "as" if t.endswith("/") else t for t in re.findall(r"tools/cc/\S+", gen_ninja.EEGCC[word])]
need += gen_ninja.fetched()
print("\n".join(dict.fromkeys(need)))
EOF
}
list_missing() {
    local all t; all="$(list_tools)"
    for t in $all; do [[ -s "$t" ]] || echo "$t"; done
}
need_tools() {
    local m
    if [[ ! -x .venv/bin/python || ! -x .venv/bin/ninja ]]; then
        echo "build: the Python environment .venv is missing or incomplete; run tools/setup.sh" >&2
        exit 1
    fi
    m="$(list_missing)"
    if [[ -n "$m" ]]; then
        printf 'build: %s is missing\n' $m >&2
        echo "build: run tools/setup.sh (it fetches or builds what is missing)" >&2
        exit 1
    fi
}
do_setup() { need_tools; need_base; $PY tools/gen_ninja.py; }
do_gate() { do_setup; .venv/bin/ninja; }

case "${1:-}" in
    setup|regen)  do_setup ;;
    gate)         do_gate ;;
    gate-all)
        for v in $(versions); do
            echo "==> gate-all: $v"
            rm -rf "build/$v"
            VERSION="$v" do_gate
        done ;;
    progress)     $PY tools/progress.py ;;
    progress-all) for v in $(versions); do VERSION="$v" $PY tools/progress.py; done ;;
    survey)       need_base; $PY tools/survey_elf.py --md ;;
    debug)        need_base; $PY tools/debug_dump.py ;;
    lines)        need_base; shift; $PY tools/line_check.py "$@" ;;
    layout)       need_base; shift; $PY tools/layout_lines.py "$@" ;;
    counters)     need_base; shift; $PY tools/counter_check.py "$@" ;;
    losttext)     need_base; shift; $PY tools/lost_text.py "$@" ;;
    textcost)     need_base; shift; $PY tools/text_cost.py "$@" ;;
    fidelity)     need_base; $PY tools/fidelity.py ;;
    report)       need_base; $PY tools/file_report.py --write ;;
    tools)        list_tools ;;
    missing)      list_missing ;;
    clean)        rm -rf "build/$(slug)" build.ninja .ninja_log .ninja_deps ;;
    *)            sed -n '2,/^set/{/^#/p}' "$0"; exit 2 ;;
esac
