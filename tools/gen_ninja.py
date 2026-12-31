#!/usr/bin/env python3
"""gen_ninja.py: write build.ninja for the configured target.

The game's sources are one edge: one mwccps2 process compiles them all, in
link order, as the developer's did (tools/compile_game.py). Every other source
named in config/matched.<slug>.txt is compiled on its own, with the compiler
(ee-gcc, or Metrowerks' assembler under wibo) and flags config/flags.<slug>.txt gives its path
prefix (the longest matching prefix; flags are per prefix, never per file or
function), writes the stubs and the linker command file (tools/gen_link.py),
links with mwldps2, and runs the gate (tools/check_elf.py) as the last step.
A tracked .c under src/ that no row names is an error: nothing sits in the
tree that the link does not hold. The initialisers config/data.<slug>.txt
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
from compile_game import compiled_before  # noqa: E402
from gen_data_inc import include_name, read_schema, schema_path  # noqa: E402
from gen_link import obj_path, read_matched  # noqa: E402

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


def read_flags(path):
    rows = []
    for line in path.read_text().splitlines():
        line = line.split("#")[0].strip()
        if line:
            prefix, compiler, flags = line.split(None, 2)
            if compiler not in kuon_version.MWCC and compiler not in EEGCC:
                raise SystemExit(f"{path.name}: unknown compiler {compiler}")
            rows.append((prefix, (compiler, flags)))
    return sorted(rows, key=lambda r: -len(r[0]))


def main() -> int:
    p = kuon_version.paths()
    slug = p["slug"]
    rows = read_matched(p["matched"])
    sources = list(dict.fromkeys(r[3] for r in rows))
    flags = read_flags(p["flags"])
    on_disk = set(subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard", "src/*.c", "src/*.s", "src/*.dsm", "src/*.vsm"],
                                 cwd=ROOT, capture_output=True, text=True).stdout.split())
    patch_sources = [f"{KPATCH_DIR}/{f}" for _, _, files in KPATCH for f in files]
    absent = sorted(s for s in sources if not (ROOT / s).exists())
    vu_texts = {s: [f"{os.path.dirname(s)}/{f}" for f in VU_INCLUDE.findall((ROOT / s).read_text())]
                for s in sources if s.endswith(".dsm") and s not in absent}
    stray = sorted(on_disk - set(sources) - set(patch_sources) - {t for v in vu_texts.values() for t in v})
    if stray or absent:
        for s in stray:
            print(f"gen_ninja: {s} is in the tree but "
                  + ("no .dsm includes it" if s.endswith(".vsm") else f"no row of {p['matched'].name} names it"),
                  file=sys.stderr)
        for s in absent:
            print(f"gen_ninja: {p['matched'].name} names {s}, which does not exist", file=sys.stderr)
        return 1
    b = f"build/{slug}"
    incs = {}
    for s, symbol, _ in read_schema(slug):
        name = include_name(s, symbol)
        if s not in sources or f'#include "{name}"' not in (ROOT / s).read_text(errors="replace"):
            print(f"gen_ninja: {schema_path(slug).name} has a row for {s} {symbol}, "
                  + (f'which does not #include "{name}"' if s in sources else "which no matched row names"),
                  file=sys.stderr)
            return 1
        incs.setdefault(s, []).append(f"{b}/inc/{name}")
    py = ".venv/bin/python -I"
    out = [
        f"# Written by tools/gen_ninja.py for target {slug}. Do not edit.",
        f"builddir = {b}",
        "wibo = tools/cc/wibo",
        f"mwld = tools/cc/{kuon_version.COMPILER}/mwldps2.exe",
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
        "rule geninc",
        f"  command = VERSION={slug} {py} tools/gen_data_inc.py",
        "  description = DATA INC",
        "  restat = 1",
        "rule kpatch",
        f"  command = {py} tools/link_kpatch.py $name $out $addr 256 $in",
        "  description = KPATCH $name",
        "rule genlink",
        f"  command = VERSION={slug} {py} tools/gen_link.py",
        "  description = STUBS + LCF",
        "  restat = 1",
        "rule ld",
        f"  command = cd {b} && rm -f kuon.elf && MWLibraries=. ../../$wibo ../../$mwld -nostdlib -keeplocal off -main _start "
        "-o kuon.elf kuon.lcf @link.rsp",
        "  description = LD $out",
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
    headers = patch_headers + sorted(str(h.relative_to(ROOT)) for h in (ROOT / "src").rglob("*.h"))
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
            out += [f"build {o}: {fl[0]} {s} | {' '.join(vu_texts[s])}".rstrip(" |"), f"  flags = {fl[1]}",
                    f"  dir = {os.path.dirname(s)}"]
            continue
        out += [f"build {o}: {fl[0]} {s} | {' '.join(headers + incs.get(s, []))}".rstrip(" |"), f"  flags = {fl[1]}"]
    text = {}
    for lo, _, section, s in rows:
        if section.startswith(".text"):
            text[s] = min(lo, text.get(s, lo))
    for n, ((word, fl), group) in enumerate(game.items()):
        group.sort(key=lambda s: text.get(s, 1 << 32))
        o = " ".join(str(obj_path(p["build"], s).relative_to(ROOT)) for s in group)
        needs = headers + [i for s in group for i in incs.get(s, [])] + ["tools/compile_game.py", "tools/kuon_version.py"]
        out += [f"build {o}: mwcc {' '.join(group)} | {' '.join(needs)}", f"  flags = {fl}", f"  compiler = {word}", f"  count = {len(group)}", f"  rsp = {b}/game{n}.rsp"]
    for s in compiled_before(slug)[1]:
        print(f"gen_ninja: note: {s} is not in the tree; the game is compiled without it before the rest "
              "(tools/compile_game.py)")
    deps = " ".join(objs + [str(p["matched"].relative_to(ROOT)), "tools/gen_link.py"]
                    + ([str(p["symbols"].relative_to(ROOT))] if p["symbols"].exists() else []))
    if incs:
        out.append(f"build {' '.join(i for v in incs.values() for i in v)}: geninc | "
                   f"{schema_path(slug).relative_to(ROOT)} {p['baseelf'].relative_to(ROOT)} "
                   "tools/gen_data_inc.py tools/debug_dump.py")
    out += [
        f"build {b}/kuon.lcf {b}/link.rsp: genlink {deps}",
        f"build {b}/kuon.elf: ld {b}/kuon.lcf {b}/link.rsp",
        f"build {b}/gate.stamp: gate {b}/kuon.elf | tools/check_elf.py config/sha1sums.{slug}.txt",
        f"default {b}/gate.stamp",
        "",
    ]
    (ROOT / "build.ninja").write_text("\n".join(out))
    print(f"gen_ninja: {len(sources)} source(s) for target {slug}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
