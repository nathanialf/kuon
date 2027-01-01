#!/usr/bin/env bash
# tools/setup.sh: one-shot host setup. Idempotent.
#
#   1. A Python venv at .venv with tools/requirements.txt.
#   2. Every tool the target's build runs (`tools/build.sh tools`, which reads
#      them from config/flags.<slug>.txt) that is not yet in tools/cc/
#      (untracked):
#        wibo         a 32-bit Windows PE loader for Linux (decompals/wibo)
#        mwcps2-*     Metrowerks CodeWarrior for PlayStation 2, each build
#                     the flags file needs (decompme/compilers)
#        ee-gcc*      each ee-gcc release, with its assembler (the same)
#        dvp-as       the assembler of the VU1 programs, built from ps2dev's
#                     public binutils (GPL), as the maintainer's ICO tree does
#        gcc-2.96-*   the files of GCC's public source libgcc's member _eh.o is
#                     compiled from (gcc-mirror/gcc; docs/LEGAL.md)
#      A download is used only if it has the SHA-256 pinned below, the source
#      of dvp-as only at the commit pinned below; GCC's files have both.
#   3. A check for mips-linux-gnu-objdump (tools/quick_diff.py's listings).
#   4. The git hooks (tools/install_hooks.sh).
#
# Downloads no disc data and nothing of Kuon's. SKIP_TOOLCHAIN=1 skips step 2.
# WIBO_URL, COMPILERS_URL, DVP_REPO and GCC_URL name a mirror; the pins stay.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"

WIBO_URL="${WIBO_URL:-https://github.com/decompals/wibo/releases/download/1.3.0/wibo-i686}"
COMPILERS_URL="${COMPILERS_URL:-https://github.com/decompme/compilers/releases/download/compilers}"
DVP_REPO="${DVP_REPO:-https://github.com/ps2dev/binutils-gdb}"
DVP_COMMIT=3eb45ea37f0efd498d1de3cf9562de07197aefa8 # branch dvp-v2.45.1
GCC_URL="${GCC_URL:-https://raw.githubusercontent.com/gcc-mirror/gcc}"
GCC_COMMIT=6ead1e9971df29c9e71b19d3f2faae33c78e13e0 # its version.c: 2.96 20000731
GCC_DIR=gcc-2.96-20000731
# Its files, as sha256sum writes them. The list is that of tools/gen_ninja.py, FETCHED.
GCC_PINS="\
6f589e57740b9c2b7c46a64dbb2a01f543a99982786aec20a74f835c38cf7eda  defaults.h
ec42404facfddea0413451a50229d712b83325ba7cc9ab7790779e9bcf1f9bbf  eh-common.h
1de089b8ecde74d133002af5ad987003bead6b78faae1ee650cf19638dda2b7b  frame.h
4bac4d01132d146ab5dd7b8556e2a9a96e492a02948c409bea45bb256af64d78  gthr-single.h
5c98e806378c4566f284fca5e4880ef20b93c9d30ae8ce65e90e59150bc36074  gthr.h
cd0f1be6cd60638df25de320bdadaadc8ca2b0dad452923a42f0b7429d16f13f  libgcc2.c
c5f04307b622b98ff1daaf4039401cf2b63ece99c7b36c0ff4dd9f125b78aa4b  libgcc2.h
95ad8ae173124d69f438586f1f0db227b9283ee06d1ff4747c6326618aa7d4e1  longlong.h
f8f68da9550be7ab0dcc37e7d3d1db9e1499e3b52af083ff6250943662095649  machmode.def
99f8b51b40b53a76088f236479bd122bb803d3fab287a7397d1fee6ac2d616e3  machmode.h
13e04cc4fcb47ed43d9abc896d478faf490fc5a198e4b321af1b88b9d847d26e  tsystem.h"

# <directory of tools/cc/> <file downloaded> <its SHA-256>
PINS="wibo                 wibo-i686                   0c84510f18d3236771d31865900b3cf99911541f1c2cda2895f9be287cabe191
mwcps2-3.0b38-030307 mwcps2-3.0b38-030307.tar.gz db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276
mwcps2-3.0b52-030722 mwcps2-3.0b52-030722.tar.gz 5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5
ee-gcc2.9-991111     ee-gcc2.9-991111-01.tar.xz  ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8
ee-gcc2.96           ee-gcc2.96.tar.xz           0590d2ca9da8f5903889d66761220d14b47a8d14ba987ca53db84a1650a1fd0a
"

