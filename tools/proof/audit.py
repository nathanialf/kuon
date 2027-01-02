#!/usr/bin/env python3
"""audit.py: every exception of the tree, taken out or written the plain way, and what then differs.

Usage: .venv/bin/python -I tools/proof/audit.py [--write | --check] [part ...]

Parts: flags, builds, process, allow, content, drivers, link, masks, assembly, texts, linkage, removed, places, helpers
(all by default), and others, which a whole run does last: what differs in nothing but the counter here is tried again
on every other configured target, each in a copy of the tree, by this program with --again <file>; so is what only
that target's text has. The stripped ELFs have one witness, the bytes.
Each test copies the tree to build/audit/<pid>/, changes the copy, compiles the changed files with the
tree's own compiler and flags, links, and compares the ELF and the objects with the built tree. The tree
and build/ are never written. Without an option the rows are printed. --write fills the tables of
docs/AUDIT.md; --check fails when that file says another thing than the run. Needs a built tree
(./build.sh). First the unchanged tree is held to itself. A row that breaks nothing is a finding, not a failure: only a row the tool could not test
fails the run.
"""
from __future__ import annotations

import bisect
import collections
import functools
import hashlib
import json
import multiprocessing
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(1, str(Path(__file__).resolve().parent.parent))
from elftools.elf.elffile import ELFFile  # noqa: E402

import check_content  # noqa: E402
import check_dev_native  # noqa: E402
import compile_game  # noqa: E402
import debug_dump as dd  # noqa: E402
import file_report  # noqa: E402
import inline_proof as ip  # noqa: E402
import kuon_version  # noqa: E402
import version_text  # noqa: E402
from gen_ninja import read_flags  # noqa: E402
from kuon_elf import base_image, obj_path, read_link_order  # noqa: E402

ROOT = Path(kuon_version.ROOT)
WORK, DOC = ROOT / f"build/audit/{os.getpid()}", ROOT / "docs/AUDIT.md"
PATHS = dict(kuon_version.paths())
SLUG = PATHS["slug"]
SOURCES = read_link_order()
FLAGS = read_flags(PATHS["flags"])
TOPS = sorted({s.split("/")[0] for s in SOURCES} | {"src"})
JOBS = max(2, len(os.sched_getaffinity(0)))


def flags_of(src):
    return next(f for p, f in FLAGS if src.startswith(p))


GAME = [s for s in SOURCES if s.endswith(".c") and s.startswith(compile_game.GAME) and flags_of(s)[0] in kuon_version.MWCC]


HEADERS = sorted(str(h.relative_to(ROOT)) for top in TOPS for h in (ROOT / top).rglob("*.h") if str(h.relative_to(ROOT)).startswith(compile_game.GAME))


# ---------------------------------------------------------------- scratch trees

SLOT = None


NOT_BUILT = shutil.ignore_patterns("cc_*", "view_*", "tree")  # what a compile leaves for itself


def put_back(src):
    """A file of the slot as the tree has it, with its times; a game source as the target's own text."""
    shutil.copy2(ROOT / src, SLOT / src)
    if src.startswith(compile_game.GAME) and src.endswith((".c", ".h")) and version_text.NAME.search((ROOT / src).read_text(encoding="latin-1")):
        (SLOT / src).write_text(text_of(src), encoding="latin-1")
        shutil.copystat(ROOT / src, SLOT / src)


def make_slot(at, slug=SLUG):
    """A whole tree of its own: copies of what a build reads or writes, links to what it only runs."""
    at.mkdir(parents=True)
    for top in TOPS:
        shutil.copytree(ROOT / top, at / top)
    shutil.copytree(ROOT / "config", at / "config")
    shutil.copytree(ROOT / "tools", at / "tools", ignore=lambda d, n: ["cc"] if Path(d) == ROOT / "tools" else [], symlinks=True)
    for link in ("tools/cc", ".venv", "baserom"):
        (at / link).symlink_to((ROOT / link).resolve())
    (at / "build").mkdir()
    shutil.copytree(ROOT / "build" / slug, at / "build" / slug, ignore=NOT_BUILT)
    for f in ("build.ninja", ".ninja_log", ".ninja_deps"):
        for d in ("", f"build/{slug}"):
            if (ROOT / d / f).exists() and not (at / d / f).exists():
                shutil.copy2(ROOT / d / f, at / d / f)


def start(queue):
    global SLOT
    SLOT = Path(queue.get())
    compile_game.ROOT = version_text.ROOT = SLOT
    for s in {*SOURCES, *HEADERS}:
        if s.startswith(compile_game.GAME):
            put_back(s)


def slot_paths():
    return {**PATHS, "build": SLOT / "build" / SLUG}


def text_of(src):
    """A source's text: of the game's, the target's own, whose lines are the base's."""
    t = (ROOT / src).read_text(encoding="latin-1")
    return version_text.target_text(t, SLUG) if src.startswith(compile_game.GAME) else t


NINJA = (ROOT / "build.ninja").read_text()
LINK = re.sub(r"\$(\w+)", lambda m: m[0] if m[1] in ("wibo", "mwld", "out", "lcf") else re.search(rf"(?m)^{m[1]} = (.*)$", NINJA)[1],
              re.search(r"(?m)^rule ld\n  command = (.*?) > \$out\.log", NINJA)[1])
INPUTS = re.search(rf"(?m)^build build/{SLUG}/kuon\.elf .*?: ld (.*?) \| ", NINJA)[1]  # the SDK's libraries again among them
WIBO, MWLD = (re.search(rf"(?m)^{k} = (.*)$", NINJA)[1] for k in ("wibo", "mwld"))


def link(command=None, lcf=None):
    """Link the slot's objects; the ELF or None, and the linker's message."""
    out = SLOT / "x.elf"
    out.unlink(missing_ok=True)
    (SLOT / "x.elf.rsp").write_text(INPUTS)
    line = (command or LINK).replace("$out", "x.elf").replace("$lcf", lcf or f"config/link.{SLUG}.lcf").replace(
        "$wibo", WIBO).replace("$mwld", MWLD)
    r = subprocess.run(["sh", "-c", line], cwd=SLOT, capture_output=True, text=True, errors="replace")
    return (out if out.exists() and r.returncode == 0 else None), " ".join((r.stdout + r.stderr).split())


# ---------------------------------------------------------------- what an ELF and an object say

class Image:
    """What is compared of a linked ELF."""

    def __init__(self, path):
        with open(path, "rb") as f:
            e = ELFFile(f)
            self.header = {k: v for k, v in e.header.items() if k not in ("e_shoff", "e_ident")}
            self.segments = [dict(s.header) for s in e.iter_segments()]
            load = next(s for s in e.iter_segments() if s["p_type"] == "PT_LOAD" and s["p_filesz"])
            self.vaddr, self.data = load["p_vaddr"], load.data()
            secs = list(e.iter_sections())
            self.sections = {s.name: s.data() for s in secs if s["sh_type"] != "SHT_NOBITS"}
            self.names = [s.name for s in secs]
            self.symbols = []
            if ".symtab" in self.names:
                kinds, strings = dict(enumerate(("NOTYPE", "OBJECT", "FUNC", "SECTION", "FILE"))), self.sections[".strtab"]
                self.symbols = [(strings[n:strings.index(b"\0", n)].decode("latin-1"), {0: "LOCAL", 1: "GLOBAL", 2: "WEAK"}.get(i >> 4, i >> 4), kinds.get(i & 15, i & 15), v, z, x)
                                for n, v, z, i, _, x in struct.iter_unpack("<IIIBBH", self.sections[".symtab"])]

    @functools.cached_property
    def places(self):
        return sorted((v, k) for k, _, t, v, _, _ in self.symbols if t in ("FUNC", "OBJECT", "NOTYPE") and k)

    def at(self, addr):
        """The function or variable an address lies in or behind."""
        i = bisect.bisect_right(self.places, (addr, "\x7f")) - 1
        return f"{plain(self.places[i][1])}+{addr - self.places[i][0]:#x}" if i >= 0 else f"{addr:#x}"

    def keys(self):
        return [(plain(n), *rest) for n, *rest in self.symbols]


plain = file_report.unnumbered


@functools.cache
def base():
    return Image(PATHS["baseelf"])


@functools.cache
def tree():
    return Image(PATHS["elf"])


def few(names, n=3):
    names = list(dict.fromkeys(names))
    return ", ".join(names[:n]) + (f" and {len(names) - n} more" if len(names) > n else "")


def image_breaks(x):
    """{witness: what} of a linked ELF against the image; the parts the tree itself lacks are held to the tree."""
    out, b, t = {}, base(), tree()
    if (x.vaddr, x.data) != (b.vaddr, b.data) or x.segments != t.segments:
        i = next((i for i, (p, q) in enumerate(zip(x.data, b.data)) if p != q), None)
        out["bytes"] = f"first at {b.at(b.vaddr + i)}" if i is not None else "the segment's size"
    p, q = collections.Counter(x.keys()), collections.Counter(b.keys())
    if p != q:
        less, more = [k[0] or k[2].lower() for k in (q - p)], [k[0] or k[2].lower() for k in (p - q)]
        moved = [n for n in less if n in more]
        less, more = [n for n in less if n not in moved], [n for n in more if n not in moved]
        out["symbols"] = "; ".join(filter(None, (less and f"lacks {few(sorted(less))}", more and f"adds {few(sorted(more))}",
                                                 moved and f"{len(moved)} with another value, size or binding")))
    for s in (".line", ".comment", ".shstrtab"):
        if x.sections.get(s) != b.sections.get(s):
            out[s] = "differs" if s in x.sections else "absent"
    for s in (".debug", ".reginfo"):
        if x.sections.get(s) != t.sections.get(s):
            out[s] = "differs" if s in x.sections else "absent"
    if len(x.sections.get(".relmain", b"")) != len(b.sections.get(".relmain", b"")):
        out[".relmain"] = "differs" if ".relmain" in x.sections else "absent"
    if x.header != t.header:
        out["ELF header"] = few([k for k in x.header if x.header[k] != t.header[k]])
    return out


class Object:
    """What is compared of one source's object: only what the image kept of it."""

    def __init__(self, path):
        with open(path, "rb") as f:
            e = ELFFile(f)
            secs = list(e.iter_sections())
            syms = list(e.get_section_by_name(".symtab").iter_symbols())
            rel = collections.defaultdict(list)
            for s in secs:
                if s["sh_type"] == "SHT_REL":
                    for r in s.iter_relocations():
                        y = syms[r["r_info_sym"]]
                        rel[s["sh_info"]].append((r["r_offset"], r["r_info_type"], plain(y.name)))
            self.code, self.order = {}, []
            for s in syms:
                if s["st_info"]["type"] in ("STT_FUNC", "STT_OBJECT") and isinstance(s["st_shndx"], int):
                    i, lo, n = s["st_shndx"], s["st_value"], s["st_size"]
                    c = secs[i]
                    data = b"" if c["sh_type"] == "SHT_NOBITS" else c.data()[lo:lo + n]
                    self.order.append((plain(s.name), c.name, s["st_info"]["bind"]))
                    self.code.setdefault(plain(s.name), []).append(
                        (n, data, tuple((o - lo, t, y) for o, t, y in rel[i] if lo <= o < lo + n)))
        try:
            from line_check import Obj
            self.lines = Obj(path).lines
        except RuntimeError:
            self.lines = {}
        self.dump = ip.Debug(path)
        view = file_report.Unit.__new__(file_report.Unit)
        view.dump = self.dump
        units = self.dump.units
        self.types = ip.types_of(self.dump, units) + collections.Counter(
            f"function {view.ty(('ref', d.off))}" for u in units for d in u.kids if d.tag == dd.SUBTYPE)
        self.vars = [(dd.scope(d), d.name(), view.ty(self.dump.typeof(d))) for u in units for d in u.kids
                     if d.tag in (dd.GLOBAL_VAR, dd.LOCAL_VAR)]
        self.funcs = {d.name(): view.function(d) for u in units for d in u.kids if d.tag in (dd.SUB, dd.GLOBAL_SUB)}


