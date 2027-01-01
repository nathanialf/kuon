#!/usr/bin/env python3
"""gen_data_inc.py: write the initialisers no tracked source may hold.

The game's content tables and long runs of values are never committed
(docs/LEGAL.md). The source keeps the developer's definition and includes the
values, which this tool writes at build time from the user's own base ELF:

    static float s_acosf_table[2001] = {
    #include "rta_util/s_acosf_table.inc"
    };

One row of config/data.<slug>.txt per definition, and nothing else, asks for
build/<slug>/inc/<source's base name>/<symbol>.inc:

    <source> <symbol> [type=<type>] [image=@<n>] [hex=<path>,...] [text=<path>,...]
                      [expr=<path>:<expression> from=<function>:<load>/<store>:<stride>[+<offset>]]

symbol  a variable of the file; `<function>.<local>` for an automatic array or
        record a function initialises, or for its static local.
type=   only where the base's debug information does not describe the variable
        (a prebuilt library, a local of a function that was inlined and
        stripped): a C type without spaces, words joined by `_`
        (`unsigned_int[26390]`, `char*[4]`), a tag (`struct_ITEMDATA_ST_[5]`)
        or an untagged record as the file's own dump in baserom/<slug>/debug/
        names it (`@anon9[124]`). Without it the element type, the record
        layout, the enumerators and the count are read from the debug
        information, so the row repeats none of them.
image=  only for an automatic local: the compiler's label (`@1368`) of the
        constant the function copies into it. Without it the constants the
        function refers to are paired with its locals by order and size, and
        the tool stops when that leaves a choice.
hex=    members written in hex (masks, packets): a dotted path from the
        element, array levels left out; `*` is every integer.
text=   unsigned or signed char arrays written as strings, the same way.
expr=   only for an automatic array: the member at <path> is not a constant in
        any row but a run-time expression, `{k}` in it a number of its own per
        row (`expr=id:lpInfo->a_part[{k}].id`, no spaces). The numbers are
        content and are read at build time, never written in the row:
from=   where they are. In <function> each row's member is stored on the stack
        by one <store> (sb, sh, sw, sd) of a register one <load> (lb, lbu, lh,
        lhu, lw, ld) filled, all loads from one unchanged base register, and
        k = (the load's offset - <offset>) / <stride>. The tool stops unless
        every row has exactly one such pair with a whole k, and the copied
        constant holds 0 in the member.

at=     the address in the target's own ELF, where nothing names the object
        and its contents cannot find it. For an assembler source: a block of
        bytes (`type=unsigned_char[<count>]`); the file it includes then holds
        `.byte` lines. For a C source of a stripped target: an object whose
        contents are this version's own; type= is wanted, a pointer in it is
        refused unless it is a `char *`, written as its string; and
        from= then spells the function by its place in the target and the
        array by its offset from the stack pointer:
        from=<first address>-<end address>/<offset>:<load>/<store>:<stride>.

count=  the length of the array in this target, where it is not the describing
        ELF's.
place=  for an object whose contents are not the describing ELF's and whose
        neighbours are no longer at one distance, since a size changed.
        `before`: it lies at the distance the nearest object in front of it
        has. `next`: it lies behind the object of the row above, at the next
        multiple of 16. The gate proves the place.

A pointer is written as the symbol its relocation names, or as the literal
when that is a string constant, cast where the declared type is not a pointer
to char or void (`(unsigned char *)"..."`); a float as the shortest decimal that reads
back to the same bits; an enumeration as its enumerator; a char array as a
string. The tool stops, naming the member, on what an initialiser cannot
say or it does not handle: non-zero padding, a union whose value lies outside
its first member, a record with an unnamed member (the debug information
flattens it), a NaN or infinity, a 128-bit integer, an address without a
relocation. A variable at address 0 was stripped by the developer's link: its
values are not in the image and no row can name it.

A stripped target (`usa`) has no names, types or relocations of its own. For it
they are read from the ELF of the target `described_by` of
tools/kuon_version.py names (`aug2`), which the user needs as well, and the
values from the target's own. A row's object is found in the target by its
contents there: the bytes of the describing ELF, every relocated field left
open, have to occur once, or once at the distance the objects around it have. An
object with other contents is at that distance too, when the nearest objects on
both sides agree on it.
A row whose object is not found that way is refused, never guessed; an object
only this version has is named by at=.

    gen_data_inc.py              every row (what ninja runs)
    gen_data_inc.py <source.c>   the rows of one source (what quick_diff.py runs)
"""
from __future__ import annotations

