#!/usr/bin/env python3
"""debug_dump.py: the base ELF's Metrowerks debug information, per source file.

Reads baserom/<slug>/baseelf.elf (`.debug`, `.line`, `.symtab`, `.relmain`)
and writes under baserom/<slug>/debug/, which is never tracked
(docs/LEGAL.md); it refuses to write anywhere else:

    <source path>.txt   functions (type, parameters, locals, line rows,
                        relocations), variables and types of one source file
    tu_map.txt          source file -> address range and functions
    types.txt           every distinct user type once, with the files using it
    index.txt           address -> symbol and source files

`.debug` is DWARF version 1. Tag, attribute, form, fundamental-type, modifier
and location-atom numbers are those of the public specification: UNIX
International, Programming Languages SIG, "DWARF Debugging Information
Format", Revision 1.1.0 (October 1992), https://dwarfstd.org/dwarf1std.html.
What this compiler does that the specification does not say, each measured on
the preview build of 2004-08-02:

- One compile-unit DIE per function, plus one without addresses per source
  file that holds the file's types and variables. Units are grouped by name.
- A variable at unit level is TAG_global_variable for an external one, whether
  the file defines it or only declares it (nothing tells the two apart: every
  file that names it is listed), and TAG_local_variable for a file static.
- Atom 0x80 is a floating-point register, atom 0x82 the 8-byte load of a saved
  integer register (`ld`). Attribute 0x201 is the caller's sp, 0x204 to 0x20c
  the saved s0 to s8, 0x20d on the saved f registers from f20; 0x230 is a list
  of the variables the function uses.
- Register 2 stands both for v0 and for a value the allocator gave no register
  of its own: a parameter still in its argument register reads 2. It is
  printed `r2?` and is not evidence of v0. The same for a float is a stack
  offset equal to the frame size: printed `<offset>(sp)?`, no such slot exists.
- An enumerator's value is as wide as the enumeration's AT_byte_size.
- AT_bit_offset counts from the least significant bit.
- Typedef names, const, volatile, prototypes ("()" against "(void)") and
  block scopes are not recorded. A type without a tag is named `@anon<n>` or
  `@enum` by the compiler, numbered per file.

`.line` is one table per function: u32 length, u32 address, then rows of u32
line, u16 position in the line (0xffff: none), u32 offset from the address;
line 0 ends the function. It names no source file. In this image no row falls
in the line range of another function of its file, and in nearly every file
the lines fall as the addresses rise: the source has its functions in the
reverse of their address order.

What the tool cannot decode is printed raw as `<raw ...>` and counted.

    debug_dump.py       write the files, then print the validation counts
"""
from __future__ import annotations

import bisect
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402

ARRAY, ENUM, PARAM, GLOBAL_SUB, GLOBAL_VAR, BLOCK, LOCAL_VAR, MEMBER, UNIT, STRUCT, SUB, SUBTYPE, UNION = (
    0x01, 0x04, 0x05, 0x06, 0x07, 0x0B, 0x0C, 0x0D, 0x11, 0x13, 0x14, 0x15, 0x17)
(A_SIBLING, A_LOCATION, A_NAME, A_FUND, A_MOD_FUND, A_USER, A_MOD_USER, A_ORDERING, A_SUBSCR, A_SIZE, A_BIT_OFF,
 A_BIT_SIZE, A_ELEMENTS, A_STMT, A_LOW, A_HIGH, A_LANGUAGE, A_PRODUCER, A_RETURN) = (
    0x01, 0x02, 0x03, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x25, 0x2A)
MW_SP, MW_S0, MW_F20, MW_USES = 0x201, 0x204, 0x20D, 0x230
TYPE_ATTRS = (A_FUND, A_MOD_FUND, A_USER, A_MOD_USER)
KNOWN_ATTRS = {A_SIBLING, A_LOCATION, A_NAME, *TYPE_ATTRS, A_ORDERING, A_SUBSCR, A_SIZE, A_BIT_OFF, A_BIT_SIZE,
               A_ELEMENTS, A_STMT, A_LOW, A_HIGH, A_LANGUAGE, A_PRODUCER, A_RETURN, MW_SP, MW_USES,
               *range(MW_S0, MW_F20 + 12)}
