#!/usr/bin/env python3
"""gen_ninja.py: write build.ninja for the configured target.

The game's sources are one edge: one mwccps2 process compiles them all, in
link order, as the developer's did (tools/compile_game.py). Every other source
of config/link_order.<slug>.txt is compiled on its own, with the compiler
(ee-gcc, or Metrowerks' assembler under wibo) and flags config/flags.<slug>.txt gives its path
prefix (the longest matching prefix; flags are per prefix, never per file or
function). mwldps2 links the objects in that file's order with the tracked
command file config/link.<slug>.lcf, and the gate (tools/check_elf.py) is the
last step. A tracked .c under Seimei/ or src/ that the link order does not list is an
error: nothing sits in the tree that the link does not hold. The initialisers config/data.<slug>.txt
names are written before the source that includes them is compiled
(tools/gen_data_inc.py); a row whose source does not include its file, or is
not in the link, is an error too. The VU1 programs are one assembler source
(.dsm) and the program texts it includes (.vsm): dvp-as assembles the first, in
whose directory it finds the others; a .vsm nothing includes is an error.
"""
from __future__ import annotations

import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
import version_text  # noqa: E402
from compile_game import GAME, compiled_before  # noqa: E402
from gen_data_inc import include_name, read_schema, schema_path  # noqa: E402
from kuon_elf import obj_path, read_link_order  # noqa: E402

ROOT = kuon_version.ROOT
# Compiler word of config/flags.<slug>.txt -> the program it names.
EEGCC = {
    "eegcc": "tools/cc/ee-gcc2.9-991111/bin/ee-gcc",
    "eegcc296": "tools/cc/ee-gcc2.96/bin/ee-gcc",
    # cc1 of 2.9-991111 with the assembler of the 2.96 release
    # (2.10-ee-001003-1): -B puts that as ahead of the driver's own.
    "mwas": f"tools/cc/wibo tools/cc/{kuon_version.COMPILER}/asm_r5900_elf.exe",
    "eegcc_as210": "tools/cc/ee-gcc2.9-991111/bin/ee-gcc -Btools/cc/ee-gcc2.96/ee/bin/",
    # ps2dev's DVP assembler, built by tools/setup.sh: the VU1 programs.
    "dvpas": "tools/cc/dvp-as/bin/dvp-as",
}
# The assemblers: what follows the flags on the command line of the others is
# for a C compiler.
ASSEMBLERS = {"mwas": "", "dvpas": " -I$dir"}
VU_INCLUDE = re.compile(r'^\s*\.include\s+"([^"]+)"', re.M)


# Kernel code three libkernl members carry as an array of words: the array's
# name, the address its sources are linked at, the sources. The array goes to
# a header under build/, never tracked.
KPATCH_DIR = "src/sce/libkernl/kpatch"
KPATCH = [
    ("tlbsrc", 0x80075000, ["tlbsrc.c"]),
    ("osdsrc", 0x80074000, ["osdsrc.c"]),
    ("srcfile", 0x80076000, ["srcfile.c", "usercall.s"]),
    ("eenull", 0x00082000, ["eenull.s"]),
]


# Text of others that a source includes and the tree does not hold (docs/LEGAL.md):
# the source, the directory tools/setup.sh fetches at a pinned commit, its files.
FETCHED = {
    "src/sce/libgcc/_eh.c": ("tools/cc/gcc-2.96-20000731", (
        "libgcc2.c", "libgcc2.h", "longlong.h", "eh-common.h", "frame.h", "defaults.h",
        "gthr.h", "gthr-single.h", "machmode.h", "machmode.def", "tsystem.h")),
}


def fetched(slug=None):
    """The fetched files the target's sources include."""
    return [f"{FETCHED[s][0]}/{f}" for s in read_link_order(slug) if s in FETCHED for f in FETCHED[s][1]]


def read_flags(path):
    rows = []
    for line in path.read_text().splitlines():
        line = line.split("#")[0].strip()
        if line:
            prefix, compiler, flags = (*line.split(None, 2), "")[:3]  # a row may have no flags
            if compiler not in kuon_version.MWCC and compiler not in EEGCC:
                raise SystemExit(f"{path.name}: unknown compiler {compiler}")
            rows.append((prefix, (compiler, flags)))
    return sorted(rows, key=lambda r: -len(r[0]))


