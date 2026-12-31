#!/usr/bin/env bash
# tools/build.sh <command>: the build's entry points.
#
#   setup         write build.ninja for the target (tools/gen_ninja.py)
#   regen         the same; run after adding a source file or a row
#   gate          setup, ninja, and the gate (ninja's last step)
#   gate-all      gate for every configured target, from a clean build/<slug>/
#   progress      docs/<slug>/progress.json and PROGRESS.md (tools/progress.py)
#   progress-all  progress for every configured target
#   survey        config/functions.<slug>.txt and docs/SURVEY.md
#   debug         baserom/<slug>/debug/ from the base's debug sections (never tracked)
#   lines [FILE]  build/<slug>/line_check.txt: our line tables against the base's (a report)
#   counters [FILE]  build/<slug>/counter_check.txt: the numbers in local symbol names (a report)
#   fidelity      lines and counters over every landed game file: one table per directory (a report)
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
    local elf; elf="$($PY tools/kuon_version.py baseelf)"
    if [[ ! -f "$elf" ]]; then
        echo "build: $elf is missing; run ./build.sh (it extracts it from your disc image)" >&2
        exit 1
    fi
}
do_setup() { need_base; $PY tools/gen_ninja.py; }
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
    counters)     need_base; shift; $PY tools/counter_check.py "$@" ;;
    fidelity)     need_base; $PY tools/fidelity.py ;;
    clean)        rm -rf "build/$(slug)" build.ninja .ninja_log .ninja_deps ;;
    *)            sed -n '2,17p' "$0"; exit 2 ;;
esac