@functools.cache
def kept():
    """The names of the functions and variables of the image; a stripped one's by its own link, with those of the image that describes it."""
    names = {plain(n) for n, _, t, *_ in base().symbols if t in ("FUNC", "OBJECT")}
    if by := kuon_version.DISCS[SLUG].get("described_by"):
        names = {plain(n) for n, _, t, *_ in Image(kuon_version.paths(by)["baseelf"]).symbols if t in ("FUNC", "OBJECT")}
        names |= {plain(m[1]) for m in re.finditer(r"(?m)^  [0-9A-F]{8} (?!0{8})[0-9A-F]{8} \.\S+\s+(\S+)\s*\(", PATHS["map"].read_text(errors="replace"))}
    return names


def object_breaks(x, t):
    """{witness: what} of one object against the tree's."""
    out, k = {}, kept()
    bad = [n for n in t.code if n in k and x.code.get(n) != t.code[n]]
    if bad:
        out["bytes"] = few(bad)
    bad = [n for n in t.lines if n in k and x.lines.get(n) != t.lines[n]]
    if bad:
        out["rows"] = few(bad)
    if x.types != t.types:
        out["types"] = "; ".join(filter(None, (
            (n := (t.types - x.types).total()) and f"{n} lost", (n := (x.types - t.types).total()) and f"{n} too many")))
    if x.vars != t.vars:
        a, b = collections.Counter(x.vars), collections.Counter(t.vars)
        out["variables"] = "; ".join(filter(None, ((b - a) and f"lacks {few(v[1] for v in b - a)}",
                                                   (a - b) and f"adds {few(v[1] for v in a - b)}"))) or "order"
    for i, what in enumerate(("locals", "order of locals", "places of locals")):
        bad = [n for n, v in t.funcs.items() if n in k and n in x.funcs and x.funcs[n][i] != v[i]]
        if bad:
            out[what] = few(bad)
            break
    return out


def counter_steps(x, files):
    """{file: [(the base's step, ours)]} between neighbours among the numbered symbols of a file."""
    number = lambda n: int(re.search(r"\d+$", n)[0]) if file_report.NUMBER.search(n) else None  # noqa: E731
    theirs = {(plain(n), *r): number(n) for n, *r in base().symbols if number(n) is not None}
    owner, out = owners(), collections.defaultdict(list)
    for n, *r in x.symbols:
        k = (plain(n), *r)
        if k in theirs and number(n) is not None and owner.get(r[2]) in files:
            out[owner[r[2]]].append((theirs[k], number(n)))
    rows = {f: sorted(set(v)) for f, v in out.items()}
    return {f: [(b[0] - a[0], b[1] - a[1]) for a, b in zip(v, v[1:])] for f, v in rows.items()}


@functools.cache
def owners():
    """Address -> source, for the tree's link."""
    from kuon_elf import Link
    ln, out = Link(PATHS), {}
    for n, _, t, v, *_ in base().symbols:
        if t in ("FUNC", "OBJECT") and v not in out:
            out[v] = ln.owner(v)
    return out


def counter_verdict(x, files):
    a, b = counter_steps(tree(), files), counter_steps(x, files)
    lost = sum(p[0] == p[1] and q[0] != q[1] for f in a for p, q in zip(a[f], b.get(f, [])))
    won = sum(p[0] != p[1] and q[0] == q[1] for f in a for p, q in zip(a[f], b.get(f, [])))
    off = lambda s: sum(abs(p - q) for f in s for p, q in s[f])  # noqa: E731
    if a == b:
        return None
    return f"{lost} equal intervals lost, {won} won; off by {off(b)}, as landed {off(a)}"


# ---------------------------------------------------------------- a changed text

@functools.cache
def landed_object(src):
    return Object(obj_path(PATHS["build"], src))


def refusal(text):
    """The compiler's first complaint."""
    m = re.search(r"#\s*Error:\s*\^+\s*\n#\s*(.*)", text) or re.search(r"#\s*(Error:.*|.*internal compiler error)", text) or re.search(r"(?mi)^(.*error.*)$", text)
    return (m[1] if m else " ".join(text.split())[-120:]).strip()


def judge(job):
    """{witness: what breaks} for {source or header: text}."""
    over = dict(job)
    users = list(dict.fromkeys(u for s in over for u in (ip.users_of(s) if s.endswith(".h") else [s])))
    p, out, moved = slot_paths(), {}, []
    keep = {}
    try:
        for s, t in over.items():
            (SLOT / s).write_text(t, encoding="latin-1")
        rows = collections.defaultdict(list)
        for u in users:
            keep[u] = obj_path(p["build"], u).read_bytes()
            rows[flags_of(u)].append(u)
        for (word, fl), group in rows.items():
            r = compile_game.compile_sources(p, {u: obj_path(p["build"], u) for u in sorted(group, key=SOURCES.index)}, shlex.split(fl), compiler=word)
            if r.returncode:
                return {"compile": refusal(r.stdout + r.stderr)}
        changed = [u for u in users if obj_path(p["build"], u).read_bytes() != keep[u]]
        if not changed:
            return {}
        for u in changed:
            if "-g" in shlex.split(flags_of(u)[1]):
                for k, v in object_breaks(Object(obj_path(p["build"], u)), landed_object(u)).items():
                    out[k] = f"{out[k]}; {os.path.basename(u)}: {v}" if k in out else (f"{os.path.basename(u)}: " if len(users) > 1 else "") + v
            elif not base().symbols:  # no names in the image: the objects say which functions
                old, new = functions_of(obj_path(PATHS["build"], u)), functions_of(obj_path(p["build"], u))
                moved += [n for n in old if n in kept() and new.get(n) != old[n]]
        elf, msg = link()
        if elf is None:
            return {**out, "link": msg[-160:]}
        x = Image(elf)
        for k, v in image_breaks(x).items():
            if k == "bytes" and "bytes" not in out:
                out[k] = few(moved) or v
            elif k == "symbols" and (v := "; ".join(q for q in v.split("; ") if "another value" not in q)):
                out[k] = v
            elif k == ".line" and "rows" not in out and "bytes" not in out:
                out["rows"] = "the table"
        if not out and (c := counter_verdict(x, set(users))):
            out["counter"] = c
        return out
    finally:
        for s in over:
            put_back(s)
        for u, b in keep.items():
            obj_path(p["build"], u).write_bytes(b)


def guarded(job):
    """A worker that exits takes its job with it and the pool waits for ever: an exit is an error here."""
    f, x = job
    try:
        return f(x)
    except SystemExit as e:
        raise RuntimeError(f"{f.__name__}: {e}") from e


# In a run for `others`: {part: [keys asked for]} and {part: [keys the first target has]}.
AGAIN, PART, SEEN, ASKED = None, "", collections.Counter(), collections.defaultdict(list)


def key(item, test):
    """What a row is called on every target: without the line, and the how-manieth of that name."""
    k = f"{re.sub(r'(?<=[.][chs]):[0-9]+', '', item)} | {test}"
    SEEN[k] += 1
    return f"{k} | {SEEN[k]}"


def asked(item, test):
    """Whether a run tries this test: all, but in a run for `others` what the first target left open or has not."""
    if AGAIN is None:
        return True
    k = key(item, test)
    if k not in AGAIN["wanted"].get(PART, ()) and k in AGAIN["known"].get(PART, ()):
        return False
    ASKED[PART].append(k)
    return True


def run(f, jobs):
    return POOL.map(guarded, [(f, x) for x in jobs], chunksize=1)


POOL = None


def open_pool():
    global POOL
    manager = multiprocessing.get_context("fork")
    q = manager.SimpleQueue()
    for i in range(JOBS):
        make_slot(WORK / f"w{i}")
        q.put(str(WORK / f"w{i}"))
    base(), tree(), owners(), kept()
    POOL = manager.Pool(JOBS, start, (q,))



def debug_breaks(path):
    """{source: what} where the debug information of a linked ELF says another thing than the tree's, order of types aside."""
    mine, ours, out = dd.Dump(path), tree_dump(), {}
    if list(mine.files) != list(ours.files):
        return {"the list of sources": "differs"}
    for f in ours.files:
        x, t = file_report.Unit(mine, f), tree_unit(f)
        what = [w for w, a, b in (("types", x.types, t.types), ("arrays", x.arrays, t.arrays), ("variables", x.vars, t.vars)) if a != b]
        what += ["locals"] * any(x.function(x.funcs[a][0]) != t.function(t.funcs[a][0]) if a in x.funcs else True for a in t.funcs)
        if what:
            out[f.replace("\\", "/").split("/")[-1]] = ", ".join(what)
    return out


@functools.cache
def tree_dump():
    return dd.Dump(PATHS["elf"])


@functools.cache
def tree_unit(f):
    return file_report.Unit(tree_dump(), f)


def build(job):
    """{witness: what breaks} of the whole build with files changed: {path: text}, by the tree's own build tools."""
    over = dict(job)
    for f, t in over.items():
        (SLOT / f).write_text(t, encoding="latin-1")
    try:
        env = {**os.environ, "VERSION": SLUG}
        for cmd in ([".venv/bin/python", "-I", "tools/gen_ninja.py"], [".venv/bin/ninja", "-j1", f"build/{SLUG}/kuon.elf"]):
            r = subprocess.run(cmd, cwd=SLOT, capture_output=True, text=True, errors="replace", env=env)
            if r.returncode:
                said_ = r.stdout + r.stderr
                bad = re.search(r"FAILED: (?:\[code=\d+\] )?(\S+)", said_)
                where = os.path.basename(bad[1]).replace("__", "/").removesuffix(".o") if bad and "obj/" in bad[1] and " " not in bad[1] else ""
                return {"compile" if "/obj/" in said_.split("FAILED:")[-1][:300] else "link":
                        " ".join(filter(None, (where and not where.startswith("src/crt") and f"{short(where)}:", refusal(said_.replace(str(SLOT) + "/", "")))))[:140]}
        elf = SLOT / "build" / SLUG / "kuon.elf"
        x, out = Image(elf), {}
        found = image_breaks(x)
        for k, v in found.items():
            if k != ".debug" or v == "absent" or "bytes" in found:  # behind other bytes the sources need no reading
                out[k] = v
            elif (d := debug_breaks(elf)):
                out[k] = f"{len(d)} sources, first {next(iter(d))}: {next(iter(d.values()))}" if len(d) > 1 else "; ".join(f"{a}: {b}" for a, b in d.items())
        if not out and (c := counter_verdict(x, set(GAME))):
            out["counter"] = c
        return out
    finally:  # everything back with its old times, or the next build would do this one's work again
        for f in over:
            put_back(f)
        shutil.rmtree(SLOT / "build" / SLUG)
        shutil.copytree(PATHS["build"], SLOT / "build" / SLUG, ignore=NOT_BUILT)
        shutil.copy2(ROOT / "build.ninja", SLOT / "build.ninja")


def relink(job):
    """{witness: what breaks} of a link alone with (command, command file's text)."""
    command, lcf = job
    (SLOT / "x.lcf").write_text(lcf)
    elf, msg = link(command, "x.lcf")
    if elf is None:
        m = re.search(r"Linker Error:[\s#]*(.*?)(?:\s*Errors caused|\s*### |\s{3,}|$)", msg)
        return {"link": (m[1] if m else msg)[:110].strip()}
    return image_breaks(Image(elf))


# ---------------------------------------------------------------- text


# over: ((path, text), ...), or Edits, or a reason why it is not tried. Cases of one group are also tried together.
Case = collections.namedtuple("Case", "item where test over group", defaults=("",))
Edits = collections.namedtuple("Edits", "src spans")


def applied(e):
    """((path, text),) of Edits: spans (lo, hi, new) of one source, each keeping the number of lines."""
    t = text_of(e.src)
    for lo, hi, new in sorted(e.spans, reverse=True):
        t = put(t, lo, hi, new)
    return ((e.src, t),)
IDENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|(?:\.|->)\s*[A-Za-z_]\w*|\.?\b\d[\w.]*|[A-Za-z_]\w*')


@functools.cache
def masked(t):
    """The text at the same offsets: comments and the inside of strings blank, line ends kept."""
    return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r"[^\n]", " ", m[0]) if m[0][0] == "/" else m[0][0] + re.sub(r"[^\n]", " ", m[0][1:-1]) + m[0][-1],
                  t, flags=re.S)


@functools.cache
def code_only(t):
    """masked(), with the preprocessor's lines blank too."""
    return re.sub(r"(?m)^[ \t]*#(?:.*\\\n)*.*$", lambda m: re.sub(r"[^\n]", " ", m[0]), masked(t))


def closing(t, i):
    """The offset behind the bracket that closes the one at i; t is masked."""
    pair, depth = {"(": ")", "{": "}", "[": "]"}[t[i]], 0
    for j in range(i, len(t)):
        depth += (t[j] == t[i]) - (t[j] == pair)
        if not depth:
            return j + 1
    raise ValueError("no end")


@functools.cache
def definitions(t):
    """{function: (lo, body, hi)}: its first column, its opening brace, behind its closing brace."""
    c, out, pos = code_only(t), {}, 0
    for m in re.finditer(r"(?m)^[ \t]*((?:[A-Za-z_]\w*[\s*]+)+)(\w+)\s*\(", c):
        if m.start() < pos:
            continue
        e = closing(c, m.end() - 1)
        b = re.match(r"\s*\{", c[e:])
        if b and m[2] not in ("if", "while", "for", "switch"):
            pos = closing(c, e + b.end() - 1)
            out[m[2]] = m.start(1), e + b.end() - 1, pos
    return out


def put(t, lo, hi, new=""):
    """t[lo:hi] replaced, with the number of lines kept: no other statement changes its line."""
    lost = t[lo:hi].count("\n") - new.count("\n")
    if lost < 0:
        raise ValueError("more lines than there were")
    return t[:lo] + new + "\n" * lost + t[hi:]


def line_of(t, at):
    return t.count("\n", 0, at) + 1


def short(src):
    return src.removeprefix(compile_game.GAME)


def find(name):
    """A source or header by the end of its path."""
    names = SOURCES + sorted(str(h.relative_to(ROOT)) for top in TOPS for h in (ROOT / top).rglob("*.h"))
    hit = [s for s in names if s.endswith("/" + name)]
    if len(hit) != 1:
        raise SystemExit(f"audit: {name}: {len(hit)} files of that name")
    return hit[0]


def statements(t, lo, hi):
    """[(lo, hi)] of the statements between two offsets inside one pair of braces."""
    c, out, i = code_only(t), [], lo
    while True:
        while i < hi and c[i].isspace():
            i += 1
        if i >= hi:
            return out
        a = i
        while i < hi and c[i] not in ";{":
            i = closing(c, i) if c[i] in "([" else i + 1
        if i < hi and c[i] == "{":  # an initialiser goes on to its `;`, a block ends here
            i = closing(c, i)
            if re.search(r"=\s*$", c[a:c.index("{", a)]):
                i = c.index(";", i) + 1
        else:
            i += 1
        out.append((a, min(i, hi)))


DECLARE = re.compile(r"\s*(?:(?:static|const|volatile|register)\s+)*(?:(?:struct|enum|union|unsigned|signed)\s+)*(?!return\b|goto\b|else\b|case\b|do\b)"
                     r"[A-Za-z_]\w*(?:\s+(?:int|char|short|long))*(?:\s*\*+\s*|\s+)(?:const\s+)?([A-Za-z_]\w*)\s*(?=[=;,\[])")


def declared(text):
    """The names a statement declares."""
    m = DECLARE.match(text)
    if not m:
        return []
    names, i, rest = [m[1]], m.end(), text
    while i < len(rest) and rest[i] != ";":
        if rest[i] in "([{":
            i = closing(rest, i)
        elif rest[i] == ",":
            n = re.match(r",[\s*]*([A-Za-z_]\w*)", rest[i:])
            names.append(n[1])
            i += n.end()
        else:
            i += 1
    return names


def words(t):
    return set(re.findall(r"[A-Za-z_]\w*", t))


# ---------------------------------------------------------------- a helper as a macro

ARRAYS = {"sceVu0FVECTOR": "float *", "sceVu0IVECTOR": "int *", "sceVu0FMATRIX": "sceVu0FVECTOR *"}


def split(text, c=None):
    """The parts of a list between commas."""
    c, out, i, a = masked(text), [], 0, 0
    while i < len(c):
        if c[i] in "([{":
            i = closing(c, i)
            continue
        if c[i] == ",":
            out.append(text[a:i])
            a = i + 1
        i += 1
    return [x.strip() for x in [*out, text[a:]] if x.strip()]


def as_macros(t, name):
    """[(test, text)] with the function a macro, or the reason why it cannot be one."""
    c, (lo, body, hi) = code_only(t), definitions(t)[name]
    if re.search(r"(?m)^[ \t]*#", masked(t)[body:hi]):
        return "a preprocessor line in the body"
    c = masked(t)
    uses = [m for m in re.finditer(rf"\b{name}\b", c) if not lo <= m.start() < hi]
    if any(not re.match(r"\s*\(", c[m.end():]) for m in uses) or re.search(rf"\b{name}\b", c[body:hi]):
        return "its address is used, or it calls itself"
    clean = re.sub(r'/\*.*?\*/|//[^\n]*', " ", t[lo:hi], flags=re.S)
    at = code_only(clean).index("(")
    end = closing(code_only(clean), at)
    result = re.sub(r"\b(static|inline)\b|\b" + name + r"\b", "", clean[:at]).strip()
    params = []
    for p in split(clean[at + 1:end - 1]):
        if p == "void":
            continue
        m = re.search(r"\(\s*\*\s*(?:const\s+)?(\w+)\s*\)", p) or re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", p)
        params.append((m[1], p))
    inner = " ".join(clean[clean.index("{", end) + 1:clean.rindex("}")].split())
    parts = [inner[a:b] for a, b in statements(inner, 0, len(inner))]
    local = [n for m in [masked(inner)] for a, b in every_statement(inner) if not m[a:b].lstrip().startswith("static") for n in declared(m[a:b])]
    new = {n: n + "_m" for n in [*local, *(p for p, _ in params)]}
    rename = lambda x: IDENT.sub(lambda m: new.get(m[0], m[0]), x)  # noqa: E731
    returns = len(re.findall(r"\breturn\b", masked(inner)))
    last = parts[-1] if parts else ""
    tail = returns == 1 and last.startswith("return")
    early = returns and not tail
    void = result == "void"
    label = "AT_LINE(end_)"  # a label of its own for each line that calls it
    if early:
        inner = re.sub(r"\breturn\b\s*([^;]*);", lambda m: f"{{ {'r_m = ' + m[1] + '; ' if m[1] else ''}goto {label}; }}", inner)
        inner += f" {label}: ;"
    changed = {p for p, _ in params if re.search(rf"(?<![\w.>]){p}\b(?:\[[^\]]*\])?\s*(?:[-+*/%&|^]|<<|>>)?=(?!=)|(\+\+|--|&)\s*{p}\b|(?<![\w.>]){p}\s*(\+\+|--)", masked(inner))}

    def form(copies):
        pre, names = "", []
        for p, d in params:
            if p in copies:
                kind = next((k for k in ARRAYS if re.search(rf"\b{k}\b\s*{p}$", d)), None)
                d = d.replace(kind, ARRAYS[kind]) if kind else re.sub(rf"\b{p}\s*\[[^\]]*\]", f"*{p}", d, count=1)
                pre += re.sub(rf"\b{p}\b", new[p], d) + f" = ({p}_a); "
                names.append(p + "_a")
            else:
                names.append(new[p])
        text = rename(inner)
        for p, _ in params:
            if p not in copies:
                text = IDENT.sub(lambda m: f"({m[0]})" if m[0] == new[p] else m[0], text)
        cast = f"({result})" if copies == {q for q, _ in params} and set(result.split()) <= {"int", "unsigned", "char", "short", "long", "float"} else ""
        if early and not void:
            whole = f"({{ {pre}{result} r_m; {text} r_m; }})"
        elif void:
            text = re.sub(r"\s*return\s*;$", "", text)
            whole = f"({text.rstrip('; ')})" if not pre and len(parts) == 1 and not re.match(r"\s*(if|for|while|do|switch|\{|asm|__asm)", text) else f"{{ {pre}{text} }}" if loose else f"do {{ {pre}{text} }} while (0)"
        else:
            i = text.rindex("return")
            value = text[i + 6:].strip().rstrip(";").strip()
            whole = f"({cast}({value}))" if not pre and len(parts) == 1 else f"({{ {pre}{text[:i]}{cast}({value}); }})"
        return f"#define {name}({', '.join(names)}) {whole}"
    loose = all(not re.match(r"\s*;\s*else\b", c[closing(c, c.index("(", m.start())):]) for m in uses)
    out = put(t, lo, hi)
    for m in reversed(list(re.finditer(rf"(?m)^[^\n;{{}}()#]*\b{name}\s*\([^;{{}}]*\)\s*;", code_only(out)))):
        head = code_only(out)[:m.start()]
        if head.count("{") == head.count("}"):
            a = m.start() + len(m[0]) - len(m[0].lstrip())
            out = put(out, a, m.end())
    first = re.search(rf"\b{name}\b", masked(out))
    if not first:
        return "nothing calls it"
    spots, depth, at, raw = [], 0, 0, out.split("\n")
    for i, row in enumerate(code_only(out).split("\n")):
        if at > first.start():
            break
        if not depth and not raw[i].strip() and not (i and raw[i - 1].endswith("\\")) and masked(out)[:at].count('"') % 2 == 0:
            spots.append(at)
        depth += row.count("{") - row.count("}")
        at += len(row) + 1
    inside = [(m.start(), m.end()) for m in re.finditer(r"/\*.*?\*/", out, re.S)]
    spots = [s for s in spots if not any(a < s < b for a, b in inside)]
    if not spots:
        return "no free line ahead of its first call"
    # behind the last #include ahead of the first call, or the helper's own place
    heads = [m.end() for m in re.finditer(r"(?m)^#include.*$", out[:first.start()])]
    spot = next((s for s in spots if not heads or s > heads[-1]), spots[-1])
    every = {p for p, _ in params}
    forms = [("a macro", form(changed))]
    if every - changed:
        forms.append(("a macro with a local for each argument", form(every)))
    unique = "#define AT_LINE2(a, b) a##b\n#define AT_LINE1(a, b) AT_LINE2(a, b)\n#define AT_LINE(a) AT_LINE1(a, __LINE__)\n" if early else ""
    if unique:  # three lines more: taken from the place the helper leaves, or its lines cannot say the same
        done = []
        for k, x in forms:
            u = out[:spot] + unique + x + out[spot:]
            free = u.find("\n\n\n\n\n", spot + len(unique) + len(x))
            if free < 0 or free > u.index(first[0] + "", spot + len(unique) + len(x)):
                return "no three free lines ahead of its first call"
            done.append((k, u[:free] + u[free + 3:]))
        return done
    return [(k, out[:spot] + x + out[spot:]) for k, x in forms]


def every_statement(t):
    """The statements of a text at every depth."""
    out = []
    c = masked(t)
    for a, b in statements(t, 0, len(t)):
        out.append((a, b))
    for m in re.finditer(r"\{", c):
        end = closing(c, m.start())
        out += statements(t, m.end(), end - 1)
    return out


REMOVED = re.compile(r"link (removed|stripped) this function|linker dropped it")


@functools.cache
def called(name):
    """Whether a source of the game or a header names a function outside a prototype and its definition."""
    for s in [*GAME, *HEADERS]:
        t = text_of(s)
        if name in t:
            at = definitions(t).get(name, (0, 0, 0))
            for m in re.finditer(rf"\b{name}\b", masked(t)):
                if not at[0] <= m.start() < at[2] and not PROTOTYPE(name).match(masked(t)[masked(t).rfind("\n", 0, m.start()) + 1:]):
                    return True
    return False


