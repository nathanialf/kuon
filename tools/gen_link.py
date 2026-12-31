#!/usr/bin/env python3
"""gen_link.py: the stubs and the linker command file of a target's link.

The link is the developer's: Metrowerks' mwldps2 placing objects in one
`main` segment at 0x100000 (docs/DECISIONS.md D2). Every address range that
a tracked source produces is a row of config/matched.<slug>.txt:

    <lo> <hi> <section> <source>

lo/hi (hex, [lo, hi)) is where the object's <section> lands in the base ELF,
<section> the object's own section name (.text, .vutext, .rodata, .data,
.sdata, .sbss, .bss), <source> the tracked file. Every range between the rows is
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

The command file has the structure of Metrowerks' own for the PlayStation 2
(docs/DECISIONS.md D2): one alignment per kind of section, and `_gp`, the
sizes and the start and end symbols computed by the linker from the layout.
Where one kind ends and the next begins (script_steps) is read from the base's
symbol table, because the stubs beside it have fixed addresses; a base
without a table gives only the place of `_gp`. Bytes the linker itself writes
(alignment fill, the words of the command file) go into no stub.

Outputs: build/<slug>/stubs/*.o, build/<slug>/kuon.lcf and
build/<slug>/link.rsp (the linker's object list).
"""
from __future__ import annotations

import os
import re
import struct
import sys
from typing import NamedTuple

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


def base_symbol_sets(elf_path):
    """(globals, statics) of the base ELF's own symbol table: name -> address,
    and name -> every address a static of that name has."""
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
    return glob, loc


def base_symbols(elf_path):
    """name -> address from the base ELF's own symbol table, when it has one
    (the preview build's does; the retail ELF is stripped). A global name
    wins; a static's name is used only when one address carries it."""
    glob, loc = base_symbol_sets(elf_path)
    out = {n: next(iter(a)) for n, a in loc.items() if len(a) == 1}
    out.update(glob)
    return out


