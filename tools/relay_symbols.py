#!/usr/bin/env python3
"""relay_symbols.py: `aug2`'s names at the addresses of another target.

`aug2` is the one ELF with a symbol table and relocations (docs/DECISIONS.md
D7); `usa`, `pal`, `jpn` and `kor` are stripped. This tool pairs the functions
and data objects of the two images and writes, for each pair, the name `aug2`
gives, the other image's address and how the pair was found. It reads both
ELFs from baserom/ at run time and writes names, addresses, sizes and classes,
never a byte of either image.

    relay_symbols.py <slug>             write build/relay/symbol_addrs.<slug>.txt and
                                        build/relay/report.<slug>.txt
    relay_symbols.py <slug> --compare <symbol_addrs file> [<source dir>]
                                        also list how the names of an existing
                                        tree agree with the relay

Classes, strongest first. "Equal" means equal after masking the operands
`aug2`'s own relocation table names; every other bit is compared.

    a   the function is equal, and its text occurs once in each image. One of
        fewer than 6 instructions also needs a reference or a neighbour that
        says the same.
    b   equal, but the text occurs more than once: placed by the calls and
        pointers of paired code, or by its position between paired neighbours.
    c   the text differs: placed by position between two class a neighbours of
        the same source file, and by the call graph.
    c2  the text differs and one side of its file has no class a neighbour: an
        equal function calls it, or paired data points at it, from the same
        place in both images (or two places of class c functions do), it is in
        the file's order, and it is alike or named three times.
    d   a data object: the same relocated operand of a paired function, or the
        same pointer of a paired object, names it in both images. The size is
        `aug2`'s and is written only where the next object follows at the same
        distance in both images.

What no rule places is listed in the report with the reason, never guessed.
A name `aug2` gives to several addresses (statics) is written as a comment
row, `#= <name> <address>`: tools/gen_link.py must not resolve it, as it does
not for `aug2` itself. The compiler's own symbols (`@<n>`) are paired and
counted but not written, since no source spells them.
"""
from __future__ import annotations

import bisect
import collections
import difflib
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402
from gen_link import base_image, read_matched, read_symbols  # noqa: E402
from survey_elf import scan  # noqa: E402

BASE = "aug2"
R_32, R_26, R_HI, R_LO, R_GP = 2, 4, 5, 6, 7
SHORT = 6            # instructions below which a unique text alone is no proof
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*(\$\d+|\.\d+)?$")
COMPILER_LABEL = re.compile(r"(\$L\d+|gcc2_compiled\.|__gnu_compiled_c|\.vu\.\d+|\.dma\.\d+|_\$.*)$")
LINKER_MARKS = {"_gp", "_fbss", "_stack_size", "__data_start", "__static_init", "__static_init_end",
                "__exception_table_start__", "__exception_table_end__", "_overlay_group_addresses"}

Func = collections.namedtuple("Func", "addr size name file glob")
Obj = collections.namedtuple("Obj", "addr size name file glob")


def s16(x):
    return (x & 0xFFFF) - ((x & 0x8000) << 1)


