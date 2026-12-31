#!/usr/bin/env python3
"""line_check.py: compare our source's line table with the developer's.

    line_check.py              every landed source the base has lines for
    line_check.py <source.c>   one or more files, with the detail on stdout

The base ELF's `.line` gives the source line of every instruction of the
game. Compiled with `-g`, our source gives the same table. Where the bytes are
equal and the tables are not, our text differs from the developer's: this
report says where. It is NOT a gate. The detail goes to
build/<slug>/line_check.txt, never tracked: it holds the base's line numbers.

Per file: the row of config/flags.<slug>.txt plus `-g` is compiled into
build/<slug>/lines/, and every allocated section (bytes, size, alignment,
relocations) is compared with the object the gate links, or with a compile
without `-g` for a file not landed. If they differ the file is reported and
not compared. A function whose bytes are not the base's is counted apart.

Per function, one verdict:

    equal    the same offsets start a row, and the lines rise by the same steps
    rows     the same offsets start a row; the steps differ (blank lines,
             comments, wrapped lines)
    format   the offsets differ, and only by line breaks of the classes below
    unclear  the offsets differ; line breaks alone give the base's table, but
             so does an ordinary other text, and the table cannot say which.
             `statement`: two or more of our statements are on one line of the
             base (one line, or the developer's macro or helper). `else-if`:
             our `else if` is on two (a line break, or `else {` and an `if`)
    text     the offsets differ, and no placing of line breaks in our tokens
             gives the base's table: the text is another
    unproven line breaks should give the base's table, but the trial did not

How the last four are told apart: the source is compiled with one token per
line, which ties every instruction to a token. The base's line of each
instruction is then a demand on that token's line. One token with two lines,
or lines that fall where tokens rise, is `text`. Otherwise the tokens are laid
out on the demanded lines (whitespace only, comments dropped), compiled, and
the function's table has to equal the base's, absolute numbers included.

`format` classes, each checked on a small file (the joined and the split form
give the same bytes and different tables; tools/format.sh turns one into the
other). Our line breaks which the developer's text does not have:

    body     `if (x) return;`: the body of an if, else, for or while without
             braces, on the line of its header
    case     `case 1: f(); break;`
    else     `if (x) f(); else g();`
    brace    `if (x) { f(); }`: one statement in braces on one line
    wrap     inside one statement or header (the 100-column limit)

A line of ours the developer broke at another place (`split`) has not been the
cause of other rows so far and has no small test: it counts as `unclear`.
Braces leave no row: `if (x) return;` and
`if (x) { return; }` on one line are the same to this report.

Limits. Equal rows do not prove equal text: a local the optimiser removes, a
declaration, a comment, a macro that expands to the same tokens leave no row,
and an expression statement is charged to the line of its `;` only. `format`
and `rows` have the same limit. Unequal rows with equal bytes do show another
text, if only in its line breaks. The compiler gives no column. Code the
compiler expanded from another function is charged to the line of the call.
Libraries without debug information in the base (src/fslib/, src/sce/) cannot
be checked.
"""
from __future__ import annotations

import collections
import os
import re
import struct
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import debug_dump  # noqa: E402
import gen_data_inc  # noqa: E402
import kuon_version  # noqa: E402
from gen_link import base_image, obj_path, read_matched  # noqa: E402
from gen_ninja import read_flags  # noqa: E402
from quick_diff import KEEP, mwcc_command  # noqa: E402

ROOT = kuon_version.ROOT
VERDICTS = ("equal", "rows", "format", "unclear", "text", "unproven")
TOKEN = re.compile(
    r"(?P<comment>/\*.*?\*/|//[^\n]*)|(?P<space>\s+)"
    r"|L?\"(?:\\.|[^\"\\])*\"|L?'(?:\\.|[^'\\])*'"
    r"|\.?[0-9](?:[eE][+-]|[\w.])*|[A-Za-z_]\w*"
    r"|\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|.", re.S)
DIRECTIVE = re.compile(r"[ \t]*#(?:\\\n|/\*.*?\*/|[^\n])*", re.S)
# text: the token; line: where it stands in the tracked file; at: its line in the one-token-per-line text.
Token = collections.namedtuple("Token", "text line at directive")
Result = collections.namedtuple("Result", "name verdict ours base notes")


