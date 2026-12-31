#!/usr/bin/env bash
# tools/setup.sh: one-shot host setup. Idempotent.
#
#   1. A Python venv at .venv with tools/requirements.txt.
#   2. wibo (a 32-bit Windows PE loader for Linux, decompals/wibo) and the
#      Metrowerks CodeWarrior for PlayStation 2 build the game was compiled
#      and linked with, and ee-gcc 2.9-991111 for SCE's SDK archives
#      (decompme/compilers), into tools/cc/ (untracked); and dvp-as, the
#      assembler of the VU1 programs, built from ps2dev's public binutils
#      (GPL), as the maintainer's ICO tree does.
#   3. A check for mips-linux-gnu-objdump (tools/quick_diff.py's listings).
#   4. The git hooks (tools/install_hooks.sh).
#
# Downloads no disc data and nothing of Kuon's. SKIP_TOOLCHAIN=1 skips step 2.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

PYTHON="${PYTHON:-python3}"
if [[ ! -d .venv ]]; then
    echo "==> creating venv at .venv"
    "$PYTHON" -m venv .venv
fi
.venv/bin/python -m pip install --upgrade pip >/dev/null
.venv/bin/python -m pip install -q -r tools/requirements.txt

COMPILER="$(.venv/bin/python -I -c 'import sys; sys.path.insert(0, "tools"); import kuon_version; print(kuon_version.COMPILER)')"
WIBO_URL="${WIBO_URL:-https://github.com/decompals/wibo/releases/download/1.3.0/wibo-i686}"
EEGCC_URL="${EEGCC_URL:-https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz}"
EEGCC296_URL="${EEGCC296_URL:-https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.96.tar.xz}"
DVP_REPO="${DVP_REPO:-https://github.com/ps2dev/binutils-gdb}"
DVP_COMMIT=3eb45ea37f0efd498d1de3cf9562de07197aefa8 # branch dvp-v2.45.1
CC_URL="${CC_URL:-https://github.com/decompme/compilers/releases/download/compilers/${COMPILER}.tar.gz}"

if [[ "${SKIP_TOOLCHAIN:-0}" != 1 ]]; then
    mkdir -p tools/cc
    if [[ ! -x tools/cc/wibo ]]; then
        echo "==> fetching wibo"
        curl -fsSL -o tools/cc/wibo "$WIBO_URL"
        chmod +x tools/cc/wibo
    fi
    if [[ ! -f "tools/cc/$COMPILER/mwccps2.exe" || ! -f "tools/cc/$COMPILER/mwldps2.exe" ]]; then
        echo "==> fetching $COMPILER from decompme/compilers"
        mkdir -p "tools/cc/$COMPILER"
        curl -fsSL "$CC_URL" | tar -xz -C "tools/cc/$COMPILER"
    fi
    if [[ ! -x tools/cc/ee-gcc2.9-991111/bin/ee-gcc ]]; then
        echo "==> fetching ee-gcc 2.9-991111 from decompme/compilers"
        mkdir -p tools/cc/ee-gcc2.9-991111
        curl -fsSL "$EEGCC_URL" | tar -xJ -C tools/cc/ee-gcc2.9-991111
    fi
    if [[ ! -x tools/cc/ee-gcc2.96/bin/ee-gcc ]]; then
        echo "==> fetching ee-gcc 2.96 from decompme/compilers"
        mkdir -p tools/cc/ee-gcc2.96
        curl -fsSL "$EEGCC296_URL" | tar -xJ -C tools/cc/ee-gcc2.96
    fi
    if [[ ! -x tools/cc/dvp-as/bin/dvp-as || "$(cat tools/cc/dvp-as/.stamp 2>/dev/null)" != "$DVP_COMMIT" ]]; then
        # gas only, --target=dvp: needs a host C compiler and make, no bison,
        # flex or makeinfo.
        echo "==> building dvp-as from ps2dev binutils-gdb $DVP_COMMIT"
        dvp="$(mktemp -d)"
        trap 'rm -rf "$dvp"' EXIT
        git init -q "$dvp/src"
        git -C "$dvp/src" fetch -q --depth 1 "$DVP_REPO" "$DVP_COMMIT"
        git -C "$dvp/src" checkout -q FETCH_HEAD
        mkdir "$dvp/build"
        if ! (cd "$dvp/build" &&
              ../src/configure --target=dvp --disable-nls --disable-werror --disable-gdb --disable-gdbserver \
                  --disable-sim --disable-gprof --disable-gprofng --disable-libdecnumber --disable-readline \
                  --without-zstd && make -j"$(nproc)" all-gas MAKEINFO=true) >"$dvp/log" 2>&1; then
            tail -n 30 "$dvp/log" >&2
            echo "setup: the dvp-as build failed (it needs a host C compiler and make)" >&2
            exit 1
        fi
        mkdir -p tools/cc/dvp-as/bin
        install -m 755 "$dvp/build/gas/as-new" tools/cc/dvp-as/bin/dvp-as
        echo "$DVP_COMMIT" >tools/cc/dvp-as/.stamp
    fi
    if ! tools/cc/wibo "tools/cc/$COMPILER/mwccps2.exe" -version >/dev/null 2>&1; then
        echo "setup: wibo cannot run mwccps2.exe on this host (it is a 32-bit x86 Linux binary;" >&2
        echo "  an x86-64 Linux kernel with 32-bit support is required)." >&2
        exit 1
    fi
fi

command -v mips-linux-gnu-objdump >/dev/null 2>&1 ||
    echo "setup: mips-linux-gnu-objdump not found (Debian/Ubuntu: binutils-mips-linux-gnu); tools/quick_diff.py's listings need it" >&2

if [[ -d .git ]]; then tools/install_hooks.sh; fi
echo "==> setup done"
