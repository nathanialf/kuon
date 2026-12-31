#!/usr/bin/env python3
"""quick_diff.py <source.c>: compile one TU and compare it with the base.

The inner loop of docs/MATCH.md. Compiles the file with its prefix's flags
(config/flags.<slug>.txt) into the scratch directory build/<slug>/quick/, a
game file in the compiler state of the whole build (tools/compile_game.py),
then compares every function's instructions with the base ELF's at the address
the base's symbol table gives its name (FUN_<addr> is its own address). A relocated field is compared with what the link
would put there: the address of the relocation's symbol plus its addend. What
the base's table does not place by name (a string, a table, a static whose name
several files have) is placed by the first field that refers to it, if the
base has its bytes there; every other reference has to agree. A variable the
file initialises is compared the same way where the base's symbol table
gives its name one address; the initialisers the file includes from
build/<slug>/inc/ are written first (tools/gen_data_inc.py). Prints, per
function, `ok` or the first difference with context, and for a file whose
functions are all equal says so. A
function that cannot be compared is printed as `not compared` with the reason,
and counts as a difference, unless the base has no function of that name at
all (the link stripped it); a static whose name several files have is
compared at the address that lies among the file's other functions, a variable
of that kind at the one the last link gave it, if the base has one there. An
isolated object can pass here and still fail the gate (a section that lands
elsewhere): the gate is the only proof.
"""
from __future__ import annotations

import bisect
import os
import shlex
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import gen_data_inc  # noqa: E402
import kuon_version  # noqa: E402
from compile_game import compile_sources, compiled_before  # noqa: E402
from kuon_elf import ADDR_NAME, Link, base_image, base_symbol_sets, base_symbols, obj_path  # noqa: E402
from gen_ninja import EEGCC, read_flags  # noqa: E402

# Relocation type -> mask of the bits the linker does not fill.
KEEP = {4: 0xFC000000, 5: 0xFFFF0000, 6: 0xFFFF0000, 7: 0xFFFF0000, 2: 0}
R_32, R_26, R_HI16, R_LO16, R_GPREL16 = 2, 4, 5, 6, 7
REL_NAME = {2: "R_MIPS_32", 4: "R_MIPS_26", 5: "R_MIPS_HI16", 6: "R_MIPS_LO16", 7: "R_MIPS_GPREL16"}


def low(word):
    """The signed 16-bit field of a word."""
    return ((word & 0xFFFF) ^ 0x8000) - 0x8000