def PROTOTYPE(name):
    return re.compile(rf"[ \t]*(?!return\b|else\b)(?:[A-Za-z_]\w*[\s*]+)+{name}\s*\([^;{{}}]*\)\s*;")


def helpers():
    """([(source, function)] that are called, [the same] that nothing calls): defined in the game, not in the image."""
    k, use, idle = kept(), [], []
    for s in GAME:
        for n in definitions(text_of(s)):
            if n not in k:
                (use if called(n) else idle).append((s, n))
    return use, idle


# ---------------------------------------------------------------- verdicts

STRONG = ("bytes", "rows", "locals", "order of locals", "places of locals", "types", "variables", "symbols", "compile", "link")


def said(d):
    return "; ".join(f"{k}: {v}" for k, v in d.items()) or "nothing"


def weight(d):
    return 2 if set(d) & set(STRONG) else 1 if d else 0


# ---------------------------------------------------------------- the parts

Row = ip.Row


def swap(text, old, new, n=0):
    """The text with the n-th of `old` replaced; the lines after it stay where they are."""
    at = -1
    for _ in range(n + 1):
        at = text.index(old, at + 1)
    return put(text, at, at + len(old), new)


# (a) ------------------------------------------------------------ the compilers' flags

VALUES = {  # what else an option can be, by the compilers' own help
    "-Op": ["-Os"], "-opt": ["level=0", "level=1", "level=2", "level=3"], "-str": ["reuse", "readonly,pool", "readonly,noreuse"],
    "-inline": ["on", "smart", "off", "auto,deferred,bottomup,level=1", "auto,deferred,bottomup,level=4", "auto,deferred,bottomup,level=8"],
    "-enum": ["int"], "-G": ["8"], "-O2": ["-O1", "-O3", "-Os"], "-mabi=64": ["-mabi=32"]}
VALUED = ("-pragma", "-opt", "-str", "-inline", "-enum", "-G")


def flag_variants(prefix, word, flags):
    """[(element, test, word, flags)] of one row."""
    items, i = shlex.split(flags), 0
    groups = []
    while i < len(items):
        n = 2 if items[i] in VALUED else 1
        groups.append(items[i:i + n])
        i += n
    line = lambda g: " ".join(shlex.quote(x) if " " not in x else f'"{x}"' for y in g for x in y)  # noqa: E731
    for k, g in enumerate(groups):
        rest = lambda new: line([*groups[:k], *new, *groups[k + 1:]])  # noqa: E731
        name = line([g])
        yield name, "dropped", word, rest([])
        if g[0] in VALUED and "," in g[1]:
            parts = g[1].split(",")
            for p in parts:
                yield name, f"without {p}", word, rest([[g[0], ",".join(q for q in parts if q != p)]])
        for v in VALUES.get(g[0], ()):
            new = [g[0], v] if g[0] in VALUED else [v]
            yield name, line([new]), word, rest([new])


def part_flags():
    """Each element of each row dropped, its values, and the row's compiler."""
    path = f"config/flags.{SLUG}.txt"
    t, jobs = text_of(path), []
    row = {p: next(q for q in t.splitlines() if q.startswith(p + " ")) for p, _ in FLAGS}
    at = lambda p, new: ((path, t.replace(row[p] + "\n", new)),)  # noqa: E731
    versions = text_of("tools/kuon_version.py")
    builds = sorted(d.name for d in (ROOT / "tools/cc").glob("mwcps2-*"))
    for p, (word, flags) in sorted(FLAGS):
        above = max((q for q, _ in FLAGS if p.startswith(q) and q != p), key=len, default=None)
        if above:
            jobs.append((p, "the row", f"dropped: {above} holds", at(p, "")))
        for name, test, w, f in flag_variants(p, word, flags):
            jobs.append((p, name, test, at(p, f"{p} {w} {f}\n")))
        if word in kuon_version.MWCC:
            mark = f'"{word}": ' + ("COMPILER" if word == "mwcc" else f'"{kuon_version.MWCC[word]}"')
            if versions.count(mark) != 1:
                raise SystemExit("audit: tools/kuon_version.py does not name the builds as this tool reads them")
            for b in builds:
                if b != kuon_version.MWCC[word]:
                    jobs.append((p, word, b.removeprefix("mwcps2-"), (*at(p, f"{p} audited {flags}\n"), ("tools/kuon_version.py", versions.replace(
                        mark, f'"audited": "{b}", {mark}')))))
        elif word == "mwas":
            rules = text_of("tools/gen_ninja.py")
            mark = "{kuon_version.COMPILER}/asm_r5900_elf.exe"
            if rules.count(mark) != 1:
                raise SystemExit("audit: tools/gen_ninja.py does not name the assembler as this tool reads it")
            for b in builds:
                if b != kuon_version.COMPILER and (ROOT / "tools/cc" / b / "asm_r5900_elf.exe").exists():
                    jobs.append((p, word, b.removeprefix("mwcps2-"), (("tools/gen_ninja.py", rules.replace(mark, f"{b}/asm_r5900_elf.exe")),)))
        elif word.startswith("eegcc"):
            for w in ("eegcc", "eegcc296", "eegcc_as210"):
                if w != word:
                    jobs.append((p, word, w, at(p, f"{p} {w} {flags}\n")))
    jobs = [j for j in jobs if asked(f"{short(j[0]) or 'the game'}: {j[1]}", j[2])]
    got = run(build, [j[3] for j in jobs])
    rows = collections.OrderedDict()
    for (p, name, test, _), d in zip(jobs, got):
        rows.setdefault((p, name), []).append((test, d))
    out = []
    for (p, name), v in rows.items():
        first = v[0] if v[0][0].startswith("dropped") else None
        ties = [k for k, d in v if not d]
        verdict = "WITHOUT EFFECT" if first and not first[1] else "NOT NEEDED IN PART" if any(k.startswith("without") for k in ties) else "needed"
        for k, d in v:
            out.append(Row(f"{short(p) or 'the game'}: {name}", k, said(d), verdict if first and (k, d) == first else "breaks" if d else "ties"))
    return out


# (b) ------------------------------------------------------------ the exceptions of the checkers

ASM = re.compile(r"(?<!\w)(?:__asm__|__asm|asm)\s*(?:volatile\s*|__volatile__\s*)?\(")
SINGLE = (*check_dev_native.MACHINE_ONLY, *check_dev_native.MACHINE_OPERAND, "mfps", "mtps")
SPELLED = {"move": "{0} = {1};", "ori": "{0} = {1} | {2};", "or": "{0} = {1} | {2};", "xor": "{0} = {1} ^ {2};", "li": "{0} = {1};"}


def asm_at(t, at):
    """(lo, hi, instructions, operands, clobbers) of the statement whose first word is at `at`."""
    c = masked(t)
    m = ASM.search(c, at)
    end = closing(c, m.end() - 1)
    body, mask_ = t[m.end():end - 1], c[m.end():end - 1]
    cuts = [i for i, x in enumerate(mask_) if x == ":"]
    parts = [body[a:b] for a, b in zip([0, *(i + 1 for i in cuts)], [*cuts, len(body)])]
    text = "".join(re.findall(r'"((?:\\.|[^"\\])*)"', parts[0], re.S)).replace("\\n", "\n").replace("\\t", "\t")
    ops = [(q, *re.match(r'\s*"([^"]*)"\s*\((.*)\)\s*$', x, re.S).groups()) for q, p in zip(("out", "in"), parts[1:3]) for x in split(p)]
    clobbers = split(parts[3]) if len(parts) > 3 else []
    return m.start(), c.index(";", end - 1) + 1, [" ".join(x.split()) for x in text.split("\n") if x.strip()], ops, clobbers


def in_pieces(code, ops):
    """The statement as C and as single instructions that check_dev_native.py allows; None where that cannot be said."""
    out, set_ = [], set()
    for x in code:
        word, _, rest = x.partition(" ")
        args = [a.strip() for a in rest.split(",")] if rest else []
        if word in SPELLED and all(re.fullmatch(r"%\d|-?\d+|0x[0-9a-fA-F]+", a) for a in args):
            out.append(SPELLED[word].format(*(ops[int(a[1])][2] if a[0] == "%" else a for a in args)))
            set_.add(args[0])
        elif word in SINGLE and not re.search(r"%\d.*%\d", x):
            m = re.search(r"%(\d)", x)
            if not m:
                out.append(f'__asm__ __volatile__("{x}");')
            else:
                o = ops[int(m[1])]
                writes = o[0] == "out" and m[0] not in set_ and word[:2] in ("mf", "cf")
                set_.add(m[0])
                out.append(f'__asm__ __volatile__("{x.replace(m[0], "%0")}" : ' + (f'"=r"({o[2]}));' if writes else f': "r"({o[2]}));'))
        else:
            return None
    return " ".join(out)


def plain_words():
    """The instructions ee-gcc writes for the C of the tree's own sources, asm statements aside."""
    rules = (ROOT / "build.ninja").read_text()

    def one(s):
        word, flags = flags_of(s)
        cmd = re.search(rf"(?m)^rule {word}\n  command = (.*)$", rules)[1]
        cmd = cmd.replace(" -c ", " -S ").replace("$flags", flags).replace("$out", "-").replace("$in", s)
        r = subprocess.run(["sh", "-c", cmd], cwd=ROOT, capture_output=True, text=True, errors="replace")
        text = re.sub(r"(?s)#APP.*?#NO_APP", "", r.stdout)
        return set(re.findall(r"(?m)^\s+([a-z][\w.]*)", text))
    return set().union(*ip.many(one, [s for s in SOURCES if s.endswith(".c") and flags_of(s)[0].startswith("eegcc")]))


def part_allow():
    """Each site of each row of tools/dev_native_allow.txt outside the game: taken out, in plain pieces, without its extras."""
    c_words, jobs = plain_words(), []
    for path, count, line, _ in check_dev_native.load_allow():
        if path.startswith(compile_game.GAME):
            continue
        t = text_of(path)
        spots = [m.start() for m in re.finditer(rf"(?m)^[ \t]*{re.escape(line)}[ \t]*$", t)]
        d = definitions(t)
        for at in spots:
            at += len(t[at:]) - len(t[at:].lstrip())
            owner = next((n for n, (lo, _, hi) in d.items() if lo <= at < hi), "")
            item = f"{path.removeprefix('src/')}:{line_of(t, at)} {owner}"
            if line.startswith("register"):
                name = re.search(r'\s*__asm__\("[^"]*"\)', line)[0]
                jobs.append((item, "`register` without the name of one", "one register over calls", ((path, swap(t, line, line.replace(name, ""))),)))
                jobs.append((item, "a plain local", "one register over calls", ((path, swap(t, line, line.replace(name, "").replace("register ", ""))),)))
                continue
            if "section(" in line:
                jobs.append((item, "without the section", "the symbol's type and size", ((path, swap(t, line, line.replace('section(".bss"), ', ""))),)))
                jobs.append((item, "without the alignment", "the symbol's type and size", ((path, swap(t, line, line.replace(', aligned(64)', ""))),)))
                jobs.append((item, "no attribute", "the symbol's type and size", ((path, swap(t, line, re.sub(r" __attribute__\(\(.*\)\)", "", line))),)))
                continue
            lo, hi, code, ops, clobbers = asm_at(t, at)
            mnemonics = [x.split()[0] for x in code if not x.startswith(".") and not x.endswith(":")]
            alien = list(dict.fromkeys(m for m in mnemonics if m not in c_words))
            fixed = sorted({r for x in code for r in re.findall(r"(?<![\w%])\$(\d+|gp|sp)\b", re.sub(r"\b([cm][ft]c[012]|ctc2|cfc2)\b.*", "", x))}, key=lambda r: (len(r), r))
            why = "; ".join(filter(None, (alien and f"{few(alien, 4)}", fixed and f"names ${', $'.join(fixed[:4])}"))) or "nothing C cannot say"
            jobs.append((item, "taken out", why, ((path, put(t, lo, hi, ";")),)))
            if len(code) > 1 and (pieces := in_pieces(code, ops)):
                jobs.append((item, "C and single instructions", why, ((path, put(t, lo, hi, "{ " + pieces + " }")),)))
            if clobbers:
                tail = t[lo:hi].rindex(":")
                jobs.append((item, "no clobber list", why, ((path, put(t, lo, hi, re.sub(r"[\s:]*$", "", t[lo:hi][:tail]) + ");")),)))
                if len(clobbers) > 1:
                    jobs += [(item, f"without the clobber {x}", why, ((path, put(t, lo, hi, t[lo:hi][:tail] + ": " + ", ".join(y for y in clobbers if y != x) + ");")),))
                             for x in clobbers]
            if ".set noreorder" in code:
                jobs.append((item, "without .set noreorder", why, ((path, put(t, lo, hi, t[lo:hi].replace('".set noreorder\\n"', '""', 1))),)))
    jobs = [j for j in jobs if asked(f"{j[0]}: {j[2]}", j[1])]
    got = run(build, [j[3] for j in jobs])
    return [Row(f"{i}: {w}", k, said(d), VERDICT[weight(d)]) for (i, k, w, _), d in zip(jobs, got)]


