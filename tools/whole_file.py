"""The rebuilt ELF against a base that is not stripped, beyond the loaded segment.

check_elf.py --gate uses it for a target with `beyond_segment` in
tools/kuon_version.py. Every byte of the file belongs to one part below, and
each part has to equal the base's. What does not is named, with its reason, in
config/open.<slug>.txt; a row there that has become equal fails too, so the
list only gets shorter.

headers     the ELF header, the program headers and the section headers, field
            by field. The offset of a section and of the section table follow
            from the sizes before them by the base's own alignment, and the size
            of a section with an open row is not compared; the padding is zero.
sections    byte for byte, but for the four below. `.line` is among them.
.symtab     the same symbols, every field, a name without the number the
            compiler counted into it (`@12`, `x$34`, `x.5`). The local ones come file by
            file as in the base, and those whose whole name is equal in its order.
.strtab     the names of .symtab, each once per symbol, in its order.
.relmain    entry by entry in order: offset, type, and the symbol it names.
.debug      source file by source file: the same units, functions, variables
            and types with every attribute, each reference to the same record.
            Records are compared as a graph, so a type counts as equal
            wherever it stands; everything else is in the base's order. The
            paths are the developer's, unless the system allows the compiler no
            directory of its own (tools/compile_game.py): then a note says so.

Rows of config/open.<slug>.txt, `<part> <what>  # <reason>`:

    .symtab numbers          the numbers in the compiler's names
    .symtab order:<prefix>   global symbols of the sources under <prefix> against the others'
    .symtab order:<source>   the statics of one source
    .debug  order            the order of the type records in a file
    .debug  <source>         one source's type records; its functions, locals and
                             variables are still compared, without their references
"""
from __future__ import annotations

import collections
import re
import struct

from elftools.elf.elffile import ELFFile

import debug_dump as dd
import kuon_version
from compile_game import namespaces
from kuon_elf import Link

NUMBER = re.compile(r"^@\d+$|(?<=[.$])\d+$")
ANON = re.compile(r"@anon(\d+)$")
TYPES = (dd.ARRAY, dd.ENUM, dd.STRUCT, dd.SUBTYPE, dd.UNION)
ROUNDS = 6  # how far a difference is carried along the references


def unnumbered(name):
    return "@" + name.split("@", 2)[1] if name.startswith("@STRING@") else NUMBER.sub("#", name)


def read_open(slug):
    """{(part, what): reason} of config/open.<slug>.txt."""
    rows = {}
    path = kuon_version.paths(slug)["open"]
    for line in path.read_text().splitlines():
        if not line.strip() or line.startswith("#"):
            continue
        row, _, reason = line.partition("#")
        key = tuple(row.split())
        known = key[:1] == (".debug",) or key[1:] == ("numbers",) or key[1:] and key[1].startswith("order:")
        if len(key) != 2 or key[0] not in (".symtab", ".debug") or not known or not reason.strip() or key in rows:
            raise SystemExit(f"{path.name}: not a row with a reason, or twice: {line}")
        rows[key] = reason.strip()
    return rows


class Whole:
    def __init__(self, path):
        self.data = path.read_bytes()
        with open(path, "rb") as f:
            e = ELFFile(f)
            self.header = {k: v for k, v in e.header.items()}
            self.segments = [dict(s.header) for s in e.iter_segments()]
            self.sections = [(s.name, dict(s.header)) for s in e.iter_sections()]
            tab = e.get_section_by_name(".symtab")
            self.symbols = [(s.name, s["st_name"], s["st_value"], s["st_size"], s["st_info"]["bind"][4:],
                             s["st_info"]["type"][4:], *s["st_other"].values(), s["st_shndx"])
                            for s in (tab.iter_symbols() if tab else ())]

    def content(self, name):
        h = dict(self.sections)[name]
        return self.data[h["sh_offset"]:h["sh_offset"] + h["sh_size"]]


