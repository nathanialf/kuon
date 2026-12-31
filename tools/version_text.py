#!/usr/bin/env python3
"""version_text.py: one source tree, and each target's own text of it.

The targets share their sources. Where one differs, the file holds its lines
inline in a version block, a preprocessor conditional on VERSION_<SLUG> and
nothing else, as in the sibling ICO tree:

    #ifdef VERSION_A                     #ifndef VERSION_A
    #if defined(VERSION_A) || defined(VERSION_B)
    #if !defined(VERSION_A) && !defined(VERSION_B)
    #elif defined(VERSION_A) [|| defined(VERSION_B)]
    #else                                #endif

The debug information of `aug2` gives the line of every statement, and a
block is not text the developer had. So the compiler is not given the shared
file but the target's own text: the file without the lines of its version
blocks that are another target's, and without the blocks' directives. Nothing
else is changed, and a file without a block is read where it stands.
`target_tree` puts that view of the game's sources under build/<slug>/tree/
(tools/compile_game.py compiles from it); a VU1 program text (.vsm) with blocks
goes to build/<slug>/vu/ by a rule of tools/gen_ninja.py.

    version_text.py                the check gen_ninja.py runs: every block has one
                                   of the forms above, names configured targets
                                   only, and stands in a source of the game
    version_text.py <slug> <file>  the target's own text of one file, on stdout
    version_text.py --self-test
"""
from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402

ROOT = kuon_version.ROOT
NAME = re.compile(r"\bVERSION_([A-Z0-9_]+)\b")
DIRECTIVE = re.compile(r"\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)$", re.S)
_DEF = r"defined\(VERSION_[A-Z0-9_]+\)"
ANY_OF = re.compile(rf"{_DEF}(?: \|\| {_DEF})*")
NONE_OF = re.compile(rf"!{_DEF}(?: && !{_DEF})*")


class BadBlock(Exception):
    pass


def condition(word, rest):
    """(the slugs named, whether the condition is that none of them is built),
    or None when the directive names no target."""
    rest = rest.strip()
    if not NAME.search(rest):
        return None
    slugs = {n.lower() for n in NAME.findall(rest)}
    if word in ("ifdef", "ifndef") and re.fullmatch(r"VERSION_[A-Z0-9_]+", rest):
        return slugs, word == "ifndef"
    if word in ("if", "elif") and ANY_OF.fullmatch(rest):
        return slugs, False
    if word == "if" and NONE_OF.fullmatch(rest):
        return slugs, True
    raise BadBlock(f"not a form of a version condition: #{word} {rest}")


def target_text(text, slug, named=None):
    """The target's own text. `named` collects the slugs the blocks name."""
    if not NAME.search(text):
        return text
    out, stack = [], []  # a block: [is it a version block, has an arm been taken, is this arm the target's]
    for n, line in enumerate(text.splitlines(keepends=True), 1):
        try:
            m = DIRECTIVE.match(line)
            if not m:
                if NAME.search(line):
                    raise BadBlock("VERSION_ outside a version condition")
            elif m[1] in ("if", "ifdef", "ifndef"):
                c = condition(m[1], m[2])
                on = c is not None and (slug in c[0]) != c[1]
                stack.append([c is not None, on, on])
                if c:
                    if named is not None:
                        named |= c[0]
                    continue
            elif not stack:
                raise BadBlock(f"#{m[1]} without its #if")
            elif stack[-1][0]:
                top = stack[-1]
                if m[1] == "endif":
                    stack.pop()
                elif m[1] == "else":
                    top[1:] = True, not top[1]
                else:
                    c = condition(m[1], m[2])
                    if c is None:
                        raise BadBlock("an #elif of a version block names no target")
                    if named is not None:
                        named |= c[0]
                    on = not top[1] and slug in c[0]
                    top[1:] = top[1] or on, on
                continue
            elif NAME.search(line):
                raise BadBlock("a version #elif in a block that is not a version block")
            elif m[1] == "endif":
                stack.pop()
                if all(on for version, _, on in stack if version):
                    out.append(line)
                continue
        except BadBlock as e:
            raise BadBlock(f"line {n}: {e}") from None
        if all(on for version, _, on in stack if version):
            out.append(line)
    if stack:
        raise BadBlock("a conditional without its #endif")
    return "".join(out)


def read(source, slug):
    """The target's own text of a source, one character a byte."""
    with open(ROOT / source, encoding="latin-1", newline="") as f:
        return target_text(f.read(), slug)