def tokens(text):
    out, i, line, start, at = [], 0, 1, True, 1
    while i < len(text):
        m = DIRECTIVE.match(text, i) if start else None
        directive = m is not None
        m = m or TOKEN.match(text, i)
        i = m.end()
        if directive or not (m["comment"] or m["space"]):
            word = re.sub(r"\\\n", " ", m[0]).strip() if directive else m[0]
            out.append(Token(word, line, at, directive))
            at += word.count("\n") + 1
            start = False
        elif m["space"]:
            start |= "\n" in m[0]
        line += m[0].count("\n")
    return out


def compile_g(p, src, flags, text=None, kind="g", extra=("-g",)):
    """The object of src, or of `text` standing in for it, in the scratch directory."""
    out = p["build"] / "lines" / kind / src  # the base name stays: __FILE__
    out.parent.mkdir(parents=True, exist_ok=True)
    obj = out.with_suffix(".o")
    obj.unlink(missing_ok=True)
    cmd = mwcc_command(p, src, obj, flags, *extra)
    if text is not None:
        out.write_text(text, encoding="latin-1")
        cmd[-1] = os.path.relpath(out, ROOT)
        after = cmd.index("src/Seimei") + 1
        cmd[after:after] = ["-i", os.path.dirname(src)]
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, errors="replace",
                       env={**os.environ, "MWCIncludes": "src/include"})
    if r.returncode or not obj.exists():
        raise RuntimeError(f"does not compile ({kind}): " + " ".join((r.stdout + r.stderr).split())[:300])
    return obj


class Obj:
    """An object's allocated sections and functions, and its line tables."""

    def __init__(self, path):
        with open(path, "rb") as f:
            elf = ELFFile(f)
            secs = list(elf.iter_sections())
            syms = list(elf.get_section_by_name(".symtab").iter_symbols())
            index = {}
            self.alloc = []
            for i, s in enumerate(secs):
                if s["sh_flags"] & 2:
                    index[i] = len(self.alloc)
                    self.alloc.append({"name": s.name, "type": s["sh_type"], "flags": s["sh_flags"],
                                       "align": s["sh_addralign"], "size": s["sh_size"], "relocations": [],
                                       "bytes": b"" if s["sh_type"] == "SHT_NOBITS" else s.data()})
            funcs = {(s["st_shndx"], s["st_value"]): s for s in syms if s["st_info"]["type"] == "STT_FUNC"}
            self.lines, self.funcs = {}, {}
            for s in secs:
                if s["sh_type"] != "SHT_REL":
                    continue
                target = secs[s["sh_info"]]
                for r in s.iter_relocations():
                    sym = syms[r["r_info_sym"]]
                    shndx, value = sym["st_shndx"], sym["st_value"]
                    if s["sh_info"] in index:
                        where = (index.get(shndx, shndx), value) if isinstance(shndx, int) else (shndx, sym.name)
                        self.alloc[index[s["sh_info"]]]["relocations"].append((r["r_offset"], r["r_info_type"], where))
                    elif target.name == ".line":
                        data, at = target.data(), r["r_offset"] - 4
                        size, addend = struct.unpack_from("<II", data, at)
                        name = funcs[(shndx, value + addend)].name
                        rows = [(n, o) for n, _, o in struct.iter_unpack("<IHI", data[at + 8:at + size])]
                        if name in self.lines or rows[-1][0]:
                            raise RuntimeError(f"unexpected line table of {name}")
                        self.lines[name] = rows[:-1]
            for (shndx, value), s in funcs.items():
                if shndx in index:
                    self.funcs[s.name] = (self.alloc[index[shndx]], value, s["st_size"])

    def same_code(self, name, base):
        sec, at, size = self.funcs[name]
        if size != len(base):
            return False
        kind = {o: t for o, t, _ in sec["relocations"]}
        return all((a ^ b) & KEEP.get(kind.get(at + 4 * i), 0xFFFFFFFF) == 0 for i, ((a,), (b,)) in enumerate(
            zip(struct.iter_unpack("<I", sec["bytes"][at:at + size]), struct.iter_unpack("<I", base))))


def alloc_changes(a, b):
    out = [f"{len(a)} allocated sections against {len(b)}"] if len(a) != len(b) else []
    return out + [f"{x['name']} (number {i}): {', '.join(k for k in x if x[k] != y[k])}"
                  for i, (x, y) in enumerate(zip(a, b)) if x != y]


def line_at(rows, offset):
    return next((n for n, o in reversed(rows) if o <= offset), rows[0][0])


def steps(rows):
    return [n - rows[0][0] for n, _ in rows]


