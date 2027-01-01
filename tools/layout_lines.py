#!/usr/bin/env python3
"""layout_lines.py: put each statement of a game source on the developer's line.

    layout_lines.py <source.c>...    lay the files out, prove each, print what was refused
    layout_lines.py --check [FILE]   exit 1 if a file is not as the tool lays it out
    layout_lines.py --owns           the tracked sources it is the formatter of
                                     (tools/format.sh gives it these and clang-format the rest)

The base ELF's `.line` gives the line of the developer's file each instruction
stood on. line_check.py turns that into demands: this token of ours stands on
that line. This tool meets them by white space alone: blank lines, and line
breaks put in or taken out. Where the developer's file had text we do not know
(a comment, a function the link removed) blank lines stand. The base's lines
are read at run time from the user's ELF; nothing of them is written but the
layout.

What it proves for each file it writes, or it writes nothing: the tokens are
the same and in the same order, the comments the same; the object's allocated
sections are the same. Then it compares each function's table with the base's
and names those that differ.

How a file is laid out. clang-format gives the file as .clang-format has it:
the indent of each line, the space between two tokens, the natural line breaks.
From one demanded token to the next the base leaves D line breaks:

- D is the natural number: nothing changes.
- D is more: the breaks stay and blank lines make up the rest, where the text
  has blank lines already, else before the last statement of the stretch. Two
  tokens on one line that the base has on two are parted, at an `else` first,
  then between statements, at a comma, after an operator.
- D is less: blank lines go first, then breaks inside an expression, then a
  comment shares the line of what it stands above, then braces, bodies, `case`
  labels, and statements share a line. A block that begins on the line of its
  header and has nothing after that line closes there. Last of all, where the
  functions above and below leave no room for what stands between them, `case`
  labels that follow each other in a function without rows, and the parts of
  one element of a table, share a line.

The brace style is the file's own: a file whose rows leave two breaks between
most control headers and the first statement in their braces has the brace on a
line of its own, the others at the end of the header. `else` after `}` begins a
line where the rows of the file's `else if` say so.

What it refuses, and prints:

    text   no placing of line breaks gives the function's table (line_check.py's
           `text`): only its first line is put in place
    order  the function's lines come before those of a function above it in our file
    room   declarations, directives or comments stand between two demands that
           leave them no room: at least one of them stood elsewhere in the
           developer's file. That stretch keeps its shape, and what follows is
           pushed down until blank lines make it good

The layout is a function of the tokens, the comments, the places of the blank
lines and the base: laying out a file twice changes nothing, which is what
`--check` checks. Blank lines may be moved by hand within the stretch between
two demands, and stay.
"""
from __future__ import annotations

import collections
import functools
import os
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import debug_dump  # noqa: E402
import gen_data_inc  # noqa: E402
import kuon_version  # noqa: E402
import version_text  # noqa: E402
import line_check as lc  # noqa: E402
from gen_ninja import read_flags  # noqa: E402
from kuon_elf import base_image, read_link_order  # noqa: E402

ROOT = kuon_version.ROOT
GAME = "Seimei/"
# Sources of the game that clang-format still formats.
NOT_YET = ()
ALLMAN = ("{BasedOnStyle: InheritParentConfig, BreakBeforeBraces: Custom, BraceWrapping: "
          "{AfterFunction: true, AfterControlStatement: Always, BeforeElse: true, AfterCaseLabel: true}}")
ASSIGN = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
BINARY = ASSIGN | {"&&", "||", "?", ":", "+", "-", "*", "/", "%", "|", "&", "^", "<<", ">>", "==", "!=", "<", ">", "<=", ">="}
# What a line break is worth when there are too many: the least goes first.
# LIST is where only the rows of the functions around it speak: no row stands in it.
OPEN, WRAP, COMMENT, ELSE_BODY, CLOSE, BRACE, FIRST, BODY, ELSE, CASE, STATEMENT, LIST, FIXED = (
    1, 2, 3, 5, 20, 30, 40, 45, 50, 55, 100, 900, 1000)


class Item:
    """A token, directive or comment, and the white space before it."""
    __slots__ = ("text", "kind", "breaks", "space", "column", "line", "tok")

    def __init__(self, text, kind, breaks, space, column, line, tok):
        self.text, self.kind, self.breaks, self.space = text, kind, breaks, space
        self.column, self.line, self.tok = column, line, tok

    @property
    def height(self):
        return self.text.count("\n")