import bisect
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import debug_dump as dd  # noqa: E402
import kuon_version  # noqa: E402
from kuon_elf import base_image, base_symbols  # noqa: E402

OPTIONS = ("type", "image", "hex", "text", "expr", "from", "at", "count", "place")
LOADS = {"lb": 0x20, "lh": 0x21, "lw": 0x23, "lbu": 0x24, "lhu": 0x25, "ld": 0x37}
STORES = {"sb": (0x28, 1), "sh": (0x29, 2), "sw": (0x2B, 4), "sd": (0x3F, 8)}  # opcode, bytes
SP = 29
R_32, R_26 = 2, 4
SOURCE_ROOT = ("C:\\cs4\\Seimei\\", "Seimei/")  # the image's path of a game source, the tree's
CHARS, CHAR, FLOAT, DOUBLE, VOID = (0x01, 0x02, 0x03), 0x01, 0x0E, 0x0F, 0x14
UNSIGNED = (0x03, 0x06, 0x09, 0x0C)
MARK = "/* Written by tools/gen_data_inc.py from the user's own ELF. Never tracked (docs/LEGAL.md). */"


class Refused(Exception):
    pass


def schema_path(slug):
    return kuon_version.ROOT / "config" / f"data.{slug}.txt"


def include_name(source, symbol):
    """What the source spells between the quotes of its #include."""
    return f"{os.path.splitext(os.path.basename(source))[0]}/{symbol}.inc"


def read_schema(slug):
    """[(source, symbol, options)]"""
    path, rows, seen = schema_path(slug), [], {}
    if not path.exists():
        return rows
    for n, line in enumerate(path.read_text().splitlines(), 1):
        words = line.split("#")[0].split()
        if not words:
            continue
        opts = dict(w.split("=", 1) for w in words[2:] if "=" in w)
        if len(words) < 2 or len(opts) != len(words) - 2 or not set(opts) <= set(OPTIONS):
            raise SystemExit(f"{path.name}:{n}: want <source> <symbol> " + " ".join(f"[{o}=...]" for o in OPTIONS))
        name = include_name(words[0], words[1])
        if name in seen:
            raise SystemExit(f"{path.name}:{n}: {name} is already line {seen[name]}'s")
        seen[name] = n
        rows.append((words[0], words[1], opts))
    return rows


def quote(raw):
    """A C string literal; bytes outside ASCII as three-digit octal, which no
    following character can extend."""
    special = {0x22: '\\"', 0x5C: "\\\\", 0x0A: "\\n", 0x0D: "\\r", 0x09: "\\t"}
    return '"' + "".join(special.get(b) or (chr(b) if 32 <= b < 127 and b != 0x3F else f"\\{b:03o}")
                         for b in raw) + '"'


def copies(words, load, store):
    """[(load's base register, its version, load's offset, store's offset)]
    of each register an instruction `load` fills and `store` puts on the stack
    unchanged, in the order of the code. The version of a register counts the
    writes to it, so two loads have the same base only where both agree."""
    held, version, out, called, slot = {}, [0] * 32, [], False, False
    for w in words:
        if slot:  # after a call and its delay slot every register may have changed
            held, version = {}, [v + 1 for v in version]
        called, slot = False, called
        op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
        off = (w & 0xFFFF ^ 0x8000) - 0x8000
        if op == STORES[store][0]:
            if rs == SP and rt in held:
                out.append((*held[rt], off))
            continue
        called = op == 3 or op == 0 and w & 63 == 9 or op == 1 and rt & 0x1C == 0x10
        # rd of SPECIAL and MMI; rt of the immediates, the integer loads and the coprocessor moves
        written = rd if op in (0, 0x1C) else rt if 8 <= op <= 0x12 or 0x18 <= op <= 0x1B \
            or op in (0x1E, 0x37) or 0x20 <= op <= 0x27 else 0
        held.pop(written, None)
        if op == LOADS[load]:
            held[rt] = (rs, version[rs], off)
        version[written] += written != 0
    return out


