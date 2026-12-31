#!/usr/bin/env python3
"""gen_link.py: the stubs and the linker command file of a target's link.

The link is the developer's: Metrowerks' mwldps2 placing objects in one
`main` segment at 0x100000 (docs/DECISIONS.md D2). Every address range that
a tracked source produces is a row of config/matched.<slug>.txt:

    <lo> <hi> <section> <source>

lo/hi (hex, [lo, hi)) is where the object's <section> lands in the base ELF,
<section> the object's own section name (.text, .rodata, .data, .sdata,
.sbss, .bss), <source> the tracked file. Every range between the rows is
still the base's: this tool writes it, from the user's own base ELF at build
time, as a relocatable object build/<slug>/stubs/gap_<lo>.o holding one
section `.stub` (or `.stubbss` past the end of the file's data), so nothing
of the disc is tracked (docs/LEGAL.md). With every range claimed the list of
stubs is empty and the link is sources only.

A stub defines the symbols the sources need that fall inside it: a name of
the form FUN_<8 hex> or D_<8 hex> is its own address; any other name is a
row `<name> <addr>` of config/symbol_addrs.<slug>.txt. The needed names are
read from the compiled objects' undefined symbols, so this runs after the
compiles and before the link. `_start` is always defined.

Outputs: build/<slug>/stubs/*.o, build/<slug>/kuon.lcf and
build/<slug>/link.rsp (the linker's object list).
"""
from __future__ import annotations

import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402

E_FLAGS = 0x20924000  # the base ELF's: 5900, eabi64, mips3
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_NOBITS, SHT_REGINFO = 1, 2, 3, 8, 0x70000006
SHF_WAX = 7
ADDR_NAME = re.compile(r"^(?:FUN|D)_([0-9a-fA-F]{8})$")


def read_matched(path):
    rows = []
    if path.exists():
        for n, line in enumerate(path.read_text().splitlines(), 1):
            line = line.split("#")[0].split()
            if not line:
                continue
            if len(line) != 4:
                raise SystemExit(f"{path.name}:{n}: want <lo> <hi> <section> <source>")
            rows.append((int(line[0], 16), int(line[1], 16), line[2], line[3]))
    rows.sort()
    for a, b in zip(rows, rows[1:]):
        if a[1] > b[0]:
            raise SystemExit(f"{path.name}: rows {a[0]:#x} and {b[0]:#x} overlap")
    return rows


def read_symbols(path):
    out = {}
    if path.exists():
        for line in path.read_text().splitlines():
            line = line.split("#")[0].split()
            if line:
                out[line[0]] = int(line[1], 16)
    return out