def demands(rows, base):
    """[(offset, line in rows, base line)] wherever either changes."""
    return [(o, line_at(rows, o), line_at(base, o)) for o in sorted({o for _, o in rows} | {o for _, o in base})]


def conflicts(pairs):
    """[(offset, line, why)]: what stops a nondecreasing map from the first line of each pair to the second."""
    want, out = {}, []
    for o, t, n in pairs:
        if want.setdefault(t, n) != n:
            out.append((o, t, f"it carries the base's lines {want[t]} and {n}"))
    order = sorted(want)
    for a, b in zip(order, order[1:]):
        if want[a] > want[b]:
            out.append((next(o for o, t, _ in pairs if t == b), b,
                        f"base line {want[b]}, after {want[a]} for the text before it"))
    return out


class Text:
    """The tokens of a source, and the context a line break stands in."""

    def __init__(self, text):
        self.toks = tokens(text)
        self.by_at = {}
        self.depth, self.closes = [], []
        stack = []
        for i, t in enumerate(self.toks):
            for k in range(t.text.count("\n") + 1):
                self.by_at[t.at + k] = i
            closed = None
            if not t.directive:
                if t.text in "([":
                    stack.append(i)
                elif t.text in ")]" and stack:
                    closed = stack.pop()
            self.closes.append(closed)
            self.depth.append(len(stack))

    def exploded(self):
        return "\n".join(t.text for t in self.toks) + "\n"

    def label(self, i):
        """Token i is the colon of a case or default label."""
        if self.toks[i].text != ":":
            return False
        while i > 0 and self.toks[i].text not in (";", "{", "}", "case", "default"):
            i -= 1
        return self.toks[i].text in ("case", "default")

    def after_label(self, i):
        """Token i ends or stands in the first statement after a case or default label."""
        i -= 1
        while i > 0 and self.toks[i].text not in (";", "{", "}") and not self.label(i):
            i -= 1
        return self.label(i)

    def break_class(self, i, in_case):
        """The class of the line break between tokens i and i + 1."""
        a, b = self.toks[i], self.toks[i + 1]
        if a.directive or b.directive:
            return "statement"
        if self.depth[i]:
            return "wrap"
        opened = self.closes[i]
        header = opened and a.text == ")" and self.toks[opened - 1].text in ("if", "for", "while", "switch")
        if a.text == "{" or b.text in ("{", "}"):
            return "brace"
        if header or a.text in ("else", "do"):
            return "body"
        if self.label(i):
            return "case"
        if a.text in (";", "}"):
            return "else" if b.text == "else" else "case" if in_case and b.text == "break" else "statement"
        return "wrap"

    def layout_classes(self, pairs):
        """[(offset, class, token)] for what the base's lines join or split in ours."""
        first, out = {}, []
        for o, at, n in pairs:
            first.setdefault(self.by_at[at], (n, o))
        order = sorted(first)
        for i, j in zip(order, order[1:]):
            a, b = self.toks[i], self.toks[j]
            same = first[i][0] == first[j][0]
            offset = max(first[i][1], first[j][1])
            if same and a.line != b.line:
                case = self.after_label(i)
                found = {self.break_class(k, case) for k in range(i, j) if self.toks[k].line != self.toks[k + 1].line}
                out += [(offset, c, j) for c in sorted(found or {"wrap"})]
            elif not same and a.line == b.line:
                words = [t.text for t in self.toks[i:j + 1]]
                out.append((offset, "else-if" if ("else", "if") in zip(words, words[1:]) else "split", j))
        return out

    def laid_out(self, want):
        """The text with token line `at` on line want[at] where that can be."""
        want = dict(want)
        out, cur, fresh = [], 1, True
        for t in self.toks:
            n = t.text.count("\n")
            line = next((want[t.at + k] - k for k in range(n + 1) if t.at + k in want), None)
            if t.directive and not fresh:
                out.append("\n")
                cur += 1
            if line is not None and line > cur:
                out.append("\n" * (line - cur))
                cur = line
            out.append(t.text + ("\n" if t.directive else " "))
            cur += n + t.directive
            fresh = t.directive
        return "".join(out) + "\n"


