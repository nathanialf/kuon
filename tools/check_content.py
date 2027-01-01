#!/usr/bin/env python3
"""
check_content.py: refuse a bulk content table typed into a source.

The rule (docs/LEGAL.md, "Content tables and constants in code"): the values a
source file with code initialises are part of the developer's code and are
typed: a position, an area, a colour, a pair of ids, a small table. A content
table, bulk records with no program in them, is written at build time from the
user's own ELF. The source has the definition and
`#include "<source>/<symbol>.inc"`, config/data.<slug>.txt has a row
(tools/README.md, "Values").

Refused, in the staged (or every tracked) source under Seimei/ and src/ outside src/sce/
and src/include/ (Sony's library code): a definition whose braces hold
  - more than NUMBERS numeric literals other than 0, 1, 127, 128 and 255
    (signs are not looked at; flags, unit vectors, identity matrices, plain
    grey, white and black pass), or
  - more than STRINGS string literals.
Character constants, names and enumerators are not counted. In a source with
version blocks each target's own text (tools/version_text.py) is counted by
itself: a table typed for two targets is one table of each.

The limits lie in the gap measured on 2026-12-31: the largest typed table of
code constants but one has 31 such numbers and 5 strings, the smallest bulk
record 64 numbers and the smallest name list 33 strings.

What it cannot see, and review has to: a content table under the limits or
split over several definitions, enumerators that are ids, a compound literal
(`(float[4]){...}`), values stored or passed one by one in code.

An exception is a row of tools/content_allow.txt,
    <path> <symbol> <count> <reason>
with <symbol> as in config/data.<slug>.txt (`<function>.<local>` in a
function) and <count> the numbers and strings counted, over all definitions of
that name that are refused; where targets have different counts, each of them,
`76/53`. Another count, or a row nothing needs, fails.

    check_content.py              staged sources (pre-commit), else every tracked source
    check_content.py <file>...    these files
    check_content.py --self-test
"""
from __future__ import annotations

import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
import version_text  # noqa: E402

REPO_ROOT = Path(__file__).resolve().parent.parent
ALLOW = REPO_ROOT / "tools" / "content_allow.txt"
NUMBERS = 48
STRINGS = 16
SRC_RE = re.compile(r"^(?:Seimei/|src/(?!sce/|include/)).*\.(c|cc|cpp|h|hpp)$")

