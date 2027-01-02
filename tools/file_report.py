#!/usr/bin/env python3
"""file_report.py: the whole rebuilt ELF against the base, beyond the gate.

    file_report.py [ELF]    print one line per part of the file (default build/<slug>/kuon.elf)
    file_report.py --write  the same, into docs/<slug>/WHOLE_FILE.md with a table per
                            source file, and the detail into build/<slug>/file_report.txt

A REPORT, not a gate: tools/whole_file.py, which the gate runs, decides what
is equal and compares more (the order of a file's variables, which records share
a type). It needs a base with a symbol table and debug sections (`aug2`). The tracked file holds counts and the names
of our own sources; names, types and lines of the base stand only in the
detail, which stays untracked (docs/LEGAL.md).

The table's columns, for the 209 source files `.debug` describes:

.debug, .line   bytes of the base, and ours less the base's
types           records, enumerations and types of functions called by pointer:
                the base's that ours lacks / ours that the base lacks, by content.
                An extra one is a declaration or a header our file uses and the
                developer's did not, or a member that differs
arrays          array types, ours less the base's. The compiler writes one per
                spelling: `float a[4]` is a type of its own each time, a
                typedef (`sceVu0FVECTOR a`) is one for all its uses. Too many
                in ours: a typedef of the developer's is spelled out here
variables       unit-level variables only in the base / only in ours
names, order, places
                functions whose parameters, locals or `uses` list differ in name or
                type; only in order or block; only in register or stack slot
sequence        `yes`: the types of the unit come in the base's order.
                The compiler writes them by address in its heap (bits 2 to 11,
                read in mwccps2.exe at 0x50c82a), so the order counts the bytes
                it allocated between two types: declarations, names, macros
lines           line tables equal / equal up to one offset / different
numbers         numbered local symbols (`@12`, `x$34`) with another number than the
                base's; right exactly when the text before them is (counter_check.py)

The second table has the intervals between two numbered symbols of a file in which the
compiler counted more or less for the base's text than for ours (`tools/text_cost.py --lost`,
whose docstring has what each construct costs).
"""
from __future__ import annotations

import bisect
import collections
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import debug_dump as dd  # noqa: E402
import kuon_version  # noqa: E402
import text_cost  # noqa: E402
from compile_game import GAME  # noqa: E402
from version_text import target_tree  # noqa: E402
from whole_file import NUMBER, unnumbered  # noqa: E402

HEAD = ("sh_type", "sh_flags", "sh_addr", "sh_info", "sh_addralign", "sh_entsize")
COLUMNS = (".debug", "±", ".line", "±", "types", "arrays", "variables", "names", "order", "places", "sequence", "lines", "numbers")


def symbol_key(s, name):
    return name, s["st_info"]["bind"][4:], s["st_info"]["type"][4:], s["st_value"], s["st_size"]


def compare_symbols(a, b):
    """(texts for the table, detail lines) of two symbol lists."""
    exact = collections.Counter(symbol_key(s, s.name) for s in a) & collections.Counter(symbol_key(s, s.name) for s in b)
    ca, cb = (collections.Counter(symbol_key(s, unnumbered(s.name)) for s in t) for t in (a, b))
    same = (ca & cb).total()
    lines = [f"  {sign} {value:08x} {size:6} {bind:<6} {kind:<7} {name}"
             for sign, only in (("+", ca - cb), ("-", cb - ca))
             for (name, bind, kind, value, size), _ in sorted(only.items(), key=lambda x: x[0][3])]
    return (f"{exact.total()} of {len(b)} symbols equal, {same - exact.total()} more but for the number in the name, "
            f"{(ca - cb).total()} ours only, {(cb - ca).total()} the base's only; "
            f"{sum(symbol_key(s, unnumbered(s.name)) != symbol_key(t, unnumbered(t.name)) for s, t in zip(a, b))} in another place"), lines


def compare_relocs(a, b, sa, sb):
    x, y = ([(o, i & 255, t[i >> 8]["st_value"]) for o, i in struct.iter_unpack("<II", d)] for d, t in ((a, sa), (b, sb)))
    same = (collections.Counter(x) & collections.Counter(y)).total()
    return f"{same} of {len(y)} equal in offset, type and address; {sum(p != q for p, q in zip(x, y))} out of order"