def align_up(value, n):
    return -(-value // n) * n


def script_symbols(elf_path):
    """(symbols, starts) from the base's symbol table: name -> value of the
    globals without a type, the developer's command file's own among them, and
    section name -> address of the first object's section of that name. Both
    are empty for a stripped base."""
    symbols, starts = {}, {}
    with open(elf_path, "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        for sym in (tab.iter_symbols() if tab else ()):
            kind, value = sym["st_info"]["type"], sym["st_value"]
            if kind == "STT_SECTION" and sym.name:
                starts[sym.name] = min(value, starts.get(sym.name, value))
            elif kind == "STT_NOTYPE" and sym["st_info"]["bind"] == "STB_GLOBAL" and sym["st_shndx"] != "SHN_UNDEF":
                symbols[sym.name] = value
    return symbols, starts


# The least alignment the developer's command file gives every object's
# section of a kind (docs/DECISIONS.md D2). crt0's .text stands before the
# first of them.
SECTION_ALIGN = {
    ".text": 8, ".vutext": 8, ".data": 8, ".vudata": 8, ".rodata": 8, ".rdata": 8,
    ".init": 4, ".ctor": 4, ".vtables": 4, ".sdata": 4, ".sbss": 4, ".scommon": 4, "SCOMMON": 4,
    ".bss": 8, ".common": 8, "COMMON": 8, ".vubss": 8,
}


class Step(NamedTuple):
    """A place where the command file does more than list objects."""
    at: int  # the location counter before the lines
    to: int  # and after them
    lead: int  # the alignment the lines begin with
    kind: str  # the kind of section that follows
    lines: list
    fill: bytes  # what the linker writes in [at, to)


def script_steps(symbols, starts, rows, funcs_end, vaddr, mem_end, gp):
    """The steps in address order. Each formula's result is known from the
    base (or from the step's own addresses) and compared here, so a wrong
    formula stops the build and not only a wrong byte."""
    small = gp - 0x7FF0  # _gp's formula, read backwards
    if small % 0x80:
        raise SystemExit(f"gen_link: the base's _gp {gp:#x} is not ALIGN(0x80) + 0x7ff0")
    set_gp = "_gp = ALIGN(0x80) + 0x7ff0;"
    if "__data_start" not in symbols:
        return [Step(small, small, 0x80, "", [set_gp, ". = ALIGN(0x80);"], b"")]
    steps = []

    def step(at, to, lead, kind, *lines, words=()):
        fill = struct.pack("<%dI" % len(words), *words)
        steps.append(Step(at, to, lead, kind, list(lines), fill + bytes(to - at - len(fill))))

    if rows and rows[0][0] == vaddr:  # crt0, the one object placed by name
        step(rows[0][1], align_up(rows[0][1], 0x10), 0x10, ".text", ". = ALIGN(0x10);")
    # The two words after the last function are the file's, "for the EE pipeline".
    if align_up(funcs_end + 8, 0x80) == starts[".vutext"]:
        step(funcs_end, starts[".vutext"], 1, ".vutext", "WRITEW 0x0;", "WRITEW 0x0;", ". = ALIGN(0x80);",
             words=(0, 0))
    data = symbols["__data_start"]
    step(data, starts[".data"], 1, ".data", "__data_start = .;", ". = ALIGN(0x80);")
    step(starts[".rodata"], starts[".rodata"], 0x80, ".rodata", ". = ALIGN(0x80);")
    tables = symbols["__static_init"]
    # The file aligns to 0x80 again for .rdata, which no object has.
    step(tables, small, 0x80, ".sdata", ". = ALIGN(0x80);", ". = ALIGN(0x10);", "__static_init = .;", "__static_init_end = .;",
         "__exception_table_start__ = .;", "__exception_table_end__ = .;", "_overlay_group_addresses = .;",
         "WRITEW ADDR(.main);", "__data_end = .;", "__data_size = __data_end - __data_start;", set_gp,
         ". = ALIGN(0x80);", words=(vaddr,))
    step(symbols["_fbss"], symbols["_fbss"], 0x80, ".sbss", ". = ALIGN(0x80);", "_fbss = .;")
    bss = symbols["__bss_start"]
    step(bss, starts[".bss"], 1, ".bss", "__bss_start = .;", ". = ALIGN(0x80);")
    step(mem_end, mem_end, 0x80, "", ". = ALIGN(0x80);", "__bss_end = .;", "__bss_size = __bss_end - __bss_start;")

    values = {"__static_init_end": tables, "__exception_table_start__": tables, "__exception_table_end__": tables,
              "_overlay_group_addresses": tables, "__data_end": tables + 4, "__data_size": tables + 4 - data,
              "_gp": gp, "__bss_end": mem_end, "__bss_size": mem_end - bss, "end": mem_end, "_end": mem_end}
    wrong = [n for n, v in values.items() if symbols.get(n) != v]
    wrong += [f"the step at {s.at:#x}" for s in steps
              if s.to not in (s.at, align_up(s.at, 0x10), align_up(s.at + 4 * sum("WRITEW" in x for x in s.lines), 0x80))]
    if wrong:
        raise SystemExit("gen_link: the command file's formulas do not give the base's value for " + ", ".join(wrong))
    return steps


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
    # stripped base has an empty table and every symbol is forced).
    with open(p["baseelf"], "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        table = [s for s in tab.iter_symbols() if s.name] if tab else []
    kept = {s.name for s in table} or None
    funcs_end = max((s["st_value"] + s["st_size"] for s in table if s["st_info"]["type"] == "STT_FUNC"), default=0)

    # What the sources need, and what they define themselves.
    need, have, aligns, vubss = {"_start"}, set(), {}, []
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
                aligns.setdefault((src, sec.name), set()).add(sec["sh_addralign"])
                # dvp-as gives every object this section, empty here; it needs
                # no row, but the linker wants a place for it.
                if sec.name == ".vubss" and not sec["sh_size"]:
                    vubss.append(o)
                if sec["sh_flags"] & 2 and sec["sh_size"] and sec.name not in claimed and i in reached:
                    raise SystemExit(f"gen_link: {src} emits {sec.name} ({sec['sh_size']} bytes) "
                                     f"and {p['matched'].name} has no row for it")
            for sym in e.get_section_by_name(".symtab").iter_symbols():
                if not sym.name or sym["st_info"]["bind"] == "STB_LOCAL":
                    continue
                (need if sym["st_shndx"] == "SHN_UNDEF" else have).add(sym.name)
    # What the command file defines itself. The typed constants are the
    # developer's choices, which only the base's symbol table records.
    symbols, starts = script_symbols(p["baseelf"])
    steps = script_steps(symbols, starts, rows, funcs_end, vaddr, mem_end, gp)
    # The base's symbol of .vubss stands at the end of memory, after the
    # alignment that precedes __bss_end.
    if vubss:
        steps[-1].lines[1:1] = [f"{o.name} (.vubss)" for o in vubss]
    typed = [n for n in ("_heap_size", "_stack", "_stack_size", "_align_segment") if n in symbols]
    heap_size = "_heap_size" in typed and symbols["_heap_size"] == symbols.get("_stack", 0) - mem_end
    if heap_size:
        typed.remove("_heap_size")
    defined = {line.split(" = ")[0] for s in steps for line in s.lines if " = " in line}
    defined |= {"end", "_end", "_heap_size" if heap_size else "end", *typed}

    wanted = {}
    for name in sorted(need - have - defined):
        m = ADDR_NAME.match(name)
        if m:
            wanted[name] = int(m.group(1), 16)
        elif name in named:
            wanted[name] = named[name]
        else:
            raise SystemExit(f"gen_link: {name} is undefined: no source defines it and "
                             f"{p['symbols'].name} has no row for it")

    def linkers_own(at, to, fill=b""):
        """Whether [at, to) holds what the linker writes there by itself."""
        want = fill or bytes(to - at)
        return (image[at - vaddr:to - vaddr] == want[:max(0, file_end - at)]
                and not any(at <= a < to for a in wanted.values()))

    for s in steps:
        if not linkers_own(s.at, s.to, s.fill):
            raise SystemExit(f"gen_link: the base's bytes {s.at:#x}-{s.to:#x} are not what the command file writes")

    # Rows and steps in address order, and a stub for each gap between them,
    # cut at the end of the file's data. A gap that is only the alignment of
    # what follows is the linker's; a stub starts where the kind's alignment
    # puts it when the bytes before that are fill.
    order, align, at, gaps = [], 1, vaddr, 0
    events = sorted([(r[0], 1, r) for r in rows] + [(s.at, 0, s) for s in steps] + [(mem_end, 2, None)],
                    key=lambda x: x[:2])
    for start, what, item in events:
        if start < at or start > mem_end or (what == 1 and item[1] > mem_end):
            raise SystemExit(f"gen_link: {start:#x} lies outside the segment or inside a claimed range")
        kind = item[2] if what == 1 else item.kind if what == 0 else ""
        # crt0 comes before the first ALIGNALL.
        kind_align = SECTION_ALIGN[kind] if kind and start != vaddr else align
        # (An object can have several sections of one name, each with its own
        # alignment; the gate shows which of them comes first.)
        leads = {item.lead} if what == 0 else {1} if what == 2 else {
            max(kind_align, a) for a in aligns.get((item[3], kind), {1})}
        if at < start and not (start in {align_up(at, a) for a in leads} and linkers_own(at, start)):
            for lo, hi in ((at, min(start, file_end)), (max(at, file_end), start)):
                if lo < hi:
                    first = align_up(lo, align)
                    if first < hi and linkers_own(lo, first):
                        lo = first
                    order.append(("gap", (lo, hi), align if lo % align == 0 else 4))
                    gaps += 1
        align = kind_align
        if what == 1:
            order.append(("row", item, align))
            at = item[1]
        elif what == 0:
            order.append(("step", item, align))
            at = item.to

    lcf = ["MEMORY", "{", "\tmain\t(RWX)\t: ORIGIN = 0x%x,\tLENGTH = 0x0" % vaddr,
           "\theap\t(RW)\t: ORIGIN = AFTER(main),\tLENGTH = 0x0", "}", "",
           "KEEP_SECTION", "{", "\t.vutext,", "\t.vudata,", "\t.vubss,", "\t.stub,", "\t.stubbss", "}", "",
           "SECTIONS", "{", *(f"\t{n} = {symbols[n]:#x};" for n in typed),
           "\t.main\t:", "\t{", "\t\t. = ALIGN(0x80);"]
    link_objs = []
    # The linker strips what nothing refers to, as the developer's link did.
    # While stubs exist the callers of a matched function may be stub bytes,
    # which refer to nothing, so every symbol the sources define is forced
    # active, and every stub too.
    active = sorted(n for n in have if kept is None or n in kept)
    first = True
    placed = set()
    align = 1
    for kind, item, wants in order:
        lines = [f"\t\t{line}" for line in item.lines] if kind == "step" else []
        # A step's ALIGNALL follows its lines, as in the developer's file.
        lcf += lines + ([f"\t\tALIGNALL({wants:#x});"] if wants != align else [])
        align = wants
        if kind == "step":
            continue
        if kind == "row":
            lo, hi, section, src = item
            o = obj_path(build, src)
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
        raise SystemExit("gen_link: these symbols lie inside a claimed range whose source "
                         "does not define them, or in the linker's own fill: " + ", ".join(missing))
    lcf += ["\t\t. = ALIGN(%s);" % ("_align_segment" if "_align_segment" in typed else "0x80"),
            "\t}\t>\tmain", "", "\t.heap\t:", "\t{", "\t\tend = .;", "\t\t_end = .;",
            *(["\t\t_heap_size = _stack - _end;"] if heap_size else []), "\t}\t>\theap", "}", ""]
    at = lcf.index("SECTIONS")
    lcf[at:at] = ["FORCE_ACTIVE", "{", ",\n".join("\t" + a for a in active), "}", ""]
    (build / "kuon.lcf").write_text("\n".join(lcf))
    (build / "link.rsp").write_text("\n".join(str(o) for o in link_objs) + "\n")
    print(f"gen_link: {len(rows)} claimed range(s), {gaps} stub(s), {len(wanted)} stub symbol(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
