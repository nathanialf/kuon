#!/usr/bin/env bash
# ./build.sh: from a clone and your own disc image to a gated build.
#
#   1. tools/setup.sh when the venv or the compiler is missing.
#   2. tools/extract_elf.py when baserom/<slug>/baseelf.elf is missing: it
#      reads the boot ELF from baserom/Kuon_USA.iso (your own dump of the USA
#      disc, SLUS-21007; a symlink is fine) and checks its SHA-1.
#   3. tools/build.sh gate: build.ninja, compile, stubs, link, gate.
#
# VERSION=<slug> picks the target (usa is the only one configured).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"

if [[ ! -x .venv/bin/python || ! -x .venv/bin/ninja || ! -x tools/cc/wibo ]] ||
   [[ ! -x tools/cc/ee-gcc2.9-991111/bin/ee-gcc ]] || ! ls tools/cc/mwcps2-*/mwldps2.exe >/dev/null 2>&1; then
    echo "==> build.sh: toolchain incomplete, running tools/setup.sh"
    tools/setup.sh
fi
PY=".venv/bin/python -I"
if [[ ! -f "$($PY tools/kuon_version.py baseelf)" ]]; then
    echo "==> build.sh: extracting the boot ELF"
    $PY tools/extract_elf.py
fi
tools/build.sh gate