TOKEN_RE = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)
NUMBER_RE = re.compile(r"(?<![\w.])(?:0[xX][0-9a-fA-F]+|(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)[uUlLfF]*(?![\w.])")
DEFINITION_RE = re.compile(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?:\)\s*\([^()]*\)\s*)?(?:__attribute__\s*\(\(.*?\)\)\s*)?=\s*\{", re.S)
FUNCTION_RE = re.compile(r"^[A-Za-z_][\w \t*]*?(\w+)\([^;{}]*\)\s*\{", re.M)
PLAIN = {0.0, 1.0, 127.0, 128.0, 255.0}


def mask(text: str) -> str:
    """The text at the same offsets: comments blank, each string literal `"  "`,
    each character constant blank."""
    def blank(m):
        t = m.group(0)
        if t[0] == '"':
            return '"' + " " * (len(t) - 2) + '"'
        return re.sub(r"[^\n]", " ", t)
    return TOKEN_RE.sub(blank, text)


def number(literal: str) -> float:
    if literal[:2] in ("0x", "0X"):
        return float(int(literal.rstrip("uUlL"), 16))
    return float(literal.rstrip("uUlLfF"))


def tables(text: str):
    """[(line, symbol, count)] of the definitions over a limit."""
    text = mask(text)
    functions = [(m.start(), m.end(), m.group(1)) for m in FUNCTION_RE.finditer(text)]
    out, pos = [], 0
    for m in DEFINITION_RE.finditer(text):
        if m.start() < pos:
            continue
        depth, pos = 1, m.end()
        while pos < len(text) and depth:
            depth += {"{": 1, "}": -1}.get(text[pos], 0)
            pos += 1
        body = re.sub(r"(?m)^[ \t]*#.*$", "", text[m.end():pos - 1])
        numbers = sum(number(n) not in PLAIN for n in NUMBER_RE.findall(body))
        strings = body.count('"') // 2
        if numbers <= NUMBERS and strings <= STRINGS:
            continue
        symbol = m.group(1)
        # inside a function: its opening brace is not closed yet, neither by a
        # brace in column 0 nor, where the body shares a line, by count
        owner = next((f for f in reversed(functions) if f[1] <= m.start()), None)
        if owner:
            since, depth = text[owner[1]:m.start()], 1
            for brace in re.findall(r"[{}]", since):
                depth += 1 if brace == "{" else -1
                if depth == 0:
                    break
            if depth and "\n}" not in since:
                symbol = f"{owner[2]}.{symbol}"
        out.append((text.count("\n", 0, m.start()) + 1, symbol, numbers + strings))
    return out


def load_allow(path: Path = ALLOW) -> dict[tuple[str, str], tuple[list[int], str]]:
    out = {}
    for n, line in enumerate(path.read_text().splitlines() if path.exists() else [], 1):
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        m = re.match(r"(\S+)\s+(\S+)\s+(\d+(?:/\d+)*)\s+(\S.*)$", line)
        if not m or (m[1], m[2]) in out:
            raise SystemExit(f"check_content: {path.name}:{n}: want one `<path> <symbol> <count> <reason>` per symbol")
        out[m[1], m[2]] = ([int(n) for n in m[3].split("/")], m[4])
    return out


def check_text(text: str, rel: str, allow) -> list[str]:
    problems, found = [], {}  # {symbol: {count: where}}
    targets = kuon_version.tree_versions() if version_text.NAME.search(text) else [None]
    for slug in targets:
        sites = {}
        for line, symbol, count in tables(version_text.target_text(text, slug) if slug else text):
            sites.setdefault(symbol, []).append((line, count))
        for symbol, at in sites.items():
            where = f"{rel}:{', '.join(str(n) for n, _ in at)}" + (f" of the text of {slug}" if slug else "")
            found.setdefault(symbol, {}).setdefault(sum(c for _, c in at), where)
    for symbol, counts in found.items():
        allowed = allow.get((rel, symbol))
        for total, where in counts.items():
            if allowed is None:
                problems.append(f"{where}: {symbol}: {total} values typed")
            elif total not in allowed[0]:
                problems.append(f"{where}: {symbol}: {total} values where tools/content_allow.txt allows {'/'.join(map(str, allowed[0]))}")
        problems += [f"{rel}: {symbol}: no target has the {n} values of its row of tools/content_allow.txt"
                     for n in (allowed[0] if allowed else ()) if n not in counts]
    problems += [f"{rel}: {symbol}: a stale row of tools/content_allow.txt" for path, symbol in allow
                 if path == rel and symbol not in found]
    return problems


def staged_or_tracked() -> list[str]:
    def git(*args):
        return subprocess.run(["git", *args], cwd=REPO_ROOT, capture_output=True, text=True, check=True).stdout.split()
    return git("diff", "--cached", "--name-only", "--diff-filter=ACMR") or git("ls-files", "--", "Seimei", "src")


def self_test() -> int:
    global NUMBERS, STRINGS
    limits, NUMBERS, STRINGS = (NUMBERS, STRINGS), 2, 2  # the cases below are written for small limits
    refused = {  # made-up values
        "float a[2][4] = {{2.5f, 3.0f, -4.0f, 1.0f}, {0.0f, 6.0f, 7.0f, 1.0f}};": ("a", 5),
        "static const int ids[] = {\n    10, /* 1 */\n    20,\n    30,\n};": ("ids", 3),
        "unsigned char b[4] = {0x12, 0x34, 0x56, 0x78};": ("b", 4),
        'static char *n[3] = {"a", "b;}", "c"};': ("n", 3),
        "void f(void)\n{\n    VEC p = {2.0f, 3.0f, 4.0f};\n}": ("f.p", 3),
        "void f(void)\n{\n}\nint t[3] = {2, 3, 4};": ("t", 3),
        "T t[1] __attribute__((aligned(16))) = {{5, DEG(6.0f), DEG(7.0f), fn}};": ("t", 3),
        "float e[3] = {1e3f, .5f, 2.f};": ("e", 3),
    }
    passes = [
        "float m[2][2] = {{1.0f, 0.0f}, {0.0f, 1.0f}};",
        "int white[4] = {255, 255, 255, 128};",
        'float t[9] = {\n#include "File/t.inc"\n};',
        "static void (*fn[4])(void) = {0, A1, B2, C3};",
        "enum { A = 5, B = 6, C = 7 };",
        "/* int t[3] = {2, 3, 4}; */",
        'char *s = "= {2, 3, 4}";',
        "void f(void)\n{\n    if (x == 5) {\n        g(6, 7, 8);\n    }\n}",
        "char id[4] = {'P', '2', '3', '4'};",
    ]
    ok = True

    def expect(what, got, want):
        nonlocal ok
        if got != want:
            print(f"self-test: {what}: {got}, not {want}")
            ok = False
    for text, want in refused.items():
        expect(text, [t[1:] for t in tables(text)], [want])
    for text in passes:
        expect(text, tables(text), [])
    text = "int t[3] = {2, 3, 4};"
    for count, problems in (([3], 0), ([2], 2), ([3, 4], 1)):
        expect(f"allowed {count}", len(check_text(text, "src/x.c", {("src/x.c", "t"): (count, "r")})), problems)
    text = "int t[3] = {\n#ifdef VERSION_USA\n2, 3, 4, 5\n#else\n2, 3, 4\n#endif\n};"
    for count, problems in (([3, 4], 0), ([3], 1), ([7], 3)):
        expect(f"by target {count}", len(check_text(text, "src/x.c", {("src/x.c", "t"): (count, "r")})), problems)
    expect("stale row", len(check_text("int t;", "src/x.c", {("src/x.c", "t"): ([3], "r")})), 1)
    expect("scope", [bool(SRC_RE.match(p)) for p in ("Seimei/a/b.c", "src/a/b.c", "src/a/b.h", "src/sce/c.c", "tools/d.c")],
           [True, True, True, False, False])
    NUMBERS, STRINGS = limits
    for n, item, limit in (("numbers", "7", NUMBERS), ("strings", '"a"', STRINGS)):
        for count in (limit, limit + 1):
            text = "T t[] = {" + ", ".join([item] * count) + "};"
            expect(f"{count} {n}", [t[2] for t in tables(text)], [count] if count > limit else [])
    print("check_content: self-test", "OK" if ok else "FAILED")
    return 0 if ok else 1


def main() -> int:
    if sys.argv[1:] == ["--self-test"]:
        return self_test()
    files = [f for f in sys.argv[1:] or staged_or_tracked() if SRC_RE.match(f) and (REPO_ROOT / f).is_file()]
    allow = load_allow()
    problems = [p for f in files for p in check_text((REPO_ROOT / f).read_text(errors="replace"), f, allow)]
    problems += [f"tools/content_allow.txt: no file {path}" for path in sorted({p for p, _ in allow})
                 if not (REPO_ROOT / path).is_file()]
    if problems:
        print("check_content: REFUSED", file=sys.stderr)
        for p in problems:
            print(f"  {p}", file=sys.stderr)
        print("  A bulk content table is not typed into a source (docs/LEGAL.md): include it from\n"
              "  the build and add a row to config/data.<slug>.txt (tools/README.md, 'Values').\n"
              "  A table of the program's own goes in tools/content_allow.txt with its reason.", file=sys.stderr)
        return 1
    print(f"check_content: OK ({len(files)} source file(s))")
    return 0


if __name__ == "__main__":
    sys.exit(main())