die() { printf 'setup: %s\n' "$@" >&2; exit 1; }
need_commands() { # <what for> <command>...
    local for="$1" c absent=(); shift
    for c in "$@"; do command -v "$c" >/dev/null 2>&1 || absent+=("$c"); done
    [[ ${#absent[@]} -eq 0 ]] || die "$for needs ${absent[*]}, not found on this host (docs/BUILDING.md, Requirements)"
}

PYTHON="${PYTHON:-python3}"
if ! .venv/bin/python -m pip --version >/dev/null 2>&1; then
    need_commands "the Python environment" "$PYTHON"
    echo "==> creating venv at .venv"
    "$PYTHON" -m venv --clear .venv || # one without pip is a failed attempt
         die "$PYTHON -m venv failed (Debian/Ubuntu: python3-venv)"
fi
.venv/bin/python -m pip install --upgrade pip >/dev/null
.venv/bin/python -m pip install -q -r tools/requirements.txt

fetch() { # <directory of tools/cc/>: download, compare with the pin, unpack
    local name="$1" file sha url
    read -r file sha < <(awk -v n="$name" '$1 == n { print $2, $3 }' <<<"$PINS") ||
        die "tools/cc/$name is needed, and tools/setup.sh has no pinned download for it"
    if [[ "$name" == wibo ]]; then url="$WIBO_URL"; else url="$COMPILERS_URL/$file"; fi
    echo "==> fetching $name: $url"
    curl -fsSL -o "$tmp/$file" "$url" || die "cannot download $url"
    [[ "$(sha256sum "$tmp/$file" | cut -d' ' -f1)" == "$sha" ]] || die "$url does not have the pinned SHA-256 $sha"
    if [[ "$name" == wibo ]]; then
        install -m 755 "$tmp/$file" tools/cc/wibo
    else
        mkdir "$tmp/$name"
        tar -xf "$tmp/$file" -C "$tmp/$name"
        rm -rf "tools/cc/$name"
        mv "$tmp/$name" "tools/cc/$name"
    fi
}

gcc_text_ok() { (cd "$1" 2>/dev/null && sha256sum --status -c - <<<"$GCC_PINS"); }
fetch_gcc_text() {
    local f
    echo "==> fetching $GCC_DIR: $GCC_URL $GCC_COMMIT"
    mkdir "$tmp/$GCC_DIR"
    for f in $(awk '{ print $2 }' <<<"$GCC_PINS"); do
        curl -fsSL -o "$tmp/$GCC_DIR/$f" "$GCC_URL/$GCC_COMMIT/gcc/$f" ||
            die "cannot download $GCC_URL/$GCC_COMMIT/gcc/$f" \
                "(GCC's source for libgcc's _eh.o; the build needs it and has no substitute)"
    done
    gcc_text_ok "$tmp/$GCC_DIR" || die "$GCC_DIR does not have the pinned SHA-256 sums"
    rm -rf "tools/cc/$GCC_DIR"
    mv "$tmp/$GCC_DIR" "tools/cc/$GCC_DIR"
}

build_dvp_as() { # gas only, --target=dvp: no bison, flex or makeinfo
    echo "==> building dvp-as from $DVP_REPO $DVP_COMMIT"
    git init -q "$tmp/src"
    git -C "$tmp/src" fetch -q --depth 1 "$DVP_REPO" "$DVP_COMMIT" || die "cannot fetch $DVP_COMMIT from $DVP_REPO"
    git -C "$tmp/src" checkout -q FETCH_HEAD
    mkdir "$tmp/build"
    if ! (cd "$tmp/build" &&
          ../src/configure --target=dvp --disable-nls --disable-werror --disable-gdb --disable-gdbserver \
              --disable-sim --disable-gprof --disable-gprofng --disable-libdecnumber --disable-readline \
              --without-zstd && make -j"$(nproc)" all-gas MAKEINFO=true) >"$tmp/log" 2>&1; then
        tail -n 30 "$tmp/log" >&2
        die "the dvp-as build failed (it needs a host C compiler and make)"
    fi
    mkdir -p tools/cc/dvp-as/bin
    install -m 755 "$tmp/build/gas/as-new" tools/cc/dvp-as/bin/dvp-as
    echo "$DVP_COMMIT" >tools/cc/dvp-as/.stamp
}

if [[ "${SKIP_TOOLCHAIN:-0}" != 1 ]]; then
    # The directories of tools/cc/ to fill.
    missing="$(tools/build.sh missing)"
    if tools/build.sh tools | grep -q '^tools/cc/dvp-as/' &&
       [[ "$(cat tools/cc/dvp-as/.stamp 2>/dev/null)" != "$DVP_COMMIT" ]]; then
        missing+=$'\n'tools/cc/dvp-as/bin/dvp-as
    fi
    if tools/build.sh tools | grep -q "^tools/cc/$GCC_DIR/" && ! gcc_text_ok "tools/cc/$GCC_DIR"; then
        missing+=$'\n'"tools/cc/$GCC_DIR/libgcc2.c"
    fi
    names="$(awk -F/ 'NF { print $3 }' <<<"$missing" | sort -u)"
    if [[ -n "$names" ]]; then
        need_commands "the toolchain" curl git tar sha256sum
        if grep -q '^ee-gcc' <<<"$names"; then need_commands "ee-gcc's archive" xz; fi
        if grep -qx dvp-as <<<"$names"; then need_commands "building dvp-as" "${CC:-cc}" make; fi
        tmp="$(mktemp -d)"
        trap 'rm -rf "$tmp"' EXIT
        mkdir -p tools/cc
        for name in $names; do
            case "$name" in
                dvp-as) build_dvp_as ;;
                "$GCC_DIR") fetch_gcc_text ;;
                *) fetch "$name" ;;
            esac
        done
        missing="$(tools/build.sh missing)"
        [[ -z "$missing" ]] || die "still missing:" $missing
    fi
    # Each of them runs here: the linker and Metrowerks' assembler run as the compiler does.
    for t in $(tools/build.sh tools); do
        case "$t" in
            */mwccps2.exe) tools/cc/wibo "$t" -version >/dev/null 2>&1 ||
                die "wibo cannot run $t on this host (it is a 32-bit x86 Linux binary;" \
                    "an x86-64 Linux kernel with 32-bit support is required)" ;;
            *.exe|"tools/cc/$GCC_DIR"/*) ;;
            *) "$t" --version >/dev/null 2>&1 ||
                die "$t does not run on this host (ee-gcc is a set of 32-bit x86 programs" \
                    "that need the 32-bit C library; Debian/Ubuntu: libc6-i386)" ;;
        esac
    done
fi

command -v mips-linux-gnu-objdump >/dev/null 2>&1 ||
    echo "setup: mips-linux-gnu-objdump not found (Debian/Ubuntu: binutils-mips-linux-gnu); tools/quick_diff.py's listings need it" >&2

if [[ -d .git ]]; then tools/install_hooks.sh; fi
echo "==> setup done"