def lex(text):
    out, i, line, start, breaks, space, tok = [], 0, 1, True, 0, "", 0
    while i < len(text):
        m = lc.DIRECTIVE.match(text, i) if start else None
        kind = "directive" if m else None
        m = m or lc.TOKEN.match(text, i)
        if not kind and m["space"]:
            breaks += m[0].count("\n")
            space = m[0].rsplit("\n", 1)[-1] if "\n" in m[0] else space + m[0]
            start |= "\n" in m[0]
        else:
            word = m[0].lstrip(" \t") if kind else m[0]
            space += m[0][:len(m[0]) - len(word)]
            kind = kind or ("comment" if m["comment"] else "token")
            at = i + len(m[0]) - len(word)
            out.append(Item(word.rstrip(), kind, breaks, space, at - text.rfind("\n", 0, at) - 1, line, tok if kind != "comment" else None))
            tok += kind != "comment"
            breaks, space = 0, ""
            start = kind == "comment" and start
        line += m[0].count("\n")
        i = m.end()
    return out


def clang(text, src, allman):
    style = ["--style=" + ALLMAN] if allman else []
    r = subprocess.run([str(ROOT / ".venv/bin/clang-format"), f"--assume-filename={ROOT / src}", *style],
                       input=text.encode("latin-1"), capture_output=True)
    if r.returncode:
        raise RuntimeError("clang-format: " + r.stderr.decode(errors="replace")[:300])
    return r.stdout.decode("latin-1")


def squeeze(text):
    return re.sub(r"\s+", " ", re.sub(r"\\\n", " ", text))


def words(items):
    """(tokens, comments): what a layout must leave as it is."""
    return ([squeeze(i.text) if i.kind == "directive" else i.text for i in items if i.kind != "comment"],
            [squeeze(i.text) for i in items if i.kind == "comment"])