def base_symbols(elf_path):
    """name -> address from the base ELF's own symbol table, when it has one
    (the preview build's does; the retail ELF is stripped). A global name
    wins; a static's name is used only when one address carries it."""
    glob, loc = {}, {}
    with open(elf_path, "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        for sym in (tab.iter_symbols() if tab else ()):
            if not sym.name or sym["st_info"]["type"] not in ("STT_FUNC", "STT_OBJECT", "STT_NOTYPE"):
                continue
            if not isinstance(sym["st_shndx"], int):
                continue
            if sym["st_info"]["bind"] == "STB_LOCAL":
                loc.setdefault(sym.name, set()).add(sym["st_value"])
            else:
                glob[sym.name] = sym["st_value"]
    out = {n: next(iter(a)) for n, a in loc.items() if len(a) == 1}
    out.update(glob)
    return out


def linker_symbols(elf_path):
    """name -> value of the base's symbols that lie in no loaded byte: the
    absolute ones and those at or past the segment's end. They are the
    developer's linker script's own (`_stack_size`, `_heap_size`, `_stack`,
    `__bss_size`, `_end`, ...), so the command file defines them."""
    out = {}
    with open(elf_path, "rb") as f:
        e = ELFFile(f)
        tab = e.get_section_by_name(".symtab")
        seg = next(s for s in e.iter_segments() if s["p_type"] == "PT_LOAD" and s["p_filesz"])
        lo, hi = seg["p_vaddr"], seg["p_vaddr"] + seg["p_memsz"]
        for sym in (tab.iter_symbols() if tab else ()):
            if not sym.name or sym["st_info"]["bind"] == "STB_LOCAL" or sym["st_shndx"] == "SHN_UNDEF":
                continue
            # The linker gives its own symbols a section index, so a value
            # inside the segment needs the name: `_stack_size` is 0x100000,
            # the segment's first address.
            if (sym["st_shndx"] == "SHN_ABS" or not lo <= sym["st_value"] < hi
                    or sym.name in ("_stack_size", "_stack", "_heap_size", "_fbss")):
                out[sym.name] = sym["st_value"]
    return out


def all_symbols(p):
    """config/symbol_addrs.<slug>.txt over the base's own table: nothing of
    that table is tracked (docs/LEGAL.md); it is read at build time."""
    out = base_symbols(p["baseelf"])
    out.update(read_symbols(p["symbols"]))
    return out


def obj_path(build, source):
    return build / "obj" / (source.replace("/", "__").rsplit(".", 1)[0] + ".o")


def base_image(elf_path):
    """(vaddr, file bytes, memory end) of the base's one loaded segment."""
    with open(elf_path, "rb") as f:
        e = ELFFile(f)
        seg = next(s for s in e.iter_segments() if s["p_type"] == "PT_LOAD" and s["p_filesz"])
        reg = e.get_section_by_name(".reginfo").data()
        return seg["p_vaddr"], seg.data(), seg["p_vaddr"] + seg["p_memsz"], reg


def write_stub(path, data, size, nobits, symbols, reginfo):
    """A relocatable ELF with one section of `data` (or `size` NOBITS bytes)
    and global symbols at the given offsets."""
    secname = b".stubbss" if nobits else b".stub"
    shstr = b"\0" + secname + b"\0.symtab\0.strtab\0.shstrtab\0.reginfo\0"
    off = {n: shstr.index(n) for n in (secname, b".symtab", b".strtab", b".shstrtab", b".reginfo")}
    strtab = b"\0"
    symtab = struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)
    for name, value in sorted(symbols, key=lambda s: s[1]):
        symtab += struct.pack("<IIIBBH", len(strtab), value, 0, 0x10, 0, 1)
        strtab += name.encode() + b"\0"
    body = b"" if nobits else data
    parts = [body, reginfo, symtab, strtab, shstr]
    offs, pos = [], 52
    for p in parts:
        pos = (pos + 3) & ~3
        offs.append(pos)
        pos += len(p)
    shoff = (pos + 3) & ~3
    sh = [
        (0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (off[secname], SHT_NOBITS if nobits else SHT_PROGBITS, 3 if nobits else SHF_WAX, 0, offs[0], size, 0, 0, 4, 0),
        (off[b".reginfo"], SHT_REGINFO, 0, 0, offs[1], len(reginfo), 0, 0, 4, 0),
        (off[b".symtab"], SHT_SYMTAB, 0, 0, offs[2], len(symtab), 4, 1, 4, 16),
        (off[b".strtab"], SHT_STRTAB, 0, 0, offs[3], len(strtab), 0, 0, 1, 0),
        (off[b".shstrtab"], SHT_STRTAB, 0, 0, offs[4], len(shstr), 0, 0, 1, 0),
    ]
    out = bytearray(shoff + 40 * len(sh))
    out[:52] = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01" + bytes(9), 1, 8, 1, 0, 0, shoff,
                           E_FLAGS, 52, 0, 0, 40, len(sh), 5)
    for p, o in zip(parts, offs):
        out[o:o + len(p)] = p
    for i, s in enumerate(sh):
        out[shoff + 40 * i:shoff + 40 * i + 40] = struct.pack("<10I", *s)
    path.write_bytes(out)