# Fundamental types: spelling and size on this target. The sizes of long (8)
# and of Metrowerks' 0xa510 (16) are checked against the records' layouts.
FUND = {0x01: ("char", 1), 0x02: ("signed char", 1), 0x03: ("unsigned char", 1), 0x04: ("short", 2),
        0x05: ("short", 2), 0x06: ("unsigned short", 2), 0x07: ("int", 4), 0x08: ("int", 4),
        0x09: ("unsigned int", 4), 0x0A: ("long", 8), 0x0B: ("long", 8), 0x0C: ("unsigned long", 8),
        0x0E: ("float", 4), 0x0F: ("double", 8), 0x14: ("void", 0), 0xA510: ("mw_a510_128bit", 16)}
REG = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp s8 ra").split()
KIND = {STRUCT: "struct", UNION: "union", ENUM: "enum"}


class Die:
    __slots__ = ("off", "tag", "at", "kids", "path")

    def __init__(self, off, tag, at):
        self.off, self.tag, self.at, self.kids, self.path = off, tag, at, [], None

    def name(self):
        return self.at.get(A_NAME, "")


class Dump:
    def __init__(self, elf_path):
        with open(elf_path, "rb") as f:
            elf = ELFFile(f)
            sec = {s.name: s for s in elf.iter_sections()}
            if ".debug" not in sec or ".line" not in sec:
                raise SystemExit(f"debug_dump: {elf_path} has no .debug/.line section")
            self.debug, self.line = sec[".debug"].data(), sec[".line"].data()
            table = list(sec[".symtab"].iter_symbols())
            rel = sec[".relmain"].data() if ".relmain" in sec else b""
        self.funcs = [(s["st_value"], s["st_size"], s.name) for s in table if s["st_info"]["type"] == "STT_FUNC"]
        self.objects = [(s["st_value"], s["st_size"], s.name) for s in table if s["st_info"]["type"] == "STT_OBJECT"]
        self.relocs = sorted((off, table[info >> 8].name or f"section {table[info >> 8]['st_value']:08x}")
                             for off, info in struct.iter_unpack("<II", rel))
        self.raw = collections.Counter()
        self.at = {}
        self.units = self.tree()
        self.files = collections.OrderedDict()
        for u in self.units:
            self.files.setdefault(u.name(), []).append(u)
        self.names = {}
        for path, units in self.files.items():
            seen = collections.Counter()
            for u in units:
                for d in u.kids:
                    self.own(d, path)
                    if d.tag in KIND:
                        seen[d.name()] += 1
                        n = seen[d.name()]
                        self.names[d.off] = d.name() if n == 1 else f"{d.name()}.{n}"

    def own(self, die, path):
        die.path = path
        for k in die.kids:
            self.own(k, path)

    # ---- .debug --------------------------------------------------------
    def tree(self):
        d, pos, top, stack = self.debug, 0, [], []
        while pos + 4 <= len(d):
            size = struct.unpack_from("<I", d, pos)[0]
            if size < 8:  # a null entry ends a sibling list
                pos += max(size, 4)
                continue
            die = Die(pos, struct.unpack_from("<H", d, pos + 4)[0], self.attributes(pos + 6, pos + size))
            self.at[pos] = die
            while stack and pos >= stack[-1][0]:
                stack.pop()
            (stack[-1][1].kids if stack else top).append(die)
            pos += size
            if die.at.get(A_SIBLING, 0) > pos:
                stack.append((die.at[A_SIBLING], die))
        for die in top:
            if die.tag != UNIT:
                self.raw["DIE outside a compile unit"] += 1
        return [t for t in top if t.tag == UNIT]

    def attributes(self, j, end):
        d, at = self.debug, {}
        while j < end:
            word = struct.unpack_from("<H", d, j)[0]
            j += 2
            name, form = word >> 4, word & 15
            if form in (1, 2, 6):
                val, j = struct.unpack_from("<I", d, j)[0], j + 4
            elif form == 3:
                n = struct.unpack_from("<H", d, j)[0]
                val, j = d[j + 2:j + 2 + n], j + 2 + n
            elif form == 4:
                n = struct.unpack_from("<I", d, j)[0]
                val, j = d[j + 4:j + 4 + n], j + 4 + n
            elif form == 5:
                val, j = struct.unpack_from("<H", d, j)[0], j + 2
            elif form == 7:
                val, j = struct.unpack_from("<Q", d, j)[0], j + 8
            elif form == 8:
                k = d.index(b"\0", j)
                val, j = d[j:k].decode("shift_jis", "backslashreplace"), k + 1
            else:
                self.raw[f"attribute form {form}"] += 1
                break
            if name not in KNOWN_ATTRS:
                self.raw[f"attribute {name:#x}"] += 1
            at[name] = val
        return at

    # ---- types ---------------------------------------------------------
    # A type is ("fund", code), ("ref", DIE offset), ("ptr", type),
    # ("array", bound or None, type) or ("raw", text).
    def bad(self, what, data):
        self.raw[what] += 1
        return ("raw", f"<raw {what} {data.hex() if isinstance(data, bytes) else data}>")

    def typeof(self, die):
        return next((self.type_attr(a, die.at[a]) for a in TYPE_ATTRS if a in die.at), ("fund", 0x14))

    def type_attr(self, attr, val):
        if attr == A_FUND:
            return ("fund", val) if val in FUND else self.bad("fundamental type", f"{val:#x}")
        if attr == A_USER:
            return ("ref", val) if val in self.at else self.bad("type reference", f"{val:#x}")
        width = 2 if attr == A_MOD_FUND else 4
        t = self.type_attr(A_FUND if width == 2 else A_USER, int.from_bytes(val[-width:], "little"))
        for m in reversed(val[:-width]):
            if m != 1:
                return self.bad("type modifier", val)
            t = ("ptr", t)
        return t

    def array(self, die):
        """The dimensions and element type of an array DIE, as nested arrays."""
        b, j, dims = die.at.get(A_SUBSCR, b""), 0, []
        while j < len(b):
            if b[j] == 0 and j + 11 <= len(b):  # FMT_FT_C_C: fundamental index type, constant bounds
                lo, hi = struct.unpack_from("<ii", b, j + 3)
                if lo:
                    return self.bad("array bound", b)
                dims.append(hi + 1 if hi >= 0 else None)
                j += 11
            elif b[j] == 8:  # FMT_ET: the element's type attribute
                attr, form = struct.unpack_from("<H", b, j + 1)[0] >> 4, b[j + 1] & 15
                if attr not in TYPE_ATTRS:
                    break
                data = b[j + 3:]
                t = self.type_attr(attr, data[2:] if form == 3 else int.from_bytes(data, "little"))
                for n in reversed(dims):
                    t = ("array", n, t)
                return t
            else:
                break
        return self.bad("array subscript", b)

    def enumerators(self, die):
        b, j, width, out = die.at.get(A_ELEMENTS, b""), 0, die.at.get(A_SIZE, 4), []
        while j < len(b):
            k = b.find(b"\0", j + width)
            if k < 0:
                out.append((self.bad("enumerator", b[j:])[1], 0))
                break
            out.append((b[j + width:k].decode("shift_jis", "backslashreplace"),
                        int.from_bytes(b[j:j + width], "little")))
            j = k + 1
        if any(v == (1 << 8 * width) - 1 for _, v in out):  # the compiler's narrowest type: all ones is -1
            half = 1 << (8 * width - 1)
            out = [(n, v - 2 * half if v >= half else v) for n, v in out]
        return out

    def size(self, t):
        if t[0] == "fund":
            return FUND[t[1]][1]
        if t[0] == "ptr":
            return 4
        if t[0] == "array":
            n = self.size(t[2])
            return None if n is None or t[1] is None else n * t[1]
        if t[0] == "ref":
            d = self.at[t[1]]
            return self.size(self.array(d)) if d.tag == ARRAY else d.at.get(A_SIZE)
        return None

    def decl(self, t, inner="", names=None):
        """A C declarator of type t around `inner`."""
        names = names or self.names
        if t[0] == "ptr":
            return self.decl(t[1], "*" + inner, names)
        if t[0] == "ref":
            d = self.at[t[1]]
            if d.tag == ARRAY:
                return self.decl(self.array(d), inner, names)
            if d.tag == SUBTYPE:
                inner = f"({inner})" if inner.startswith("*") else inner
                args = ", ".join(self.decl(self.typeof(p), p.name(), names) for p in d.kids if p.tag == PARAM)
                return self.decl(self.typeof(d), f"{inner}({args})", names)
            base = f"{KIND[d.tag]} {names[d.off]}" if d.tag in KIND else self.bad("type tag", f"{d.tag:#x}")[1]
        elif t[0] == "array":
            inner = f"({inner})" if inner.startswith("*") else inner
            return self.decl(t[2], f"{inner}[{'' if t[1] is None else t[1]}]", names)
        else:
            base = FUND[t[1]][0] if t[0] == "fund" else t[1]
        return f"{base} {inner}" if inner else base

    def key(self, off, memo):
        """What makes a user type distinct: its content, with untagged types by content too."""
        if off in memo:
            return memo[off]
        memo[off] = f"cycle {off:#x}"
        d = self.at[off]
        out = [KIND[d.tag], "" if d.name().startswith("@") else d.name(), str(d.at.get(A_SIZE))]
        if d.tag == ENUM:
            out += [f"{n}={v}" for n, v in self.enumerators(d)]
        for m in d.kids:
            out.append(f"{m.name()}@{self.where(m)[0]}:{m.at.get(A_BIT_OFF)}:{m.at.get(A_BIT_SIZE)}:"
                       + self.type_key(self.typeof(m), memo))
        memo[off] = "{" + ";".join(out) + "}"
        return memo[off]

    def type_key(self, t, memo):
        if t[0] == "ptr":
            return "*" + self.type_key(t[1], memo)
        if t[0] == "array":
            return f"[{t[1]}]" + self.type_key(t[2], memo)
        if t[0] == "ref":
            d = self.at[t[1]]
            if d.tag == ARRAY:
                return self.type_key(self.array(d), memo)
            if d.tag == SUBTYPE:
                return "(" + ",".join(self.type_key(self.typeof(p), memo) for p in d.kids) + ")" \
                    + self.type_key(self.typeof(d), memo)
            return self.key(t[1], memo) if d.name().startswith("@") else f"{KIND[d.tag]} {d.name()}"
        return str(t[1])

    def print_type(self, off, names):
        d = self.at[off]
        size = d.at.get(A_SIZE, 0)
        head = f"{KIND[d.tag]} {names[off]}"
        if not size and not d.kids:
            return [f"{head};  /* no definition in the file */"]
        out = [f"{head} {{  /* {size:#x} ({size}) bytes */"]
        if d.tag == ENUM:
            out += [f"    {n} = {v}," for n, v in self.enumerators(d)]
        for m in d.kids:
            if m.tag != MEMBER:
                out.append("    " + self.bad("record child", f"{m.tag:#x}")[1])
                continue
            pos, text = self.where(m)
            t, n = self.typeof(m), self.size(self.typeof(m))
            bits = f" : {m.at[A_BIT_SIZE]}" if A_BIT_SIZE in m.at else ""
            note = f", bit {m.at.get(A_BIT_OFF)}" if bits else ""
            out.append(f"    /* {text if pos is None else f'{pos:#05x}'}{note} */ "
                       f"{self.decl(t, m.name(), names)}{bits};  /* {'?' if n is None else f'{n:#x}'} */")
        return out + ["};"]

    # ---- locations -----------------------------------------------------
    def where(self, die):
        """(offset or address, text) of AT_location."""
        return self.location(die.at.get(A_LOCATION))

    def location(self, b):
        if b is None:
            return None, "no location"
        if len(b) == 5:
            v = int.from_bytes(b[1:], "little")
            if b[0] == 1 and v < 32:
                return None, "r2?" if v == 2 else REG[v]
            if b[0] == 2 and v < 32:
                return 0, f"0x0({REG[v]})"
            if b[0] == 3:
                return v, f"{v:08x}"
            if b[0] == 0x80 and v < 32:
                return None, f"f{v}"
        if len(b) == 6 and b[0] == 4 and b[5] == 7:  # a member: constant, add
            return struct.unpack_from("<I", b, 1)[0], ""
        if len(b) == 11 and b[0] in (1, 2) and b[5] == 4 and b[10] == 7:
            reg, off = struct.unpack_from("<I", b, 1)[0], struct.unpack_from("<i", b, 6)[0]
            if reg < 32:
                return off, f"{off:#x}({REG[reg]})"
        if b[-1] in (6, 0x82) and b[0] == 2:  # a saved register: the same, then the load
            inner = b[:-1]
            if len(inner) in (5, 11):
                return self.location(inner)
        return None, self.bad("location", b)[1]

    # ---- .line ---------------------------------------------------------
    def rows(self, off):
        size, base = struct.unpack_from("<II", self.line, off)
        out = []
        for line, pos, delta in struct.iter_unpack("<IHI", self.line[off + 8:off + size]):
            if pos != 0xFFFF:
                self.raw["line position"] += 1
            out.append((line, base + delta))
        return out