class Layout:
    def __init__(self, text, want, src):
        self.want, self.src, self.said = want, src, []
        given = lex(text)
        self.allman, self.split_else = self.style([i for i in given if i.kind != "comment"])
        self.items = lex(clang(text, src, self.allman))
        if words(self.items) != words(given):
            raise RuntimeError("clang-format changes a token")
        self.blank = [max(i.breaks - 1, 0) for i in given]
        self.structure()

    def style(self, toks):
        """(a brace after a control header has its own line, `else` begins a line)."""
        headers, elses = collections.Counter(), collections.Counter()
        keys = sorted(self.want)
        for a, b in zip(keys, keys[1:]):
            w = [t.text for t in toks[a:b + 1]]
            n = self.want[b] - self.want[a]
            if w[0] == "}" and w[1:3] == ["else", "if"]:
                elses[n > 0] += 1
            elif w.count("{") == 1 and w[0] != "{" and ";" not in w[:-1] and "}" not in w and w[w.index("{") - 1] == ")":
                headers[min(n, 2)] += 1
        return headers[2] > 2 * headers[1], elses[True] > elses[False]

    # ---- what stands where ---------------------------------------------
    def structure(self):
        """The bracket each item stands in, its statement's first item, and whether it is a function's."""
        it = self.items
        n = len(it)
        self.inside, self.match, self.code = [None] * n, [None] * n, [False] * n
        self.prev, self.next = [None] * n, [None] * n
        stack, last = [], None
        for i, t in enumerate(it):
            self.prev[i] = last
            if t.kind == "comment":
                self.inside[i] = stack[-1] if stack else None
                self.code[i] = bool(stack) and self.code[stack[0]]
                continue
            if last is not None:
                self.next[last] = i
            if t.kind == "token" and t.text in ")]}" and stack:
                self.match[i] = stack.pop()
                self.match[self.match[i]] = i
            self.inside[i] = stack[-1] if stack else None
            self.code[i] = self.code[stack[0]] if stack else t.text == "}" and self.match[i] is not None and self.code[self.match[i]]
            if t.kind == "token" and t.text in "([{":
                if t.text == "{" and not stack:
                    self.code[i] = last is not None and it[last].text == ")"
                stack.append(i)
            last = i

    def header_end(self, i):
        """Item i is the `)` of an if, for, while or switch."""
        o = self.match[i]
        return self.items[i].text == ")" and o is not None and self.prev[o] is not None and self.items[self.prev[o]].text in (
            "if", "for", "while", "switch")

    def label(self, i):
        if self.items[i].text != ":":
            return False
        k = self.prev[i]
        while k is not None and self.items[k].kind == "token" and self.items[k].text not in (";", "{", "}", "?", ")"):
            if self.items[k].text in ("case", "default"):
                return True
            k = self.prev[k]
        return k is not None and self.prev[i] is not None and self.prev[self.prev[i]] == k and self.items[k].text in (";", "{", "}")

    def must(self, i):
        """The language wants a line break before item i."""
        return "directive" in (self.items[i].kind, self.items[i - 1].kind) or self.items[i - 1].text.startswith("//")

    def worth(self, i):
        """What a line break before item i is worth."""
        it = self.items
        t = it[i]
        if self.must(i):
            return FIXED
        n = i  # what the comments here stand above
        while it[n].kind == "comment" and n + 1 < len(it):
            n += 1
        if it[i - 1].kind == "comment" and it[i - 1].breaks and t.kind != "comment" and t.text != "}":
            return COMMENT
        if t.kind == "comment" and (n == i or it[n].kind == "directive" or it[n].text == "}"):
            return COMMENT
        return self.worth_of(n)

    def worth_of(self, i):
        """The same, but for comments and directives."""
        it, a = self.items, self.prev[i]
        t = it[i]
        if t.kind != "token" or a is None or it[a].kind == "directive":
            return FIXED
        p = it[a]
        o = self.inside[i]
        if o is not None and it[o].text != "{":
            return OPEN if a == o else WRAP
        fixed = FIXED if not self.code[i] else 0
        if t.text == "{" or t.text == "}":
            return fixed or (CLOSE if t.text == "}" else BRACE)
        if p.text == "{":
            return fixed or FIRST
        if self.header_end(a) or p.text in ("else", "do"):
            return BODY
        if self.label(a):
            return CASE
        if t.text == "else":
            return ELSE
        if p.text in (";", "}"):
            return fixed or STATEMENT
        if p.text == "," and o is not None:  # the elements of an initialiser; one element's own breaks can go
            return (LIST if self.inside[o] is not None else FIXED) if fixed else WRAP
        return WRAP

    def part(self, i):
        """What a break before item i is worth where the base has two lines and the text one."""
        it, a = self.items, self.prev[i]
        t, p = it[i].text, it[a].text
        deep, o = 0, self.inside[i]
        while o is not None:
            deep += it[o].text != "{"
            o = self.inside[o]
        kind = (90 if t == "else" else 80 if p in (";", "}") else 70 if self.header_end(a) or self.label(a) or p == "else" else
                65 if t == "{" else 64 if p == "{" else 60 if p in (",", "&&", "||") else 50 if p in ("?", ":") else
                45 if p in ASSIGN else 40 if p in BINARY else 30 if p in "([" else 20 if t == "}" else
                0 if {t, p} & {".", "->", "++", "--", ";", ",", "!", "~"} else 5)
        return kind - 100 * (deep if kind < 90 else 0)

    # ---- from one demand to the next -----------------------------------
    def stretch(self, a, b, at, room, apart):
        """Set the breaks before items a + 1 to b so that b stands `room` lines
        below the end of a (None: no demand). `apart` is what the base has: more
        than room where a is late, which blank lines make good, not the code."""
        it, br = self.items, self.breaks
        gaps = list(range(a + 1, b + 1))
        natural = {i: self.worth(i) for i in gaps if it[i].breaks or self.must(i)}
        k = a + 1
        while k < b:  # a function without rows between the two keeps its shape
            o = self.match[k]
            if it[k].text == "{" and self.inside[k] is None and self.code[k] and o is not None and o < b:
                natural.update({i: LIST if it[i].text == "case" and self.label(self.prev[i]) else FIXED
                                for i in range(k, o + 1) if natural.get(i, 0) > COMMENT})
                k = o
            k += 1
        high = sum(it[i].height for i in gaps[:-1])
        closed = None
        for i in gaps:  # a block all on this line closes on it
            if it[i].kind == "comment" and not it[i].breaks:
                continue
            o = self.match[i]
            if it[i].text == "}" and o is not None and self.code[i] and o < a and self.lines[o] == at:
                natural.pop(i, None)
                closed = i
                continue
            if i in natural:
                break
        if closed is not None and closed < b and self.next[closed] is not None and it[self.next[closed]].text == "else":
            e = self.next[closed]
            natural.setdefault(e, ELSE)
            n = self.next[e]
            if n is not None and it[n].text == "{" and self.next[n] in natural:
                natural[self.next[n]] = ELSE_BODY
        for o in gaps:  # a block whose end the base has on the line of its first statement
            if it[o].text == "{" and self.match[o] and self.match[o] != b and self.line_of.get(self.match[o], 0) == self.line_of.get(b, 1):
                natural.pop(self.next[o], None)
        blank = {i: self.blank[i] for i in natural if self.blank[i]}
        if room is None:
            for i in natural:
                br[i] = 1 + self.blank[i]
            return
        room = max(room, min(high + len(natural), apart))
        spare = room - high - len(natural)
        if spare < 0 and high + sum(w == FIXED for w in natural.values()) > room:
            pass  # refused: the text keeps its shape
        elif spare < 0:
            blank = {}
            for i in sorted(natural, key=lambda i: (natural[i], i)):
                if spare == 0 or natural[i] == FIXED:
                    break
                if natural[i] == COMMENT and it[i].height:
                    continue
                del natural[i]
                spare += 1
        else:
            have = sum(blank.values())
            if spare > have:
                e = next((i for i in gaps if it[i].text == "else" and i not in natural and it[self.prev[i]].text == "}"), None)
                if e is not None and self.split_else or not natural:
                    k = e if e is not None and self.split_else else max(
                        (i for i in gaps if it[i].kind != "comment"), key=lambda i: (self.part(i), i))
                    natural[k] = STATEMENT
                    spare -= 1
            if spare > have:
                k = max(blank) if blank else self.place(natural)
                blank[k] = blank.get(k, 0) + spare - have
            for keep in (1, 0):
                for i in sorted(blank, reverse=True):
                    less = min(max(blank[i] - keep, 0), max(sum(blank.values()) - spare, 0))
                    blank[i] -= less
        for i in natural:
            br[i] = 1 + blank.get(i, 0)

    def place(self, natural):
        """Where blank lines go: before the last statement, above its comments."""
        def score(i):
            k = i
            while k is not None and self.items[k].kind == "comment":
                k = k + 1 if k + 1 < len(self.items) else None
            if self.items[i - 1].kind == "comment" and self.items[i - 1].breaks:
                return -1, i  # not between a comment and what it stands above
            if k is None:
                return 0, i
            w = self.worth(k)
            a = self.prev[k]
            if w == FIXED:
                top = self.inside[k] is None and a is not None and (self.items[a].kind == "directive" or self.items[a].text in (";", "}"))
                w = STATEMENT if top else 0
            return w, i
        return max(natural, key=score)

    def run(self):
        it = self.items
        self.breaks, self.lines = [0] * len(it), [0] * len(it)
        at_tok = {t.tok: i for i, t in enumerate(it) if t.tok is not None}
        stops = [(at_tok[k], n) for k, n in sorted(self.want.items())]
        self.line_of = dict(stops)
        done, late, last = -1, 0, 1
        self.pushed = {}
        for b, n in [*stops, (len(it) - 1, None)]:
            if b <= done:
                continue
            if done < 0:  # a file begins on its first line
                self.lines[0] = 1
                done = 0
                if b == 0:
                    continue
            end = self.lines[done] + it[done].height
            self.stretch(done, b, self.lines[done], None if n is None else n - end, 0 if n is None else n - last)
            for i in range(done + 1, b + 1):
                self.lines[i] = self.lines[i - 1] + it[i - 1].height + self.breaks[i]
            if n is not None:
                over = self.lines[b] - n
                if over > late:
                    self.pushed[b] = over
                late, last = max(over, 0), n + it[b].height
            done = b
        return self.write()

    # ---- the text ------------------------------------------------------
    def write(self):
        it, out, col = self.items, [], [0] * len(self.items)
        now = 0
        begin, same = 0, True  # the first item of the statement; its breaks are clang-format's
        head = 0  # where the line of clang-format's text that holds the item begins
        indent = [0] * len(it)
        for i, t in enumerate(it):
            a = i - 1
            new = self.breaks[i] > 0 or i == 0
            if t.breaks or i == 0:
                head = i
            starts = self.starts(i)
            if starts:
                begin, same = i, True
            elif new != bool(t.breaks):
                same = False
            if new:
                out.append("\n" * self.breaks[i])
                if t.kind == "directive":
                    now = t.column
                elif starts or t.kind == "comment" or t.text in ("{", "}"):
                    now = t.column if t.breaks or i == 0 else it[head].column + (4 if it[a].text == "{" else 0)
                elif same and t.breaks:
                    now = t.column
                else:
                    now = self.under(i, begin, col, indent)
                indent[i] = now
                out.append(" " * now)
            else:
                gap = t.space
                if t.breaks:
                    gap = "" if it[a].text in ("(", "[", ".", "->") or t.text in (")", "]", ";", ",", ".", "->") else " "
                elif t.kind == "comment" and it[a].kind != "directive" and not self.whole(i):
                    gap = " "
                out.append(gap)
                now += len(gap)
                indent[i] = indent[a]
            col[i] = now
            out.append(t.text)
            now = len(t.text.rsplit("\n", 1)[-1]) if t.height else now + len(t.text)
        return "".join(out) + "\n"

    def whole(self, i):
        """The line that ends with comment i is a line of clang-format's text."""
        k = i
        while k > 0 and not self.breaks[k]:
            if self.items[k].breaks:
                return False
            k -= 1
        return bool(self.items[k].breaks) or k == 0

    def starts(self, i):
        """Item i begins a statement, a declaration, a clause or an element between braces."""
        it, a = self.items, self.prev[i]
        t = it[i]
        if t.kind != "token" or a is None or it[a].kind == "directive":
            return True
        o = self.inside[i]
        if o is not None and it[o].text != "{":
            return False
        p = it[a].text
        return (p in (";", "{", "}", "else", "do") or t.text in ("else", "{", "}") or self.header_end(a) or self.label(a)
                or p == "," and o is not None and not self.code[i])

    def under(self, i, begin, col, indent):
        """The column of a line that goes on with a statement."""
        it, o, a = self.items, self.inside[i], self.prev[i]
        base = indent[begin] + 4
        if o is not None and it[o].text != "{":
            if self.next[o] == i or self.breaks[self.next[o]]:
                return base
            k, start = self.next[o], self.next[o]
            while k != i:  # after an operator: under the operand's own argument
                if it[k].text in (",", ";") and self.inside[k] == o and it[a].text not in (",", ";"):
                    start = self.next[k]
                k = self.next[k]
            return col[start]
        k, start = begin, None
        while k is not None and k != i:
            if self.inside[k] == o and (it[k].text in ASSIGN or it[k].text == "return") and self.next[k] != i:
                start = self.next[k]
            k = self.next[k]
        return base if start is None or it[a].text == "," else col[start]


