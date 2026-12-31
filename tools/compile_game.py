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
compile_sources() below. An object that comes out as it was is not touched.
"""
from __future__ import annotations

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from gen_link import obj_path  # noqa: E402

ROOT = kuon_version.ROOT


def compiled_before(slug):
    """The files the process had compiled: (those in the tree, those missing)."""
    files = kuon_version.DISCS[slug].get("compiled_before", ())
    return [f for f in files if (ROOT / f).exists()], [f for f in files if not (ROOT / f).exists()]


def compile_sources(p, objects, flags, *extra, include=(), compiler="mwcc"):
    """Compile the sources {source: object to write} in order, in one process."""
    if len({os.path.basename(s).lower() for s in objects}) != len(objects):
        raise SystemExit("compile_game: two sources share a base name; one output directory cannot hold both")
    build = p["build"]
    build.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="cc_", dir=build) as out:
        before = compiled_before(p["slug"])[0] if compiler == "mwcc" else []
        mwcc = ROOT / "tools" / "cc" / kuon_version.MWCC[compiler] / "mwccps2.exe"
        r = subprocess.run(
            [str(p["wibo"]), str(mwcc), "-c", *flags, *extra, "-I-", "-cwd", "source",
             "-ir", "src/Seimei", *(x for d in include for x in ("-i", d)), "-i", "src/include",
             "-i", os.path.relpath(build / "inc", ROOT), "-o", os.path.relpath(out, ROOT) + "/", *before, *objects],
            cwd=ROOT, capture_output=True, text=True, errors="replace", env={**os.environ, "MWCIncludes": "src/include"})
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
    r = compile_sources(p, {s: obj_path(p["build"], s) for s in sources}, sys.argv[3:], compiler=sys.argv[2])
    sys.stdout.write(r.stdout + r.stderr)
    return r.returncode


if __name__ == "__main__":
    sys.exit(main())