# ---- headers, padding ----------------------------------------------------
def headers(a, b, sized):
    """Differences of the headers and of the bytes between the sections; the
    size of a section in `sized` is not compared."""
    out = [f"ELF header: {k} {a.header[k]}, want {v}" for k, v in b.header.items() if k != "e_shoff" and a.header[k] != v]
    out += [f"program header {i}: {x}, want {y}" for i, (x, y) in enumerate(zip(a.segments, b.segments)) if x != y]
    if [n for n, _ in a.sections] != [n for n, _ in b.sections]:
        return [*out, f"sections {' '.join(n for n, _ in a.sections)}, want {' '.join(n for n, _ in b.sections)}"]
    for (name, x), (_, y) in zip(a.sections, b.sections):
        # An empty section fills nothing: its offset is a plain field.
        free = {"sh_offset"} if y["sh_size"] else set()
        free |= {"sh_size"} if name in sized else set()
        out += [f"section header {name}: {k} {x[k]}, want {v}" for k, v in y.items() if k not in free and x[k] != v]
    order = [sorted(((h["sh_offset"], h["sh_size"], n) for n, h in e.sections if h["sh_size"])) for e in (a, b)]
    if [n for *_, n in order[0]] != [n for *_, n in order[1]]:
        return [*out, "the sections stand in another order in the file"]
    ends = [e.header["e_phoff"] + e.header["e_phnum"] * e.header["e_phentsize"] for e in (a, b)]
    for (at, size, name), (want, base_size, _) in zip(*(o + [(e.header["e_shoff"], e.header["e_shnum"] * e.header["e_shentsize"], "section table")]
                                                        for o, e in zip(order, (a, b)))):
        up = next((n for n in (16, 4, 1) if -ends[1] % n == want - ends[1]), None)
        if up is None:
            raise SystemExit(f"whole_file: the base's {name} does not follow the section before it")
        if at != ends[0] + -ends[0] % up:
            out.append(f"{name}: at file offset {at:#x}, want {ends[0] + -ends[0] % up:#x} after the section before it")
        elif any(a.data[ends[0]:at]) or any(b.data[ends[1]:want]):
            out.append(f"{name}: the padding in front of it is not zero")
        ends = [at + size, want + base_size]
    if ends != [len(a.data), len(b.data)]:
        out.append(f"the file has {len(a.data) - ends[0]} bytes after the section table, want {len(b.data) - ends[1]}")
    return out


# ---- .symtab, .strtab, .relmain ------------------------------------------
def blocks(x, y):
    """The shortest runs [i, j) in which two orders of the same things differ."""
    i = 0
    while i < len(x):
        if x[i] == y[i]:
            i += 1
            continue
        j, open_ = i, collections.Counter()
        while True:
            for item, step in ((x[j], 1), (y[j], -1)):
                open_[item] += step
                if not open_[item]:
                    del open_[item]
            j += 1
            if not open_:
                break
        yield i, j
        i = j