# ---- demands ---------------------------------------------------------------
class Base:
    """The base's line tables, and the compiler."""

    def __init__(self):
        self.p = kuon_version.paths()
        self.flags = read_flags(self.p["flags"])
        self.dump = debug_dump.Dump(self.p["baseelf"])
        self.vaddr, self.data = base_image(self.p["baseelf"])[:2]
        self.units = {GAME + q.replace("\\", "/").split("/Seimei/")[-1]: u for q, u in self.dump.files.items()}

    def compile(self, src, text, kind):
        return lc.Obj(lc.compile_g(self.p, src, next(f for pre, (_, f) in self.flags if src.startswith(pre)), text, kind))

    def rows(self, src):
        """[(function, address, size, [(line, offset)])] of a source, in address order."""
        out = []
        for d, rows in debug_dump.functions(self.dump, self.units[src]):
            lo = d.at[debug_dump.A_LOW]
            out.append((d.name(), lo, d.at[debug_dump.A_HIGH] - lo, [(n, a - lo) for n, a in rows if n]))
        return out

    def demands(self, src, text):
        """({token: line}, the object of the text with a token a line, [refusal])."""
        toks = lc.Text(text)
        single = self.compile(src, toks.exploded(), "tokens")
        found, said = [], []
        for name, lo, size, base in self.rows(src):
            if name not in single.lines or not single.same_code(name, self.data[lo - self.vaddr:lo - self.vaddr + size]):
                said.append(f"text   {name}: its bytes are not the base's")
                continue
            pairs = lc.demands(single.lines[name], base)
            clash = lc.conflicts(pairs)
            if clash:
                said.append(f"text   {name}: {len(clash)} rows ask for another text; only its first line is placed")
            placed = {}
            for _, at, n in pairs[:1] if clash else pairs:
                k = toks.by_at[at]
                placed.setdefault(k, n - (at - toks.toks[k].at))
            found.append((min(placed), name, placed))
        want, top, above = {}, 0, None
        for _, name, w in sorted(found, key=lambda x: x[0]):
            if min(w.values()) < top:
                said.append(f"order  {name}: the base has it above {above}")
                continue
            want.update(w)
            top, above = max(w.values()), name
        self.where = {k: name for _, name, w in found for k in w}
        return want, single, said


