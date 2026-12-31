#!/usr/bin/env python3
"""counter_check.py: compare the numbers in the compiler's local names with the developer's.

    counter_check.py              every landed game source
    counter_check.py <source.c>   one or more files, with the detail on stdout

The compiler names what the source leaves unnamed `@<n>` (strings, images of
initialised arrays and records, jump tables) and a function's statics
`<name>$<n>`. <n> comes from one counter per source file, which many
constructs that leave no byte and no line row advance too. The base's symbol
table keeps the names, so the gap between two of them measures the text (and
the compiler's work) between them. A REPORT, not a gate. The detail goes to
build/<slug>/counter_check.txt, never tracked: it holds the base's symbols.

The counter runs in two phases (build 3.0b38 with the row of
config/flags.aug2.txt; each cost measured on a small file; `-g` changes none):

parse     The whole file from the top, headers included. Numbered here: images
          of initialised local aggregates, function statics, `__FUNCTION__`,
          strings in initialisers of variables with static storage. Costs:
            function defined 3, and 1 per parameter (static, `inline` or never
            called alike, in a header too); local 1, used or not, static or
            not; initialised aggregate or compound literal 2 (a compound
            literal 2 more at the end of its function); `if` 2, `else` 1;
            each `&&` and `||` in a condition 1; `for` 5 (1 of it after the
            body), `while` 5, `do` 4 (also `do {} while (0)`), `break` and
            `continue` 0; `switch` 1 and 1 per label, `default` included;
            `goto` label 1; operand of a GNU asm statement 2; enum without a
            tag 1; string of a static initialiser 1.
            0: prototypes, records, typedefs, tagged enums, macros, variables
            of the file, calls, expressions, `?:`, `sizeof`, blocks, empty
            statements, `return` (its `if` 2), asm without operands. Text the
            compiler drops (`if (0)`) costs what it costs elsewhere.
codegen   After the last line, function by function from the LAST defined to
          the first (deferred inlining). Numbered here: strings used in
          functions and jump tables, 1 each. Costs: function 1 (an `inline`
          one never called 0), an `if` 1, a loop 2 to 4, `?:` 8 and more, a
          local held in a register about 4, each expansion of a function 1 and
          more for its arguments, locals and branches. These depend on the
          code around them: compare them, do not add them up.

Symbols are paired through relocations: same function (or variable) and offset
where the bytes are equal, else by order in the function when both have the
same number of numbered symbols (noted).

Per interval between two neighbours: the base's gap, ours, the difference, and
the functions whose text or code lies in it. Any difference between equal
functions means another text (or something the link stripped, below); a minus
means ours holds something the developer's does not. The start of the file up
to the first symbol is the `head`. It holds the headers: ours are not the
developer's (theirs cost some 250 to 1100 numbers more), so it is printed and
never judged.

Per file, one verdict:

    equal   every interval has the base's gap (the head may differ)
    gaps    some have not
    single  one paired symbol: only the head is known
    none    no numbered symbol to pair

Limits. Most files have no symbol or one, and the text before the first parse
symbol is covered by the head alone. An interval is a sum: an equal one does
not prove its functions, and a difference does not name its construct (a local
the optimiser removed and a `default:` are both 1). A function the developer's
link stripped (never called, or static and expanded everywhere) is in no table
of the base and still costs in both phases. The interval from the last parse
symbol to the first codegen one spans the text to the end of the file and the
code of the last functions. The keyword `inline` costs nothing at parse.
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
from line_check import Obj, compile_g  # noqa: E402

ROOT = kuon_version.ROOT
VERDICTS = ("equal", "gaps", "single", "none")
NUMBERED = re.compile(r"^(@|.+\$)(\d+)$")
# base, ours: the numbers; owner: the function or variable that refers to the symbol first; phase: see above.
Pair = collections.namedtuple("Pair", "base ours name ours_name owner phase")


def number(name):
    m = NUMBERED.match(name or "")
    return int(m[2]) if m else None


class Base:
    def __init__(self, path):
        self.dump = debug_dump.Dump(path)
        with open(path, "rb") as f:
            elf = ELFFile(f)
            syms = list(elf.get_section_by_name(".symtab").iter_symbols())
            # address -> (symbol name, address, size) of what the word there refers to
            self.relocs = {off: (syms[info >> 8].name, syms[info >> 8]["st_value"], syms[info >> 8]["st_size"])
                           for off, info in struct.iter_unpack("<II", elf.get_section_by_name(".relmain").data())}
        self.sizes = {(n, a): s for a, s, n in self.dump.objects}
        self.vaddr, self.data = base_image(path)[:2]

    def owners(self, src):
        """{name: (address, size)} of the functions and of the variables of a file; None without debug information."""
        tail = "/Seimei/" + src.removeprefix("src/Seimei/")
        path = next((q for q in self.dump.files if q.replace("\\", "/").endswith(tail)), None)
        if path is None:
            return None
        units = self.dump.files[path]
        funcs = {d.name(): (d.at[debug_dump.A_LOW], d.at[debug_dump.A_HIGH] - d.at[debug_dump.A_LOW])
                 for d, _ in debug_dump.functions(self.dump, units)}
        variables = {}
        for d in (d for u in units for d in u.kids if d.tag in (debug_dump.GLOBAL_VAR, debug_dump.LOCAL_VAR)):
            where = d.at.get(debug_dump.A_LOCATION, b"")
            if len(where) == 5 and where[0] == 3:  # one atom: an address
                at = struct.unpack("<I", where[1:])[0]
                if (d.name(), at) in self.sizes:
                    variables[d.name()] = at, self.sizes[d.name(), at]
        return funcs, variables

    def refs(self, lo, size):
        """{offset: (symbol name, address, size)}"""
        return {a - lo: self.relocs[a] for a in range(lo, lo + size, 4) if a in self.relocs}


def our_refs(path):
    """({function or variable: {offset: symbol name}}, {variable: section name}) of an object."""
    with open(path, "rb") as f:
        elf = ELFFile(f)
        secs, syms = list(elf.iter_sections()), list(elf.get_section_by_name(".symtab").iter_symbols())
        held, out, section = collections.defaultdict(list), {}, {}
        for s in syms:
            if s["st_info"]["type"] in ("STT_FUNC", "STT_OBJECT") and isinstance(s["st_shndx"], int):
                held[s["st_shndx"]].append((s["st_value"], s["st_size"], s.name))
                out[s.name] = {}
                if s["st_info"]["type"] == "STT_OBJECT":
                    section[s.name] = secs[s["st_shndx"]].name
        for s in secs:
            if s["sh_type"] == "SHT_REL" and secs[s["sh_info"]]["sh_flags"] & 2:
                for r in s.iter_relocations():
                    for lo, size, name in held[s["sh_info"]]:
                        if lo <= r["r_offset"] < lo + size:
                            out[name][r["r_offset"] - lo] = syms[r["r_info_sym"]].name
    return out, section


def check(p, base, src, flags, landed):
    """(problem or None, pairs in the order of the base's numbers, facts)."""
    owners = base.owners(src)
    if owners is None:
        return "no such source file in the base's .debug", [], {}
    path = obj_path(p["build"], src) if landed else compile_g(p, src, flags, None, "plain", ())
    obj, (ours, section) = Obj(path), our_refs(path)
    funcs, variables = owners
    pairs, notes, wanted, static = {}, [], set(), set()
    # (name in the base, name in ours, address, size, the function or variable that led here)
    todo = [(n, n, *at, n) for n, at in [*funcs.items(), *variables.items()]]
    while todo:
        name, our_name, lo, size, owner = todo.pop(0)
        theirs = [(o, r) for o, r in sorted(base.refs(lo, size).items()) if number(r[0]) is not None]
        if not theirs:
            continue
        wanted |= {r[0] for _, r in theirs}
        mine = ours.get(our_name)
        if mine is None:
            notes.append(f"{name}: not in our object")
            continue
        if name not in funcs or obj.same_code(name, base.data[lo - base.vaddr:lo - base.vaddr + size]):
            matched = [(r, mine.get(o)) for o, r in theirs]
        else:
            a = list(dict.fromkeys(r for _, r in theirs))
            b = list(dict.fromkeys(n for _, n in sorted(mine.items()) if number(n) is not None))
            matched = list(zip(a, b)) if len(a) == len(b) else []
            notes.append(f"{name}: bytes differ, its {len(a)} numbered symbols paired by order" if matched else
                         f"{name}: bytes differ, {len(a)} numbered symbols against our {len(b)}: not paired")
        for r, m in matched:
            if number(m) is None:
                notes.append(f"{name}: the base's {r[0]} is `{m}` in ours")
                continue
            if name not in funcs:
                static.add(m)
            if r[0] not in pairs:
                pairs[r[0]] = m, owner
                todo.append((r[0], m, r[1], r[2], owner))
            elif pairs[r[0]][0] != m:
                notes.append(f"{name}: the base's {r[0]} is both {pairs[r[0]][0]} and {m} in ours")
    # Strings and jump tables a function refers to lie in .rodata; images of initialised locals do not.
    rows = sorted(Pair(number(n), number(m), n, m, owner, "codegen" if m.startswith("@") and m not in static
                       and section[m] == ".rodata" else "parse") for n, (m, owner) in pairs.items())
    if [r.phase for r in rows] != sorted((r.phase for r in rows), reverse=True):
        notes.append("the phases are not in order: a symbol is classed wrongly")
    if [r.ours for r in rows] != sorted(r.ours for r in rows):
        notes.append("our symbols are in another order than the base's")
    return None, rows, {"order": sorted(funcs, key=lambda n: -funcs[n][0]), "notes": notes,  # the image is reversed
                        "unpaired": sorted(wanted - set(pairs), key=number)}


def between(order, a, b):
    """The functions whose text (parse) or code (codegen) lies between two pairs, in the counter's order."""
    if a.owner not in order or b.owner not in order:
        return "a variable's initialiser on one side"
    i, j = order.index(a.owner), order.index(b.owner)
    if a.phase != b.phase:
        return f"text of {len(order) - i} functions from {a.owner} on, code of the last {len(order) - j} to {b.owner}"
    held = order[i:j + 1] if a.phase == "parse" else order[j:i + 1][::-1]
    if len(held) < 6:
        return ", ".join(held)
    return f"{len(held)} functions, {a.owner} to {b.owner}"


def verdict(rows):
    if len(rows) < 2:
        return "single" if rows else "none"
    return "equal" if len({r.base - r.ours for r in rows}) == 1 else "gaps"


def detail(src, problem, rows, facts):
    out = [f"==== {src}"]
    if problem:
        return out + [f"  NOT COMPARED: {problem}"]
    out.append(f"  {verdict(rows)}: {len(rows)} paired symbols" + (
        f", head {rows[0].base} base, {rows[0].ours} ours ({rows[0].base - rows[0].ours:+d}) up to {rows[0].name} "
        f"in {rows[0].owner}" if rows else ""))
    for a, b in zip(rows, rows[1:]):
        theirs, mine = b.base - a.base, b.ours - a.ours
        phase = a.phase if a.phase == b.phase else "parse+codegen"
        out.append(f"  {a.name:>22} -> {b.name:<22} {phase:<13} base {theirs:>4}  ours {mine:>4}  "
                   f"{'equal' if theirs == mine else format(theirs - mine, '+d'):>5}  {between(facts['order'], a, b)}")
    out += [f"  note: {n}" for n in facts["notes"]]
    if facts["unpaired"]:
        out.append("  in the base only: " + " ".join(facts["unpaired"]))
    return out


def compare(p, named):
    """(sources, {source: what check() gives}) of the named files, or of every
    landed game file, whose detail goes to counter_check.txt."""
    flags = read_flags(p["flags"])
    landed = {r[3] for r in read_matched(p["matched"])}
    row = {s: next((f for pre, f in flags if s.startswith(pre)), ("none", "")) for s in landed | set(named)}
    sources = named or sorted(s for s in landed if row[s][0] == "mwcc" and s.startswith("src/Seimei/"))
    for s in named:
        if row[s][0] != "mwcc" or not (ROOT / s).exists():
            raise SystemExit(f"counter_check: {s} is not a game source")
        if s not in landed:
            gen_data_inc.generate(s)
    objects = [str(obj_path(p["build"], s).relative_to(ROOT)) for s in sources if s in landed]
    if objects:
        r = subprocess.run([str(ROOT / ".venv/bin/ninja"), *objects], cwd=ROOT, capture_output=True, text=True)
        if r.returncode:
            raise SystemExit("counter_check: the landed objects do not build (tools/build.sh regen first?)\n"
                             + (r.stdout + r.stderr)[-800:])
    base = Base(p["baseelf"])

    def one(s):
        try:
            return check(p, base, s, row[s][1], s in landed)
        except RuntimeError as e:
            return str(e), [], {}

    with ThreadPoolExecutor(os.cpu_count()) as pool:
        done = dict(zip(sources, pool.map(one, sources)))
    if not named:
        (p["build"] / "counter_check.txt").write_text(text_of(sources, done), encoding="latin-1", errors="replace")
    return sources, done


def text_of(sources, done):
    return "\n".join(line for s in sources for line in detail(s, *done[s]) + [""])


def differences(pairs):
    """The base's gap less ours, for each interval between neighbouring pairs."""
    return [(b.base - a.base) - (b.ours - a.ours) for a, b in zip(pairs, pairs[1:])]


def main() -> int:
    if any(a.startswith("-") for a in sys.argv[1:]):
        print(__doc__)
        return 2
    p = kuon_version.paths()
    named = [os.path.relpath(os.path.abspath(a), ROOT) for a in sys.argv[1:]]
    sources, done = compare(p, named)
    if named:
        print(text_of(sources, done))

    ok = [s for s in sources if not done[s][0]]
    count = collections.Counter(verdict(done[s][1]) for s in ok)
    kinds = collections.defaultdict(collections.Counter)
    for s in ok:
        for a, b in zip(done[s][1], done[s][1][1:]):
            kinds[a.phase if a.phase == b.phase else "parse to codegen"][b.base - a.base == b.ours - a.ours] += 1
    print(f"counter_check: {len(ok)} of {len(sources)} files compared: " + ", ".join(f"{v} {count[v]}" for v in VERDICTS))
    print("intervals equal (parse: the text; codegen: strings and jump tables): " + (", ".join(f"{k} {c[True]} of {c[True] + c[False]}" for k, c in sorted(kinds.items()))
                                 or "none to compare"))
    for s in sources:
        if done[s][0]:
            print(f"  {s}: NOT COMPARED: {done[s][0]}")
    if not named:
        for s in ok:
            d = differences(done[s][1])
            if any(d):
                print(f"  {s}: {sum(map(bool, d))} of {len(d)} intervals differ, base less ours: "
                      + " ".join(f"{x:+d}" for x in d if x))
        print(f"detail: {(p['build'] / 'counter_check.txt').relative_to(ROOT)} (untracked)")
    return 1 if len(ok) != len(sources) else 0


if __name__ == "__main__":
    sys.exit(main())
