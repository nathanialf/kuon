#!/usr/bin/env python3
"""compile_game.py: compile the game's sources in one mwccps2 process.

    compile_game.py <build>/<rsp> <flags...>    (the edge of build.ninja; the
                                                 file lists the sources)

The compiler keeps one thing from a source file to the next: how many integer
argument registers the runtime helpers it has called so far take (`dptofp` 1,
`dpmul` 2). It holds a temporary that lives near a helper call above them
(`rand() % 100` with its divisor in a0, a1 or a2). The bytes of five images
show that the developer compiled the target in one process, in link order, and
that for `aug2` this process had already compiled MiniGame/sgh/sghKoma.c, the
one game file that calls a two-argument helper (docs/DECISIONS.md, "The
developer's compiler process"). So the sources are given to one process in
that order, behind the files `compiled_before` of tools/kuon_version.py names.
A name there that is not in the tree is left out, with a note.

Nothing else passes from file to file, so a single file behind the same
`compiled_before` gives the object the whole process gives: the tools that
compile one file (quick_diff.py, line_check.py, counter_check.py) use
compile_sources() below. Where the process was a new one (`usa`, `jpn`) the files
it took before count, and quick_diff.py puts the first one that matters in front. An object that comes out as it was is not touched.

`-g` writes a source's full path into the debug information, as the compiler
gets it: C:\\cs4\\Seimei\\src\\Pad.c on the developer's machine (`source_root` of
tools/kuon_version.py). wibo reads `C:\\` as the host's `/`, so the compiler
runs in a user and mount namespace (unshare, util-linux) whose root is the
host's plus C:\\cs4, which is this repository, whatever its place here. In it
Seimei is build/<slug>/tree/Seimei: the shared sources without the lines of other
targets (tools/version_text.py). Every name the compiler gets or finds is under
that one root: the sources, their headers, and the headers of src/include/, whose
place the developer's files do not tell (docs/DECISIONS.md, "The developers' header
paths"; a header's full name counts in the order of the types in `.debug`). The
host's own root is not touched. Where the system allows no user namespaces the
files go by the paths they have here, with a note: only the names in `.debug` and
that order change.
"""
from __future__ import annotations

import functools
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from kuon_elf import obj_path  # noqa: E402
from version_text import target_tree  # noqa: E402

ROOT = kuon_version.ROOT
GAME = "Seimei/"


def compiled_before(slug):
    """The files the process had compiled: (those in the tree, those missing)."""
    files = kuon_version.DISCS[slug].get("compiled_before", ())
    return [f for f in files if (ROOT / f).exists()], [f for f in files if not (ROOT / f).exists()]


# $1 an empty directory for the root, $2 the developer's directory as wibo sees
# it, $3 the repository that stands there, $4 the game's directory in it and $5
# what stands in that one's place; then the command.
NEW_ROOT = """set -e
mount -t tmpfs none "$1"
for d in /*; do
    if [ -L "$d" ]; then ln -s "$(readlink "$d")" "$1$d"
    elif [ -d "$d" ]; then mkdir "$1$d"; mount --rbind "$d" "$1$d"; fi
done
mkdir -p "$1$2"; mount --rbind "$3" "$1$2"
mount --rbind "$5" "$1$2/$4"
r="$1" w="$2"; shift 5
exec unshare -R "$r" -w "$w" -- "$@"
"""


@functools.lru_cache(None)
def namespaces():
    """Whether this system lets a user make a mount namespace."""
    try:
        ok = subprocess.run(["unshare", "-Urm", "true"], capture_output=True).returncode == 0
    except FileNotFoundError:
        ok = False
    if not ok:
        print("compile_game: note: no user namespaces here: .debug names this machine's paths, not the developer's")
    return ok


def compile_sources(p, objects, flags, *extra, include=(), compiler="mwcc", again=(), behind=()):
    """Compile the sources {source: object to write} in order, in one process, after
    those of `behind`, and those of `again` once more at the end: the later object stands."""
    if len({os.path.basename(s).lower() for s in objects}) != len(objects):
        raise SystemExit("compile_game: two sources share a base name; one output directory cannot hold both")
    build = p["build"]
    build.mkdir(parents=True, exist_ok=True)
    root = kuon_version.DISCS[p["slug"]].get("source_root")
    with tempfile.TemporaryDirectory(prefix="cc_", dir=build) as out:
        before = [*(compiled_before(p["slug"])[0] if compiler == "mwcc" else []), *behind]
        mwcc = ROOT / "tools" / "cc" / kuon_version.MWCC[compiler] / "mwccps2.exe"
        tree = target_tree(p["slug"], GAME)
        enter, home = [], os.path.relpath(tree, ROOT)
        if root and any(s.startswith(GAME) for s in objects) and namespaces():
            (new_root := Path(out) / "root").mkdir()
            enter = ["unshare", "-Urm", "sh", "-c", NEW_ROOT, "sh", new_root, root[2:].replace("\\", "/"), ROOT, GAME, tree / GAME]
            home = root

        def path(s):
            if not s.startswith(GAME):
                return s
            return f"{home}/{s}".replace("/", "\\") if enter else f"{home}/{s}"

        def header_dir(s):
            return f"{root}/{s}".replace("/", "\\") if enter else s

        r = subprocess.run(
            [*enter, p["wibo"], mwcc, "-c", *flags, *extra, "-I-", "-cwd", "source",
             "-ir", path(GAME), *(x for d in include for x in ("-i", path(d))), "-i", header_dir("src/include"),
             "-i", header_dir(os.path.relpath(build / "inc", ROOT)), "-o", os.path.relpath(out, ROOT) + "/", *map(path, [*before, *objects, *again])],
            cwd=ROOT, capture_output=True, text=True, errors="replace", env={**os.environ, "MWCIncludes": header_dir("src/include")})
        if r.returncode == 0:
            for source, obj in objects.items():
                new, obj = Path(out) / (Path(source).stem + ".o"), Path(obj)
                if not obj.exists() or obj.read_bytes() != new.read_bytes():
                    obj.parent.mkdir(parents=True, exist_ok=True)
                    shutil.move(new, obj)
    return r


def main() -> int:
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    p = kuon_version.paths()
    sources = Path(sys.argv[1]).read_text().split()
    again = [s for s in kuon_version.DISCS[p["slug"]].get("compiled_again", ()) if s in sources]
    r = compile_sources(p, {s: obj_path(p["build"], s) for s in sources}, sys.argv[3:], compiler=sys.argv[2], again=again)
    sys.stdout.write(r.stdout + r.stderr)
    return r.returncode


if __name__ == "__main__":
    sys.exit(main())
