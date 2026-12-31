#!/usr/bin/env python3
"""fidelity.py: how close the landed game sources are to the developer's text, per directory.

Runs tools/line_check.py and tools/counter_check.py over every landed game
source and prints one table. A REPORT, not a gate: the bytes of everything
counted here are the base's already. The columns:

files      landed sources compared
equal, rows, format, unclear, text
           functions by line_check.py's verdict; `other` is what it could not
           judge (`unproven`, a function that is not in our object or has
           other bytes)
=, ours>, ours<
           counter_check.py's intervals between two numbered symbols: the same
           gap as the base's; ours larger (our text holds something the
           developer's does not); ours smaller (the reverse, or something the
           developer's link stripped)

What each verdict proves and does not is in those tools' docstrings. Their
detail goes to build/<slug>/line_check.txt and counter_check.txt, never
tracked. Libraries without debug information in the base (src/fslib/,
src/sce/) have neither witness and are not in the table.
"""
from __future__ import annotations

import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import counter_check  # noqa: E402
import kuon_version  # noqa: E402
import line_check  # noqa: E402

FUNCTIONS = ("equal", "rows", "format", "unclear", "text", "other")
INTERVALS = ("=", "ours>", "ours<")


def main() -> int:
    if len(sys.argv) > 1:
        print(__doc__)
        return 2
    p = kuon_version.paths()
    sources, lines, _ = line_check.compare(p, [])
    _, counters = counter_check.compare(p, [])
    table, total, problems = {}, collections.Counter(), []
    for s in sources:
        row = table.setdefault(os.path.dirname(s), collections.Counter())
        problem, results, _ = lines[s]
        problems += [f"{s}: {tool}: NOT COMPARED: {why}" for tool, why in (
            ("lines", problem), ("counters", counters[s][0])) if why]
        row["files"] += 1
        row.update(r.verdict if r.verdict in FUNCTIONS else "other" for r in results)
        row.update("=" if d == 0 else "ours<" if d > 0 else "ours>" for d in counter_check.differences(counters[s][1]))
    for row in table.values():
        total.update(row)
    columns = ("files", *FUNCTIONS, *INTERVALS)
    wide = max(map(len, [*table, "directory"]))
    print(f"{'':{wide}}  {'':>5} | {'functions, by line table':^47} | {'counter intervals':^23}")
    for name, row in [("directory", {c: c for c in columns}), *sorted(table.items()), ("total", total)]:
        cells = [f"{row[c]:>7}" for c in columns[1:]]
        print(f"{name:{wide}}  {row['files']:>5} | " + " ".join(cells[:6]) + " | " + " ".join(cells[6:]))
    for line in problems:
        print(line)
    build = p["build"].relative_to(kuon_version.ROOT)
    print(f"detail: {build}/line_check.txt, {build}/counter_check.txt (untracked)")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