def owned(src):
    """Whether this tool is the formatter of src. On a stripped target too, where it has no line tables to go by:
    the text stands on the describing ELF's lines, and clang-format would move it."""
    return src.startswith(GAME) and src.endswith(".c") and not src.startswith(NOT_YET)


@functools.lru_cache(None)
def has_lines():
    base = Path(kuon_version.paths()["baseelf"])
    if not base.exists():
        raise SystemExit(f"layout_lines: {base} is missing; run ./build.sh")
    with open(base, "rb") as f:
        return ELFFile(f).get_section_by_name(".line") is not None


def lay(base, src, text):
    """(the text laid out, the object of its tokens, what was refused)."""
    want, single, said = base.demands(src, text)
    names = dict(base.where)
    old = text
    for _ in range(6):
        layout = Layout(text, want, src)
        new = layout.run()
        if words(lex(new)) != words(lex(old)):
            raise RuntimeError("the layout changes a token or a comment")
        if new == text:
            break
        text = new
    else:
        raise RuntimeError("the layout does not settle")
    for i, over in layout.pushed.items():
        k = layout.items[i].tok
        said.append(f"room   before `{layout.items[i].text[:30]}` in {names.get(k, '?')}, line {layout.lines[i]}: {over} too many")
    return new, single, said


def main() -> int:
    args = sys.argv[1:]
    landed = {s for s in read_link_order() if owned(s)}
    if args == ["--owns"]:
        print("\n".join(sorted(landed)))
        return 0
    if not has_lines():
        print("layout_lines: the base has no line tables: the layout of the game's sources is not looked at")
        return 0
    check = "--check" in args
    args = [a for a in args if a != "--check"]
    if any(a.startswith("-") for a in args) or not (args or check):
        print(__doc__)
        return 2
    files = [os.path.relpath(os.path.abspath(a), ROOT) for a in args] or sorted(landed)
    base = Base()
    for s in files:
        if s not in base.units:
            raise SystemExit(f"layout_lines: the base has no lines for {s}")

    def one(src):
        # The base's lines are those of the target's own text (tools/version_text.py).
        text = version_text.read(src, base.p["slug"])
        try:
            b = object.__new__(Base)
            b.__dict__.update(base.__dict__)
            gen_data_inc.generate(src)
            new, single, said = lay(b, src, text)
            if check:
                return src, new == text, None, said
            done = b.compile(src, new, "layout")
            changed = lc.alloc_changes(single.alloc, done.alloc)
            if changed:
                raise RuntimeError("the layout changes allocated sections: " + "; ".join(changed))
            rows = b.rows(src)
            off = [name for name, _, _, r in rows if done.lines.get(name) != r]
            if new != text:
                if text != (ROOT / src).read_text(encoding="latin-1"):
                    raise RuntimeError("it has version blocks: move its lines by hand")
                (ROOT / src).write_text(new, encoding="latin-1")
            return src, new == text, (len(rows) - len(off), len(rows), off), said
        except RuntimeError as e:
            return src, False, None, [f"FAILED {e}"]

    bad = 0
    total = [0, 0]
    with ThreadPoolExecutor(os.cpu_count()) as pool:
        for src, same, tables, said in pool.map(one, files):
            failed = any(s.startswith("FAILED") for s in said)
            if check:
                if not same:
                    print(f"layout_lines: {src} is not laid out (run tools/format.sh {src})", file=sys.stderr)
                    bad = 1
                if failed:
                    print("  " + said[-1], file=sys.stderr)
                continue
            bad |= failed
            if tables:
                total = [total[0] + tables[0], total[1] + tables[1]]
            print(f"{src}: " + (f"{tables[0]} of {tables[1]} line tables equal" if tables else "not written")
                  + (", as it was" if same else ""))
            for s in said:
                print("  " + s)
            if tables and tables[2]:
                print("  differ: " + " ".join(tables[2]))
    if not check:
        print(f"layout_lines: {total[0]} of {total[1]} line tables equal the base's")
    return bad


if __name__ == "__main__":
    sys.exit(main())