def main() -> int:
    p = kuon_version.paths()
    slug = p["slug"]
    sources = read_link_order()
    flags = read_flags(p["flags"])
    on_disk = set(subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard",
                              *(f"{d}/*.{e}" for d in ("Seimei", "src") for e in ("c", "s", "dsm", "vsm"))],
                                 cwd=ROOT, capture_output=True, text=True).stdout.split())
    patch_sources = [f"{KPATCH_DIR}/{f}" for _, _, files in KPATCH for f in files]
    absent = sorted(s for s in sources if not (ROOT / s).exists())
    vu_texts = {s: [f"{os.path.dirname(s)}/{f}" for f in VU_INCLUDE.findall((ROOT / s).read_text())]
                for s in sources if s.endswith(".dsm") and s not in absent}
    # A source only another target links is in the tree for that one.
    listed = {s for v in kuon_version.tree_versions() for s in read_link_order(v)}
    stray = sorted(on_disk - listed - set(patch_sources) - {t for v in vu_texts.values() for t in v})
    if stray or absent:
        for s in stray:
            print(f"gen_ninja: {s} is in the tree but "
                  + ("no .dsm includes it" if s.endswith(".vsm") else "no config/link_order.<slug>.txt lists it"),
                  file=sys.stderr)
        for s in absent:
            print(f"gen_ninja: {p['link_order'].name} lists {s}, which does not exist", file=sys.stderr)
        return 1
    unfetched = [f for f in fetched(slug) if not (ROOT / f).exists()]
    if unfetched:
        for f in unfetched:
            print(f"gen_ninja: {f} is missing; run tools/setup.sh (it needs the network, and nothing stands in for the file)",
                  file=sys.stderr)
        return 1
    blocks = version_text.problems(GAME)
    if blocks:
        print("\n".join(f"gen_ninja: {line}" for line in blocks), file=sys.stderr)
        return 1
    b = f"build/{slug}"
    incs = {}
    for s, symbol, _ in read_schema(slug):
        name = include_name(s, symbol)
        if s not in sources or f'{"." if s.endswith(".s") else "#"}include "{name}"' not in (ROOT / s).read_text(errors="replace"):
            print(f"gen_ninja: {schema_path(slug).name} has a row for {s} {symbol}, "
                  + (f'which does not include "{name}"' if s in sources else "which the link order does not list"),
                  file=sys.stderr)
            return 1
        incs.setdefault(s, []).append(f"{b}/inc/{name}")
    py = ".venv/bin/python -I"
    out = [
        f"# Written by tools/gen_ninja.py for target {slug}. Do not edit.",
        f"builddir = {b}",
        "wibo = tools/cc/wibo",
        f"mwld = tools/cc/{kuon_version.COMPILER}/mwldps2.exe",
        f"ldflags = {kuon_version.DISCS[slug]['ldflags']}",
        "",
        "rule mwcc",
        f"  command = VERSION={slug} {py} tools/compile_game.py $rsp $compiler $flags",
        "  rspfile = $rsp",
        "  rspfile_content = $in",
        "  description = MWCC $count sources in one process",
        "  restat = 1",
        *(line for name, driver in EEGCC.items() for line in (
            f"rule {name}",
            f"  command = {driver} $flags{ASSEMBLERS[name]} -o $out $in" if name in ASSEMBLERS else f"  command = {driver} -c $flags -nostdinc -Isrc/include/sce -Ibuild/{slug}/kpatch -o $out $in",
            f"  description = {name.upper()} $in")),
        "rule version_text",
        f"  command = {py} tools/version_text.py {slug} $in > $out",
        "rule geninc",
        f"  command = VERSION={slug} {py} tools/gen_data_inc.py",
        "  description = DATA INC",
        "  restat = 1",
        "rule kpatch",
        f"  command = {py} tools/link_kpatch.py $name $out $addr 256 $in",
        "  description = KPATCH $name",
        "rule ld",
        "  command = rm -f $out && MWLibraries=. $wibo $mwld $ldflags -nostdlib -main _start -map -o $out $lcf @$out.rsp > $out.log 2>&1; "
        f"{py} tools/link_log.py $$? $out.log",
        "  rspfile = $out.rsp",
        "  rspfile_content = $in",
        "  description = LD $out",
        # Sony's library from its members, by the developer's own linker.
        "rule mwlib",
        "  command = rm -f $out && MWLibraries=. $wibo $mwld -library -nostdlib -o $out @$out.rsp",
        "  rspfile = $out.rsp",
        "  rspfile_content = $in",
        "  description = LIB $out",
        "rule gate",
        f"  command = VERSION={slug} {py} tools/check_elf.py --gate && touch $out",
        "  description = GATE",
        "",
    ]
    objs = []
    patch_headers = []
    for name, addr, files in KPATCH:
        po = []
        for f in files:
            s = f"{KPATCH_DIR}/{f}"
            o = str(obj_path(p["build"], s).relative_to(ROOT))
            fl = next(f for pre, f in flags if s.startswith(pre))
            po.append(o)
            out += [f"build {o}: {fl[0]} {s} | {KPATCH_DIR}/kpatch.h", f"  flags = {fl[1]}"]
        h = f"{b}/kpatch/{name}.h"
        patch_headers.append(h)
        out += [f"build {h}: kpatch {' '.join(po)} | tools/link_kpatch.py", f"  name = {name}", f"  addr = {addr:#x}"]
    headers = patch_headers + sorted(str(h.relative_to(ROOT)) for d in ("Seimei", "src") for h in (ROOT / d).rglob("*.h"))
    game = {}
    for s in sources:
        o = str(obj_path(p["build"], s).relative_to(ROOT))
        fl = next((f for pre, f in flags if s.startswith(pre)), None)
        if fl is None:
            print(f"gen_ninja: no row of {p['flags'].name} covers {s}", file=sys.stderr)
            return 1
        objs.append(o)
        if fl[0] in kuon_version.MWCC:
            game.setdefault(fl, []).append(s)
            continue
        if s in vu_texts:
            # A program text with version blocks: dvp-as finds the target's own first.
            own = {t: f"{b}/vu/{os.path.basename(t)}" for t in vu_texts[s]
                   if version_text.NAME.search((ROOT / t).read_text(encoding="latin-1"))}
            for t, view in own.items():
                out.append(f"build {view}: version_text {t} | tools/version_text.py")
            out += [f"build {o}: {fl[0]} {s} | {' '.join([*vu_texts[s], *own.values()])}".rstrip(" |"),
                    f"  flags = {fl[1]}", f"  dir = {f'{b}/vu -I' if own else ''}{os.path.dirname(s)}"]
            continue
        others = [f"{FETCHED[s][0]}/{f}" for f in FETCHED[s][1]] if s in FETCHED else []
        values = f" -Wa,-I{b}/inc" if s.endswith(".s") and s in incs else ""
        out += [f"build {o}: {fl[0]} {s} | {' '.join(headers + incs.get(s, []) + others)}".rstrip(" |"), f"  flags = {fl[1]}{values}"]
    if like := kuon_version.DISCS[slug].get("compiled_in_order_of"):
        place = {s: n for n, s in enumerate(read_link_order(like))}
        for group in game.values():
            group.sort(key=lambda s: place.get(s, len(place)))
    for n, ((word, fl), group) in enumerate(game.items()):
        o = " ".join(str(obj_path(p["build"], s).relative_to(ROOT)) for s in group)
        needs = headers + [i for s in group for i in incs.get(s, [])] + ["tools/compile_game.py", "tools/version_text.py", "tools/kuon_version.py"]
        out += [f"build {o}: mwcc {' '.join(group)} | {' '.join(needs)}", f"  flags = {fl}", f"  compiler = {word}", f"  count = {len(group)}", f"  rsp = {b}/game{n}.rsp"]
    for s in compiled_before(slug)[1]:
        print(f"gen_ninja: note: {s} is not in the tree; the game is compiled without it before the rest "
              "(tools/compile_game.py)")
    if incs:
        out.append(f"build {' '.join(i for v in incs.values() for i in v)}: geninc | "
                   f"{schema_path(slug).relative_to(ROOT)} {p['baseelf'].relative_to(ROOT)} "
                   "tools/gen_data_inc.py tools/debug_dump.py")
    inputs = list(objs)
    if place := kuon_version.DISCS[slug].get("sdk_again_before"):
        # The link reads Sony's libraries a second time, in their own order, in
        # front of this source (docs/DECISIONS.md, "The SDK is defined twice in
        # the link"). The linker ignores every one of these definitions.
        libs = {}
        for s, o in zip(sources, objs):
            if s.startswith("src/sce/") and not s.startswith("src/sce/crt0/"):
                libs.setdefault(f"{b}/lib/{s.split('/')[2]}.a", []).append(o)
        out += [f"build {a}: mwlib {' '.join(members)}" for a, members in libs.items()]
        at = sources.index(place)
        inputs[at:at] = libs
    out += [
        f"build {b}/kuon.elf | {b}/kuon.elf.xMAP: ld {' '.join(inputs)} | {p['lcf'].relative_to(ROOT)} tools/link_log.py",
        f"  lcf = {p['lcf'].relative_to(ROOT)}",
        f"build {b}/gate.stamp: gate {b}/kuon.elf | tools/check_elf.py tools/kuon_version.py config/sha1sums.{slug}.txt"
        + (f" tools/whole_file.py tools/debug_dump.py {p['open'].relative_to(ROOT)}" if kuon_version.DISCS[slug].get("beyond_segment") else ""),
        f"default {b}/gate.stamp",
        "",
    ]
    (ROOT / "build.ninja").write_text("\n".join(out))
    print(f"gen_ninja: {len(sources)} source(s) for target {slug}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