def main() -> int:
    p = kuon_version.paths()
    build = p["build"]
    stubs = build / "stubs"
    stubs.mkdir(parents=True, exist_ok=True)
    for old in stubs.glob("*.o"):
        old.unlink()
    rows = read_matched(p["matched"])
    named = all_symbols(p)
    vaddr, image, mem_end, base_reg = base_image(p["baseelf"])
    file_end = vaddr + len(image)
    gp = struct.unpack("<I", base_reg[20:24])[0]

    # A symbol the base's own table lacks was stripped by the developer's
    # link (an unused variable), so it is not forced (the preview build; a
    # stripped base has no table and every symbol is forced).
    with open(p["baseelf"], "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        kept = {sym.name for sym in tab.iter_symbols()} if tab else None

    # What the sources need, and what they define themselves.
    need, have = {"_start"}, set()
    for src in dict.fromkeys(r[3] for r in rows):
        o = obj_path(build, src)
        claimed = {r[2] for r in rows if r[3] == src}
        with open(o, "rb") as f:
            e = ELFFile(f)
            # A section no relocation and no global symbol of the object
            # reaches is dead: the linker strips it, as the developer's did
            # (newlib's float constant tables, loaded as immediates).
            reached = {s["st_shndx"] for s in e.get_section_by_name(".symtab").iter_symbols()
                       if s["st_info"]["bind"] != "STB_LOCAL" and (kept is None or s.name in kept)}
            for rel in e.iter_sections():
                if rel["sh_type"] in ("SHT_REL", "SHT_RELA"):
                    st = e.get_section(rel["sh_link"])
                    reached |= {st.get_symbol(x["r_info_sym"])["st_shndx"] for x in rel.iter_relocations()}
            for i, sec in enumerate(e.iter_sections()):
                if sec["sh_flags"] & 2 and sec["sh_size"] and sec.name not in claimed and i in reached:
                    raise SystemExit(f"gen_link: {src} emits {sec.name} ({sec['sh_size']} bytes) "
                                     f"and {p['matched'].name} has no row for it")
            for sym in e.get_section_by_name(".symtab").iter_symbols():
                if not sym.name or sym["st_info"]["bind"] == "STB_LOCAL":
                    continue
                (need if sym["st_shndx"] == "SHN_UNDEF" else have).add(sym.name)
    wanted, script = {}, {}
    linker = linker_symbols(p["baseelf"])
    for name in sorted(need - have):
        m = ADDR_NAME.match(name)
        if name in ("end", "_end", "_gp"):
            continue  # the command file defines them below
        if name in linker:
            script[name] = linker[name]
        elif m:
            wanted[name] = int(m.group(1), 16)
        elif name in named:
            wanted[name] = named[name]
        else:
            raise SystemExit(f"gen_link: {name} is undefined: no source defines it and "
                             f"{p['symbols'].name} has no row for it")

    # The gaps between the rows, cut at the end of the file's data.
    gaps, at = [], vaddr
    for lo, hi, _, _ in rows + [(mem_end, mem_end, "", "")]:
        if lo < at or hi > mem_end:
            raise SystemExit(f"gen_link: row {lo:#x}-{hi:#x} lies outside the segment")
        if at < lo:
            if at < file_end < lo:
                gaps += [(at, file_end), (file_end, lo)]
            else:
                gaps.append((at, lo))
        at = hi
    order = sorted([(g[0], "gap", g) for g in gaps] + [(r[0], "row", r) for r in rows])

    lcf = ["MEMORY", "{", "\tmain\t(RWX)\t: ORIGIN = 0x%x,\tLENGTH = 0x0" % vaddr,
           "\theap\t(RW)\t: ORIGIN = AFTER(main),\tLENGTH = 0x0", "}", "",
           "KEEP_SECTION", "{", "\t.stub,", "\t.stubbss", "}", "",
           "SECTIONS", "{", "\t.main\t:", "\t{", "\t\t. = ALIGN(0x80);"]
    link_objs = []
    # The linker strips what nothing refers to, as the developer's link did.
    # While stubs exist the callers of a matched function may be stub bytes,
    # which refer to nothing, so every symbol the sources define is forced
    # active, and every stub too.
    active = sorted(n for n in have if kept is None or n in kept)
    first = True
    placed = set()
    for _, kind, item in order:
        if kind == "row":
            lo, hi, section, src = item
            o = obj_path(build, src)
            # The base's .rodata objects all lie on 8 bytes where the
            # compiler asks for 4 (docs/DECISIONS.md D2).
            if section == ".rodata" and kept is not None:
                lcf += ["\t\tALIGNALL(8);", f"\t\t{o.name} ({section})", "\t\tALIGNALL(1);"]
            # Likewise .sbss: the compiler gives a one-byte variable a section
            # aligned 1, and the base has every one of them on 4 bytes.
            elif section == ".sbss" and kept is not None:
                lcf += ["\t\tALIGNALL(4);", f"\t\t{o.name} ({section})", "\t\tALIGNALL(1);"]
            else:
                lcf.append(f"\t\t{o.name} ({section})")
            if o not in link_objs:
                link_objs.append(o)
            continue
        lo, hi = item
        nobits = lo >= file_end
        syms = [(n, a - lo) for n, a in wanted.items() if lo <= a < hi]
        placed.update(n for n, _ in syms)
        # Each stub has a symbol of its own for FORCE_ACTIVE to name.
        syms.append((f"stub_{lo:08x}", 0))
        active.append(f"stub_{lo:08x}")
        # The link's register masks are the base's; the first stub carries
        # them while stubs exist (a stub is data to the assembler's eye).
        reg = base_reg[:20] + bytes(4) if first else bytes(24)
        first = False
        o = stubs / f"gap_{lo:08x}.o"
        write_stub(o, b"" if nobits else image[lo - vaddr:hi - vaddr], hi - lo, nobits, syms, reg)
        lcf.append(f"\t\t{o.name} ({'.stubbss' if nobits else '.stub'})")
        link_objs.append(o)
    missing = sorted(set(wanted) - placed)
    if missing:
        raise SystemExit("gen_link: these symbols lie inside a claimed range but its source "
                         "does not define them: " + ", ".join(missing))
    lcf += ["\t\t. = ALIGN(0x80);", "\t}\t>\tmain", "", "\t_gp = 0x%x;" % gp,
            *("\t%s = 0x%x;" % kv for kv in sorted(script.items())), "",
            "\t.heap\t:", "\t{", "\t\tend = .;", "\t\t_end = .;", "\t}\t>\theap", "}", ""]
    at = lcf.index("SECTIONS")
    lcf[at:at] = ["FORCE_ACTIVE", "{", ",\n".join("\t" + a for a in active), "}", ""]
    (build / "kuon.lcf").write_text("\n".join(lcf))
    (build / "link.rsp").write_text("\n".join(str(o) for o in link_objs) + "\n")
    print(f"gen_link: {len(rows)} claimed range(s), {len(gaps)} stub(s), {len(wanted)} stub symbol(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