class Relocations:
    """The relocated fields of one object against the base's.

    An address the base's table gives by name is taken from there. Any other
    symbol belongs to a section of the object that has to be placed first: by
    the first field that refers to it, on the condition that the base holds
    the section's bytes there."""

    def __init__(self, e, vaddr, image, gp, named, statics, own):
        self.secs = list(e.iter_sections())
        self.syms = list(e.get_section_by_name(".symtab").iter_symbols())
        self.vaddr, self.image, self.gp = vaddr, image, gp
        self.named, self.statics, self.own = named, statics, own
        self.chosen = {}  # index of a static several files name -> its address
        self.place = {}  # section index -> (address, who placed it)
        self.by_addr = {}
        for name, addr in named.items():
            self.by_addr.setdefault(addr, name)
        for name, several in statics.items():
            for addr in several:
                self.by_addr.setdefault(addr, name)
        self.addrs = sorted(self.by_addr)
        self.rels, self.lo_of = {}, {}
        for s in self.secs:
            if s["sh_type"] not in ("SHT_REL", "SHT_RELA"):
                continue
            at = s["sh_info"]
            entries = [(x["r_offset"], x["r_info_type"], x["r_info_sym"], x["r_addend"] if x.is_RELA() else None)
                       for x in s.iter_relocations()]
            # ee-gcc 2.96's assembler writes an empty .rela.text beside
            # .rel.text: merge them, never replace.
            self.rels.setdefault(at, {}).update({r[0]: r[1:] for r in entries})
            # A HI16's addend needs the low half: the next LO16 of its symbol.
            for i, (off, kind, sym, _) in enumerate(entries):
                if kind == R_HI16:
                    self.lo_of[at, off] = next((r[0] for r in entries[i + 1:] if r[1] == R_LO16 and r[2] == sym), None)

    def name(self, index):
        sym = self.syms[index]
        return sym.name or self.secs[sym["st_shndx"]].name

    def known(self, index):
        """The address the base gives a symbol of this object, or None."""
        sym = self.syms[index]
        if index in self.chosen:
            return self.chosen[index]
        m = ADDR_NAME.match(sym.name)
        if m:
            return int(m.group(1), 16)
        # `@1381`, `name$1118` and `name.12` carry the compiler's own numbering.
        if sym["st_info"]["bind"] == "STB_LOCAL" and (sym["st_info"]["type"] not in ("STT_FUNC", "STT_OBJECT")
                                                       or set("@$.") & set(sym.name)):
            return None
        if sym["st_info"]["bind"] == "STB_LOCAL" and self.statics and sym.name not in self.own:
            # A static of ours is not another file's global of the same name.
            several = self.statics.get(sym.name, ())
            return next(iter(several)) if len(several) == 1 else None
        return self.named.get(sym.name)

    def address(self, index, addend):
        """Where the base has <symbol + addend>, or None while not known."""
        sym, addr = self.syms[index], self.known(index)
        if addr is not None:
            return addr + addend
        shndx = sym["st_shndx"]
        if not isinstance(shndx, int):
            return None
        at = sym["st_value"] + addend
        for i, s in enumerate(self.syms):
            if s["st_shndx"] == shndx and s["st_value"] <= at < s["st_value"] + s["st_size"]:
                addr = self.known(i)
                if addr is not None:
                    return addr + at - s["st_value"]
        return self.place[shndx][0] + at if shndx in self.place else None

    def put(self, index, addend, target, who):
        """Place the symbol's section so that <symbol + addend> is `target`;
        returns why it cannot be there, or None."""
        sym = self.syms[index]
        shndx = sym["st_shndx"]
        if not isinstance(shndx, int):
            return "the base's symbol table has no such name" if self.statics else None
        sec = self.secs[shndx]
        base = target - addend - sym["st_value"]
        several = self.statics.get(sym.name, ())
        if several and sym["st_info"]["type"] != "STT_SECTION" and not set("@$.") & set(sym.name) \
                and target - addend not in several:
            return "the base has no variable or function of that name there"
        if sec["sh_type"] != "SHT_NOBITS":
            data, off, rel = sec.data(), base - self.vaddr, self.rels.get(shndx, {})
            if not 0 <= off <= len(self.image) - len(data):
                return "that is outside the file's data"
            diff = next((i for i in range(len(data)) if i & ~3 not in rel and data[i] != self.image[off + i]), None)
            if diff is not None:
                return f"the base does not hold this {sec.name} there (byte {diff:#x} of {len(data):#x} differs)"
        self.place[shndx] = (base, who)
        return None

    def base_name(self, addr):
        i = bisect.bisect_right(self.addrs, addr) - 1
        if i < 0:
            return f"{addr:#010x}"
        off = addr - self.addrs[i]
        return self.by_addr[self.addrs[i]] + (f"+{off:#x}" if off else "")

    def differs(self, shndx, off, base_addr, who):
        """The relocated field at `off` of section `shndx`, whose function or
        variable lies so that the field is at `base_addr` in the base: None
        when equal, or what differs. The bits outside the field are equal."""
        kind, index, rela = self.rels[shndx][off]
        data = self.secs[shndx].data()

        def words(delta):
            return (struct.unpack_from("<I", data, off + delta)[0],
                    struct.unpack_from("<I", self.image, base_addr + delta - self.vaddr)[0])

        mine, base = words(0)
        exact = True  # whether the base's fields give the whole address
        if kind == R_32:
            addend, target = mine, base
        elif kind == R_26:
            top = base_addr + 4 & 0xF0000000
            addend, target = (mine & 0x3FFFFFF) << 2, (base & 0x3FFFFFF) << 2 | top
        elif kind == R_GPREL16:
            addend, target = low(mine), self.gp + low(base)
        elif kind == R_HI16:
            lo = self.lo_of.get((shndx, off))
            if lo is None:
                return "a R_MIPS_HI16 without its R_MIPS_LO16"
            mlo, blo = words(lo - off)
            if (mlo ^ blo) & KEEP[R_LO16]:
                return None  # the instruction of the low half differs: reported there
            addend, target = ((mine & 0xFFFF) << 16) + low(mlo), ((base & 0xFFFF) << 16) + low(blo)
        elif kind == R_LO16:
            # Its HI16 has placed the symbol; the field is the low half alone.
            addend, target, exact = low(mine), low(base), False
            hi = max((o for (s, o), l in self.lo_of.items() if s == shndx and l is not None and o < off
                      and self.rels[shndx][o][1] == index), default=None)
            if hi is not None:
                mhi, bhi = words(hi - off)
                addend += (mhi & 0xFFFF) << 16
                target += (bhi & 0xFFFF) << 16
                exact = not (mhi ^ bhi) & KEEP[R_HI16]
        else:
            return None if mine == base else f"relocation type {kind}, which is not resolved here"
        addend, target = addend & 0xFFFFFFFF if rela is None else rela, target & 0xFFFFFFFF
        signed = (addend ^ 0x80000000) - 0x80000000
        shown = f"{REL_NAME[kind]} {self.name(index)}" + (f"{signed:+#x}" if signed else "")
        ours = self.address(index, signed)
        if ours is None:
            why = self.put(index, signed, target, who) if exact else None
            return f"{shown}, base {self.base_name(target)} ({target:#010x}): {why}" if why else None
        ours &= 0xFFFFFFFF
        if kind == R_LO16:
            same = (ours ^ base) & 0xFFFF == 0
        elif kind == R_HI16:
            same = (ours + 0x8000 >> 16 ^ base) & 0xFFFF == 0
        else:
            same = ours == target
        if same:
            return None
        placed = self.place.get(self.syms[index]["st_shndx"])
        first = f", placed by {placed[1]}" if placed and self.known(index) is None else ""
        return f"{shown} ({ours:#010x}{first}), base {self.base_name(target)} ({target:#010x})"