def functions(dump, units):
    """(function DIE, line rows) of a file, in address order."""
    out = [(d, dump.rows(u.at[A_STMT]) if A_STMT in u.at else [])
           for u in units for d in u.kids if d.tag in (SUB, GLOBAL_SUB)]
    return sorted(out, key=lambda x: x[0].at[A_LOW])


def scope(die):
    return "global" if die.tag in (GLOBAL_SUB, GLOBAL_VAR) else "static"


def signature(dump, d):
    args = ", ".join(dump.decl(dump.typeof(p), p.name()) for p in d.kids if p.tag == PARAM)
    return dump.decl(dump.typeof(d), f"{d.name()}({args})")


def span(rows):
    lines = [n for n, _ in rows if n]
    return f"{min(lines)}-{max(lines)}" if lines else "none"


def file_text(dump, path, units, users):
    out = [f"{path}", "",
           "Read from the user's own ELF by tools/debug_dump.py. Never tracked (docs/LEGAL.md).",
           "`r2?`: v0, or a value left where it arrived (a parameter in its argument register);",
           "read the code. `<n>(sp)?`: the same for a float. The rest is in the tool's docstring.", "",
           "==== functions, in address order ===="]
    reloc_at = [r[0] for r in dump.relocs]
    for d, rows in functions(dump, units):
        lo, hi = d.at[A_LOW], d.at[A_HIGH]
        out += ["", f"{lo:08x} {hi - lo:#x} ({hi - lo}) {scope(d)} {d.name()}  lines {span(rows)}",
                f"  {signature(dump, d)}"]
        frame = dump.location(d.at.get(MW_SP))[0]
        saved = [("ra", d.at[A_RETURN])] if A_RETURN in d.at else []
        saved += [(f"s{a - MW_S0}" if a < MW_F20 else f"f{20 + a - MW_F20}", v)
                  for a, v in sorted(d.at.items()) if MW_S0 <= a < MW_F20 + 12]
        if frame is not None or saved:
            out.append(f"  frame {frame if frame is not None else '?'}; saved: "
                       + (", ".join(f"{r} {dump.location(v)[1]}" for r, v in saved) or "none"))

        def place(k):
            pos, text = dump.where(k)
            unplaced = "(sp)" in text and pos == (frame or 0) and dump.typeof(k) == ("fund", 0x0E)
            return text + "?" * unplaced

        def walk(die, depth):
            for k in die.kids:
                if k.tag in (PARAM, LOCAL_VAR):
                    static = "static " if k.tag == LOCAL_VAR and k.at.get(A_LOCATION, b"\0")[0] == 3 else ""
                    what = "param" if k.tag == PARAM else "local"
                    out.append(f"  {'  ' * depth}{what} {place(k):<12} "
                               f"{static}{dump.decl(dump.typeof(k), k.name())}")
                elif k.tag == BLOCK:
                    if (k.at.get(A_LOW), k.at.get(A_HIGH)) != (lo, hi):
                        out.append(f"  {'  ' * depth}block {k.at.get(A_LOW, 0):08x}-{k.at.get(A_HIGH, 0):08x}")
                    walk(k, depth + (die is not d))
                else:
                    out.append("  " + dump.bad("function child", f"{k.tag:#x}")[1])
        walk(d, 0)
        uses = [dump.at[o] for (o,) in struct.iter_unpack("<I", d.at.get(MW_USES, b"")) if o in dump.at]
        if len(uses) * 4 != len(d.at.get(MW_USES, b"")):
            dump.raw["use list reference"] += 1
        if uses:
            out.append("  uses " + ", ".join(u.name() for u in uses))
        near = dump.relocs[bisect.bisect_left(reloc_at, lo):bisect.bisect_left(reloc_at, hi)]
        if near:
            out.append("  relocations against " + ", ".join(dict.fromkeys(n for _, n in near)))
        out.append("  line -> address")
        out += [f"    {n if n else 'end':>5} {a:08x}" for n, a in rows]
    out += ["", "==== variables, in address order ====",
            "(global: this file defines or declares it, the image does not say which)", ""]
    seen = {}
    for u in units:
        for d in u.kids:
            if d.tag in (GLOBAL_VAR, LOCAL_VAR):
                seen[(dump.where(d)[0] or 0, d.name(), d.tag)] = d
    for (addr, name, _), d in sorted(seen.items(), key=lambda x: x[0]):
        n = dump.size(dump.typeof(d))
        others = [short(p) for p in users.get((addr, name), ()) if p != path] if d.tag == GLOBAL_VAR else []
        out.append(f"{addr:08x} {'?' if n is None else f'{n:#x}':>7} {scope(d)} {dump.decl(dump.typeof(d), name)};"
                   + (f"  /* also named in {', '.join(others)} */" if others else ""))
    out += ["", "==== types ===="]
    for off in type_offsets(units):
        out += [""] + dump.print_type(off, dump.names)
    return "\n".join(out) + "\n"