def row_numbers(words, load, store, stride, offset, slots):
    """k of each row, whose member is at slots[row] from the stack pointer."""
    found, bases = {}, set()
    for reg, version, source, slot in copies(words, load, store):
        if slot in slots:
            if slot in found:
                raise Refused(f"from=: row {slots.index(slot)} has two {load}/{store} pairs")
            k, rest = divmod(source - offset, stride)
            if rest or k < 0:
                raise Refused(f"from=: row {slots.index(slot)} loads offset {source}, not {offset} + k * {stride}")
            found[slot] = k
            bases.add((reg, version))
    if len(found) != len(slots):
        raise Refused(f"from=: {len(found)} of {len(slots)} rows have a {load}/{store} pair")
    if len(bases) != 1:
        raise Refused("from=: the loads do not share one base register")
    return [found[s] for s in slots]


class Writer:
    described = None  # (address, bytes) of the ELF that describes a stripped target
    direct = (0, 0)  # [lo, hi) of the at= object being read: addresses of the target itself
    place = None  # the row's place=
    end = 0  # of the object located last

    def __init__(self, p):
        self.slug = p["slug"]
        self.base, self.image, _, _ = base_image(p["baseelf"])
        # The ELF with the names, types and relocations: the target's own, or the one that describes it.
        by = kuon_version.DISCS[self.slug].get("described_by")
        elf_path = kuon_version.paths(by)["baseelf"] if by else p["baseelf"]
        self.described = base_image(elf_path)[:2] if by else None
        self.at = {}  # an object's or function's (address, size) in the describing ELF -> its address in the target
        self.dump = dd.Dump(elf_path)
        self.named = base_symbols(elf_path)
        with open(elf_path, "rb") as f:
            elf = ELFFile(f)
            table = list(elf.get_section_by_name(".symtab").iter_symbols())
            rel = elf.get_section_by_name(".relmain").data()
        self.symbols = {i: (s["st_value"], s["st_size"], s.name) for i, s in enumerate(table) if s.name}
        self.relocs = sorted((off, info >> 8) for off, info in struct.iter_unpack("<II", rel))
        self.word_relocs = {off for off, info in struct.iter_unpack("<II", rel) if info & 0xFF in (R_32, R_26)}
        self.reloc_at = [r[0] for r in self.relocs]
        self.hex = self.text = frozenset()
        self.run_time = {}  # (member path, address in the image) -> the expression written there

    # ---- what a row names ----------------------------------------------
    def units(self, source):
        name = source.replace(SOURCE_ROOT[1], SOURCE_ROOT[0], 1).replace("/", "\\")
        return self.dump.files.get(name, [])

    def resolve(self, source, symbol, opts):
        """(address, type) of a row's object."""
        function, _, name = symbol.rpartition(".")
        dies = [d for u in self.units(source) for d in u.kids]
        t = self.parse_type(opts["type"], dies) if "type" in opts else None
        if function:
            f = next((d for d in dies if d.tag in (dd.SUB, dd.GLOBAL_SUB) and d.name() == function), None)
            if f is None:
                raise Refused(f"the debug information has no function {function} in this file")
            local = next((d for d in self.locals(f) if d.name() == name), None)
            if t is None and local is None:
                raise Refused(f"{function} has no local {name} in the debug information: give type= and image=")
            t = t or self.dump.typeof(local)
            if local is not None and local.at.get(dd.A_LOCATION, b"\0")[0] == 3:
                return self.dump.where(local)[0], t
            return self.constant(f, local, t, opts.get("image")), t
        if "image" in opts:
            raise Refused("image= is for a local, <function>.<local>")
        die = next((d for d in dies if d.tag in (dd.GLOBAL_VAR, dd.LOCAL_VAR) and d.name() == name), None)
        if die is not None:
            return self.dump.where(die)[0], t or self.dump.typeof(die)
        if t is None:
            raise Refused("the debug information does not describe it in this file: give type=")
        if name not in self.named:
            raise Refused("no address: the base's symbol table does not give the name one")
        return self.named[name], t

    def parse_type(self, text, dies):
        m = re.fullmatch(r"(@?\w+(?:\.\d+)?)(\**)((?:\[\d+\])*)", text)
        if not m:
            raise Refused(f"type={text}: not understood")
        words = m[1].replace("_", " ")
        code = next((c for c, (n, _) in dd.FUND.items() if n == words), None)
        if code is not None:
            t = ("fund", code)
        else:
            tag = re.sub(r"^(struct|union|enum)_", "", m[1])
            # The file's own record first; a source with no debug information
            # may name a tag another file's describes.
            own = [d for d in dies if d.tag in dd.KIND and self.dump.names[d.off] == tag]
            if not own and not tag.startswith("@"):
                own = [d for d in self.dump.at.values() if d.tag in dd.KIND and d.name() == tag and d.kids]
            if not own:
                raise Refused(f"type={text}: no such type in the debug information")
            t = ("ref", own[0].off)
        for _ in m[2]:
            t = ("ptr", t)
        for n in reversed(re.findall(r"\d+", m[3])):
            t = ("array", int(n), t)
        return t

    def locals(self, die):
        """A function's locals in the order the debug information lists them."""
        for k in die.kids:
            if k.tag == dd.LOCAL_VAR:
                yield k
            elif k.tag == dd.BLOCK:
                yield from self.locals(k)

    def constant(self, function, local, t, label):
        """The address of the constant an automatic local is copied from."""
        lo, hi = (bisect.bisect_left(self.reloc_at, function.at[a]) for a in (dd.A_LOW, dd.A_HIGH))
        found = {self.symbols[i] for _, i in self.relocs[lo:hi]
                 if i in self.symbols and re.fullmatch(r"@\d+", self.symbols[i][2])}
        images = sorted(found, key=lambda s: int(s[2][1:]))
        size = self.dump.size(t)
        if label:
            fits = [s for s in images if s[2] == label]
            if not fits:
                raise Refused(f"{function.name()} does not refer to {label}")
            if fits[0][1] != size:
                raise Refused(f"{label} is {fits[0][1]} bytes, the type {size}")
            return fits[0][0]
        wanted = [(d.off, self.dump.size(self.dump.typeof(d))) for d in self.locals(function)
                  if d.at.get(dd.A_LOCATION, b"\0")[0] != 3 and self.aggregate(self.dump.typeof(d))]
        # The compiler numbers its constants in the order of the text, and the
        # debug information lists the locals in the order of declaration.
        if local is None or [s[1] for s in images] != [n for _, n in wanted]:
            raise Refused(f"the constants {function.name()} refers to ("
                          + ", ".join(f"{s[2]}: {s[1]} bytes" for s in images)
                          + ") do not pair one to one with its locals: give image=")
        return images[[off for off, _ in wanted].index(local.off)][0]

    # ---- where a stripped target has it ----------------------------------
    def candidates(self, addr, n):
        """The addresses in the target whose bytes are those of [addr, addr + n)
        of the describing ELF, relocated fields left open."""
        base, image = self.described
        raw, pattern, at = image[addr - base:addr - base + n], b"", 0
        i = bisect.bisect_left(self.reloc_at, addr)
        while i < len(self.relocs) and self.reloc_at[i] < addr + n:
            k = self.reloc_at[i] - addr
            wild = 4 if self.reloc_at[i] in self.word_relocs else 2
            pattern += re.escape(raw[at:k]) + b"." * wild
            at, i = k + wild, i + 1
        pattern += re.escape(raw[at:])
        return [a for m in re.finditer(b"(?=" + pattern + b")", self.image, re.S)
                if (a := self.base + m.start()) % 4 == addr % 4]

    def locate(self, addr, n):
        """The target's address of [addr, addr + n) of the describing ELF."""
        if not self.described:
            return addr
        if (addr, n) not in self.at:
            found = self.candidates(addr, n)
            if len(found) != 1:  # the distance the nearest objects on both sides have
                around = sorted({(a, size) for a, size, _ in self.symbols.values()
                                 if size >= 6 and self.described[0] <= a < self.described[0] + len(self.described[1])})
                k = bisect.bisect_left(around, (addr, 0))
                sides = [next((c[0] - a for a, size in side if a != addr and len(c := self.candidates(a, size)) == 1), None)
                         for side in (reversed(around[max(0, k - 40):k]), around[k:k + 40])]
                if self.place == "next":
                    found = [self.end + 15 & ~15]
                elif sides[0] is not None and (sides[0] == sides[1] or self.place == "before"):
                    found = [a for a in found if a - addr == sides[0]] or [addr + sides[0]] * (not found)
                else:
                    found = []
            if len(found) != 1:
                raise Refused(f"the target does not hold the {n} bytes {addr:#x} has in the ELF that describes it")
            self.at[addr, n] = found[0]
            self.end = found[0] + n
        return self.at[addr, n]

    # ---- values ----------------------------------------------------------
    def strip(self, t):
        """t with a reference to an array record resolved."""
        while t[0] == "ref" and self.dump.at[t[1]].tag == dd.ARRAY:
            t = self.dump.array(self.dump.at[t[1]])
        return t

    def aggregate(self, t):
        t = self.strip(t)
        return t[0] == "array" or t[0] == "ref" and self.dump.at[t[1]].tag in (dd.STRUCT, dd.UNION)

    def bytes(self, addr, n):
        if self.described and addr and not self.is_direct(addr):
            addr = max(((old, new + addr - old) for (old, size), new in self.at.items() if old <= addr and addr + n <= old + size),
                       default=(0, -1))[1]
        at = addr - self.base
        if not addr or at < 0 or at + n > len(self.image):
            raise Refused("address 0: the developer's link stripped it, its values are not in the image" if not addr
                          else f"{addr:#x} is not in the file's loaded bytes (zero-initialised data needs no row)")
        return self.image[at:at + n]

    def is_direct(self, addr):
        return self.direct[0] <= addr < self.direct[1]

    def integer(self, value, signed, size, path):
        if path in self.hex or "*" in self.hex:
            return f"{value & (1 << 8 * size) - 1:#x}"
        if signed and value == -1 << (8 * size - 1) and size >= 4:
            return f"(-{-value - 1} - 1)"
        return f"{value}U" if not signed and size == 4 and value >> 31 else str(value)

    def real(self, raw, path):
        code = "<f" if len(raw) == 4 else "<d"
        value = struct.unpack(code, raw)[0]
        if value != value or value in (float("inf"), float("-inf")):
            raise Refused(f"{path}: {raw[::-1].hex()} is no decimal constant")
        for digits in range(1, 18):
            text = f"{value:.{digits}g}"
            try:
                if struct.pack(code, float(text)) == raw:
                    break
            except OverflowError:  # rounded up past the largest float
                continue
        text = text if "." in text or "e" in text else text + ".0"
        return text + ("f" if len(raw) == 4 else "")

    def pointer(self, addr, t, path):
        word = struct.unpack("<I", self.bytes(addr, 4))[0]
        if self.is_direct(addr):  # nothing names what it points to, but a string is its own name
            if word and self.strip(t[1]) == ("fund", CHAR):
                at = word - self.base
                if not 0 < at < len(self.image):
                    raise Refused(f"{path}: {word:#x} is not in the target's loaded bytes")
                return quote(self.image[at:self.image.index(b"\0", at)])
            if word:
                raise Refused(f"{path}: a pointer in an object at= names")
            return "0"
        i = bisect.bisect_left(self.reloc_at, addr)
        if i == len(self.relocs) or self.reloc_at[i] != addr:
            if word:
                raise Refused(f"{path}: {word:#x} is a pointer without a relocation")
            return "0"
        value, size, name = self.symbols.get(self.relocs[i][1], (0, 0, ""))
        if self.described:  # the target's word is the address of the same thing, or the gate fails
            base, image = self.described
            off = struct.unpack_from("<I", image, addr - base)[0] - value
        else:
            off = word - value
        if name.startswith("@"):
            if self.described:
                size = self.image.index(b"\0", word - self.base) + 1 - (word - self.base)
            raw = self.image[word - self.base:word - self.base + size]
            if off or b"\0" not in raw or raw.index(b"\0") != size - 1:
                raise Refused(f"{path}: {name}+{off:#x} is not a string constant")
            return self.string_cast(t, path) + quote(raw[:-1])
        if not re.fullmatch(r"[A-Za-z_]\w*", name):
            raise Refused(f"{path}: its relocation names no C symbol ({name or 'a section'})")
        if not off:
            return name if self.decays(name, value) else f"&{name}"
        step = self.dump.size(t[1])
        if not step or off % step or not self.decays(name, value):
            raise Refused(f"{path}: points {off:#x} bytes into {name}")
        return f"{name} + {off // step}"

    def string_cast(self, t, path):
        """The cast a literal needs to initialise a pointer of type t: the
        compiler takes an array of char for a `char *` or a `void *` only."""
        to = self.strip(t[1])
        if to[0] == "fund" and to[1] in (CHAR, VOID):
            return ""
        name = self.dump.decl(t)
        if "@" in name:
            raise Refused(f"{path}: a string where the type is a pointer to an untagged record")
        return f"({name})"

    def decays(self, name, value):
        """Whether the bare name is the address: an array or a function."""
        if any(f[0] == value and f[2] == name for f in self.dump.funcs):
            return True
        for units in self.dump.files.values():
            for d in (k for u in units for k in u.kids):
                if d.tag in (dd.GLOBAL_VAR, dd.LOCAL_VAR) and d.name() == name and self.dump.where(d)[0] == value:
                    return self.strip(self.dump.typeof(d))[0] == "array"
        return True  # a prebuilt library's data: not described; the compiler checks the use

    def value(self, addr, t, path=""):
        """The initialiser of the object of type t at addr."""
        t = self.strip(t)
        if (path, addr) in self.run_time:
            if any(self.bytes(addr, self.dump.size(t))):
                raise Refused(f"{path}: expr= names it, but the copied constant is not 0 there")
            return self.run_time.pop((path, addr))
        if t[0] == "ptr":
            return self.pointer(addr, t, path)
        if t[0] == "array":
            return self.array(addr, t, path)
        size = self.dump.size(t)
        if t[0] == "ref":
            d = self.dump.at[t[1]]
            if d.tag in (dd.STRUCT, dd.UNION):
                return self.record(addr, d, path)
            if d.tag != dd.ENUM:
                raise Refused(f"{path}: a member of tag {d.tag:#x}")
            v = int.from_bytes(self.bytes(addr, size), "little")
            names = {n & (1 << 8 * size) - 1: e for e, n in reversed(self.dump.enumerators(d))}
            return names.get(v, str(v))
        if t[0] != "fund" or size not in (1, 2, 4, 8):
            raise Refused(f"{path}: type {self.dump.decl(t)} is not handled")
        raw = self.bytes(addr, size)
        if t[1] in (FLOAT, DOUBLE):
            return self.real(raw, path)
        i = bisect.bisect_left(self.reloc_at, addr)
        if size == 4 and i < len(self.relocs) and self.reloc_at[i] == addr and not self.is_direct(addr):
            raise Refused(f"{path}: an integer that holds an address")
        signed = t[1] not in UNSIGNED
        return self.integer(int.from_bytes(raw, "little", signed=signed), signed, size, path)

    def array(self, addr, t, path):
        el = self.strip(t[2])
        if t[1] is None:
            raise Refused(f"{path}: an array without a count: give type=")
        if el[0] == "fund" and el[1] in CHARS and (el[1] == 0x01 or path in self.text):
            return quote(self.bytes(addr, t[1]).rstrip(b"\0"))
        return "{" + ", ".join(self.elements(addr, t, path)) + "}"

    def elements(self, addr, t, path):
        step = self.dump.size(t[2])
        return [self.value(addr + i * step, t[2], path) for i in range(t[1])]

    def record(self, addr, d, path):
        return "{" + ", ".join(self.members(addr, d, path)) + "}"

    def members(self, addr, d, path):
        size, covered, end, out = d.at.get(dd.A_SIZE, 0), 0, 0, []
        for m in d.kids[:1] if d.tag == dd.UNION else d.kids:
            t, at = self.dump.typeof(m), self.dump.where(m)[0]
            n, where = self.dump.size(t), f"{path}.{m.name()}".lstrip(".")
            low, bits = 8 * at + m.at.get(dd.A_BIT_OFF, 0), m.at.get(dd.A_BIT_SIZE, 8 * n)
            if low < end:
                raise Refused(f"{where}: overlaps the member before it (an unnamed union or struct member)")
            end = low + bits
            covered |= (1 << bits) - 1 << low
            if dd.A_BIT_SIZE not in m.at:
                out.append(self.value(addr + at, t, where))
                continue
            v = int.from_bytes(self.bytes(addr + at, n), "little") >> m.at.get(dd.A_BIT_OFF, 0) & (1 << bits) - 1
            signed = t[0] == "fund" and t[1] not in UNSIGNED
            out.append(self.integer(v - (1 << bits) if signed and v >> bits - 1 else v, signed, n, where))
        if int.from_bytes(self.bytes(addr, size), "little") & ~covered:
            raise Refused(f"{path or 'the element'}: bytes outside its members are not zero"
                          + (" (a union is initialised by its first)" if d.tag == dd.UNION else ""))
        return out

    # ---- a member that is a run-time expression --------------------------
    def member_at(self, t, path):
        """(offset, size) of a member of a record type."""
        at = 0
        for name in path.split("."):
            t = self.strip(t)
            record = t[0] == "ref" and self.dump.at[t[1]]
            m = next((m for m in record.kids if m.name() == name), None) if record else None
            if m is None or dd.A_BIT_SIZE in m.at:
                raise Refused(f"expr=: {path} is not a plain member of the element")
            at, t = at + self.dump.where(m)[0], self.dump.typeof(m)
        return at, self.dump.size(t)

    def expressions(self, source, symbol, opts, addr, t):
        """The run_time map of a row with expr= and from=."""
        path, _, template = opts["expr"].partition(":")
        m = re.fullmatch(r"([\w/-]+):(\w+)/(\w+):([1-9]\d*)(?:\+(\d+))?", opts["from"])
        if template.count("{k}") != 1:
            raise Refused("expr=: want <member>:<expression with one {k}>")
        if not m or m[2] not in LOADS or m[3] not in STORES:
            raise Refused("from=: want <function>:<load>/<store>:<stride>[+<offset>]")
        function, load, store, stride, offset = m[1], m[2], m[3], int(m[4]), int(m[5] or 0)
        if "at" in opts:
            place = re.fullmatch(r"(0x[0-9a-f]+)-(0x[0-9a-f]+)/(\d+)", function)
            if not place:
                raise Refused("from=: with at=, want <first address>-<end address>/<offset from sp>")
            lo, hi, frame = int(place[1], 16), int(place[2], 16), int(place[3])
            words = struct.unpack(f"<{(hi - lo) // 4}I", self.image[lo - self.base:hi - self.base])
            return self.numbered(words, load, store, stride, offset, frame, addr, t, path, template)
        f = next((d for u in self.units(source) for d in u.kids
                  if d.tag in (dd.SUB, dd.GLOBAL_SUB) and d.name() == function), None)
        name = symbol.rpartition(".")[2]
        local = next((d for d in self.locals(f) if d.name() == name), None) if f else None
        frame, place = self.dump.where(local) if local else (None, "")
        if frame is None or not place.endswith("(sp)"):
            raise Refused(f"from=: the debug information places no {name} on the stack of {function}")
        lo, hi = f.at[dd.A_LOW], f.at[dd.A_HIGH]
        self.locate(lo, hi - lo)
        words = struct.unpack(f"<{(hi - lo) // 4}I", self.bytes(lo, hi - lo))
        return self.numbered(words, load, store, stride, offset, frame, addr, t, path, template)

    def numbered(self, words, load, store, stride, offset, frame, addr, t, path, template):
        at, size = self.member_at(t[2], path)
        if size != STORES[store][1]:
            raise Refused(f"from=: {store} does not store the {size} bytes of {path}")
        step = self.dump.size(t[2])
        numbers = row_numbers(words, load, store, stride, offset, [frame + n * step + at for n in range(t[1])])
        return {(path, addr + n * step + at): template.replace("{k}", str(k)) for n, k in enumerate(numbers)}

    def find(self, source, symbol, opts):
        """resolve(), and at= of a C source: the object is there in the target."""
        self.direct = (0, 0)
        if "at" not in opts:
            return self.resolve(source, symbol, opts)
        if not self.described or "type" not in opts:
            raise Refused("at= in a C source is for a target without debug information, and wants type=")
        t = self.parse_type(opts["type"], [d for u in self.units(source) for d in u.kids])
        addr, size = int(opts["at"], 16), self.dump.size(self.strip(t))
        if not 0 <= addr - self.base <= len(self.image) - size:
            raise Refused(f"{addr:#x} is not in the file's loaded bytes")
        self.direct = (addr, addr + size)
        return addr, t

    # ---- the file --------------------------------------------------------
    def text_of(self, source, symbol, opts):
        """The address, and the lines between the braces of the definition."""
        if source.endswith(".s"):
            m = re.fullmatch(r"unsigned_char\[(\d+)\]", opts.get("type", ""))
            if set(opts) != {"type", "at"} or not m:
                raise Refused("an assembler source wants at=<address> type=unsigned_char[<count>]")
            addr, size = int(opts["at"], 16), int(m[1])
            if not 0 <= addr - self.base <= len(self.image) - size:
                raise Refused(f"{addr:#x} is not in the file's loaded bytes")
            raw = self.image[addr - self.base:][:size]
            return addr, "\n".join([MARK, *("\t.byte\t" + ",".join(map(str, raw[i:i + 16])) for i in range(0, size, 16))]) + "\n"
        addr, t = self.find(source, symbol, opts)
        self.hex, self.text = (frozenset(opts.get(o, "").split(",")) - {""} for o in ("hex", "text"))
        t = self.strip(t)
        if "count" in opts:
            if t[0] != "array" or not self.described:
                raise Refused("count= is for an array of a target another ELF describes")
            t = ("array", int(opts["count"]), t[2])
        self.place = opts.get("place")
        if self.place not in (None, "before", "next"):
            raise Refused("place=: want before or next")
        if addr and not self.is_direct(addr):
            self.locate(addr, self.dump.size(t))
        self.run_time = {}
        if "expr" in opts or "from" in opts:
            if not {"expr", "from"} <= set(opts) or "." not in symbol or t[0] != "array" or t[1] is None:
                raise Refused("expr= and from= go together, on an automatic array with a count")
            self.run_time = self.expressions(source, symbol, opts, addr, t)
        if t[0] == "array":
            if t[1] is None:
                raise Refused("an array without a count: give type=")
            items = self.elements(addr, t, "")
            single = self.strip(t[2])[0] == "fund"
        elif self.aggregate(t):
            items, single = self.members(addr, self.dump.at[t[1]], ""), False
        else:
            raise Refused("a single value belongs in the source")
        if self.run_time:
            raise Refused(f"expr=: {len(self.run_time)} row(s) did not reach the member")
        lines, line = [MARK], ""
        for item in items:
            if line and (not single or len(line) + len(item) > 96):
                lines.append(line)
                line = ""
            line += (" " if line else "") + item + ","
        where = addr if self.is_direct(addr) else self.locate(addr, self.dump.size(t))
        return where, "\n".join(lines + [line]) + "\n"