class Unit:
    """What `.debug` and `.line` say about one source file."""

    def __init__(self, dump, path):
        self.dump, units = dump, dump.files[path]
        self.debug = sum(self.extent(u) for u in units)
        self.funcs, self.vars, self.types, self.arrays = {}, collections.Counter(), collections.Counter(), 0
        self.sequence, self.shared, self.show = [], collections.defaultdict(list), {}
        self.lines = 0
        for u in units:
            if dd.A_STMT in u.at:
                self.lines += struct.unpack_from("<I", dump.line, u.at[dd.A_STMT])[0]
            for d in u.kids:
                if d.tag in (dd.SUB, dd.GLOBAL_SUB):
                    self.funcs[d.at[dd.A_LOW]] = d, dump.rows(u.at[dd.A_STMT])
                    self.share(d, d.name() + "()")
                elif d.tag in (dd.GLOBAL_VAR, dd.LOCAL_VAR):
                    self.vars[dd.scope(d), d.name(), self.ty(dump.typeof(d))] += 1
                    self.share(d, "")
                elif d.tag == dd.ARRAY:
                    self.arrays += 1
                    self.sequence.append(self.ty(dump.array(d)))
                elif d.tag == dd.SUBTYPE:  # one per spelling, as an array; without a user where the link took the function
                    k = "function", "", 0, self.ty(("ref", d.off))
                    self.types[k] += 1
                    self.show[k] = d.off
                elif d.tag in dd.KIND:
                    k = self.record(d)
                    self.types[k] += 1
                    self.sequence.append(k)
                    self.show[k] = d.off
                    self.share(d, k[1] or f"{k[0]} of {k[2]} bytes ({', '.join(m.name() for m in d.kids[:2])}, ...)")

    def extent(self, u):
        return u.at.get(dd.A_SIBLING, len(self.dump.debug)) - u.off

    def share(self, die, owner):
        """Which declarations use the same array type."""
        for d in (die, *die.kids):
            ref = d.at.get(dd.A_USER) or int.from_bytes(d.at.get(dd.A_MOD_USER, b"")[-4:], "little")
            if ref in self.dump.at and self.dump.at[ref].tag == dd.ARRAY and (d is not die or not die.kids):
                self.shared[ref].append(f"{owner}{'.' * bool(owner)}{d.name()}")
            if d is not die and d.tag == dd.BLOCK:
                self.share(d, owner)

    def ty(self, t):
        """A type without the tag of its record: kind and size."""
        if t[0] == "ptr":
            return "*" + self.ty(t[1])
        if t[0] == "array":
            return f"[{t[1]}]" + self.ty(t[2])
        if t[0] != "ref":
            return str(t[1])
        d = self.dump.at[t[1]]
        if d.tag == dd.ARRAY:
            return self.ty(self.dump.array(d))
        if d.tag == dd.SUBTYPE:
            return "(" + ",".join(self.ty(self.dump.typeof(p)) for p in d.kids) + ")" + self.ty(self.dump.typeof(d))
        return f"{dd.KIND[d.tag]}:{d.at.get(dd.A_SIZE, 0)}"

    def record(self, d):
        name = "" if d.name().startswith("@") else d.name()
        if d.tag == dd.ENUM:
            return "enum", name, d.at.get(dd.A_SIZE, 0), tuple(self.dump.enumerators(d))
        return dd.KIND[d.tag], name, d.at.get(dd.A_SIZE, 0), tuple(
            (m.name(), self.dump.where(m)[0], m.at.get(dd.A_BIT_OFF), m.at.get(dd.A_BIT_SIZE), self.ty(self.dump.typeof(m)))
            for m in d.kids)

    def function(self, d):
        """(names and types, order and blocks, places) of a function's DIE."""
        names, order, places = collections.Counter(), [], [sorted((a, v) for a, v in d.at.items() if a >= dd.MW_SP and a != dd.MW_USES)]

        def walk(die, depth):
            for k in die.kids:
                what = k.tag, k.name(), self.ty(self.dump.typeof(k)) if k.tag != dd.BLOCK else ""
                names[what] += k.tag != dd.BLOCK
                order.append((depth, *what))
                places.append((k.at.get(dd.A_LOCATION), k.at.get(dd.A_LOW), k.at.get(dd.A_HIGH)))
                walk(k, depth + 1)
        walk(d, 0)
        uses = [self.dump.at[o].name() for (o,) in struct.iter_unpack("<I", d.at.get(dd.MW_USES, b"")) if o in self.dump.at]
        names.update(("uses", u) for u in uses)
        return (+names, self.ty(self.dump.typeof(d)), d.tag), (order, uses), places