def type_offsets(units):
    return [d.off for u in units for d in u.kids if d.tag in KIND]


def short(path):
    return path.split("Seimei/", 1)[-1]


def types_text(dump, paths):
    memo, order = {}, collections.OrderedDict()
    for raw, units in dump.files.items():
        for off in type_offsets(units):
            order.setdefault(dump.key(off, memo), []).append((paths[raw], off))
    names, total = {}, collections.Counter()
    for n, uses in enumerate(order.values(), 1):
        tag = dump.at[uses[0][1]].name()
        for _, off in uses:
            names[off] = f"@{n}" if tag.startswith("@") else tag
        total[names[uses[0][1]]] += 1
    out = ["Every distinct user type once. An untagged type is @<n>, n its number in this file;",
           "the name in brackets after a source file is the one that file's own dump uses. A tag",
           "marked `variants` has more than one content across the files (an undefined one counts).", ""]
    ranked = sorted(order.values(), key=lambda u: (names[u[0][1]].startswith("@"),
                                                   names[u[0][1]] if names[u[0][1]][0] != "@" else "",
                                                   int(names[u[0][1]][1:]) if names[u[0][1]][0] == "@" else 0))
    for uses in ranked:
        name = names[uses[0][1]]
        out += dump.print_type(uses[0][1], names)
        if total[name] > 1:
            out.append(f"  variants of {name}: {total[name]}")
        per = collections.OrderedDict()
        for p, off in uses:
            per.setdefault(p, []).append(dump.names[off])
        out += ["  in " + ", ".join(short(p) + (f" [{' '.join(n)}]" if name.startswith("@") else "")
                                    for p, n in per.items()), ""]
    return "\n".join(out), len(order), sum(1 for v in total.values() if v > 1)


