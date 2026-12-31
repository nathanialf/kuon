#!/usr/bin/env bash
# ./build.sh: from a clone and your own disc image to a gated build.
#
#   1. tools/setup.sh when the venv or the compiler is missing.
#   2. tools/extract_elf.py when baserom/<slug>/baseelf.elf is missing: it
#      reads the boot ELF from your own disc image and checks its SHA-1. The
#      image (a symlink is fine) is baserom/Kuon_Aug2.bin for aug2, the
#      preview build of 2004-08-02, baserom/Kuon_USA.iso for usa, the USA retail
#      disc, baserom/Kuon_PAL.iso for pal, the European disc,
#      baserom/Kuon_JPN.iso for jpn, the Japanese disc, and
#      baserom/Kuon_KOR.iso for kor, the Korean disc.
#   3. tools/build.sh gate: build.ninja, compile, stubs, link, gate.
#
# VERSION=<slug> picks the target, by default the first configured one. A
# target is configured when config/sha1sums.<slug>.txt exists: aug2 on main,
# each other on the branch of its own name (docs/DECISIONS.md D7).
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