def check(p, dump, image, src, flags, landed):
    """(problem or None, results, facts of the file)."""
    unit = next((u for path, u in dump.files.items() if path.replace("\\", "/").endswith(
        "/Seimei/" + src.removeprefix("src/Seimei/"))), None)
    if unit is None:
        return "no such source file in the base's .debug", [], {}
    plain = Obj(obj_path(p["build"], src) if landed else compile_g(p, src, flags, None, "plain", ()))
    ours = Obj(compile_g(p, src, flags))
    changed = alloc_changes(plain.alloc, ours.alloc)
    if changed:
        return "-g changes allocated sections: " + "; ".join(changed), [], {}
    text = Text((ROOT / src).read_text(encoding="latin-1"))
    single = Obj(compile_g(p, src, flags, text.exploded(), "tokens"))
    changed = alloc_changes(plain.alloc, single.alloc)
    if changed:
        return "one token per line changes allocated sections: " + "; ".join(changed), [], {}

    vaddr, data = image
    work, results, want = [], [], {}
    for d, rows in debug_dump.functions(dump, unit):
        name, lo, hi = d.name(), d.at[debug_dump.A_LOW], d.at[debug_dump.A_HIGH]
        if name not in ours.lines or not ours.same_code(name, data[lo - vaddr:hi - vaddr]):
            results.append(Result(name, "bytes" if name in ours.lines else "absent", [], [], []))
            continue
        base = [(n, a - lo) for n, a in rows if n]
        pairs = demands(single.lines[name], base)
        clash = conflicts(pairs)
        work.append((name, ours.lines[name], base, pairs, clash))
        # A function of another text keeps its first line only: the others need their place.
        want.update({at: n for _, at, n in (pairs[:1] if clash else pairs)})
    trial = Obj(compile_g(p, src, flags, text.laid_out(want), "layout")) if work else None
    if trial and alloc_changes(plain.alloc, trial.alloc):
        return "the layout trial changes allocated sections", [], {}

    absolute = 0
    for name, mine, base, pairs, clash in work:
        same_rows = [o for _, o in mine] == [o for _, o in base]
        proven = not clash and trial.lines[name] == base
        absolute += proven
        layout = [] if clash else text.layout_classes(pairs)
        if same_rows:
            verdict = "equal" if steps(mine) == steps(base) else "rows"
        elif clash:
            verdict = "text"
        elif not proven:
            verdict = "unproven"
        else:
            verdict = "unclear" if any(c in ("statement", "else-if", "split") for _, c, _ in layout) else "format"
        if clash:
            at_token = [(o, text.toks[text.by_at[at]], why) for o, at, why in clash]
            notes = [f"+{o:#x} our line {t.line} `{t.text[:40]}`: {why}" for o, t, why in at_token]
        else:
            notes = [f"+{o:#x} {c}: our line {text.toks[i].line} `{text.toks[i].text[:40]}`" for o, c, i in layout]
        results.append(Result(name, verdict, mine, base, notes))

    done = [w for w in work if not w[4]]
    shifts = {n - line_at(mine, o) for _, mine, base, _, _ in work for n, o in base}
    whole = len(work) == len(results)
    # Adding lines alone: every token's shift is at least the one before it, and no line is split or joined.
    moved = sorted((at, n - text.toks[text.by_at[at]].line - (at - text.toks[text.by_at[at]].at))
                   for w in done for _, at, n in w[3])
    tidy = all(r.verdict in ("equal", "rows") and not r.notes for r in results)
    return None, results, {
        "shift": next(iter(shifts)) if whole and len(shifts) == 1 and all(r.verdict == "equal" for r in results) else None,
        "layout": whole and absolute == len(work),
        "padding": whole and tidy and bool(moved) and moved[0][1] >= 0
        and all(a[1] <= b[1] for a, b in zip(moved, moved[1:]))}


def detail(src, problem, results, facts):
    out = [f"==== {src}"]
    if problem:
        return out + [f"  NOT COMPARED: {problem}"]
    count = collections.Counter(r.verdict for r in results)
    out.append("  " + ", ".join(f"{v} {n}" for v, n in count.items()))
    out.append("  absolute lines: " + (
        f"one shift fits the file ({facts['shift']:+d})" if facts["shift"] is not None else
        "reachable by adding lines only" if facts["padding"] else
        "reachable by line breaks only (tools/format.sh undoes most)" if facts["layout"] else
        "not reachable with this text"))
    for r in results:
        if r.verdict in ("bytes", "absent"):
            out.append(f"  {r.name}: " + ("bytes differ from the base's" if r.verdict == "bytes" else "not in our object"))
            continue
        out.append(f"  {r.name}: {r.verdict}  rows {len(r.ours)} ours, {len(r.base)} base; "
                   f"first line {r.ours[0][0]} ours, {r.base[0][0]} base")
        out += ["    " + n for n in r.notes]
        if r.verdict != "equal":
            for o, a, b in demands(r.ours, r.base):
                has = [any(o == x for _, x in rows) for rows in (r.ours, r.base)]
                out.append(f"      +{o:#05x}  ours {a if has[0] else '-':>5}  base {b if has[1] else '-':>5}")
    return out