class Image:
    def __init__(self, slug):
        self.slug = slug
        self.path = kuon_version.paths(slug)["baseelf"]
        if not self.path.exists():
            raise SystemExit(f"relay_symbols: {self.path} is missing (tools/extract_elf.py)")
        self.lo, self.data, self.end, reg = base_image(self.path)
        self.gp = struct.unpack("<I", reg[20:24])[0]
        self.words = struct.unpack("<%dI" % (len(self.data) // 4), self.data)
        self.text = kuon_version.DISCS[slug]["text"]

    def word(self, a):
        return self.words[(a - self.lo) >> 2]


class Base(Image):
    """`aug2`: functions, objects, relocations and source files."""

    def __init__(self):
        super().__init__(BASE)
        files, obj_files = self.source_files()
        rows = [r for r in read_matched(kuon_version.paths(BASE)["matched"])]
        funcs, objs, labels = {}, {}, []
        with open(self.path, "rb") as f:
            e = ELFFile(f)
            syms = list(e.get_section_by_name(".symtab").iter_symbols())
            rel = e.get_section_by_name(".relmain").data()
        for s in syms:
            a, n, glob = s["st_value"], s["st_size"], s["st_info"]["bind"] != "STB_LOCAL"
            kind = s["st_info"]["type"]
            if not s.name or not isinstance(s["st_shndx"], int) or not self.lo <= a < self.end:
                continue
            owner = next((r[3] for r in rows if r[0] <= a < r[1]), None)
            if kind == "STT_FUNC" and n:
                funcs[a] = Func(a, n, s.name, files.get(a) or owner or "-", glob)
            elif kind not in ("STT_OBJECT", "STT_NOTYPE"):
                continue
            elif a >= self.text[1] and not COMPILER_LABEL.match(s.name):
                # The linker's own marks stand on a variable's address.
                if s.name not in LINKER_MARKS and (a not in objs or n > objs[a].size):
                    objs[a] = Obj(a, n, s.name, obj_files.get((a, s.name)) or owner or "-", glob)
            elif not COMPILER_LABEL.match(s.name) and s.name != "_stack_size":
                labels.append((a, s.name, owner or "-", glob))
        self.objs = [objs[a] for a in sorted(objs)]
        # Hand-written code has labels and no function symbol (crt0): the
        # stretch from its first label to the next function is one function.
        starts = sorted(funcs)
        self.labels = collections.defaultdict(list)
        for a, name, owner, glob in sorted(labels):
            i = bisect.bisect_right(starts, a)
            if i and a < starts[i - 1] + funcs[starts[i - 1]].size:
                self.labels[starts[i - 1]].append((a, name, owner, glob))
                continue
            stop = starts[i] if i < len(starts) else self.text[1]
            while stop > a and self.word(stop - 4) == 0:
                stop -= 4
            if stop > a:
                funcs[a] = Func(a, stop - a, name, owner, glob)
                starts = sorted(funcs)
        self.funcs = [funcs[a] for a in starts]
        self.by_addr = {f.addr: f for f in self.funcs}
        # Relocations, each with the address its operand means.
        self.rel, self.ptr = {}, {}
        hi = {}
        section = {i for i, s in enumerate(syms) if s["st_info"]["type"] == "STT_SECTION"}
        for off, info in struct.iter_unpack("<II", rel):
            typ, sym = info & 0xFF, syms[info >> 8]
            # ee-gcc's objects name a static by its section: the operand's
            # address then says which one it is (owner()).
            s = None if info >> 8 in section else sym["st_value"]
            if typ == R_HI:
                hi[info >> 8] = off
                self.rel[off] = (typ, s, None)
            elif typ == R_LO:
                self.rel[off] = (typ, s, hi.get(info >> 8))
            elif typ in (R_26, R_GP):
                self.rel[off] = (typ, s, None)
            elif typ == R_32:
                self.ptr[off] = s
        self.ptr_at = sorted(self.ptr)
        self.ptr = {p: self.owner(self.word(p)) if s is None else s for p, s in self.ptr.items()}

    def owner(self, x):
        """The function or object the address x lies in; x itself if none."""
        for things in (self.funcs, self.objs):
            if not hasattr(self, "_at"):
                self._at = {}
            k = id(things)
            if k not in self._at:
                self._at[k] = [t.addr for t in things]
            i = bisect.bisect_right(self._at[k], x) - 1
            if i >= 0 and x < things[i].addr + max(things[i].size, 1):
                return things[i].addr
        return x

    def source_files(self):
        """address -> file and (address, name) -> file, from the listings of
        the user's own ELF (`tools/build.sh debug`)."""
        d = self.path.parent / "debug"
        if not (d / "tu_map.txt").exists():
            raise SystemExit("relay_symbols: baserom/aug2/debug/ is missing; run tools/build.sh debug")
        files, objs, cur = {}, {}, None
        for line in (d / "tu_map.txt").read_text().splitlines():
            if line and not line[0].isspace():
                path = line.split("  ")[0]
                cur = "src/Seimei/" + path.split("/Seimei/", 1)[1] if "/Seimei/" in path else None
            elif cur and re.match(r"\s+[0-9a-f]{8} ", line):
                files[int(line.split()[0], 16)] = cur
        for line in (d / "index.txt").read_text().splitlines():
            m = re.match(r"([0-9a-f]{8})\s+0x\w+ (?:static|global) (\S+)  (\S.*)$", line)
            if m and "," not in m[3] and int(m[1], 16):
                objs[int(m[1], 16), m[2]] = "src/Seimei/" + m[3]
        return files, objs


def masked(base, f):
    """The function's words as (value, mask), trailing fill dropped."""
    out = []
    for a in range(f.addr, f.addr + f.size, 4):
        r = base.rel.get(a)
        m = 0xFFFFFFFF if r is None else 0xFC000000 if r[0] == R_26 else 0xFFFF0000
        out.append((base.word(a) & m, m))
    while len(out) > 1 and out[-1] == (0, 0xFFFFFFFF):
        out.pop()
    return tuple(out)


def loose(img, a, n):
    """Words with every operand a relocation could change masked, for likeness only."""
    out = []
    for p in range(a, a + n, 4):
        x = img.word(p)
        op, rs = x >> 26, x >> 21 & 31
        if op in (2, 3):
            x = op << 26
        elif op == 15 or ((op in (9, 13) or op >= 32 or op in (30, 31)) and rs != 29):
            x &= 0xFFFF0000
        elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            x &= 0xFFFF0000
        out.append(x)
    while out and out[-1] == 0:
        out.pop()
    return out


class Relay:
    def __init__(self, base, slug):
        self.b, self.t = base, Image(slug)
        t = self.t
        found, targets = scan(t.words, t.lo, *t.text)
        starts = sorted({a for a, _ in found} | targets)
        size = dict(found)
        self.g = [(a, size.get(a) or (starts[i + 1] if i + 1 < len(starts) else t.text[1]) - a)
                  for i, a in enumerate(starts)]
        self.gi = {a: i for i, (a, _) in enumerate(self.g)}
        self.fi = {f.addr: i for i, f in enumerate(base.funcs)}
        self.obj = {o.addr: o for o in base.objs}
        self.pair, self.back = {}, {}      # base address -> (address, class, evidence)
        self.log = []
        self.loose_b, self.loose_t = {}, {}
        self.known, self.likes = {}, {}
        self.counted, self.asked = collections.defaultdict(collections.Counter), set()
        self.occurrences()
        self.seed()
        # What an equal function calls or takes the address of is a function,
        # also where the scan saw no boundary (the kernel's exception code).
        more = {y - (x - s) for (f, (g, c, _)) in self.pair.items() for s, x, y in self.refs(f, g, c)
                if s in self.fi and t.text[0] <= y - (x - s) < t.text[1]} - set(self.gi)
        if more:
            starts = sorted(set(self.gi) | more)
            stop = {a: a + n for a, n in self.g}
            self.g = []
            for i, a in enumerate(starts):
                e = max(x for y, x in stop.items() if y <= a)
                n = min(e, starts[i + 1]) if i + 1 < len(starts) else e
                self.g.append((a, max(n, a + 4) - a))
            self.gi = {a: i for i, (a, _) in enumerate(self.g)}
            self.occurrences()

    # Text -------------------------------------------------------------
    def occurrences(self):
        b, t = self.b, self.t
        self.txt = {f.addr: masked(b, f) for f in b.funcs}
        cache = {}
        self.occ, self.bocc = {}, {}
        tables = [{}, {}]
        for f in b.funcs:
            k = self.txt[f.addr]
            if k not in cache:
                hit = [a for a in self.places(t, self.gi, tables[0], k) if self.ends(a, 4 * len(k))]
                own = [a for a in self.places(b, self.fi, tables[1], k) if len(self.txt[a]) == len(k)]
                cache[k] = (hit, own)
            self.occ[f.addr], self.bocc[f.addr] = cache[k]

    def places(self, img, starts, table, text):
        """The function starts of an image at which the masked text stands."""
        at = next((i for i, (_, m) in enumerate(text) if m == 0xFFFFFFFF), None)
        if at is None:
            some = starts
        else:
            if at not in table:
                table[at] = collections.defaultdict(list)
                for a in starts:
                    if a + 4 * at < img.text[1]:
                        table[at][img.word(a + 4 * at)].append(a)
            some = table[at].get(text[at][0], ())
        return [a for a in some if a + 4 * len(text) <= img.text[1]
                and all(img.word(a + 4 * i) & m == v for i, (v, m) in enumerate(text))]

    def ends(self, a, n):
        """Nothing but fill lies between a + n and the next function. A long
        text is its own proof: the scan also cuts hand-written code."""
        if n >= 64:
            return True
        i = self.gi[a]
        stop = self.g[i + 1][0] if i + 1 < len(self.g) else self.t.text[1]
        return a + n <= stop and all(self.t.word(p) == 0 for p in range(a + n, stop, 4))

    def equal(self, f, g):
        return g in self.occ[f]

    def lb(self, f):
        if f not in self.loose_b:
            self.loose_b[f] = loose(self.b, f, self.b.by_addr[f].size)
        return self.loose_b[f]

    def lt(self, g):
        if g not in self.loose_t:
            self.loose_t[g] = loose(self.t, *self.g[self.gi[g]])
        return self.loose_t[g]

    def like(self, f, g):
        if (f, g) not in self.likes:
            self.likes[f, g] = self.likeness(f, g)
        return self.likes[f, g]

    def likeness(self, f, g):
        x, y = self.lb(f), self.lt(g)
        if not x or not y or min(len(x), len(y)) < .3 * max(len(x), len(y)):
            return 0.0
        return difflib.SequenceMatcher(None, x, y, autojunk=False).ratio()

    # References -------------------------------------------------------
    def refs(self, f, g, cls):
        k = f, g, cls
        if k not in self.known:
            self.known[k] = list(self.read_refs(f, g, cls))
        return self.known[k]

    def read_refs(self, f, g, cls):
        """(symbol address, base operand, target operand) for each relocated
        operand of a paired function, by the same instruction in both."""
        b, t = self.b, self.t
        size = b.by_addr[f].size
        if cls[0] != "c":
            where = {a: a - f + g for a in range(f, f + size, 4)}
        else:
            sm = difflib.SequenceMatcher(None, self.lb(f), self.lt(g), autojunk=False)
            where = {f + 4 * (i + k): g + 4 * (j + k) for i, j, n in sm.get_matching_blocks()
                     if n >= 4 for k in range(n)}
        for a, ta in where.items():
            r = b.rel.get(a)
            if r is None or ta >= t.text[1]:
                continue
            typ, s, hi = r
            x, y = b.word(a), t.word(ta)
            if x >> 16 != y >> 16 and typ != R_26:
                continue
            if typ == R_26:
                x, y = (x & 0x3FFFFFF) << 2, (y & 0x3FFFFFF) << 2
            elif typ == R_GP:
                x, y = b.gp + s16(x), t.gp + s16(y)
            elif typ == R_LO and hi in where:
                x = ((b.word(hi) << 16) + s16(x)) & 0xFFFFFFFF
                y = ((t.word(where[hi]) << 16) + s16(y)) & 0xFFFFFFFF
            else:
                continue
            yield b.owner(x) if s is None else s, x, y

    def votes(self):
        """symbol address -> Counter of (target address of the symbol, strong?, addend is 0?)"""
        v = self.counted
        for f, (g, cls, _) in self.pair.items():
            if f in self.asked:
                continue
            self.asked.add(f)
            for s, x, y in self.refs(f, g, cls):
                if s <= x <= s + 0x400000 or -0x10000 < x - s < 0:
                    v[s][y - (x - s), cls[0] != "c", x == s] += 1
        return v

    def func_votes(self, v, f):
        """The target functions that references to f name: (strong, weak)."""
        strong, weak = collections.Counter(), collections.Counter()
        for (a, st, _), n in v.get(f, {}).items():
            (strong if st else weak)[a] += n
        for a, n in self.pvotes.get(f, {}).items():
            strong[a] += n
        return strong, weak

    # Pairing ----------------------------------------------------------
    def put(self, f, g, cls, why):
        if f in self.pair or g in self.back:
            self.log.append(f"collision: {f:08x} {self.b.by_addr[f].name} and {g:08x}")
            return False
        self.pair[f], self.back[g] = (g, cls, why), f
        return True

    def near(self, f, step, cls=None):
        """The nearest paired function (of class cls) of the same file."""
        i, name = self.fi[f] + step, self.b.by_addr[f].file
        while 0 <= i < len(self.b.funcs):
            h = self.b.funcs[i]
            if h.file != name:
                return None
            if h.addr in self.pair and (cls is None or self.pair[h.addr][1] == cls):
                return h.addr
            i += step
        return None

    def in_order(self, f, g):
        """g lies between the partners of f's nearest neighbours in its file
        whose text is unique (the compiler writes a file in one order)."""
        for step in (-1, 1):
            i = self.fi[f] + step
            while 0 <= i < len(self.b.funcs) and self.b.funcs[i].file == self.b.by_addr[f].file:
                h = self.b.funcs[i].addr
                if h in self.seeded:
                    if (self.pair[h][0] - g) * step < 0:
                        return False
                    break
                i += step
        return True

    def edge(self, f, step):
        """Where f's file ends on a side without a paired neighbour: the
        index of the first target function there that is another file's, when
        that function opens its own file, so the gap is this file's alone."""
        h = self.near(f, -step)
        if h is None:
            return None
        i = self.gi[self.pair[h][0]] + step
        while 0 <= i < len(self.g) and self.g[i][0] not in self.back:
            i += step
        if not 0 <= i < len(self.g):
            return None
        o = self.back[self.g[i][0]]
        j = self.fi[o] - step
        name = self.b.by_addr[o].file
        if name == self.b.by_addr[f].file or (0 <= j < len(self.b.funcs) and self.b.funcs[j].file == name):
            return None
        return i

    def whole_gap(self, f):
        """f's place in the stretch between the nearest paired functions of
        any file, when both images have the same texts there in one order."""
        i = j = self.fi[f]
        while i >= 0 and self.b.funcs[i].addr not in self.pair:
            i -= 1
        while j < len(self.b.funcs) and self.b.funcs[j].addr not in self.pair:
            j += 1
        if i < 0 or j == len(self.b.funcs):
            return None
        a, z = (self.gi[self.pair[self.b.funcs[k].addr][0]] for k in (i, j))
        mine = [h.addr for h in self.b.funcs[i + 1:j]]
        there = [g for g, _ in self.g[a + 1:z]]
        if len(mine) == len(there) and all(self.equal(x, y) for x, y in zip(mine, there)):
            return there[mine.index(f)]
        return None

    def between(self, f, cls=None):
        """Unpaired target functions between the partners of f's neighbours,
        and the unpaired base functions of the same gap."""
        lo, hi = self.near(f, -1, cls), self.near(f, 1, cls)
        if cls and (lo is None or hi is None):
            return None
        a = self.edge(f, -1) if lo is None else self.gi[self.pair[lo][0]]
        z = self.edge(f, 1) if hi is None else self.gi[self.pair[hi][0]]
        if a is None or z is None or not a < z:
            return None
        first = self.fi[f] if lo is None else self.fi[lo] + 1
        last = self.fi[f] + 1 if hi is None else self.fi[hi]
        same = self.b.by_addr[f].file
        while lo is None and first and self.b.funcs[first - 1].file == same:
            first -= 1
        while hi is None and last < len(self.b.funcs) and self.b.funcs[last].file == same:
            last += 1
        gap = [self.g[i][0] for i in range(a + 1, z) if self.g[i][0] not in self.back]
        mine = [self.b.funcs[i].addr for i in range(first, last)
                if self.b.funcs[i].addr not in self.pair]
        return mine, gap

    def seed(self):
        self.pvotes = {}
        for f in self.b.funcs:
            if len(self.occ[f.addr]) == 1 == len(self.bocc[f.addr]) and len(self.txt[f.addr]) >= SHORT:
                self.put(f.addr, self.occ[f.addr][0], "a", "unique")

    def run(self):
        self.seeded = set(self.pair)
        while True:
            while self.equal_round():
                pass
            if not self.changed_round():
                break
        self.v = self.votes()
        self.data()

    def equal_round(self):
        v, new = self.votes(), []
        self.pointers(v)
        for f in self.b.funcs:
            a = f.addr
            if a in self.pair or not self.occ[a]:
                continue
            one = len(self.occ[a]) == 1 == len(self.bocc[a])
            free = [g for g in self.occ[a] if g not in self.back]
            strong, weak = self.func_votes(v, a)
            strong = strong or weak
            if strong:
                if len(strong) == 1 and next(iter(strong)) in free and self.in_order(a, next(iter(strong))):
                    new.append((a, next(iter(strong)), "a" if one else "b", "referenced"))
                continue
            gap = self.between(a)
            if gap:
                same = [x for x in gap[0] if self.txt[x] == self.txt[a]]
                there = [g for g in gap[1] if g in free]
                if len(same) == len(there):
                    new.append((a, there[same.index(a)], "a" if one else "b", "position"))
                    continue
            g = self.whole_gap(a)
            if g in free:
                new.append((a, g, "a" if one else "b", "position"))
        # What a call names goes before what only the position says.
        return self.commit([x for x in new if x[3] == "referenced"]) or self.commit(new)

    def commit(self, new):
        use = collections.Counter(g for _, g, _, _ in new)
        n = 0
        for a, g, cls, why in new:
            if use[g] == 1:
                n += self.put(a, g, cls, why)
        return n

    def callees(self, img, a, n):
        return [(img.word(p) & 0x3FFFFFF) << 2 for p in range(a, a + n, 4) if img.word(p) >> 26 == 3]

    def graph(self, f, g, v):
        """(agrees, text): what the call graph says of the pair f, g."""
        strong, weak = self.func_votes(v, f)
        mine = [self.pair[c][0] for c in self.callees(self.b, f, self.b.by_addr[f].size) if c in self.pair]
        theirs = self.callees(self.t, *self.g[self.gi[g]])
        both = sum((collections.Counter(mine) & collections.Counter(theirs)).values())
        text = f"callers {strong[g] + weak[g]}/{sum(strong.values()) + sum(weak.values())}, callees {both}/{len(mine)}"
        if any(x != g for x in strong) or any(x != g for x in weak):
            return False, text
        if strong[g] or weak[g]:
            return True, text
        return bool(mine) and 2 * both >= max(len(mine), len([c for c in theirs if c in self.back])), text

    def changed_round(self):
        v, new, done = self.votes(), [], set()
        self.pointers(v)
        self.why = {}
        for f in self.b.funcs:
            a = f.addr
            if a in self.pair or a in done:
                continue
            gap = self.between(a, "a")
            if gap is None:
                self.why[a] = "no class a neighbour on both sides in its file"
                continue
            mine, there = gap
            done.update(mine)
            for x, g in self.align(mine, there):
                ok, text = self.graph(x, g, v)
                if ok and not self.equal(x, g) and (self.like(x, g) >= .3 or text.startswith("callers") and
                                                    not text.startswith("callers 0/")):
                    new.append((x, g, "c", f"like {self.like(x, g):.2f}, {text}"))
                else:
                    self.why[x] = f"position says {g:08x}, the call graph does not ({text})"
            for x in mine:
                self.why.setdefault(x, "no counterpart by position")
        placed = {x[0] for x in new}
        for f in self.b.funcs:
            a = f.addr
            if a in self.pair or a in placed or self.near(a, -1, "a") and self.near(a, 1, "a"):
                continue
            strong, weak = self.func_votes(v, a)
            sure = sum(strong.values()) >= 3
            strong = strong or (weak if sum(weak.values()) >= 2 else {})
            g = next(iter(strong), None)
            if len(strong) == 1 and g in self.gi and g not in self.back and not self.equal(a, g):
                like = self.like(a, g)
                if (like >= .5 or sure) and self.in_order(a, g):
                    new.append((a, g, "c2", f"like {like:.2f}, {self.graph(a, g, v)[1]}"))
        return self.commit(new)

    def align(self, mine, there):
        """In-order alignment of a gap. Equal counts pair by position; else by likeness."""
        if not mine or not there:
            return []
        q = [[self.like(x, y) for y in there] for x in mine]
        if len(mine) == len(there):
            return list(zip(mine, there))
        d = [[0.0] * (len(there) + 1) for _ in range(len(mine) + 1)]
        for i in range(1, len(mine) + 1):
            for j in range(1, len(there) + 1):
                s = q[i - 1][j - 1]
                d[i][j] = max(d[i - 1][j], d[i][j - 1], d[i - 1][j - 1] + (s if s > .5 else 0))
        i, j, out = len(mine), len(there), []
        while i and j:
            if d[i][j] == d[i - 1][j]:
                i -= 1
            elif d[i][j] == d[i][j - 1]:
                j -= 1
            else:
                out.append((mine[i - 1], there[j - 1]))
                i, j = i - 1, j - 1
        return out[::-1]

    # Data ---------------------------------------------------------------
    def settle(self, c):
        """The one address the votes for an object give, or None and why."""
        for pick, note in ((lambda st, z: st, "operand"), (lambda st, z: st and z, "operand, layout changed"),
                           (lambda st, z: True, "operand of a class c function")):
            seen = collections.Counter()
            for (a, st, z), n in c.items():
                if pick(st, z):
                    seen[a] += n
            if len(seen) == 1:
                return next(iter(seen)), f"{note}, {sum(seen.values())}"
            if note == "operand" and not seen:
                continue
        return None, "operands disagree: " + ", ".join(f"{a:08x} x{n}" for a, n in
                                                       collections.Counter({a: 0 for a, _, _ in c}).items()) if c else ""

    def pointers(self, v):
        """References held in data: a pointer of an object whose place is
        known names its target in both images."""
        b, t = self.b, self.t
        self.pvotes = collections.defaultdict(collections.Counter)
        self.dpair, self.dwhy = {}, {}
        for o in b.objs:
            if v.get(o.addr):
                a, why = self.settle(v[o.addr])
                if a is not None and t.text[1] <= a < t.end:
                    self.dpair[o.addr] = (a, why)
                else:
                    self.dwhy[o.addr] = why or f"operand names {a:08x}, not data"
        todo = list(self.dpair)
        by = self.obj
        cnt = collections.defaultdict(collections.Counter)
        seen, self.moved = set(), {}
        while todo:
            a = todo.pop()
            if a in seen:
                continue
            seen.add(a)
            ta, got = self.dpair[a][0], []
            for p in b.ptr_at[bisect.bisect_left(b.ptr_at, a):bisect.bisect_left(b.ptr_at, a + by[a].size)]:
                q = p - a + ta
                if q + 4 <= t.lo + len(t.data) and not q & 3:
                    s = b.ptr[p]
                    if b.word(p) != s and self.pair.get(s, "  ")[1][0] == "c":
                        continue  # a switch table: into a function whose text changed
                    got.append((s, t.word(q) - (b.word(p) - s)))
            # A table whose rows moved names other things at the same offset:
            # one pointer that contradicts a paired function voids it all.
            wrong = sum(s in self.pair and self.pair[s][0] != y for s, y in got)
            if wrong:
                self.moved[a] = (wrong, len(got))
                continue
            for s, y in got:
                if s in self.fi:
                    if y in self.gi:
                        self.pvotes[s][y] += 1
                elif s in by and t.text[1] <= y < t.end:
                    cnt[s][y] += 1
                    if s not in self.dpair and s not in self.dwhy:
                        self.dpair[s] = (y, "pointer")
                        todo.append(s)
        for s, c in cnt.items():
            if self.dpair.get(s, ("", ""))[1] == "pointer" and len(c) > 1:
                del self.dpair[s]
                self.dwhy[s] = "pointers disagree"

    def data(self):
        self.pointers(self.v)
        back = collections.defaultdict(list)
        for s, (a, _) in self.dpair.items():
            back[a].append(s)
        for a, ss in back.items():
            if len(ss) > 1:
                for s in ss:
                    del self.dpair[s]
                    self.dwhy[s] = f"{len(ss)} objects at {a:08x}"
        # What rests on changed code alone must keep the file's order and stay
        # in initialised or in zeroed memory.
        odd = set(self.odd_objects())
        fb, ft = self.b.lo + len(self.b.data), self.t.lo + len(self.t.data)
        for s in list(self.dpair):
            a, why = self.dpair[s]
            if "class c" in why and (s in odd or (s < fb) != (a < ft)):
                del self.dpair[s]
                self.dwhy[s] = f"changed code names {a:08x}, out of the file's order or in another section"
        order = sorted((a, s) for s, (a, _) in self.dpair.items())
        by = self.obj
        nxt = {o.addr: self.b.objs[i + 1].addr for i, o in enumerate(self.b.objs[:-1])}
        self.dsize, self.overlap = {}, []
        for (a, s), (a2, s2) in zip(order, order[1:] + [(self.t.end, None)]):
            n = by[s].size
            if n and a + n > a2:
                self.overlap.append((s, a, n, s2, a2))
            elif n and nxt.get(s) == s2 and s2 is not None and s2 - s == a2 - a:
                self.dsize[s] = n

    # Checks -------------------------------------------------------------
    def check(self):
        out = collections.OrderedDict()
        out["functions paired twice"] = len(self.pair) - len(set(g for g, _, _ in self.pair.values()))
        out["objects paired twice"] = len(self.dpair) - len(set(a for a, _ in self.dpair.values()))
        self.bad = []
        total = 0
        for f, (g, cls, _) in self.pair.items():
            if cls[0] == "c":
                continue
            for s, x, y in self.refs(f, g, cls):
                if s not in self.fi:
                    continue
                total += 1
                if s in self.pair and self.pair[s][0] + x - s != y:
                    self.bad.append((cls + self.pair[s][1], f, g, s, y))
                elif s not in self.pair and y - (x - s) in self.back:
                    self.bad.append((cls + "-", f, g, s, y))
        out["calls checked (class a and b callers)"] = total
        out["calls that disagree, class a caller and callee"] = sum(k[0] == "aa" for k in self.bad)
        out["calls that disagree, any class"] = len(self.bad)
        inv = self.inversions()
        out["pairs out of order inside a file"] = len(inv)
        out["objects out of order inside a file"] = len(self.odd_objects())
        out["pointer tables whose rows moved (not used)"] = len(self.moved)
        out["objects now smaller than aug2's (no size written)"] = len(self.overlap)
        self.inv = inv
        return out

    def odd_objects(self):
        bad, last = [], {}
        for o in self.b.objs:
            if o.addr in self.dpair and o.file != "-":
                a = self.dpair[o.addr][0]
                if a < last.get(o.file, 0):
                    bad.append(o.addr)
                last[o.file] = max(a, last.get(o.file, 0))
        return bad

    def unnamed(self):
        """Target functions no pair covers (a cut the scan made inside a
        paired one is not a function)."""
        inside = [(g, g + self.b.by_addr[f].size) for f, (g, c, _) in self.pair.items() if c[0] != "c"]
        inside.sort()
        lows = [a for a, _ in inside]
        out = []
        for a, n in self.g:
            i = bisect.bisect_right(lows, a) - 1
            if a not in self.back and not (i >= 0 and a < inside[i][1]):
                out.append((a, n))
        return out

    def inversions(self):
        bad, last = [], {}
        for f in self.b.funcs:
            if f.addr in self.pair and f.file != "-":
                g = self.pair[f.addr][0]
                if g < last.get(f.file, 0):
                    bad.append(f.addr)
                last[f.file] = max(g, last.get(f.file, 0))
        return bad


def names_file(r, slug):
    """The rows of config/symbol_addrs.<slug>.txt, by address."""
    b = r.b
    rows = []
    for f, (g, cls, why) in r.pair.items():
        h = b.by_addr[f]
        n = h.size if cls[0] != "c" else r.g[r.gi[g]][1]
        rows.append((g, h.name, h.glob, f"{cls} func {n:#x} {h.file}"))
        if cls[0] != "c":
            rows += [(a - f + g, name, glob, f"{cls} label - {o}") for a, name, o, glob in b.labels.get(f, ())]
    for o in b.objs:
        if o.addr in r.dpair and IDENT.match(o.name):
            size = f"{r.dsize[o.addr]:#x}" if o.addr in r.dsize else "-"
            rows.append((r.dpair[o.addr][0], o.name, o.glob, f"d data {size} {o.file}"))
    # The names this tree's sources use beside the image's own.
    for name, a in read_symbols(kuon_version.paths(BASE)["symbols"]).items():
        if a in r.pair and r.pair[a][1][0] != "c":
            rows.append((r.pair[a][0], name, True, f"{r.pair[a][1]} func {b.by_addr[a].size:#x} {b.by_addr[a].file}"))
        elif a in r.dpair:
            rows.append((r.dpair[a][0], name, True, f"d data {hex(r.dsize[a]) if a in r.dsize else '-'} {r.obj[a].file}"))
    carried = collections.defaultdict(list)
    for x in list(b.funcs) + b.objs:
        carried[x.name].append(x.glob)
    out = [f"# config/symbol_addrs.{slug}.txt: <name> <address> # <class> <kind> <size> <source file>",
           "# Names of the preview build (`aug2`) at this ELF's addresses, written by tools/relay_symbols.py on",
           "# branch main. Classes: a equal text found once in each image; b equal text placed by calls or",
           "# neighbours; c, c2 other text placed by position and calls, or by calls alone; d data named by",
           "# paired code. A size is `-` where the next object does not follow at the same distance. A row that",
           "# begins `#=` has a name of several addresses."]
    for a, name, glob, text in sorted(rows):
        many = len(carried[name]) > 1 and not (glob and sum(carried[name]) == 1)
        out.append(f"{'#= ' if many else ''}{name} {a:08x} # {text}")
    return "\n".join(out) + "\n", rows


def report(r, slug):
    b = r.b
    cls = collections.Counter(c for _, c, _ in r.pair.values())
    literal = [o for o in b.objs if not IDENT.match(o.name)]
    named = [o for o in b.objs if IDENT.match(o.name)]
    out = [f"# relay {BASE} -> {slug}", "", f"functions: {len(b.funcs)} in {BASE}, {len(r.g)} in {slug}"]
    for k in ("a", "b", "c", "c2"):
        out.append(f"  class {k}: {cls[k]}")
    eq = [f for f, (_, c, _) in r.pair.items() if c[0] != "c"]
    out += [f"  unpaired in {BASE}: {len(b.funcs) - len(r.pair)}; in {slug}: {len(r.unnamed())}",
            f"  equal after masking: {len(eq)}, {sum(b.by_addr[f].size for f in eq)} of "
            f"{sum(f.size for f in b.funcs)} bytes",
            f"objects with a name: {len(named)}; class d {sum(o.addr in r.dpair for o in named)}, "
            f"with a size {sum(o.addr in r.dsize for o in named)}",
            f"compiler's own objects (@<n>): {len(literal)}; paired {sum(o.addr in r.dpair for o in literal)}", "",
            "checks:"]
    out += [f"  {k}: {n}" for k, n in r.check().items()]
    files = collections.defaultdict(lambda: [0, 0, 0, 0])
    for f in b.funcs:
        w = files[f.file]
        w[0] += 1
        if f.addr not in r.pair:
            w[2] += 1
        elif r.pair[f.addr][1][0] == "c":
            w[1] += 1
        if f.addr not in r.pair or r.pair[f.addr][1][0] == "c":
            w[3] += f.size
    out += ["", "files with a function that is not equal: file, functions, class c, unpaired, bytes of those"]
    for n, w in sorted(files.items(), key=lambda kv: (-kv[1][1] - kv[1][2], -kv[1][3])):
        if w[1] or w[2]:
            out.append(f"  {n} {w[0]} {w[1]} {w[2]} {w[3]}")
    out += ["", "class c"]
    out += [f"  {f:08x} {r.pair[f][0]:08x} {b.by_addr[f].size} {r.g[r.gi[r.pair[f][0]]][1]} {b.by_addr[f].name} "
            f"{r.pair[f][1]} [{r.pair[f][2]}]" for f in sorted(r.pair) if r.pair[f][1][0] == "c"]
    out += ["", f"functions of {BASE} not paired"]
    for f in b.funcs:
        if f.addr not in r.pair:
            why = "equal text, place not decided" if r.occ[f.addr] else r.why.get(f.addr, "-")
            strong, weak = r.func_votes(r.v, f.addr)
            seen = ", ".join(f"{a:08x} x{n}" for a, n in (strong + weak).most_common(3))
            out.append(f"  {f.addr:08x} {f.size} {f.name} {f.file}: {why}" + (f"; calls name {seen}" if seen else ""))
    out += ["", f"functions of {slug} not paired"]
    out += [f"  {a:08x} {n}" for a, n in r.unnamed()]
    out += ["", f"named objects of {BASE} not paired"]
    out += [f"  {o.addr:08x} {o.size} {o.name} {o.file}: {r.dwhy.get(o.addr) or 'no paired code refers to it'}"
            for o in named if o.addr not in r.dpair]
    out += ["", "objects whose layout changed or that rest on class c code"]
    out += [f"  {o.addr:08x} {r.dpair[o.addr][0]:08x} {o.name} [{r.dpair[o.addr][1]}]" for o in named
            if o.addr in r.dpair and ("layout" in r.dpair[o.addr][1] or "class c" in r.dpair[o.addr][1])]
    out += ["", "pointer tables whose rows moved: pointers that contradict a paired function, of all"]
    out += [f"  {a:08x} {r.dpair.get(a, (0,))[0]:08x} {r.obj[a].name} {r.obj[a].file} {w}/{n}"
            for a, (w, n) in sorted(r.moved.items())]
    out += ["", "calls that disagree: classes, caller in both, callee, the target's callee"]
    out += [f"  {k} {b.by_addr[f].name} {f:08x} {g:08x} -> {b.by_addr[s].name}, {y:08x}" for k, f, g, s, y in r.bad]
    out += ["", "pairs out of order inside a file"]
    out += [f"  {b.by_addr[f].name} {f:08x} {r.pair[f][0]:08x} {r.pair[f][1]} {r.pair[f][2]}" for f in r.inv]
    out += ["", "objects out of order inside a file"]
    out += [f"  {a:08x} {r.dpair[a][0]:08x} {r.obj[a].name} {r.obj[a].file} [{r.dpair[a][1]}]" for a in r.odd_objects()]
    by = r.obj
    out += ["", "objects now smaller than aug2's: the next object begins inside its old size"]
    out += [f"  {by[s].name} {a:08x}+{n:#x} and {by[s2].name if s2 else 'the end'} {a2:08x}"
            for s, a, n, s2, a2 in r.overlap]
    if r.log:
        out += ["", "log"] + ["  " + x for x in r.log]
    return "\n".join(out) + "\n"


def compare(r, rows, sym_file, src):
    """An existing names file and source tree against the relay."""
    relay = collections.defaultdict(list)
    for a, name, _, text in rows:
        relay[a].append((name, text))
    have = {}
    for line in open(sym_file):
        w = line.split("#")[0].split()
        if len(w) == 2:
            have[int(w[1], 16)] = w[0]
    out, n = [], collections.Counter()
    for a, name in sorted(have.items()):
        other = [x for x, _ in relay.get(a, ())]
        verdict = "agrees" if name in other else "differs" if other else "no relay"
        n["name " + verdict] += 1
        if verdict != "agrees":
            out.append(f"  {verdict}: {a:08x} {name} {' '.join(f'{x} [{t}]' for x, t in relay.get(a, ()))}")
    if src:
        used = set()
        for d, _, fs in os.walk(src):
            for fn in fs:
                with open(os.path.join(d, fn), encoding="utf-8", errors="replace") as fh:
                    used |= set(re.findall(r"\b(?:FUN|D)_[0-9a-f]{8}\b", fh.read()))
        for x in sorted(used):
            a = int(x.split("_")[1], 16)
            c = relay.get(a)
            n[f"{x.split('_')[0]}_ " + (c[0][1].split()[0] if c else "no relay")] += 1
            out.append(f"  {x}: " + (" ".join(f"{y} [{t}]" for y, t in c) if c else "no relay"))
    return "\n".join(["", f"compared with {sym_file}" + (f" and {src}" if src else "")]
                     + [f"  {k}: {v}" for k, v in sorted(n.items())] + [""] + out) + "\n"


def main() -> int:
    args = sys.argv[1:]
    slugs = [v for v in kuon_version.VERSIONS if v != BASE]
    if not args or args[0] not in slugs:
        raise SystemExit(f"usage: relay_symbols.py <{'|'.join(slugs)}> [--compare <symbol_addrs file> [<source dir>]]")
    slug = args[0]
    r = Relay(Base(), slug)
    r.run()
    text, rows = names_file(r, slug)
    rep = report(r, slug)
    if len(args) > 2 and args[1] == "--compare":
        rep += compare(r, rows, args[2], args[3] if len(args) > 3 else None)
    out = kuon_version.ROOT / "build" / "relay"
    out.mkdir(parents=True, exist_ok=True)
    (out / f"symbol_addrs.{slug}.txt").write_text(text)
    (out / f"report.{slug}.txt").write_text(rep)
    print(rep.split("\nfiles with")[0])
    print(f"relay_symbols: wrote {out}/symbol_addrs.{slug}.txt and report.{slug}.txt")
    return 0


if __name__ == "__main__":
    sys.exit(main())