def check_records(dump):
    """Members inside the record and, in a struct, after the end of the one before.

    Bit fields are checked by bit. The compiler flattens an unnamed struct or
    union member into the record, so a struct whose member starts again at an
    earlier offset is counted apart. Returns (records, flattened, violations).
    """
    count, flat, bad = 0, 0, []
    for d in dump.at.values():
        if d.tag not in (STRUCT, UNION) or not d.kids:
            continue
        count, end, again = count + 1, 0, False
        for m in d.kids:
            pos, n = dump.where(m)[0], dump.size(dump.typeof(m))
            start = (pos or 0) * 8 + m.at.get(A_BIT_OFF, 0)
            stop = start + m.at.get(A_BIT_SIZE, (n or 0) * 8)
            again |= d.tag == STRUCT and start < end
            end = stop
            if pos is None or stop > d.at.get(A_SIZE, 0) * 8:
                bad.append(f"{d.path}: {dump.names[d.off]}.{m.name()} at {pos}, size {n}, record {d.at.get(A_SIZE)}")
        flat += again
    return count, flat, bad


def write(root, rel, text):
    """The tool's only write: refuses a path outside baserom/<slug>/debug/."""
    slug_dir, target = root.parent.resolve(), (root / rel).resolve()
    if ".." in rel.split("/") or slug_dir.parent.name != "baserom" or slug_dir / "debug" not in target.parents:
        raise SystemExit(f"debug_dump: refusing to write {target}: not under {root}")
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_text(text)