def compare(p, named):
    """(sources, {source: what check() gives}, landed mwcc sources) of the named
    files, or of every landed game file, whose detail goes to line_check.txt."""
    flags = read_flags(p["flags"])
    landed = {r[3] for r in read_matched(p["matched"])}
    row = {s: next((f for pre, f in flags if s.startswith(pre)), ("none", "")) for s in landed | set(named)}
    game = [s for s in sorted(landed) if row[s][0] == "mwcc"]
    sources = named or [s for s in game if s.startswith("src/Seimei/")]
    for s in named:
        if row[s][0] != "mwcc" or not (ROOT / s).exists():
            raise SystemExit(f"line_check: {s} is not a game source")
        if s not in landed:
            gen_data_inc.generate(s)
    dump = debug_dump.Dump(p["baseelf"])
    objects = [str(obj_path(p["build"], s).relative_to(ROOT)) for s in sources if s in landed]
    if objects:
        r = subprocess.run([str(ROOT / ".venv/bin/ninja"), *objects], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            raise SystemExit("line_check: the landed objects do not build (tools/build.sh regen first?)\n"
                             + (r.stdout + r.stderr)[-800:])

    def one(s):
        try:
            return check(p, dump, base_image(p["baseelf"])[:2], s, row[s][1], s in landed)
        except RuntimeError as e:
            return str(e), [], {}

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        done = dict(zip(sources, pool.map(one, sources)))
    if not named:
        (p["build"] / "line_check.txt").write_text(text_of(sources, done), encoding="latin-1", errors="replace")
    return sources, done, game


def text_of(sources, done):
    return "\n".join(line for s in sources for line in detail(s, *done[s]) + [""])


def main() -> int:
    if any(a.startswith("-") for a in sys.argv[1:]):
        print(__doc__)
        return 2
    p = kuon_version.paths()
    named = [os.path.relpath(os.path.abspath(a), ROOT) for a in sys.argv[1:]]
    sources, done, game = compare(p, named)
    if named:
        print(text_of(sources, done))

    count = collections.Counter(r.verdict for _, results, _ in done.values() for r in results)
    checked = sum(count[v] for v in VERDICTS)
    ok = [s for s in sources if not done[s][0]]
    print(f"line_check: {len(ok)} of {len(sources)} files compared (in each, -g leaves every allocated section as it is); "
          f"{checked} byte-equal functions" + "".join(f", {count[v]} {w}" for v, w in (
              ("bytes", "with other bytes"), ("absent", "not in our object")) if count[v]))
    for s in sources:
        if done[s][0]:
            print(f"  {s}: NOT COMPARED: {done[s][0]}")
    print(f"equal rows {count['equal'] + count['rows']} (with equal line steps {count['equal']}); other rows "
          f"{checked - count['equal'] - count['rows']}: " + ", ".join(f"{v} {count[v]}" for v in VERDICTS[2:]))
    classes = collections.Counter(c for s in ok for r in done[s][1] if r.verdict in ("format", "unclear")
                                  for c in {n.split(":")[0].split()[-1] for n in r.notes})
    print("functions by line-break class: " + (", ".join(f"{c} {n}" for c, n in classes.most_common()) or "none"))
    print(f"absolute lines: one shift fits the whole file in {sum(done[s][2]['shift'] is not None for s in ok)}; adding "
          f"lines alone would do in {sum(done[s][2]['padding'] for s in ok)}; line breaks alone give every line in "
          f"{sum(done[s][2]['layout'] for s in ok)}")
    if not named:
        def score(s):
            c = collections.Counter(r.verdict for r in done[s][1])
            return c["text"] + c["unproven"], c["unclear"], c["format"]
        print("most functions with other rows (text, unclear, format):")
        for s in sorted(ok, key=lambda s: score(s), reverse=True)[:10]:
            print("  {}: {} {} {}  of {}".format(s, *score(s), len(done[s][1])))
        print(f"detail: {(p['build'] / 'line_check.txt').relative_to(ROOT)} (untracked); not checked, no debug information in the base: "
              f"{len(game) - len(sources)} mwcc source(s) outside src/Seimei/")
    return 1 if len(ok) != len(sources) else 0


if __name__ == "__main__":
    sys.exit(main())