def target_tree(slug, game):
    """build/<slug>/tree/, holding the directory of the game's sources under
    its own name: its files by symbolic links, and in the place of those with
    version blocks the target's own text. src/ beside it (the libraries, which
    hold no block) is a link. What is as it was is not touched."""
    top = ROOT / game
    tree = ROOT / "build" / slug / "tree" / top.name
    want = {}
    for d, _, files in os.walk(top):
        for f in files:
            want[(Path(d) / f).relative_to(top)] = Path(d) / f
    if tree.is_dir():
        for d, _, files in os.walk(tree, topdown=False):
            for f in files:
                if (Path(d) / f).relative_to(tree) not in want:
                    (Path(d) / f).unlink(missing_ok=True)
    for rel, path in want.items():
        at = tree / rel
        at.parent.mkdir(parents=True, exist_ok=True)
        text = path.read_bytes().decode("latin-1") if path.suffix in (".c", ".h") else ""
        if NAME.search(text):
            view = target_text(text, slug).encode("latin-1")
            if at.is_symlink() or not at.exists() or at.read_bytes() != view:
                put(at, tree.parent.parent, lambda t: Path(t).write_bytes(view))  # noqa: B023
        elif not at.is_symlink() or os.readlink(at) != str(path):
            put(at, tree.parent.parent, lambda t: os.symlink(path, t))  # noqa: B023
    beside = tree.parent / "src"  # three sources of the game include a header of src/fslib/ by a relative path
    if not beside.is_symlink():
        put(beside, tree.parent.parent, lambda t: os.symlink(ROOT / "src", t))
    return tree.parent


def put(at, scratch, write):
    """Make the file in one step: another process may be reading the tree."""
    with tempfile.TemporaryDirectory(prefix="view_", dir=scratch) as d:
        write(os.path.join(d, "new"))
        os.replace(os.path.join(d, "new"), at)


def problems(game):
    """What is wrong with the version blocks of the tree."""
    out, known = [], set(kuon_version.tree_versions())
    files = subprocess.run(["git", "ls-files", "--cached", "--others", "--exclude-standard",
                            *("*" + e for e in (".c", ".h", ".s", ".inc", ".dsm", ".vsm"))],
                           cwd=ROOT, capture_output=True, text=True).stdout.split()
    for f in files:
        text = (ROOT / f).read_text(encoding="latin-1") if (ROOT / f).exists() else ""
        if not NAME.search(text):
            continue
        if not f.startswith(game) or not f.endswith((".c", ".h", ".vsm")):
            out.append(f"{f}: version blocks work only in the C sources, headers and VU1 program texts under {game}")
            continue
        named = set()
        try:
            target_text(text, "", named)
        except BadBlock as e:
            out.append(f"{f}: {e}")
        out += [f"{f}: VERSION_{s.upper()} names no configured target" for s in sorted(named - known)]
    return out


def self_test():
    src = "a\n#if defined(VERSION_USA) || defined(VERSION_PAL)\nb\n#ifdef X\nc\n#endif\n#elif defined(VERSION_KOR)\nd\n#else\ne\n#endif\nf\n"
    cases = [(src, "usa", "a\nb\n#ifdef X\nc\n#endif\nf\n"), (src, "kor", "a\nd\nf\n"), (src, "aug2", "a\ne\nf\n"),
             ("#ifndef VERSION_USA\nx\n#endif\n", "usa", ""), ("#ifndef VERSION_USA\nx\n#endif\n", "aug2", "x\n"),
             ("#if !defined(VERSION_USA) && !defined(VERSION_PAL)\nx\n#else\ny\n#endif\n", "pal", "y\n"),
             ("#ifdef X\n#else\n#ifdef VERSION_USA\ny\n#endif\n#endif\n", "aug2", "#ifdef X\n#else\n#endif\n"),
             ("#if VERSION_USA\n#endif\n", "usa", None), ("#ifdef VERSION_USA\n", "usa", None),
             ("int VERSION_USA;\n", "usa", None), ("#ifdef VERSION_USA\n#elif X\n#endif\n", "usa", None),
             ("#ifdef X\n#elif defined(VERSION_USA)\n#endif\n", "usa", None)]
    bad = 0
    for text, slug, want in cases:
        try:
            got = target_text(text, slug)
        except BadBlock:
            got = None
        if got != want:
            print(f"version_text: self-test: {slug} {text!r}: {got!r}, want {want!r}")
            bad = 1
    print("version_text: self-test " + ("FAILED" if bad else f"OK ({len(cases)} cases)"))
    return bad


def main() -> int:
    from compile_game import GAME
    if sys.argv[1:] == ["--self-test"]:
        return self_test()
    if len(sys.argv) == 3 and sys.argv[1] in kuon_version.VERSIONS:
        sys.stdout.buffer.write(read(sys.argv[2], sys.argv[1]).encode("latin-1"))
        return 0
    if len(sys.argv) != 1:
        print(__doc__)
        return 2
    bad = problems(GAME)
    for line in bad:
        print(f"version_text: {line}", file=sys.stderr)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