# (c) ------------------------------------------------------------ the link

def part_link():
    """Each line of the command file and each option of the linker taken out, and their neighbours."""
    t, jobs = PATHS["lcf"].read_text(), []
    lines = t.split("\n")
    kept_, spelled = "", collections.Counter()
    for i, raw in enumerate(lines):
        x = " ".join(raw.split("#")[0].split())
        kept_ = x if re.search(r"^\*|\.o \(", x) else kept_
        if not x or x in "{}" or re.fullmatch(r"(MEMORY|KEEP_SECTION|SECTIONS|\.main :|\.heap :|} > \w+)", x):
            continue
        spelled[x] += 1
        n = sum(" ".join(q.split("#")[0].split()) == x for q in lines)
        after = next((q for q in (" ".join(r.split("#")[0].split()) for r in lines[i + 1:]) if q and not re.match(r"\. =|ALIGNALL", q)), "the end")
        item = x + (f" (ahead of {after})" if n > 1 or x.startswith((". =", "ALIGNALL")) else "")
        if x == ".vubss":  # the list's last name: the comma ahead of it goes too
            jobs.append((item, "taken out", LINK, "\n".join([*lines[:i - 1], lines[i - 1].replace(",", ""), "", *lines[i + 1:]])))
            continue
        put_ = lambda new, i=i: "\n".join([*lines[:i], new, *lines[i + 1:]])  # noqa: E731
        jobs.append((item, "taken out", LINK, put_("")))
        for m in re.finditer(r"0x[0-9A-Fa-f]+|\b128\b", x):
            v = int(m[0], 0)
            for w in ([v // 2, v * 2] if "ALIGN" in x or "_align" in x else [v - 16, v + 16] if v > 0x10000 else [v ^ 1]):
                if w:
                    jobs.append((item, f"{m[0]} to {w:#x}", LINK, put_(x[:m.start()] + f"{w:#x}" + x[m.end():])))
    for option in ("MWLibraries=.", kuon_version.DISCS[SLUG]["ldflags"], "-nostdlib", "-main _start", "-map"):
        if LINK.count(option + " ") != 1:
            raise SystemExit(f"audit: the linker's command line has no {option}")
        jobs.append((option, "taken out", LINK.replace(option + " ", ""), t))
    for b in sorted(d.parent.name for d in (ROOT / "tools/cc").glob("mwcps2-*/mwldps2.exe")):
        if b not in MWLD:
            jobs.append((f"the linker, {Path(MWLD).parent.name.removeprefix('mwcps2-')}", b.removeprefix("mwcps2-"), LINK.replace("$mwld", f"tools/cc/{b}/mwldps2.exe"), t))
    left = set(re.findall(r"(?:^| )(-\w+)", LINK.split("$mwld")[1])) - {"-g", "-keeplocal", "-nostdlib", "-main", "-map", "-o"}
    jobs = [j for j in jobs if asked(j[0], j[1])]
    got = run(relink, [j[2:] for j in jobs])
    rows = [Row(i, k, said(d), "breaks" if d else "WITHOUT EFFECT" if k == "taken out" else "ties") for (i, k, *_), d in zip(jobs, got)]
    if AGAIN is not None:
        return rows
    order = SOURCES
    rows.append(Row(f"the order of {len(order)} objects", "config/link_order", "an address of every object", "the image's"))
    return rows + [Row(o, "none", "an option this tool does not know", "UNTESTED") for o in sorted(left)]


# (d) ------------------------------------------------------------ the assembly of the game

C_FORMS = {  # what each says in C
    "fsvu0_CopyVectorF": "{ int i; for (i = 0; i < 4; i++) v0[i] = v1[i]; }",
    "fsvu0_MulMatrix": "{ int i, j; sceVu0FMATRIX t; for (i = 0; i < 4; i++) for (j = 0; j < 4; j++) t[i][j] = m1[0][j] * m2[i][0] + m1[1][j] * m2[i][1] + m1[2][j] * m2[i][2] + m1[3][j] * m2[i][3]; sceVu0CopyMatrix(m0, t); }",
    "fsvu0_ApplyMatrix": "{ int j; sceVu0FVECTOR t; for (j = 0; j < 4; j++) t[j] = m0[0][j] * v1[0] + m0[1][j] * v1[1] + m0[2][j] * v1[2] + m0[3][j] * v1[3]; sceVu0CopyVector(v0, t); }",
    "fsvu0_AddVector": "v0[0] = v1[0] + v2[0]; v0[1] = v1[1] + v2[1]; v0[2] = v1[2] + v2[2]; v0[3] = v1[3];",
    "fsvu0_SubVector": "v0[0] = v1[0] - v2[0]; v0[1] = v1[1] - v2[1]; v0[2] = v1[2] - v2[2]; v0[3] = v1[3];",
    "fsvu0_ScaleVector": "v0[0] = v1[0] * s; v0[1] = v1[1] * s; v0[2] = v1[2] * s; v0[3] = v1[3];",
    "fsvu0_OuterProduct": "sceVu0OuterProduct(op, (float *)v0, (float *)v1);", "fsvu0_Normalize": "sceVu0Normalize(v0, (float *)v1);",
    "SFX_ApplyMatrix": "sceVu0ApplyMatrix(v0, (float (*)[4])m0, (float *)v1);", "SFX_OuterProduct": "sceVu0OuterProduct(op, (float *)v0, (float *)v1);",
    "SFX_MUL_MATRIX": "sceVu0MulMatrix(m0, (float (*)[4])m1, (float (*)[4])m2);",
    "Math_GetDist": "ret[0] = sqrtf((v2[0] - v1[0]) * (v2[0] - v1[0]) + (v2[1] - v1[1]) * (v2[1] - v1[1]) + (v2[2] - v1[2]) * (v2[2] - v1[2]));"}


def part_assembly():
    """Each assembly statement outside src/sce: taken out, in C or by the library's call, and one instruction a statement."""
    jobs = []
    for s in sorted({*GAME, *HEADERS, *(x for x in SOURCES if x.startswith("src/fslib/") and x.endswith(".c"))}):
        t = text_of(s)
        for m in ASM.finditer(code_only(t)):
            lo, hi, code, ops, _ = asm_at(t, m.start())
            owner = next(n for n, (a, _, b) in definitions(t).items() if a <= lo < b)
            item = f"{short(s)} {owner}: {code[0]}{f' and {len(code) - 1} more' if len(code) > 1 else ''}"
            jobs.append((item, "taken out", ((s, put(t, lo, hi, ";")),)))
            if len(code) > 1:
                c = C_FORMS.get(owner)
                jobs.append((item, "in C, or the library's call", ((s, put(t, lo, hi, c)),) if c else "no C form is written for it"))
                asm = t[m.start():m.end()]

                def one(x):
                    used = list(dict.fromkeys(re.findall(r"%(\d)", x)))
                    for i, u in enumerate(used):
                        x = x.replace(f"%{u}", f"@{i}")
                    return f'{asm}"{x.replace("@", "%")}" : : ' + ", ".join(f'"{ops[int(u)][1]}"({ops[int(u)][2]})' for u in used) + ");"
                jobs.append((item, "one statement an instruction, on its line", ((s, put(t, lo, hi, "{\n" + "\n".join(map(one, code)) + " }")),)))
    jobs = [j for j in jobs if asked(j[0], j[1])]
    got = iter(run(judge, [j[2] for j in jobs if not isinstance(j[2], str)]))
    return [Row(i, k, o, "UNTESTED") if isinstance(o, str) else Row(i, k, said(d := next(got)), VERDICT[weight(d)]) for i, k, o in jobs]


VERDICT = ("TIES", "COUNTER ONLY", "breaks")


# (e) ------------------------------------------------------------ derived text

def texts():
    """[Case]: derived text that docs/FINISHING.md F21 lists, and what stands in its place."""
    out = []

    def case(item, src, test, *swaps, n=0):
        t = text_of(src)
        at = None
        for old, new in swaps:
            if t.count(old) <= n:
                out.append(Case(item, src, test, f"`{old[:40]}` is not in the text"))
                return
            at = line_of(t, find_n(t, old, n)) if at is None else at
            t = swap(t, old, new, n)
        out.append(Case(item, f"{short(src)}:{at}", test, ((src, t),)))

    def find_n(t, old, n):
        at = -1
        for _ in range(n + 1):
            at = t.index(old, at + 1)
        return at

    # emptied switches
    f = find("KuonMenu.c")
    t = text_of(f)
    lo, body, hi = definitions(t)["KnMenuMng_MenuIdCtrlIdCheck"]
    parts = statements(t, body + 1, hi - 1)
    a, b = parts[0]
    where = f"{short(f)}:{line_of(t, a)}"
    item = "the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck"
    out.append(Case(item, where, "taken out", ((f, put(t, a, b)),)))
    c = code_only(t)
    inner = re.search(r"switch\s*\(ctrl\)\s*\{", c[a:b])
    if inner:
        x = a + inner.start()
        y = closing(c, a + inner.end() - 1)
        out.append(Case(item, where, "without the `switch` on ctrl", ((f, put(t, x, y)),)))
    for m in re.finditer(r"\n[ \t]*case (\w+):\s*\n\s*break;", c[a:b]):
        out.append(Case(item, where, f"without case {m[1]}", ((f, put(t, a + m.start(), a + m.end())),)))
    f = find("Vmd.c")
    for i, fn in enumerate(("MakePresetPrimListPacket", "MakePresetMorphPrimListPacket")):
        old = re.search(r"switch \(lpVmdHead->PrimNodeFormat\) \{ case 0x97A5:\s*break; \}", text_of(f))[0]
        item = f"the emptied `switch` of {fn}"
        case(item, f, "taken out", (old, ""), n=i)
        case(item, f, "two cases", (old, old.replace("case 0x97A5:", "case 0x97A4: case 0x97A5:")), n=i)
        case(item, f, "`if` for it", (old, "if (lpVmdHead->PrimNodeFormat == 0x97A5) { }"), n=i)
    f = find("Script.c")
    old = re.search(r"switch \(ss->arg\[0\]\.val\) \{\s*case 0:\s*break;\s*\}", text_of(f))[0]
    item = "the emptied `switch` of SCR_SetPhantomBlast"
    case(item, f, "taken out", (old, ""))
    for n in (2, 3, 4):
        case(item, f, f"{n} case{'s' * (n > 1)}", (old, "switch (ss->arg[0].val) { " + " ".join(f"case {i}: break;" for i in range(n)) + " }"))
    # FontReplaceUnicode
    f = find("FsFontReplace.c")
    first = re.search(r"if \(formatType & 2\)\s*va_arg\(vaList, unsigned long\);\s*else\s*va_arg\(vaList, unsigned int\);", text_of(f))[0]
    second = re.search(r"(?<=case 'X':)\s*va_arg\(vaList, int\);", text_of(f))[0]
    item = "the test for a long argument in FontReplaceUnicode"
    case(item, f, "taken out", (first, "va_arg(vaList, unsigned int);"))
    case(item, f, "in case 'd' and not in 'u'", (first, "va_arg(vaList, unsigned int);"), (second, "if (formatType & 2) va_arg(vaList, long); else va_arg(vaList, int);"))
    case(item, f, "in both", (second, "if (formatType & 2) va_arg(vaList, long); else va_arg(vaList, int);"))
    # the message and the check of the sound files
    messages(out)
    # initialisers
    for name, fn in (("sghKoma.c", "sghKoma_UpdatePos"), ("sghMarker.c", "sghMarker_SetTgtPos"), ("sghEneThk.c", "__sghEneThk_GetGoalByAddSai"), ("FsFont.c", "FontFindGlyph")):
        f = find(name)
        t = text_of(f)
        lo, body, hi = definitions(t)[fn]
        decls = [(a, b) for a, b in statements(t, body + 1, hi - 1) if declared(code_only(t)[a:b])]
        for a, b in decls:
            m = re.match(r"(?s)(.*?\b(\w+))\s*=\s*(.*);$", t[a:b])
            if not m or "{" in m[3]:
                continue
            item, where = f"the initialiser of {m[2]} in {fn}", f"{short(f)}:{line_of(t, a)}"
            if m[3] in ("0", "NULL"):
                out.append(Case(item, where, "taken out", Edits(f, ((a, b, m[1] + ";"),)), f"the initialisers of {fn}"))
            moved = t[:decls[-1][1]] + f" {m[2]} = {m[3]};" + t[decls[-1][1]:]
            out.append(Case(item, where, "a statement behind the declarations", ((f, put(moved, a, b, m[1] + ";") if (a, b) != decls[-1] else put(t, a, b, f"{m[1]}; {m[2]} = {m[3]};")),)))
    # the rest
    case("the local buf of clearGsMem", "src/fslib/fsmpg/disp.c", "the parameter in its place", ("unsigned int *buf = packet;", ""), ("sceGifPkInit(&pkt, buf);", "sceGifPkInit(&pkt, packet);"))
    f = "src/fslib/fsmmo/MmoFsFontDraw.c"
    item = "the cursor uiAddr of _TransTexture"
    case(item, f, "the parameter in its place", ("unsigned int uiAddr = uiTbp;", ""), ("(unsigned long)uiAddr", "(unsigned long)uiTbp"), ("uiAddr += ", "uiTbp += "))
    f = find("SndVoice.c")
    for a in (0, 16, 32, 128, 256):
        case("the alignment of s_aFadeInfo", f, f"{a}" if a else "none", (" __attribute__((aligned(64)))", f" __attribute__((aligned({a})))" if a else ""))
    f = find("PtclMng.c")
    cast = "(sceVu0FVECTOR *)(int)MRX1"
    for i in range(text_of(f).count(cast)):
        owner = next(n for n, (a, _, b) in definitions(text_of(f)).items() if a <= find_n(text_of(f), cast, i) < b)
        case(f"the conversion of MRX1 in {owner}", f, "taken out", (cast, "MRX1"), n=i)
    f = find("sghMode.c")
    t = text_of(f)
    m = re.search(r"switch \(spots0 - spots1\)\s*\{", t)
    out.append(Case("the emptied `switch` of __sghMode_OrderPlayerEnd", f"{short(f)}:{line_of(t, m.start())}", "taken out", ((f, put(t, m.start(), closing(code_only(t), m.end() - 1))),)))
    f = find("Hmd.c")
    item = "the local buffer of ClearHmdName"
    case(item, f, "a buffer of 19 and one of 21", ("char Name[20];", "char Name[19];"))
    out[-1] = out[-1]._replace(test="a buffer of 19")
    case(item, f, "`static`", ("char Name[20];", "static char Name[20];"))
    case(item, f, "`__FUNCTION__` in a function whose name has 19 letters", ("void ClearHmdName(void)", "void ClearHmdNameOfModel(void)"), ("char Name[20];", ""), ("memset(Name, 0, sizeof(Name));", "MemAllocTop(0, __FUNCTION__);"))
    return out


def messages(out):
    """The compiled-out message and the check of the sound files, each site and each part of the macro."""
    head = find("Sound/Snd.h")
    h = text_of(head)
    for s in [x for x in GAME if "/Sound/" in x]:
        t, c = text_of(s), code_only(text_of(s))
        d = definitions(t)
        rows = [m for m in re.finditer(r"\bDEBUG_PRINT\(\);", c)]
        run_ = [m for m in rows if next(n for n, (a, _, b) in d.items() if a <= m.start() < b) == "_TransBankData_EE2SPU"]
        for m in rows:
            if m in run_:
                continue
            owner = next(n for n, (a, _, b) in d.items() if a <= m.start() < b)
            item, where = f"DEBUG_PRINT() in {owner}", f"{short(s)}:{line_of(t, m.start())}"
            alone = re.search(r"\belse\s*(\{\s*)?$", c[:m.start()])
            end = m.end()
            if alone and alone[1]:
                end = re.match(r"\s*\}", c[m.end():])
                end = m.end() + end.end() if end else None
            if alone and end:
                out.append(Case(item, where, "taken out with its `else`", Edits(s, ((alone.start(), end, ""),)), f"DEBUG_PRINT() in {os.path.basename(s)}"))
            else:
                out.append(Case(item, where, "taken out", Edits(s, ((m.start(), m.end(), ""),)), f"DEBUG_PRINT() in {os.path.basename(s)}"))
        if run_:
            a, b = run_[0].start(), run_[-1].end()
            for n in range(0, 21):
                if n != len(run_):
                    out.append(Case(f"the {len(run_)} messages of _TransBankData_EE2SPU", f"{short(s)}:{line_of(t, a)}", f"{n}", ((s, put(t, a, b, "DEBUG_PRINT(); " * n)),)))
        for m in re.finditer(r"\bSND_CHECK(?:_VOID)?\(", c):
            end = closing(c, m.end() - 1)
            args = split(t[m.end():end - 1])
            if len(args) == 1:
                args.append("")
            owner = next(n for n, (a, _, b) in d.items() if a <= m.start() < b)
            out.append(Case(f"SND_CHECK({' '.join(args[0].split())}) in {owner}", f"{short(s)}:{line_of(t, m.start())}", "a plain `if`",
                            Edits(s, ((m.start(), end, f"if (!({' '.join(args[0].split())})) return {args[1]}"),)), f"SND_CHECK in {os.path.basename(s)}"))
    item, where = "the body of SND_CHECK", f"{short(head)}:{line_of(h, h.index('#define SND_CHECK('))}"
    lo = h.index("#define SND_CHECK(")
    hi = h.index("while (0)", lo) + 9
    m = lambda body, tail="while (0)", first="do": ((head, put(h, lo, hi, f"#define SND_CHECK(expr, ret) {first} {{ {body} }} {tail}")),)  # noqa: E731
    for n in range(0, 9):
        if n != 4:
            out.append(Case(item, where, f"{n} message{'s' * (n != 1)}", m("if (!(expr)) { if (SND_DEBUG) { " + "DEBUG_PRINT(); " * n + "} return ret; }")))
    four = "DEBUG_PRINT(); " * 4
    out.append(Case(item, where, "no `if (SND_DEBUG)`, four messages", m(f"if (!(expr)) {{ {four}return ret; }}")))
    out.append(Case(item, where, "no `if (SND_DEBUG)`, no message", m("if (!(expr)) return ret;")))
    out.append(Case(item, where, "a block for the loop", m(f"if (!(expr)) {{ if (SND_DEBUG) {{ {four}}} return ret; }}", "", "")))


def part_texts():
    return verdicts(texts())


def verdicts(cases):
    """One Row a test. The sites of a group that no strong witness holds alone are then changed all together."""
    over = lambda c: applied(c.over) if isinstance(c.over, Edits) else c.over  # noqa: E731
    cases = [c for c in cases if asked(f"{c.item} ({c.where})", c.test)]
    got = iter(run(judge, [over(c) for c in cases if not isinstance(c.over, str)]))
    rows, loose = [], collections.OrderedDict()
    for c in cases:
        d = None if isinstance(c.over, str) else next(got)
        rows.append((c, d))
        if c.group and d is not None and weight(d) < 2 and AGAIN is None:
            loose.setdefault(c.group, collections.OrderedDict()).setdefault(c.item + c.where, c)
    joint = [Case(g, short(next(iter(v.values())).over.src), f"the {len(v)} sites that nothing but the counter holds alone, together",
                  Edits(next(iter(v.values())).over.src, tuple(x for c in v.values() for x in c.over.spans))) for g, v in loose.items() if len(v) > 1]
    rows += zip(joint, run(judge, [over(c) for c in joint]))
    return [Row(f"{c.item} ({c.where})", c.test, c.over if d is None else said(d), "UNTESTED" if d is None else VERDICT[weight(d)]) for c, d in rows]


def part_removed():
    """Each function nothing calls and the image lacks: taken out whole, and each of its statements alone."""
    cases = []
    others = [(s, n) for s in SOURCES if s.endswith(".c") and s not in GAME and flags_of(s)[0] in kuon_version.MWCC
              for n in definitions(text_of(s)) if n not in kept() and len(re.findall(rf"\b{n}\b", code_only(text_of(s)))) == 1]
    for s, name in helpers()[1] + others:
        t = text_of(s)
        lo, body, hi = definitions(t)[name]
        where = f"{short(s)}:{line_of(t, lo)}"
        cases.append(Case(name, where, "taken out", ((s, take_out(t, name)),)))
        c = code_only(t)
        parts = statements(t, body + 1, hi - 1)
        local = {n: i for i, (a, b) in enumerate(parts) for n in declared(c[a:b])}
        if len(parts) < 2:
            continue
        for i, (a, b) in enumerate(parts):
            names = [n for n, j in local.items() if j == i]
            if not names and words(c[a:b]) & set(local):
                continue
            gone = [p for j, p in enumerate(parts) if j == i or words(c[p[0]:p[1]]) & set(names)]
            x = t
            for p in reversed(gone):
                x = put(x, *p)
            cases.append(Case(name, where, f"without {', '.join(names) or ' '.join(t[a:b].split())[:60]}", ((s, x),)))
    return verdicts(cases)


def take_out(t, name):
    """The text without a function and its prototypes."""
    lo, _, hi = definitions(t)[name]
    t = put(t, lo, hi)
    while (m := PROTOTYPE(name).search(code_only(t))) and code_only(t)[:m.start()].count("{") == code_only(t)[:m.start()].count("}"):
        t = put(t, m.start() + len(m[0]) - len(m[0].lstrip()), m.end())
    return t


def part_helpers():
    """Each helper of the game the image has no copy of, as a macro: its text written where it is called."""
    jobs, rows = [], []
    for s, name in helpers()[0]:
        forms = as_macros(text_of(s), name)
        where = f"{name} ({short(s)}:{line_of(text_of(s), definitions(text_of(s))[name][0])})"
        jobs += [(where, None, forms)] if isinstance(forms, str) else [(where, k, ((s, x),)) for k, x in forms]
    jobs = [j for j in jobs if asked(j[0], j[1] or "a macro")]
    got = iter(run(judge, [j[2] for j in jobs if j[1]]))
    for where, k, over in jobs:
        d = next(got) if k else {"compile": over}
        rows.append(Row(where, k or "a macro", said(d), "no macro" if "compile" in d else VERDICT[weight(d)]))
    return rows


def part_linkage():
    """Each global function the image has no symbol of, with `static`."""
    cases = []
    protos = {h: text_of(h) for h in {*HEADERS, *(str(p.relative_to(ROOT)) for p in (ROOT / "src/fslib").rglob("*.h"))}}
    for s in [x for x in SOURCES if x.endswith(".c") and flags_of(x)[0] in kuon_version.MWCC]:
        t = text_of(s)
        for name, (lo, _, hi) in definitions(t).items():
            head = t[lo:t.index("(", lo)]
            if name in kept() or re.search(r"\b(static|inline)\b", head):
                continue
            uses = len(re.findall(rf"\b{name}\b", code_only(t[:lo] + " " * (hi - lo) + t[hi:])))
            over = [(s, t[:lo] + "static " + t[lo:])]
            for h, x in sorted(protos.items()):
                for m in reversed(list(PROTOTYPE(name).finditer(code_only(x)))):
                    a = m.start() + len(m[0]) - len(m[0].lstrip())
                    x = x[:a] + "static " + x[a:]
                if x != protos[h]:
                    over.append((h, x))
            cases.append((Case(name, f"{short(s)}:{line_of(t, lo)}", "`static`" if uses else "`static`; nothing in its file calls it", tuple(over))))
    return verdicts(cases)


EQUAL = []  # the places part_places() found equal, for `others`
PLACES = ("SfxBugs.c", "DrawOT.c", "Dss.c", "Ene.c", "FrontEnd_Card.c")


def part_places():
    """Each helper of five files at every other place between two functions that has the lines for it."""
    jobs = []
    for s in [x for x in GAME if os.path.basename(x) in PLACES]:
        t = text_of(s)
        d = definitions(t)
        for name in [n for q, n in helpers()[0] if q == s]:
            lo, _, hi = d[name]
            text = " ".join(re.sub(r"/\*.*?\*/|//[^\n]*", " ", t[lo:hi], flags=re.S).split())
            if "#" in text:
                continue
            head = text[:text.index("{")].strip()
            order = sorted(d, key=lambda n: d[n][0])
            for n, following in zip(order, [*order[1:], None]):
                gap = (d[n][2], d[following][0] if following else len(t))
                rows = t[gap[0]:gap[1]].count("\n") - 1 - len([q for q in re.sub(r"/\*.*?\*/", " ", t[gap[0]:gap[1]], flags=re.S).split("\n") if q.strip()])
                if name in (n, following) or rows < t[lo:hi].count("\n") + 1:
                    continue
                spot = t.index("\n", gap[0]) + 1
                if gap[0] < lo < gap[1] or "/*" in t[gap[0]:spot]:
                    continue
                if spot > lo:
                    x = t[:spot] + text + t[spot:]
                    x = put(x, lo, hi, head + ";")
                else:
                    x = put(t, lo, hi)
                    x = x[:spot] + text + x[spot:]
                jobs.append((s, name, f"behind {n}", ((s, x),)))
    if AGAIN is not None:  # only the places that are equal there
        jobs = [j for j in jobs if f"{j[1]} ({short(j[0])}) | {j[2]}" in AGAIN["wanted"].get(PART, ())]
    got = run(judge, [j[3] for j in jobs])
    if AGAIN is not None:
        return [Row(f"{name} ({short(s)})", k, said(d), VERDICT[weight(d)]) for (s, name, k, _), d in zip(jobs, got)]
    EQUAL.extend(f"{name} ({short(s)}) | {k}" for (s, name, k, _), d in zip(jobs, got) if not d)
    rows = collections.OrderedDict()
    for (s, name, k, _), d in zip(jobs, got):
        rows.setdefault((s, name), []).append((k, d))
    out = []
    for (s, name), v in rows.items():
        by = [[k for k, d in v if weight(d) == w and "compile" not in d] for w in (0, 1, 2)]
        out.append(Row(f"{name} ({short(s)})", f"{len(v)} places with room", "; ".join(filter(None, (
            by[0] and f"{len(by[0])} equal: {few(by[0])}", by[1] and f"{len(by[1])} break the counter alone", by[2] and f"{len(by[2])} break more",
            (n := sum("compile" in d for _, d in v)) and f"{n} do not compile"))), "TIES" if by[0] else "COUNTER ONLY" if by[1] else "breaks"))
    return out


# (b), the content tables ---------------------------------------------

def part_content():
    """Each row of tools/content_allow.txt: the checker without it, and what the values are."""
    rows = []
    for q in [q for q in (ROOT / "tools/content_allow.txt").read_text().splitlines() if q.strip() and not q.startswith("#")]:
        path, symbol, count, reason = q.split(None, 3)
        t = text_of(path)
        name = symbol.split(".")[-1]
        lo = definitions(t)[symbol.split(".")[0]][1] if "." in symbol else 0
        at = re.search(rf"\b{name}\s*\[[^=;]*=\s*\{{", t[lo:])
        a = lo + at.end() - 1
        body = t[a + 1:closing(masked(t), a) - 1]
        numbers = [int(x, 0) for x in re.findall(r"-?\b(?:0x[0-9a-fA-F]+|\d+)\b", masked(body))]
        kinds = sorted(set(numbers))
        if name == "s_SinTable":
            import math
            wrong = sum(v != min(16383, int(16384 * math.sin(math.pi / 2 * i / 127))) for i, v in enumerate(numbers))
            says = f"{len(numbers)} values, {wrong} of them another than its formula gives"
        elif not numbers or '"' in body:
            says = f"{body.count(chr(34)) // 2} names and {len(re.findall(r'[A-Za-z_]\w*', masked(body)))} callbacks and constants: functions of the program"
        else:
            says = f"{len(numbers)} values of {len(kinds)} kinds ({', '.join(map(str, kinds))}), codes the function switches on"
        allow = check_content.load_allow()
        without = check_content.check_text(t, path, {k: v for k, v in allow.items() if k != (path, symbol)})
        rows.append(Row(f"{path.split('/')[-1]} {symbol}", "without the row", f"{'refused' if without else 'passes'}; {says}", "breaks" if without else "WITHOUT EFFECT"))
    return rows


def part_drivers():
    """The proofs that have a driver of their own, run again."""
    jobs = [("inline_proof.py", ["minimal"]), ("ptclmng_proof.py", ["--check"]), ("sghmode_proof.py", ["--check"])]
    rows = []
    for tool, args in jobs:
        r = subprocess.run([sys.executable, "-I", str(ROOT / "tools/proof" / tool), *args], cwd=ROOT, capture_output=True, text=True, errors="replace")
        for x in r.stdout.splitlines():
            if x.startswith("== "):
                rows.append(Row(f"{tool} {' '.join(args)}", x[3:].split(":")[0], x.split(": ", 1)[1], "OK" if not r.returncode else "FAILS"))
        if r.returncode or not rows:
            rows.append(Row(f"{tool} {' '.join(args)}", "the run", " ".join((r.stdout + r.stderr).split())[-160:], "FAILS"))
    return rows


# (f) ------------------------------------------------------------ the compiler's process

def functions_of(path):
    """{function: [code with its relocations]} of an object."""
    with open(path, "rb") as f:
        e = ELFFile(f)
        secs, out = list(e.iter_sections()), collections.defaultdict(list)
        syms, rel = list(e.get_section_by_name(".symtab").iter_symbols()), collections.defaultdict(list)
        for s in secs:
            if s["sh_type"] == "SHT_REL":
                for r in s.iter_relocations():
                    rel[s["sh_info"]].append((r["r_offset"], r["r_info_type"], plain(syms[r["r_info_sym"]].name)))
        for s in syms:
            if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int):
                i, lo, n = s["st_shndx"], s["st_value"], s["st_size"]
                out[plain(s.name)].append((secs[i].data()[lo:lo + n], tuple((o - lo, t, y) for o, t, y in rel[i] if lo <= o < lo + n)))
    return dict(out)


def process(job):
    """{source: functions that change} when a target's compiler process is without its second compile of a file."""
    slug, key = job
    at, path, blocks = SLOT / "build" / slug, SLOT / "tools/kuon_version.py", []
    env, text = {**os.environ, "VERSION": slug}, text_of("tools/kuon_version.py")

    def ninja(target):
        for cmd in ([".venv/bin/python", "-I", "tools/gen_ninja.py"], [".venv/bin/ninja", "-j2", target]):
            r = subprocess.run(cmd, cwd=SLOT, capture_output=True, text=True, errors="replace", env=env)
            if r.returncode:
                raise RuntimeError(f"{slug}: " + " ".join((r.stdout + r.stderr).split())[-300:])
    try:
        for s in {*HEADERS, *GAME}:  # the shared text: the slot holds that of one target
            if version_text.NAME.search((ROOT / s).read_text(encoding="latin-1")):
                blocks.append(s)
                shutil.copy2(ROOT / s, SLOT / s)
        ninja(f"build/{slug}/gate.stamp")
        old = {o.name: (o.read_bytes(), functions_of(o)) for o in sorted((at / "obj").glob("*.o"))}
        lo = text.index(f'    "{slug}": {{')
        path.write_text(text[:lo] + re.sub(rf'(?m)^        "{key}": .*$', "", text[lo:], count=1))
        ninja(f"build/{slug}/kuon.elf")
        out = {}
        for name, (data, funcs) in old.items():
            if (at / "obj" / name).read_bytes() != data:
                new = functions_of(at / "obj" / name)
                if bad := sorted(n for n in funcs if new.get(n) != funcs[n]):
                    out[name.split("__")[-1].removesuffix(".o") + ".c"] = bad
        return out
    finally:
        for s in blocks:
            put_back(s)
        put_back("tools/kuon_version.py")
        shutil.rmtree(at, ignore_errors=True)
        shutil.rmtree(SLOT / "build" / SLUG, ignore_errors=True)
        shutil.copytree(PATHS["build"], SLOT / "build" / SLUG, ignore=NOT_BUILT)
        shutil.copy2(ROOT / "build.ninja", SLOT / "build.ninja")


def part_process():
    """The second compile of a file in the compiler's process, each target without it."""
    jobs = [(v, k) for v in kuon_version.configured_versions() for k in ("compiled_before", "compiled_again") if kuon_version.DISCS[v].get(k)]
    rows = []
    for (v, k), d in zip(jobs, run(process, jobs)):
        what = "; ".join(f"{s}: {', '.join(f)}" for s, f in sorted(d.items()))
        rows.append(Row(f"{v}: {k} {', '.join(short(x) for x in kuon_version.DISCS[v][k])}", "taken out",
                        f"bytes: {sum(map(len, d.values()))} functions: {what}" if d else "nothing", "breaks" if d else "WITHOUT EFFECT"))
    return rows


# (g) ------------------------------------------------------------ what the compilers say of a tie

TWINS = (("Seimei/fslib/lib/FsFont.c", "FontInitTable", "src/fslib/fsmmo/MmoFsFont.c", "MmoFontInitTable"),
         ("Seimei/fslib/lib/FsFontReplace.c", "FontReplaceUnicode", "src/fslib/fsmmo/MmoFsFontReplace.c", "MmoFontReplaceUnicode"))
CHAIN = 12


def words_of(function):
    """A function's words with what the linker fills in blank, to hold two names' code to each other."""
    code, rel = function
    w = list(struct.unpack(f"<{len(code) // 4}I", code))
    for at, _, _ in rel:
        w[at // 4] &= 0xFC000000
    return w


def part_builds():
    """The depth of the inliner, in a chain of calls; and two functions of the movie library by the game's text of them."""
    chain = f"int g(int);\nint f{CHAIN}(int x) {{ return g(x + {CHAIN}); }}\n" + "".join(
        f"int f{i}(int x) {{ return f{i + 1}(x) + 1; }}\n" for i in reversed(range(CHAIN)))
    fl, rows = [x for x in shlex.split(flags_of(GAME[0])[1]) if x != "-g"], []
    at = fl.index("-inline") + 1
    for b in sorted(set(kuon_version.MWCC.values()) | {"mwcps2-3.0b52-030722"}):
        got = {}
        for n in ("", *(f",level={i}" for i in range(9))):
            (WORK / "chain.c").write_text(chain)
            r = subprocess.run([str(PATHS["wibo"]), str(ROOT / "tools/cc" / b / "mwccps2.exe"), "-c", *fl[:at], fl[at] + n, *fl[at + 1:], "-o", "chain.o", "chain.c"],
                               cwd=WORK, capture_output=True, text=True, errors="replace")
            if r.returncode:
                raise SystemExit(f"audit: {b}: {refusal(r.stdout + r.stderr)}")
            got[n] = functions_of(WORK / "chain.o")
        same = [n[7:] for n, v in got.items() if n and v == got[""]]
        rows.append(Row(f"the depth of `-inline {fl[at]}`, {b.removeprefix('mwcps2-')}", f"{CHAIN} functions, each calling the next, with level=0 to 8",
                        f"the code without a level: {', '.join(same)}; other code: {', '.join(n[7:] for n in got if n and n[7:] not in same)}", "read"))
    shutil.copytree(PATHS["build"] / "inc", WORK / "twin/inc", dirs_exist_ok=True)
    for game, name, lib, copy in TWINS:
        have, mine = (words_of(functions_of(obj_path(PATHS["build"], s))[n][0]) for s, n in ((lib, copy), (game, name)))
        for b in ("mwcps2-3.0b38-030307", "mwcps2-3.0b50-030527", "mwcps2-3.0b52-030722"):
            kuon_version.MWCC["twin"] = b
            r = compile_game.compile_sources(PATHS | {"build": WORK / "twin"}, {game: WORK / "twin.o"}, [x for x in shlex.split(flags_of(game)[1]) if x != "-g"], compiler="twin")
            if r.returncode:
                raise SystemExit(f"audit: {b}: {refusal(r.stdout + r.stderr)}")
            w = words_of(functions_of(WORK / "twin.o")[name][0])
            off = lambda q: "equal" if w == q else f"{sum(x != y for x, y in zip(w, q))} of {len(q)} words differ" if len(w) == len(q) else "another length"  # noqa: E731
            rows.append(Row(f"the game's text of {name}", f"compiled by {b.removeprefix('mwcps2-')}", f"against the library's {copy}: {off(have)}; against the game's own: {off(mine)}", "read"))
    return rows


def part_masks():
    """The coprocessor mask of .reginfo: what each part of the link adds to it."""
    def mask(path):
        with open(path, "rb") as f:
            s = ELFFile(f).get_section_by_name(".reginfo")
            return struct.unpack_from("<I", s.data(), 8)[0] if s else 0
    eh = "src/sce/libgcc/_eh.c"
    each = {s: mask(obj_path(PATHS["build"], s)) for s in SOURCES}
    join = functools.reduce(lambda a, b: a | b, (v for s, v in each.items() if s != eh))
    want = struct.unpack_from("<I", base().sections[".reginfo"], 8)[0]
    top = [s for s, v in each.items() if s != eh and v & 0xF8000000]
    rows = [Row(f"every object but _eh.o, {len(each) - 1}", "the FPU masks joined", f"{join:08x}; {len(top)} of them name a register above f26; the image has {want:08x}", "breaks" if join != want else "TIES"),
            Row("_eh.o", "its FPU mask", f"{each[eh]:08x}; joined {join | each[eh]:08x}", "needed" if join | each[eh] == want else "FAILS")]
    rule = re.search(rf"(?m)^rule {flags_of(eh)[0]}\n  command = (.*)$", NINJA)[1]
    for fl in ("-O0", "-O1", "-O2", "-O3", "-O2 -fexceptions", "-O2 -g -G 0 -fno-builtin"):
        r = subprocess.run(["sh", "-c", rule.replace("$flags", fl).replace("$out", str(WORK / "eh.o")).replace("$in", eh)], cwd=ROOT, capture_output=True, text=True, errors="replace")
        rows.append(Row("_eh.c", fl, f"{mask(WORK / 'eh.o'):08x}" if not r.returncode else refusal(r.stdout + r.stderr), "read" if not r.returncode else "UNTESTED"))
    return rows


# (h) ------------------------------------------------------------ the other targets

OPEN = ("TIES", "COUNTER ONLY", "ties", "WITHOUT EFFECT")
ELSEWHERE = ("flags", "allow", "link", "assembly", "texts", "linkage", "removed", "places", "helpers")
# Not open here, but asked for on every target: the one element of a row that had no effect before the rows were joined.
EVERYWHERE = (("src/", "without bottomup"),)


def part_others(got):
    """Each test that differs in nothing but the counter here, on every other target; and what only another target's text has."""
    want, known, rows = {}, {}, collections.OrderedDict()
    for p in ELSEWHERE:
        SEEN.clear()
        keys = [(key(r.item, r.test), r) for r in got[p]]
        known[p] = [k for k, _ in keys]
        want[p] = [k for k, r in keys if r.verdict in OPEN or (r.item.split(":")[0], r.test) in EVERYWHERE]
    want["places"], known["places"] = list(EQUAL), []
    for p in ELSEWHERE:
        for k in want[p]:
            rows[p, k] = {}
    (WORK / "again.json").write_text(json.dumps({"wanted": want, "known": known}))
    slugs = [v for v in kuon_version.configured_versions() if v != SLUG]
    for v in slugs:
        at, env = WORK / v, {**os.environ, "VERSION": v}
        if not (ROOT / "build" / v / "kuon.elf").exists():
            raise SystemExit(f"audit: build/{v} is missing; run tools/build.sh gate-all, then VERSION={SLUG} tools/build.sh gate")
        make_slot(at, v)
        subprocess.run([".venv/bin/python", "-I", "tools/gen_ninja.py"], cwd=at, env=env, check=True, capture_output=True)
        r = subprocess.run([".venv/bin/python", "-I", "tools/proof/audit.py", "--again", str(WORK / "again.json")], cwd=at, env=env, capture_output=True, text=True, errors="replace")
        if r.returncode:
            raise SystemExit(f"audit: {v}: " + (r.stdout + r.stderr)[-1500:])
        for p, k, what, verdict in json.loads(r.stdout.splitlines()[-1]):
            rows.setdefault((p, k), {})[v] = (what, verdict)
        shutil.rmtree(at, ignore_errors=True)
    out = []
    for (p, k), by in rows.items():
        item, test = k.split(" | ")[:2]
        held = [f"{v}: {what}" for v, (what, x) in by.items() if x not in (*OPEN, "no macro")]
        silent = [v for v in slugs if v in by and by[v][1] in OPEN]
        mute = [f"{v}: {by[v][0]}" if v in by else f"{v}: not in its text" for v in slugs if v not in silent and not (v in by and by[v][1] not in (*OPEN, "no macro"))]
        new = k not in want[p]
        out.append(Row(f"{p}: {item}", test + (f" (not in {SLUG}'s text)" if new else ""), "; ".join([*held, *mute, *(["nothing: " + ", ".join(silent)] if silent else [])]),
                       "breaks" if held else "TIES" if silent else "no macro" if by else "not there"))
    return out


def again(path):
    """A target's own run for `others`: one line of JSON, [part, key, what differs, verdict]."""
    global AGAIN, PART
    AGAIN = {k: {p: set(x) for p, x in v.items()} for k, v in json.loads(Path(path).read_text()).items()}
    out = []
    for PART in ELSEWHERE:
        SEEN.clear()
        rows = globals()["part_" + PART]()
        # the rows are those asked for, in order: their keys count every test, so they are made from the same walk
        out += [[PART, k, r.result, r.verdict] for k, r in zip(ASKED[PART], rows, strict=True)] if PART != "places" else [
            [PART, f"{r.item} | {r.test}", r.result, r.verdict] for r in rows]
    print(json.dumps(out))


# ---------------------------------------------------------------- the document

PARTS = ("flags", "builds", "process", "allow", "content", "drivers", "link", "masks", "assembly", "texts", "linkage", "removed", "places", "helpers", "others")
SPLIT = {"helpers", "removed"}  # parts whose rows that break a strong witness are counted, not listed


def table(part, rows):
    """The rows of a part; of the long parts only those that no strong witness holds."""
    if part in SPLIT:
        rows = [r for r in rows if r.verdict != "breaks"]
    if part == "others":  # what stays open on every target is in the lists and tables of its own part
        rows = [r for r in rows if r.verdict != "TIES"]
    head = ("Item", "Test", "What differs", "Verdict")
    return "\n".join([f"| {' | '.join(head)} |", "| --- | --- | --- | --- |", *(f"| {' | '.join(map(ip.cell, r[:4]))} |" for r in rows)])


def listed(got, verdict):
    """The items of every part none of whose tests breaks more than the counter (or nothing) on any target, by part."""
    out, held = [], {r.item for r in got["others"] if r.verdict == "breaks"}
    for p, rows in got.items():
        if p not in ("texts", "removed", "helpers", "allow"):
            continue
        by = collections.OrderedDict()
        for r in rows:
            by.setdefault(r.item, []).append(r.verdict)
        items = [i for i, v in by.items() if verdict in v and all(x in (verdict, "no macro") for x in v)
                 and f"{p}: {key(i, '').split(' | ')[0]}" not in held]
        out += [f"- `{p}`, {len(items)}: " + ("; ".join(sorted(items)) if items else "none") + "."]
    return "\n".join(out)


def main(argv):
    child = argv[1] if argv[:1] == ["--again"] and len(argv) == 2 else None
    argv = [] if child else argv
    write, check = "--write" in argv, "--check" in argv
    parts = [a for a in argv if not a.startswith("-")] or list(PARTS)
    if "others" in parts and not set(ELSEWHERE) <= set(parts):
        sys.exit("audit: the part others needs the rows of " + ", ".join(ELSEWHERE))
    if set(parts) - set(PARTS) or set(a for a in argv if a.startswith("-")) - {"--write", "--check"} or ((write or check) and len(parts) < len(PARTS)):
        sys.exit(__doc__)
    if hashlib.sha1(ip.EXE.b).hexdigest() != ip.COMPILER:
        sys.exit("audit: tools/cc does not hold the compiler this was read from")
    if not (PATHS["build"] / "kuon.elf").exists():
        sys.exit("audit: no built tree; run ./build.sh")
    if f"build build/{SLUG}/kuon.elf" not in NINJA:
        sys.exit(f"audit: build.ninja is another target's; run VERSION={SLUG} tools/build.sh gate")
    open_pool()
    try:
        s = GAME[0]
        for f, x in ((relink, (LINK, PATHS["lcf"].read_text())), (judge, ((s, text_of(s) + "\n"),)), (build, ((s, text_of(s) + "\n"),))):
            if d := run(f, [x])[0]:  # the tree against itself
                sys.exit(f"audit: {f.__name__} finds a difference in the unchanged tree: {said(d)}")
        if child:
            again(child)
            return 0
        got = {}
        for p in parts:
            got[p] = part_others(got) if p == "others" else globals()["part_" + p]()
    finally:
        POOL.terminate()
        POOL.join()
        shutil.rmtree(WORK, ignore_errors=True)
    text = old = DOC.read_text() if write or check else ""
    fills = {p: ip.count(rows) + "\n\n" + table(p, rows) for p, rows in got.items()}
    if len(got) == len(PARTS):
        fills |= {"ties": listed(got, "TIES"), "counter": listed(got, "COUNTER ONLY")}
    for p, rows in got.items():
        print(f"== {p}: {ip.count(rows)}")
        if not (write or check):
            for r in rows:
                print("  " + " | ".join(map(ip.cell, r[:4])))
    bad = sum(r.verdict in ("UNTESTED", "FAILS") for v in got.values() for r in v)
    for p, x in fills.items():
        if write or check:
            text, n = re.subn(rf"(<!-- {p} -->\n).*?(<!-- /{p} -->)", lambda m: m[1] + x + "\n" + m[2], text, flags=re.S)
            if n != 1:
                sys.exit(f"audit: docs/AUDIT.md has no place for {p}")
    if write:
        DOC.write_text(text)
    if check and text != old:
        import difflib
        print("\n".join(q[:300] for q in list(difflib.unified_diff(old.splitlines(), text.splitlines(), lineterm="", n=0))[:40]))
        print("audit: docs/AUDIT.md does not say what this run gives")
        bad += 1
    print("audit: " + ("OK" if not bad else f"{bad} rows fail"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
