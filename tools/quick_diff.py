#!/usr/bin/env python3
"""quick_diff.py <source.c>: compile one TU and compare it with the base.

The inner loop of docs/MATCH.md. Compiles the file with its prefix's flags
(config/flags.<slug>.txt) into the scratch directory build/<slug>/quick/,
then, for every function named FUN_<addr> (or named in
config/symbol_addrs.<slug>.txt), compares its instructions with the base
ELF's at that address. A word a relocation fills is compared outside the
relocated field (the link resolves it; the gate proves it). A variable the
file initialises is compared the same way where the base's symbol table
gives its name one address; the initialisers the file includes from
build/<slug>/inc/ are written first (tools/gen_data_inc.py). Prints, per
function, `ok` or the first differing instruction with context, and for a
file whose functions are all equal the rows to add to
config/matched.<slug>.txt. An isolated object can pass here and still fail
the gate (a wrong relocation target, a section that lands elsewhere): the
gate is the only proof.
"""
from __future__ import annotations

import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import gen_data_inc  # noqa: E402
import kuon_version  # noqa: E402
from gen_link import ADDR_NAME, all_symbols, base_image  # noqa: E402
from gen_ninja import EEGCC, read_flags  # noqa: E402

# Relocation type -> mask of the bits the linker does not fill.
KEEP = {4: 0xFC000000, 5: 0xFFFF0000, 6: 0xFFFF0000, 7: 0xFFFF0000, 2: 0}


def disasm(words, addr):
    raw = struct.pack("<%dI" % len(words), *words)
    tmp = kuon_version.paths()["build"] / "quick" / "dis.bin"
    tmp.write_bytes(raw)
    r = subprocess.run(["mips-linux-gnu-objdump", "-D", "-b", "binary", "-m", "mips:5900", "-EL", "-z",
                        f"--adjust-vma={addr:#x}", str(tmp)], capture_output=True, text=True)
    return [l.split("\t", 2)[-1].replace("\t", " ") for l in r.stdout.splitlines() if l.startswith("  ")]