def symbols(a, b, link, rows):
    """(errors, {open row: what is still open})."""
    def key(s):
        return unnumbered(s[0]), *s[2:]

    def text(k):
        return f"{k[0]} at {k[1]:#x}, size {k[2]}, {' '.join(map(str, k[3:]))}"

    errors, found = [], {}
    x, y = ([key(s) for s in e.symbols] for e in (a, b))
    cx, cy = collections.Counter(x), collections.Counter(y)
    errors += [f".symtab: only in ours: {text(k)}" for k in cx - cy] + [f".symtab: only in the base: {text(k)}" for k in cy - cx]
    for e, who in ((a, "ours"), (b, "the base's")):
        at, want = 0, []
        for s in e.symbols:
            if s[1] != at:
                errors.append(f".strtab: {who} is not the symbols' names in their order (at {s[0]})")
                break
            want.append(s[0])
            at += len(s[0].encode()) + 1
        else:
            if e.content(".strtab") != "".join(n + "\0" for n in want).encode():
                errors.append(f".strtab: {who} holds more than the symbols' names")
    if errors:
        return errors, found
    exact = {s[:1] + s[2:] for s in a.symbols} & {s[:1] + s[2:] for s in b.symbols}
    if len(exact) != len(b.symbols):
        found[".symtab", "numbers"] = f"{len(b.symbols) - len(exact)} of {len(b.symbols)} names have another number"
    owner = {k: link.owner(k[1]) or "" for k in cy}
    local = [[owner[k] for k in t if k[3] == "LOCAL"] for t in (x, y)]
    if local[0] != local[1] or any((k[3] == "LOCAL") != (q[3] == "LOCAL") for k, q in zip(x, y)):
        errors.append(".symtab: the local symbols do not come file by file as in the base")
    x, y = ([s[:1] + s[2:] for s in e.symbols if s[:1] + s[2:] in exact] for e in (a, b))
    prefixes = [w[6:] for p, w in rows if p == ".symtab" and w.startswith("order:")]
    moved = collections.Counter()
    for i, j in blocks(x, y):
        run, want = x[i:j], y[i:j]
        files = {link.owner(s[1]) or "" for s in run}
        row = next((p for p in prefixes if files == {p}), None)
        if row is None and all(s[3] != "LOCAL" for s in run):
            for p in prefixes:  # each side keeps its own order
                sides = [[[s for s in t if (link.owner(s[1]) or "").startswith(p) == side] for t in (run, want)] for side in (True, False)]
                if p.endswith("/") and all(s and s == w for s, w in sides):
                    row = p
        if row is None:
            errors.append(f".symtab: {run[0][0]} stands where the base has {want[0][0]} ({', '.join(sorted(files))})")
        else:
            moved[row] += j - i
    found.update({(".symtab", f"order:{p}"): f"{n} symbols in another place" for p, n in moved.items()})
    return errors, found


def relocations(a, b):
    x, y = ([(off, info & 255, unnumbered(e.symbols[info >> 8][0]), *e.symbols[info >> 8][2:])
             for off, info in struct.iter_unpack("<II", e.content(".relmain"))] for e in (a, b))
    if len(x) != len(y):
        return [f".relmain: {len(x)} relocations, want {len(y)}"]
    bad = [(p, q) for p, q in zip(x, y) if p != q]
    return [f".relmain: {len(bad)} relocations differ, first at {bad[0][1][0]:#x}: ours {bad[0][0]}, want {bad[0][1]}"] if bad else []