def main() -> int:
    if len(sys.argv) > 1:
        print(__doc__)
        return 2
    p = kuon_version.paths()
    if not p["baseelf"].exists():
        raise SystemExit(f"debug_dump: {p['baseelf']} is missing; run ./build.sh")
    root = kuon_version.ROOT / "baserom" / p["slug"] / "debug"
    dump = Dump(p["baseelf"])
    paths = {raw: raw.replace("\\", "/") for raw in dump.files}
    users, owner = collections.defaultdict(list), collections.defaultdict(list)
    sizes, statics = {}, {}
    for raw, units in dump.files.items():
        for u in units:
            for d in u.kids:
                if d.tag in (GLOBAL_VAR, LOCAL_VAR):
                    where = (dump.where(d)[0] or 0, d.name())
                    if paths[raw] not in users[where]:
                        users[where].append(paths[raw])
                    sizes[where], statics[where] = dump.size(dump.typeof(d)), scope(d)
                elif d.tag in (SUB, GLOBAL_SUB):
                    owner[d.at[A_LOW]].append((d.at[A_HIGH] - d.at[A_LOW], d.name(), scope(d), paths[raw]))

    tu = []
    for raw, units in dump.files.items():
        funcs = functions(dump, units)
        write(root, paths[raw] + ".txt", file_text(dump, paths[raw], units, users))
        lo = min((d.at[A_LOW] for d, _ in funcs), default=0)
        hi = max((d.at[A_HIGH] for d, _ in funcs), default=0)
        total = sum(d.at[A_HIGH] - d.at[A_LOW] for d, _ in funcs)
        head = f"{paths[raw]}  {len(funcs)} functions  {lo:08x}-{hi:08x}  {total} bytes"
        tu.append((lo or 1 << 32, "\n".join(
            [head] + [f"    {d.at[A_LOW]:08x} {d.at[A_HIGH] - d.at[A_LOW]:6d} {scope(d)[0].upper()} {d.name()}"
                      f"  lines {span(rows)}" for d, rows in funcs])))
    write(root, "tu_map.txt", "\n".join(t for _, t in sorted(tu)) + "\n")
    text, distinct, variants = types_text(dump, paths)
    write(root, "types.txt", text)

    index = {}
    for addr, size, name in dump.funcs + dump.objects:
        index[(addr, name)] = f"{addr:08x} {size:#8x} -      {name}  (.symtab only)"
    for addr, defs in owner.items():
        for size, name, kind, _ in defs:
            files = ", ".join(dict.fromkeys(short(d[3]) for d in defs))
            index[(addr, name)] = f"{addr:08x} {size:#8x} {kind} {name}()  {files}"
    for (addr, name), files in users.items():
        size = sizes[(addr, name)]
        index[(addr, name)] = f"{addr:08x} {'?' if size is None else f'{size:#x}':>8} {statics[(addr, name)]} {name}" \
                              f"  {', '.join(map(short, files))}"
    write(root, "index.txt", "\n".join(v for _, v in sorted(index.items())) + "\n")

    first = min(owner)
    table = sorted(f for f in dump.funcs if f[0] >= first)
    odd, without = [], []
    for addr, size, name in table:
        defs = owner.get(addr, [])
        if not defs:  # neighbours without debug information make one run
            if without and not any(without[-1][-1][0] < a < addr for a in owner):
                without[-1].append((addr, size, name))
            else:
                without.append([(addr, size, name)])
        elif len(defs) != 1 or defs[0][:2] != (size, name):
            odd.append(f"{addr:08x} {size:#x} {name}: "
                       + "; ".join(f"{d[1]} {d[0]:#x} in {short(d[3])}" for d in defs))
    known = {f[0] for f in table}
    extra = [f"{a:08x} {d[0][1]}" for a, d in sorted(owner.items()) if a not in known]
    records, flat, broken = check_records(dump)
    print(f"debug_dump: {root}: {len(dump.files)} source files, {sum(map(len, owner.values()))} functions, "
          f"{len(users)} variables, {distinct} distinct types ({variants} tags with variants)")
    print(f"functions: {len(table)} in .symtab from {first:08x}; {sum(f[0] in owner for f in table) - len(odd)} in "
          f"exactly one file with the same name and size; {len(odd)} otherwise; {sum(map(len, without))} in no "
          f"file; {len(extra)} only in .debug")
    for run in without:
        print(f"  {run[0][0]:08x}-{run[-1][0] + run[-1][1]:08x} no debug information: {len(run)} functions "
              f"({run[0][2]} to {run[-1][2]}; index.txt has them all)")
    for line in odd + extra:
        print("  " + line)
    print(f"records: {records} checked, {len(broken)} members out of bounds, "
          f"{flat} structs whose offsets do not increase (an unnamed member, flattened)")
    for line in broken:
        print("  " + line)
    print("undecoded: " + (", ".join(f"{k} {v}" for k, v in sorted(dump.raw.items())) or "none"))
    return 0


if __name__ == "__main__":
    sys.exit(main())