def mwcc_command(p, src, obj, flags, *extra):
    """The game compile of build.ninja (tools/gen_ninja.py), into another object."""
    return [str(p["wibo"]), str(p["mwcc"]), "-c", *flags.split(), *extra, "-I-", "-cwd", "source", "-ir", "src/Seimei",
            "-i", "src/include", "-i", os.path.relpath(p["build"] / "inc", kuon_version.ROOT), "-o", str(obj), src]


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    p = kuon_version.paths()
    src = os.path.relpath(os.path.abspath(sys.argv[1]), kuon_version.ROOT)
    flags = next((f for pre, f in read_flags(p["flags"]) if src.startswith(pre)), None)
    if flags is None:
        print(f"quick_diff: no row of {p['flags'].name} covers {src}")
        return 2
    quick = p["build"] / "quick"
    quick.mkdir(parents=True, exist_ok=True)
    obj = quick / "tu.o"
    obj.unlink(missing_ok=True)
    generated = gen_data_inc.generate(src)
    compiler, flags = flags
    if compiler == "mwcc":
        cmd = mwcc_command(p, src, obj, flags)
    else:
        cmd = [*EEGCC[compiler].split(), "-c", *flags.split(), "-nostdinc", "-Isrc/include/sce", "-o", str(obj), src]
    r = subprocess.run(cmd, cwd=kuon_version.ROOT, capture_output=True, text=True,
                       env={**os.environ, "MWCIncludes": "src/include"})
    if not obj.exists():
        print(r.stdout + r.stderr)
        return 1
    if r.stdout.strip():
        print(r.stdout.strip())
    vaddr, image, _, _ = base_image(p["baseelf"])
    named = all_symbols(p)
    # A static several files name: the file's own, where its initialiser is generated.
    named.update({symbol: addr for (_, symbol), addr in generated.items() if "." not in symbol})
    rows, bad, others = [], 0, {}
    with open(obj, "rb") as f:
        e = ELFFile(f)
        secs = list(e.iter_sections())
        rels = {}
        for s in secs:
            if s["sh_type"] in ("SHT_REL", "SHT_RELA"):
                # ee-gcc 2.96's assembler writes an empty .rela.text beside
                # .rel.text: merge them, never replace.
                rels.setdefault(s["sh_info"], {}).update(
                    {x["r_offset"]: x["r_info_type"] for x in s.iter_relocations()})
        for sym in e.get_section_by_name(".symtab").iter_symbols():
            if not isinstance(sym["st_shndx"], int) or not sym.name:
                continue
            # (`@1381` and `name$1118` carry the compiler's own numbering.)
            if sym["st_info"]["type"] == "STT_OBJECT" and sym.name in named and not set("@$") & set(sym.name):
                sec, at, size = secs[sym["st_shndx"]], sym["st_value"], sym["st_size"]
                off = named[sym.name] - vaddr
                if sec["sh_type"] != "SHT_NOBITS" and 0 <= off <= len(image) - size:
                    rel = rels.get(sym["st_shndx"], {})
                    diff = next((i for i in range(size) if (at + i & ~3) not in rel
                                 and sec.data()[at + i] != image[off + i]), None)
                    if diff is not None:
                        bad += 1
                    print(f"{sym.name}: " + (f"ok ({size} bytes of {sec.name})" if diff is None else
                                             f"differs at byte {diff:#x} of {size:#x} ({named[sym.name] + diff:#010x})"))
                    continue
            # A static function is compared when the base's own table places
            # its name at one address (the preview build's does).
            if sym["st_info"]["bind"] == "STB_LOCAL" and (sym["st_info"]["type"] != "STT_FUNC"
                                                           or sym.name not in named):
                continue
            # ee-gcc types a function's symbol only with -g; a global in .text is one.
            if sym["st_info"]["type"] != "STT_FUNC" and not secs[sym["st_shndx"]].name.startswith(".text"):
                continue
            m = ADDR_NAME.match(sym.name)
            addr = int(m.group(1), 16) if m else named.get(sym.name)
            if addr is None:
                print(f"{sym.name}: no address (not FUN_<addr>, no row in {p['symbols'].name})")
                bad += 1
                continue
            sec = secs[sym["st_shndx"]]
            n = sym["st_size"] // 4
            mine = struct.unpack_from("<%dI" % n, sec.data(), sym["st_value"])
            base = struct.unpack_from("<%dI" % n, image, addr - vaddr)
            rel = rels.get(sym["st_shndx"], {})
            diff = None
            for i in range(n):
                keep = KEEP.get(rel.get(sym["st_value"] + 4 * i), 0xFFFFFFFF)
                if (mine[i] ^ base[i]) & keep:
                    diff = i
                    break
            if diff is None:
                print(f"{sym.name}: ok ({n} instructions)")
                rows.append((addr, addr + 4 * n, sec.name, src))
                continue
            bad += 1
            print(f"{sym.name}: differs at +{4 * diff:#x} ({addr + 4 * diff:#010x}), instruction {diff + 1} of {n}")
            lo, hi = max(0, diff - 5), min(n, diff + 6)
            dm, db = disasm(mine[lo:hi], addr + 4 * lo), disasm(base[lo:hi], addr + 4 * lo)
            print(f"    {'ours':<44}base")
            for i, (a, b) in enumerate(zip(dm, db)):
                mark = ">" if lo + i == diff else " "
                print(f"  {mark} {a:<44}{b}")
        for s in secs:
            if s["sh_flags"] & 2 and s["sh_size"] and not s.name.startswith(".text"):
                others.setdefault(s.name, []).append(s["sh_size"])
    if others:
        print("data sections this object also emits (each needs its own row, placed by hand): " + ", ".join(
            f"{name} ({sum(sizes)} bytes" + (f" in {len(sizes)} sections)" if len(sizes) > 1 else ")")
            for name, sizes in others.items()))
    if not bad and rows:
        print(f"rows for {p['matched'].name}:")
        for lo, hi, sec, s in sorted(rows):
            print(f"{lo:08x} {hi:08x} {sec} {s}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