# ---- .debug --------------------------------------------------------------
class Records:
    """The entries of `.debug`: per source file, nodes with their own bytes and
    their edges. An offset within the section is an edge or, for the next
    sibling, a distance; every other byte stands in the node's label."""

    def __init__(self, data):
        self.data = data
        self.files = collections.OrderedDict()  # path -> [index of its nodes]
        self.anon = {}  # number of the file -> the numbers of its records without a tag
        self.label, self.refs, self.kids, self.tag, self.at = [], [], [], [], {}
        stack, path, pos = [], None, 0  # stack: (end, node)
        while pos < len(data):
            while stack and pos >= stack[-1][0]:
                stack.pop()
            size = max(struct.unpack_from("<I", data, pos)[0], 4) if pos + 4 <= len(data) else len(data) - pos
            node = len(self.label)
            self.at[pos] = node
            tag, label, refs, sibling, name = self.entry(pos, size)
            if not stack:
                if tag not in (0, dd.UNIT):
                    raise SystemExit(f"whole_file: .debug has an entry of tag {tag:#x} outside a unit at {pos:#x}")
                path = name or path  # a null entry ends the file before it
            self.files.setdefault(path, []).append(node)
            self.label.append(label)
            self.refs.append(refs)
            self.kids.append([])
            self.tag.append(tag)
            if stack:
                self.kids[stack[-1][1]].append(node)
            pos += size
            if sibling is not None and sibling > pos:
                stack.append((sibling, node))
        if any(n != list(range(len(n))) for n in self.anon.values()):
            raise SystemExit("whole_file: .debug does not number a file's records without a tag as they stand")
        self.refs = [[self.at.get(r, -1) for r in refs] for refs in self.refs]

    def entry(self, pos, size):
        """(tag, own bytes, offsets it refers to, sibling, name) of one entry."""
        d, end = self.data, pos + size
        if size < 8:
            return 0, d[pos:end], [], None, None
        tag, j, out, refs, sibling, name = struct.unpack_from("<H", d, pos + 4)[0], pos + 6, [size], [], None, None
        while j < end:
            start, word = j, struct.unpack_from("<H", d, j)[0]
            attr, form = word >> 4, word & 15
            j += 2
            if form in (1, 2, 6):
                j += 4
            elif form == 3:
                j += 2 + struct.unpack_from("<H", d, j)[0]
            elif form == 4:
                j += 4 + struct.unpack_from("<I", d, j)[0]
            elif form == 5:
                j += 2
            elif form == 7:
                j += 8
            elif form == 8:
                j = d.index(b"\0", j) + 1
            else:
                raise SystemExit(f"whole_file: .debug has a form {form} at {start:#x}")
            raw = d[start:j]
            if attr == dd.A_SIBLING:
                sibling = struct.unpack_from("<I", raw, 2)[0]
                raw = raw_sibling = raw[:2] + struct.pack("<I", sibling - pos)
            elif attr == dd.MW_USES:
                head = 4 if form == 3 else 6
                refs += [r for (r,) in struct.iter_unpack("<I", raw[head:])]
                raw = raw[:head]
            elif attr in (dd.A_USER, dd.A_MOD_USER) or attr == dd.A_SUBSCR and self.of_record(raw[4:]):
                refs.append(struct.unpack("<I", raw[-4:])[0])
                raw = raw[:-4]
            elif attr == dd.A_NAME:
                name, raw_name = raw[2:-1].decode("shift_jis", "backslashreplace"), raw
            out.append(raw)
        if j != end:
            raise SystemExit(f"whole_file: .debug's entry at {pos:#x} does not end with its last attribute")
        if tag in dd.KIND and (m := ANON.match(name or "")):
            # The compiler numbers a file's records without a tag as it writes
            # them: the number says no more than the order does.
            self.anon.setdefault(len(self.files), []).append(int(m[1]))
            digits = len(m[1])
            out[0] -= digits
            out = [x[:2] + b"@anon" if x == raw_name else x for x in out]
            out = [x[:2] + struct.pack("<I", sibling - pos - digits) if isinstance(x, bytes) and x == raw_sibling else x for x in out]
        if tag == dd.UNIT and name:  # its path is compared apart, in debug()
            out[0] -= len(raw_name)
            out = [x for x in out if x != raw_name]
            out = [x[:2] + struct.pack("<I", sibling - pos - len(raw_name)) if x == raw_sibling else x for x in out]
        return tag, (tag, *out), refs, sibling, name

    @staticmethod
    def of_record(b):
        """Whether an array's subscript data ends with a reference to a record."""
        j = 0
        while b[j] == 0:
            j += 11
        return b[j] == 8 and struct.unpack_from("<H", b, j + 1)[0] >> 4 in (dd.A_USER, dd.A_MOD_USER)

    def file(self, path):
        """(colours of the file's entries in their order without the types, the
        types' as they stand). A node's colour is its label, its
        children in order, what it refers to and what refers to it, ROUNDS deep;
        an entry that is no type starts with its number in the file."""
        nodes = self.files[path]
        low = {n: i for i, n in enumerate(nodes)}
        parent = {k: n for n in nodes for k in self.kids[n]}
        def of_type(n):
            while n in parent and self.tag[parent[n]] != dd.UNIT:
                n = parent[n]
            return self.tag[n] in TYPES
        kind = [of_type(n) for n in nodes]
        count, colour = 0, []
        for n, t in zip(nodes, kind):
            colour.append(hash((self.label[n], None if t else count)))
            count += not t
        links = [([low[k] for k in self.kids[n] if self.tag[n] != dd.UNIT or self.tag[k] not in TYPES], [low.get(r, -1) for r in self.refs[n]], low.get(parent.get(n), -1)) for n in nodes]
        users = [[] for _ in nodes]
        for i, (_, refs, _) in enumerate(links):
            for slot, r in enumerate(refs):
                if r >= 0:
                    users[r].append((i, slot))
        colour.append(0)  # what lies outside the file
        for _ in range(ROUNDS):
            colour = [hash((colour[i], tuple([colour[k] for k in kids]), tuple([colour[r] for r in refs]), colour[up],
                            tuple(sorted([hash((colour[u], slot)) for u, slot in users[i]]))))
                      for i, (kids, refs, up) in enumerate(links)] + [0]
        return [c for c, t in zip(colour, kind) if not t], [c for c, t in zip(colour, kind) if t]


    def plain(self, path):
        """The own bytes of a file's functions, parameters, locals and variables, in order."""
        out, inside = [], set()
        for n in self.files[path]:
            if self.tag[n] in TYPES or n in inside:
                inside.update(self.kids[n])
            elif self.tag[n] != dd.UNIT:
                out.append(self.label[n])
        return out