def generate(source=None):
    """Write the .inc files of one source, or of every row: {(source, symbol): address}."""
    p = kuon_version.paths()
    rows = [r for r in read_schema(p["slug"]) if source in (None, r[0])]
    if not rows:
        return {}
    writer, failed, done = Writer(p), 0, {}
    for src, symbol, opts in rows:
        out = p["build"] / "inc" / include_name(src, symbol)
        try:
            done[src, symbol], text = writer.text_of(src, symbol, opts)
        except Refused as e:
            print(f"gen_data_inc: {src} {symbol}: {e}", file=sys.stderr)
            out.unlink(missing_ok=True)
            failed += 1
            continue
        out.parent.mkdir(parents=True, exist_ok=True)
        if not out.exists() or out.read_text() != text:
            out.write_text(text)
    if failed:
        raise SystemExit(f"gen_data_inc: {failed} of {len(rows)} row(s) refused")
    return done


def extents(slug):
    """[lo, hi) of every row's object in the base. The strings its pointers name lie elsewhere."""
    writer, out = Writer(kuon_version.paths(slug)), []
    for src, symbol, opts in read_schema(slug):
        if src.endswith(".s"):
            addr = int(opts["at"], 16)
            out.append((addr, addr + int(re.search(r"\d+", opts["type"])[0])))
            continue
        addr, t = writer.find(src, symbol, opts)
        t, writer.place = writer.strip(t), opts.get("place")
        size = writer.dump.size(("array", int(opts["count"]), t[2]) if "count" in opts else t)
        addr = addr if "at" in opts else writer.locate(addr, size)
        out.append((addr, addr + size))
    return sorted(out)


def main() -> int:
    if len(sys.argv) > 2 or sys.argv[1:2] in (["-h"], ["--help"]):
        print(__doc__)
        return 2
    source = os.path.relpath(os.path.abspath(sys.argv[1]), kuon_version.ROOT) if len(sys.argv) == 2 else None
    print(f"gen_data_inc: {len(generate(source))} initialiser(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