def shifted(a, b):
    """0: equal line rows; 1: equal up to one offset; 2: different."""
    if a == b:
        return 0
    steps = {x[0] - y[0] for x, y in zip(a, b) if x[0] and y[0]}
    return 1 if len(a) == len(b) and len(steps) == 1 and all((bool(x[0]), x[1]) == (bool(y[0]), y[1]) for x, y in zip(a, b)) else 2


def compare_unit(a, b):
    """(cells, detail lines) of one source file; a is ours."""
    c, out = collections.Counter(), []
    lack, extra = b.types - a.types, a.types - b.types
    for sign, only, u in (("-", lack, b), ("+", extra, a)):
        for k in only:
            text = [f"function {k[3]}"] if k[0] == "function" else u.dump.print_type(u.show[k], u.dump.names)
            out += [f"  type {sign} {text[0]}", *(f"       {sign} {t}" for t in text[1:])]
    va, vb = a.vars, b.vars
    out += [f"  variable {sign} {' '.join(v)}" for sign, only in (("-", vb - va), ("+", va - vb)) for v in only]
    for at, (d, rows) in b.funcs.items():
        if at not in a.funcs:
            out.append(f"  function - {d.name()}")
            c["names"] += 1
            continue
        mine = a.funcs[at]
        x, y = a.function(mine[0]), b.function(d)
        kind = next((k for k, p, q in zip(("names", "order", "places"), x, y) if p != q), None)
        c[kind] += 1
        if kind:
            what = [f"{sign}{' '.join(map(str, n[1:]))}" for sign, only in (("-", y[0][0] - x[0][0]), ("+", x[0][0] - y[0][0])) for n in only]
            out.append(f"  {kind:<6} {d.name()}: " + ", ".join(what))
        c["lines", shifted(mine[1], rows)] += 1
    # Declarations that share an array type in the base and not in ours: a typedef.
    groups = {n: i for i, v in a.shared.items() for n in v}
    for v in b.shared.values():
        known = [n for n in dict.fromkeys(v) if n in groups]
        if len({groups[n] for n in known}) > 1:
            out.append("  one array type (a typedef): " + ", ".join(known))
    return {"types": (lack.total(), extra.total()), "arrays": a.arrays - b.arrays,
            "variables": ((vb - va).total(), (va - vb).total()), **{k: c[k] for k in ("names", "order", "places")},
            "sequence": a.sequence == b.sequence, "lines": tuple(c["lines", i] for i in range(3))}, out