def tail(path):
    """A source's path from the repository's root, whatever directory that is."""
    return "Seimei/" + path.replace("\\", "/").split("Seimei/", 1)[-1]


def debug(a, b, rows):
    """(errors, {open row: what is still open}, bytes of the files that are equal)."""
    errors, found, equal, moved = [], {}, 0, 0
    x, y = (Records(e.content(".debug")) for e in (a, b))
    names = [[tail(f) for f in r.files] for r in (x, y)]
    if names[0] != names[1]:
        return [".debug: the source files are not the base's, in its order: "
                + ", ".join(sorted(set(names[0]) ^ set(names[1])))[:300]], found, 0
    if list(x.files) != list(y.files):
        if namespaces():
            errors.append(f".debug: the sources have not the developer's paths: {next(iter(x.files))}, want {next(iter(y.files))}")
        else:
            print("gate: note: .debug has this machine's paths, not the developer's: the system allows no user namespace "
                  "(docs/BUILDING.md); everything else in it is compared")
    for ours, path, name in zip(x.files, y.files, names[1]):
        mine, base = x.file(ours), y.file(path)
        same = mine[0] == base[0] and collections.Counter(mine[1]) == collections.Counter(base[1])
        if not same:
            what = f"{len(mine[0])} entries and {len(mine[1])} of type records, want {len(base[0])} and {len(base[1])}"
            if (".debug", name) in rows and x.plain(ours) == y.plain(path):
                found[".debug", name] = what
            else:
                errors.append(f".debug: {name} differs: {what}")
            continue
        equal += 1
        moved += mine[1] != base[1]
    if moved:
        found[".debug", "order"] = f"{moved} of {len(y.files)} files have the base's types in another order"
    return errors, found, equal


def compare(p):
    """(errors, [line to print per open row], a line for what is equal)."""
    a, b = Whole(p["elf"]), Whole(p["baseelf"])
    rows = read_open(p["slug"])
    names = [n for n, _ in b.sections]
    sized = {".strtab"} & set(names) if (".symtab", "numbers") in rows else set()
    sized |= {".debug"} if any(part == ".debug" and what != "order" for part, what in rows) else set()
    errors = headers(a, b, sized)
    if names != [n for n, _ in a.sections]:
        return errors, [], ""
    apart = (".symtab", ".strtab", ".relmain", ".debug")
    plain = [n for n in names if n and n not in apart]
    errors += [f"{n}: differs from the base" for n in plain if a.content(n) != b.content(n)]
    wrong, found = symbols(a, b, Link(p), rows)
    errors += wrong + relocations(a, b)
    wrong, more, equal = debug(a, b, rows)
    errors += wrong
    found.update(more)
    errors += [f"{part} {what}: open and in no row of config/open.{p['slug']}.txt ({text})"
               for (part, what), text in found.items() if (part, what) not in rows]
    errors += [f"{part} {what}: is equal now; take its row out of config/open.{p['slug']}.txt" for part, what in rows if (part, what) not in found]
    lines = [f"{part} {what}: {found[part, what]} ({reason})" for (part, what), reason in rows.items() if (part, what) in found]
    return errors, lines, (f"headers, {', '.join(plain)} byte for byte; {len(b.symbols)} symbols, "
                           f"{len(b.content('.relmain')) // 8} relocations, {equal} files of .debug")
