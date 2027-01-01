#!/usr/bin/env python3
"""target_tree.py <slug> <commit>: main's tree for one target.

Writes into the working tree and the index what <commit> of main holds for the
one target: what the branch of that target carries (README.md, "Targets and
branches"). tools/carry_to_branch.sh runs it; it commits nothing.

- A file with version blocks is written as the target's own text
  (tools/version_text.py), which is what the compiler is given on main. A
  header whose text that changes is clang-formatted again. Every other file is main's.
- The sources are those of the target's link order, with the kernel patch code and
  the VU1 program texts; a header that only other targets' text includes goes.
- config/ and docs/ keep the files of the target and those of none. For a target
  with `compiled_in_order_of` (tools/kuon_version.py) the link order named there stays too.
- Of the two allow lists the rows of sources that are gone go, and a count that
  differs by target becomes this target's.
- README.md is the branch's own and is left as it is.
"""
from __future__ import annotations

import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402

ROOT = kuon_version.ROOT
OWN = ("README.md",)
SOURCE = re.compile(r"^(Seimei|src)/")
INCLUDE = re.compile(r'^\s*[#.]\s*include\s+["<]([^">]+)[">]', re.M)


def git(*args):
    return subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=True).stdout


def read(path):
    with open(ROOT / path, encoding="latin-1", newline="") as f:
        return f.read()


def write(path, text):
    with open(ROOT / path, "w", encoding="latin-1", newline="") as f:
        f.write(text)


def included(start, texts, headers):
    """The headers the files of `start` reach in `texts`, by the tail of the path an #include spells."""
    found, todo = set(), list(start)
    while todo:
        for name in INCLUDE.findall(texts[todo.pop()]):
            tail = re.sub(r"^(\.\.?/)+", "", name)
            new = {h for h in headers - found if h == tail or h.endswith("/" + tail)}
            found |= new
            todo += new
    return found


def main() -> int:
    if len(sys.argv) != 3 or sys.argv[1] not in kuon_version.VERSIONS:
        print(__doc__)
        return 2
    slug, ref = sys.argv[1:]
    git("restore", f"--source={ref}", "--staged", "--worktree", "--", ".", *(f":(exclude){f}" for f in OWN))

    # The tree is main's now, so its own modules read it.
    import check_content
    import version_text
    from gen_ninja import KPATCH, KPATCH_DIR, VU_INCLUDE
    from kuon_elf import read_link_order

    files = [f for f in git("ls-files", "-z").split("\0") if f]
    others = [s for s in kuon_version.VERSIONS if s != slug]
    keep_config = {f"config/link_order.{kuon_version.DISCS[slug].get('compiled_in_order_of')}.txt"}
    gone = {f for f in files for o in others
            if f.startswith(f"docs/{o}/") or (re.match(rf"config/\w+\.{o}\.\w+$", f) and f not in keep_config)}

    shared = {f: read(f) for f in files if SOURCE.match(f)}
    own = {f: version_text.target_text(t, slug) for f, t in shared.items()}
    headers = {f for f in shared if f.endswith(".h")}
    sources = set(read_link_order(slug)) | {f"{KPATCH_DIR}/{f}" for _, _, group in KPATCH for f in group}
    sources |= {f"{os.path.dirname(s)}/{t}" for s in sources if s.endswith(".dsm") for t in VU_INCLUDE.findall(own[s])}
    missing = sorted(sources - set(own))
    if missing:
        raise SystemExit(f"target_tree: not in {ref}: {' '.join(missing)}")
    gone |= set(shared) - sources - headers
    gone |= included(set(shared) - headers, shared, headers) - included(sources, own, headers)

    for f in sorted(gone):
        os.unlink(ROOT / f)
        d = (ROOT / f).parent
        while d != ROOT and not any(d.iterdir()):
            d.rmdir()
            d = d.parent
    changed = sorted(f for f in own if f not in gone and own[f] != shared[f])
    for f in changed:
        write(f, own[f])
    reformat = [f for f in changed if f.endswith(".h")]
    if reformat:
        subprocess.run([str(ROOT / ".venv/bin/clang-format"), "-i", *reformat], cwd=ROOT, check=True)

    rows = []
    for line in read("tools/dev_native_allow.txt").splitlines():
        m = re.match(r"(\S+) (\d+) `(.*?)`( .*)$", line)
        if m and not line.startswith("#"):
            n = sum(t.strip() == m[3].strip() for t in own.get(m[1], "").splitlines()) if m[1] not in gone else 0
            if not n:
                continue
            line = f"{m[1]} {n} `{m[3]}`{m[4]}"
        rows.append(line)
    write("tools/dev_native_allow.txt", "\n".join(rows) + "\n")
    rows = []
    for line in read("tools/content_allow.txt").splitlines():
        m = re.match(r"(\S+) (\S+) \d+(?:/\d+)* (.*)$", line)
        if m and not line.startswith("#"):
            n = sum(c for _, symbol, c in check_content.tables(own.get(m[1], "")) if symbol == m[2]) if m[1] not in gone else 0
            if not n:
                continue
            line = f"{m[1]} {m[2]} {n} {m[3]}"
        rows.append(line)
    write("tools/content_allow.txt", "\n".join(rows) + "\n")

    # The index of docs/: a row whose files are all another target's goes.
    rows = [line for line in read("docs/README.md").splitlines()
            if not ((named := re.findall(r"`(\w+)/[\w.]+`", line.split("|")[1] if line.startswith("|") else ""))
                    and set(named) <= set(others))]
    write("docs/README.md", "\n".join(rows) + "\n")

    git("add", "-u")
    print(f"target_tree: {slug} from {ref[:7]}: {len(changed)} sources with version blocks written as {slug}'s text, "
          f"{len([f for f in gone if SOURCE.match(f)])} sources and headers and {len([f for f in gone if not SOURCE.match(f)])} "
          "other files of other targets left out")
    for f in sorted(f for f in gone if SOURCE.match(f)):
        print(f"  left out: {f}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