def compare(p, elf_path):
    """({part of the file: verdict}, {source file: cells}, detail lines)."""
    parts, detail = {}, []
    with open(elf_path, "rb") as f, open(p["baseelf"], "rb") as g:
        mine, base = ELFFile(f), ELFFile(g)
        for what, a, b in (("ELF header", mine.header, base.header),
                           *((f"program header {i}", x.header, y.header)
                             for i, (x, y) in enumerate(zip(mine.iter_segments(), base.iter_segments())))):
            diff = [f"{k} {a[k]}, want {b[k]}" for k in b if a[k] != b[k]]
            parts[what] = "; ".join(diff) or "equal"
        ours, theirs = ({s.name: s for s in e.iter_sections()} for e in (mine, base))
        if ".symtab" not in theirs or ".debug" not in theirs:
            raise SystemExit(f"file_report: {p['baseelf']} has no symbol table or debug sections; its gate is the whole file")
        sa, sb = (list(t[".symtab"].iter_symbols()) for t in (ours, theirs))
        for name in dict.fromkeys([*theirs, *ours]):
            if name not in ours or name not in theirs:
                parts[name] = "absent" if name not in ours else "not in the base"
                continue
            a, b = ours[name].data(), theirs[name].data()
            text = []
            if a != b:
                text = [f"differs: {len(a)} bytes, want {len(b)}"]
                if name == ".symtab":
                    said, detail = compare_symbols(sa, sb)
                    text.append(said)
                elif name == ".relmain":
                    text.append(compare_relocs(a, b, sa, sb))
                elif name == ".reginfo":
                    text += [f"{r} mask {x:08x}, want {y:08x}" for r, x, y in zip(
                        ("integer", "coprocessor 0", "FPU", "VU0", "coprocessor 3", "gp"),
                        struct.unpack("<6I", a), struct.unpack("<6I", b)) if x != y]
            text += [f"{k} {ours[name][k]}, want {theirs[name][k]}" for k in HEAD if ours[name][k] != theirs[name][k]]
            parts[name or "(null)"] = "; ".join(text) or "equal"
        detail = [".symtab", *detail]
        if ".debug" not in ours or ".line" not in ours:
            return parts, {}, detail
        statics = collections.defaultdict(dict)
        for i, t in enumerate((sa, sb)):  # a numbered local's place and kind name it in both tables
            for s in t:
                if NUMBER.search(s.name):
                    statics[symbol_key(s, unnumbered(s.name))][i] = s.name
    da, db = dd.Dump(elf_path), dd.Dump(p["baseelf"])
    root = kuon_version.DISCS[p["slug"]].get("source_root", "")
    tail = lambda path: path.replace("\\", "/").split("/Seimei/")[-1]  # noqa: E731
    ours, theirs = ({tail(x): x for x in d.files} for d in (da, db))
    files, total = {}, collections.Counter()
    for name in ours.keys() - theirs.keys():
        detail.append(f"==== {name}: not in the base's .debug")
    for name, path in theirs.items():
        if name not in ours:
            detail.append(f"==== {name}: only in the base's .debug")
            continue
        a, b = Unit(da, ours[name]), Unit(db, path)
        cells, out = compare_unit(a, b)
        files[name] = {".debug": b.debug, "d": a.debug - b.debug, ".line": b.lines, "l": a.lines - b.lines, **cells}
        detail += [f"==== {name}", *out]
    owner = sorted((lo, d.at[dd.A_HIGH], n) for n, x in theirs.items() for u in db.files[x] for d in u.kids
                   if d.tag in (dd.SUB, dd.GLOBAL_SUB) for lo in [d.at[dd.A_LOW]])
    users = numbered_users(db, owner)
    for key, names in statics.items():
        if len(names) == 2 and names[0] != names[1]:
            total[users.get(key[3], "?")] += 1
    for name, cells in files.items():
        cells["numbers"] = total.pop(name, 0)
    detail += [f"{n} numbered symbols that differ have no file" for n in [total.total()] if n]
    same = [n for n in theirs if n in ours]
    f = list(files.values())
    parts[".debug"] += (f"; {len(same)} of {len(theirs)} source files" + (
        " in the base's order" if list(ours) == list(theirs) else " in another order") + (
        ", by the developer's paths" if all(ours[n] == theirs[n] for n in same) else f", not by the developer's paths under {root}")
        + f"; {sum(x['types'] == (0, 0) and x['variables'] == (0, 0) for x in f)} files with the base's types and variables, "
        f"{sum(x['sequence'] for x in f)} in its order; functions: {sum(x['names'] for x in f)} differ in names or types, "
        f"{sum(x['order'] for x in f)} in order, {sum(x['places'] for x in f)} in places")
    tables = [sum(x["lines"][i] for x in f) for i in range(3)]
    parts[".line"] += f"; of {sum(tables)} tables {tables[0]} equal, {tables[1]} up to one offset"
    return parts, files, detail