def disasm(words, addr):
    raw = struct.pack("<%dI" % len(words), *words)
    tmp = kuon_version.paths()["build"] / "quick" / "dis.bin"
    tmp.write_bytes(raw)
    r = subprocess.run(["mips-linux-gnu-objdump", "-D", "-b", "binary", "-m", "mips:5900", "-EL", "-z",
                        f"--adjust-vma={addr:#x}", str(tmp)], capture_output=True, text=True)
    return [l.split("\t", 2)[-1].replace("\t", " ") for l in r.stdout.splitlines() if l.startswith("  ")]


def main() -> int:
    if len(sys.argv) != 2:
        print(__doc__)
        return 2
    p = kuon_version.paths()
    if not base_symbols(p["baseelf"]):
        print(f"quick_diff: {p['slug']}'s ELF is stripped, so nothing places a name in it; use tools/build.sh gate, "
              "which names the file and address of the first difference")
        return 2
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
    if compiler in kuon_version.MWCC:
        for f in compiled_before(p["slug"])[1]:
            print(f"note: {f} is not in the tree, so the compiler's state is not the developer's (tools/compile_game.py)")
        r = compile_sources(p, {src: obj}, shlex.split(flags), compiler=compiler)
    else:
        cmd = [*EEGCC[compiler].split(), "-c", *shlex.split(flags), "-nostdinc", "-Isrc/include/sce", "-o", str(obj), src]
        r = subprocess.run(cmd, cwd=kuon_version.ROOT, capture_output=True, text=True)
    if not obj.exists():
        print(r.stdout + r.stderr)
        return 1
    if r.stdout.strip():
        print(r.stdout.strip())
    vaddr, image, _, reginfo = base_image(p["baseelf"])
    gp = struct.unpack("<I", reginfo[20:24])[0]
    named = base_symbols(p["baseelf"])
    table, statics = base_symbol_sets(p["baseelf"])
    # A static several files name: the file's own, where its initialiser is
    # generated or the last link placed it.
    own = {}
    if p["map"].exists():
        mine = obj_path(p["build"], src).name
        for (o, name), at in Link(p).placed.items():
            if o == mine and len(at) == 1 and len(statics.get(name, ())) > 1 and at <= statics[name]:
                own[name] = next(iter(at))
    own.update({symbol: addr for (_, symbol), addr in generated.items() if "." not in symbol})
    named.update(own)
    equal, bad, others, left_out = 0, 0, {}, []
    with open(obj, "rb") as f:
        e = ELFFile(f)
        rel = Relocations(e, vaddr, image, gp, named, statics, own)
        secs, syms = rel.secs, rel.syms
        funcs, variables = [], []

        def static(i):
            return syms[i]["st_info"]["bind"] == "STB_LOCAL"

        for i, sym in enumerate(syms):
            if not isinstance(sym["st_shndx"], int) or not sym.name:
                continue
            kind = sym["st_info"]["type"]
            in_text = secs[sym["st_shndx"]].name.startswith(".text")
            # ee-gcc types a function's symbol only with -g; a global in .text is one.
            if kind == "STT_FUNC" or in_text and not static(i):
                funcs.append(i)
            elif kind == "STT_OBJECT" and not set("@$") & set(sym.name):
                variables.append(i)
        # The functions of one file lie together in the link: a static whose
        # name other files have too is the one among this file's others.
        # At the file's edge it is the one that no function of another file
        # separates from them, or, in one .text (ee-gcc), the one at the same
        # distance as in the object.
        fixed = {i: a for i in funcs if (a := rel.known(i)) is not None}
        names = {syms[i].name for i in funcs}
        first, last = min(fixed.values(), default=0), max(fixed.values(), default=0)
        at = bisect.bisect_left(rel.addrs, first)
        while fixed and at and rel.by_addr[rel.addrs[at - 1]] in names:
            at -= 1
            first = rel.addrs[at]
        at = bisect.bisect_left(rel.addrs, last)
        while fixed and at + 1 < len(rel.addrs) and rel.by_addr[rel.addrs[at + 1]] in names:
            at += 1
            last = rel.addrs[at]
        reasons, stripped = {}, set()
        for i in funcs:
            name = syms[i].name
            if i in fixed:
                continue
            among = [a for a in statics.get(name, ()) if fixed and first <= a <= last]
            beside = {a - syms[j]["st_value"] + syms[i]["st_value"] for j, a in fixed.items()
                      if syms[j]["st_shndx"] == syms[i]["st_shndx"]}
            if len(among) != 1:
                among = [a for a in statics.get(name, ()) if a in beside] or among
            if len(among) == 1:
                rel.chosen[i] = among[0]
            elif name in statics:
                reasons[i] = (f"{len(statics[name])} functions of the base have this name ("
                              + ", ".join(f"{a:#010x}" for a in sorted(statics[name]))
                              + f"), {len(among)} of them among this file's others")
            elif table or statics:
                stripped.add(i)
            else:
                reasons[i] = "no address (the base has no symbol table and the name is not FUN_<addr>)"

        for i in variables:
            sym = syms[i]
            sec, at, size, addr = secs[sym["st_shndx"]], sym["st_value"], sym["st_size"], rel.known(i)
            if sec["sh_type"] == "SHT_NOBITS":
                continue
            if addr is None or not 0 <= addr - vaddr <= len(image) - size:
                left_out.append(sym.name)
                continue
            off, fields = addr - vaddr, rel.rels.get(sym["st_shndx"], {})
            data, why = sec.data(), None
            for k in range(size):
                if at + k & ~3 not in fields:
                    if data[at + k] != image[off + k]:
                        why = f"differs at byte {k:#x} of {size:#x} ({addr + k:#010x})"
                elif not at + k & 3:
                    why = rel.differs(sym["st_shndx"], at + k, addr + k, sym.name)
                    why = why and f"differs at byte {k:#x} of {size:#x} ({addr + k:#010x}): {why}"
                if why:
                    break
            bad += bool(why)
            print(f"{sym.name}: {why or f'ok ({size} bytes of {sec.name})'}")

        for i in funcs:
            sym, addr = syms[i], rel.known(i)
            if i in stripped:
                continue  # listed below
            if addr is None:
                print(f"{sym.name}: not compared: {reasons[i]}")
                bad += 1
                continue
            sec = secs[sym["st_shndx"]]
            n = sym["st_size"] // 4
            if not n:
                print(f"{sym.name}: not compared: its symbol has no size")
                continue
            if not 0 <= addr - vaddr <= len(image) - 4 * n:
                print(f"{sym.name}: not compared: {addr:#010x} is outside the base's file data")
                bad += 1
                continue
            mine = struct.unpack_from("<%dI" % n, sec.data(), sym["st_value"])
            base = struct.unpack_from("<%dI" % n, image, addr - vaddr)
            fields = rel.rels.get(sym["st_shndx"], {})
            diff = why = None
            for k in range(n):
                off = sym["st_value"] + 4 * k
                keep = KEEP.get(fields[off][0], 0xFFFFFFFF) if off in fields else 0xFFFFFFFF
                if (mine[k] ^ base[k]) & keep:
                    diff = k
                elif off in fields:
                    why = rel.differs(sym["st_shndx"], off, addr + 4 * k, sym.name)
                    diff = k if why else None
                if diff is not None:
                    break
            if diff is None:
                print(f"{sym.name}: ok ({n} instructions)")
                equal += 1
                continue
            bad += 1
            print(f"{sym.name}: differs at +{4 * diff:#x} ({addr + 4 * diff:#010x}), instruction {diff + 1} of {n}"
                  + (f", in the relocated field: ours {why}" if why else ""))
            lo, hi = max(0, diff - 5), min(n, diff + 6)
            dm, db = disasm(mine[lo:hi], addr + 4 * lo), disasm(base[lo:hi], addr + 4 * lo)
            print(f"    {'ours':<44}base")
            for i, (a, b) in enumerate(zip(dm, db)):
                mark = ">" if lo + i == diff else " "
                print(f"  {mark} {a:<44}{b}")

        if stripped:
            print("not compared, the base's symbol table has no function of this name with this linkage (the link "
                  "strips one that nothing calls; or the name is wrong): "
                  + ", ".join(syms[i].name for i in sorted(stripped)))

        # The sections the functions placed: their own relocated words (a
        # switch's jump table).
        for shndx, (addr, who) in sorted(rel.place.items()):
            for off in sorted(rel.rels.get(shndx, {})):
                why = rel.differs(shndx, off, addr + off, secs[shndx].name)
                if why:
                    bad += 1
                    print(f"{secs[shndx].name} used by {who}: differs at byte {off:#x} ({addr + off:#010x}): ours {why}")
                    break
        for s in secs:
            if s["sh_flags"] & 2 and s["sh_size"] and not s.name.startswith(".text"):
                others.setdefault(s.name, []).append(s["sh_size"])
    if others:
        print("data sections this object also emits (the gate compares them): " + ", ".join(
            f"{name} ({sum(sizes)} bytes" + (f" in {len(sizes)} sections)" if len(sizes) > 1 else ")")
            for name, sizes in others.items()))
    if left_out:
        print("initialised variables without one address in the base's symbol table, compared only as far as a "
              "function refers to them: " + ", ".join(left_out))
    if not bad and equal:
        print(f"all equal: {equal} functions")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
