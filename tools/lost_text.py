#!/usr/bin/env python3
"""lost_text.py: per game source, where the text the developer's file had and ours lacks shows.

    lost_text.py                 every game source, ranked: the least that differs first
    lost_text.py <source.c> ...  both type sequences of the files side by side, and their intervals

Two things measure text that left no byte, no line row and no type: the
compiler's counter (the numbers of `@<n>` and `<name>$<n>`, counter_check.py)
and the order of a file's type records in `.debug`. The compiler enters types
in a table of 1024 buckets by bits 2 to 11 of their address in its heap and
writes the buckets upward, so a shift of everything turns the sequence round
(it is a CYCLE), and text lost in one place turns only what stands behind it
(docs/DECISIONS.md, "Type order as a witness"). The columns:

    types     type records of the file, in the base
    first     the first record whose neighbour in the sequence is another one, its place and kind
    off       records that stand outside the longest run that agrees with the base's cycle (records
              whose type occurs once in the file only)
    head      the base's first paired number less ours: text above it, the headers'
    gaps      the intervals between numbered symbols that differ, base less ours, each with the
              symbol's owner it opens behind

A file with `off` 0 that is not equal differs by a turn alone: the order of its
declarations agrees and the text above the first record does not. A pointer type
writes the record it points to in its own bucket when that comes first, so a
plain turn can move single records too. The path of the checkout is in the heap
as well, so `first` and `off` can change a little from one checkout to another. A REPORT, not
a gate. It reads build/<slug>/kuon.elf and the user's own ELF; the names it
prints of the base go to stdout and are never tracked.
"""
from __future__ import annotations

import bisect
import collections
import itertools
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import counter_check  # noqa: E402
import debug_dump as dd  # noqa: E402
import kuon_version  # noqa: E402
import whole_file  # noqa: E402

TYPES = (dd.ARRAY, dd.ENUM, dd.STRUCT, dd.SUBTYPE, dd.UNION)
Order = collections.namedtuple("Order", "records first kind off")


def sequence(dump, src):
    """[(what the record says, without its unstable number, a short name)] in the order of the file."""
    path = next((f for f in dump.files if f.replace("\\", "/").endswith("/" + src)), None)
    memo, out = {}, []
    for d in (d for u in dump.files.get(path, ()) for d in u.kids if d.tag in TYPES):
        if d.tag in (dd.ARRAY, dd.SUBTYPE):
            out.append((f"{d.tag:x} {dd.Dump.type_key(dump, ('ref', d.off), memo)}", dump.decl(("ref", d.off), "", dump.names)))
        else:
            first = d.kids[0].name() if d.kids else "-"
            out.append((f"{d.tag:x} {dump.key(d.off, memo)}", f"{dd.KIND[d.tag]} {d.name()} #{d.at.get(dd.A_SIZE)} {first}"))
    return out


def longest(values):
    """The length of the longest rising subsequence."""
    tails = []
    for v in values:
        i = bisect.bisect_left(tails, v)
        tails[i:i + 1] = [v]
    return len(tails)


def gate_equal(p):
    """The sources whose type records the gate finds in the base's order."""
    x, y = (whole_file.Records(whole_file.Whole(p[k]).content(".debug")) for k in ("elf", "baseelf"))
    return {whole_file.tail(b) for a, b in zip(x.files, y.files) if x.file(a)[1] == y.file(b)[1]}


def order(base, ours, equal):
    a, b = [k for k, _ in base], [k for k, _ in ours]
    if equal:
        return Order(len(a), None, "", 0)
    if a == b:
        return Order(len(a), 0, "like records, told apart by their users", 0)
    na, nb = collections.Counter(a), collections.Counter(b)
    place = {k: i for i, k in enumerate(a) if na[k] == 1 == nb[k]}
    at = [place[k] for k in b if k in place]
    run = max((longest([(v - r) % len(a) for v in at]) for r in at), default=0)
    # the first record of ours that another one follows than in the base, both read as cycles
    follows = collections.defaultdict(set)
    for i, k in enumerate(a):
        follows[k].add(a[(i + 1) % len(a)])
    first = next((i for i, k in enumerate(b) if b[(i + 1) % len(b)] not in follows[k]), None)
    if first is None:
        return Order(len(a), 0, "a turn of the whole cycle", len(at) - run)
    first = (first + 1) % len(b)
    return Order(len(a), first, ours[first][1], len(at) - run)


def gaps(pairs):
    return [f"{d:+d} {a.owner}" for (a, _), d in zip(zip(pairs, pairs[1:]), counter_check.differences(pairs)) if d]


def main() -> int:
    if any(a.startswith("-") for a in sys.argv[1:]):
        print(__doc__)
        return 2
    p = kuon_version.paths()
    named = [os.path.relpath(os.path.abspath(a), kuon_version.ROOT) for a in sys.argv[1:]]
    sources, done = counter_check.compare(p, named)
    theirs, mine = dd.Dump(p["baseelf"]), dd.Dump(p["elf"])
    equal = gate_equal(p)
    rows = []
    for s in sources:
        base, ours = sequence(theirs, s), sequence(mine, s)
        rows.append((order(base, ours, s in equal), done[s][1], s))
        if named:
            print(f"==== {s}: base | ours")
            for i, (x, y) in enumerate(itertools.zip_longest(base, ours, fillvalue=("", ""))):
                print(f"{i:4} {' ' if x[0] == y[0] else '*'} {x[1][:56]:56} | {y[1][:56]}")
            print("\n".join(counter_check.detail(s, *done[s])))
    rows.sort(key=lambda r: (r[0].first is not None, r[0].off, len(gaps(r[1])), r[0].records, r[2]))
    print(f"{'file':<44}{'types':>6}{'first':>6}{'off':>5}{'head':>7}  the first record's kind; the gaps")
    for o, pairs, s in rows:
        head = f"{pairs[0].base - pairs[0].ours:+d}" if pairs else "-"
        found = gaps(pairs)
        print(f"{s.removeprefix('Seimei/'):<44}{o.records:>6}{'-' if o.first is None else o.first:>6}{o.off:>5}{head:>7}  "
              + "; ".join([o.kind[:48] or "equal", *found[:6], *([f"{len(found) - 6} more"] if len(found) > 6 else [])]))
    same = [o for o, _, _ in rows if o.first is None]
    turned = [s for o, _, s in rows if o.first is not None and not o.off]
    print(f"lost_text: {len(same)} of {len(rows)} files have the base's type order (at most "
          f"{max((o.records for o in same), default=0)} records each); {len(turned)} more differ by a turn or like records alone; "
          f"{sum(o.off for o, _, _ in rows)} of {sum(o.records for o, _, _ in rows)} records stand outside the cycle")
    print(f"numbers: {sum(r[1] != [] and r[1][0].base == r[1][0].ours for r in rows)} of "
          f"{sum(bool(r[1]) for r in rows)} files with a pair have the head of the base; "
          f"{sum(len(gaps(r[1])) for r in rows)} intervals differ")
    return 0


if __name__ == "__main__":
    sys.exit(main())