def numbered_users(dump, owner):
    """Address of an object -> the source file whose function or variable refers to it, from the relocations."""
    with open(kuon_version.paths()["baseelf"], "rb") as f:
        elf = ELFFile(f)
        table = list(elf.get_section_by_name(".symtab").iter_symbols())
        rel = [(o, table[i >> 8]["st_value"]) for o, i in struct.iter_unpack("<II", elf.get_section_by_name(".relmain").data())]
    lows, out = [x[0] for x in owner], {}
    spans = sorted((s["st_value"], s["st_value"] + s["st_size"]) for s in table if s["st_info"]["type"] == "STT_OBJECT" and s["st_size"])
    held = collections.defaultdict(list)
    for at, value in rel:
        i = bisect.bisect_right(lows, at) - 1
        if i >= 0 and at < owner[i][1]:
            out.setdefault(value, owner[i][2])
        else:
            j = bisect.bisect_right(spans, (at, 1 << 40)) - 1
            if j >= 0 and at < spans[j][1]:
                held[spans[j][0]].append(value)
    for path, units in dump.files.items():
        for u in units:
            for d in u.kids:
                if d.tag == dd.LOCAL_VAR:
                    out.setdefault(dump.where(d)[0], path.replace("\\", "/").split("/Seimei/")[-1])
    todo = list(out)
    while todo:
        a = todo.pop()
        for v in held.get(a, ()):
            if v not in out:
                out[v] = out[a]
                todo.append(v)
    return out


def cells_of(c):
    pair = lambda x: f"{x[0]} / {x[1]}" if any(x) else "0"  # noqa: E731
    return [str(c[".debug"]), f"{c['d']:+d}", str(c[".line"]), f"{c['l']:+d}", pair(c["types"]), f"{c['arrays']:+d}", pair(c["variables"]),
            str(c["names"]), str(c["order"]), str(c["places"]), "yes" if c["sequence"] else "no", " / ".join(map(str, c["lines"])), str(c["numbers"])]


def main() -> int:
    args = [a for a in sys.argv[1:] if a not in ("--write", "--report")]
    if len(args) > 1 or any(a.startswith("-") for a in args):
        print(__doc__)
        return 2
    p = kuon_version.paths()
    parts, files, detail = compare(p, args[0] if args else p["elf"])
    wide = max(map(len, parts))
    for name, text in parts.items():
        print(f"{name:<{wide}}  {text}")
    if "--write" not in sys.argv:
        return 0
    out = p["build"] / "file_report.txt"
    out.write_text("\n".join(detail) + "\n", encoding="utf-8")
    gaps = text_cost.intervals(p, [f"Seimei/{n}" for n in sorted(files)], str(target_tree(p["slug"], GAME)))
    open_gaps = [g for g in gaps if g[1]]
    doc = [f"# The whole file: {kuon_version.DISCS[p['slug']]['region']}", "",
           "Written by `tools/build.sh report` (`tools/file_report.py`): the rebuilt ELF against the base,",
           "part by part. A report; the gate's own comparison is `tools/whole_file.py`, and what is open, with the",
           "reasons, `config/open.aug2.txt` (`docs/DECISIONS.md`, \"The gate on the whole file\"). The columns are explained in the tool's docstring.", "",
           "| part | against the base |", "|---|---|", *(f"| `{n}` | {t} |" for n, t in parts.items()), "",
           f"## By source file ({len(files)})", "",
           "| source | " + " | ".join(COLUMNS) + " |", "|---|" + "---:|" * len(COLUMNS),
           *(f"| {n} | " + " | ".join(cells_of(c)) + " |" for n, c in sorted(files.items(), key=lambda x: (-abs(x[1]["d"]), x[0]))), "",
           f"## Where the compiler counted another text ({len(open_gaps)} of {len(gaps)} intervals)", "",
           "An interval lies between two numbered symbols of a file. `by` is what the compiler counted for the base",
           "less what it counted for ours; `lines` are our lines between the two (`+`: and the code made behind them;",
           "`code`: that alone). Which construct it was the number does not say, so these are sites and not text.", "",
           "| source | lines | by | functions |", "|---|---|---:|---|",
           *(f"| {n.removeprefix('Seimei/')} | {lines} | {by:+d} | {functions} |" for n, by, _, lines, functions in open_gaps), ""]
    (p["docs"] / "WHOLE_FILE.md").write_text("\n".join(doc), encoding="utf-8")
    print(f"written: docs/{p['slug']}/WHOLE_FILE.md, {out.relative_to(kuon_version.ROOT)} (untracked)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
