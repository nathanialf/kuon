#!/usr/bin/env python3
"""sghmode_proof.py: which texts give the registers of __sghMode_OrderPlayerEnd's last test?

    sghmode_proof.py [part ...]     run the parts (default: all), print one verdict per row
    sghmode_proof.py --write        run all and fill the tables of docs/SGHMODE_PROOF.md
    sghmode_proof.py --check        run all and fail when the tables of the document differ

Parts: image, compiler, kinds, file.

The compiler is read and run as in inline_proof.py, pinned by its SHA-1. Every
form is the landed file with this one function written another way. FITS is
what the image shows: its 72 words, the landed text's words under 3.0b52 (which
are PAL's), and no local that `.debug` does not list. Every kind says what it
needs beside the plain text; a form that fits and needs nothing is OPEN, and
OPEN fails the run, as does a form that does not compile (UNTESTED).
"""
from __future__ import annotations

import collections
import re
import shutil
import subprocess
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
import debug_dump as dd  # noqa: E402
import inline_proof as ip  # noqa: E402
import line_check  # noqa: E402
import ptclmng_proof as pp  # noqa: E402

DOC = ip.ROOT / "docs/SGHMODE_PROOF.md"
SRC = "src/Seimei/src/MiniGame/sgh/sghMode.c"
FN = "__sghMode_OrderPlayerEnd"
B52 = "mwcps2-3.0b52-030722"
Row = ip.Row
PARTS = ("image", "compiler", "kinds", "file")


# ---------------------------------------------------------------- the landed text and its parts

def landed():
    """(text ahead of the function, the function without the derived switch, that switch, the text behind)"""
    text = (ip.ROOT / SRC).read_bytes()
    # The file stands on the developer's lines (tools/layout_lines.py); the pieces below are in clang-format's.
    text = subprocess.run([ip.ROOT / ".venv/bin/clang-format", f"--assume-filename={ip.ROOT / SRC}"],
                          input=text, capture_output=True, check=True).stdout.decode("latin-1")
    lo = text.index(f"static void {FN}(void)\n{{")
    hi = text.index("\n}\n", lo) + 3
    f = re.sub(r"\n{2,}", "\n", text[lo:hi])
    a = f.index("\n        /*\n         * Derived")
    b = f.index("\n        }\n", f.index("switch (", a)) + len("\n        }\n")
    return text[:lo], f[:a + 1] + f[b:], f[f.index("        switch (", a):b], text[hi:]


HEAD, PLAIN, SWITCH, TAIL = landed()
CALL = "        aSots = sghDice_GetDiceSpotsList();\n"
SET = "        spots0 = aSots.spots[0];\n        spots1 = aSots.spots[1];\n"
TEST = "spots0 == SPOTS_NONE || spots1 == SPOTS_NONE"
RET = "            return;\n        }\n"
FIRST = "    unsigned char spots0 = aSots.spots[0]; /* derived name */\n    unsigned char spots1 = aSots.spots[1];\n"
NOW, TYPE = "pGmInfo->nowPlayerID", "pGmInfo->aPlayerType"
TWICE = f"if ({NOW} == SGH_PLAYER_1 || {NOW} == SGH_PLAYER_2) {{ break; }}"
SW0 = "switch (spots0) { case 0: break; }"


def make(*changes, local="", head=""):
    """The plain function with changes (the last occurrence each), a local behind `dice`, and text ahead of the function."""
    f = PLAIN
    for a, b in changes:
        i = f.rindex(a)
        f = f[:i] + b + f[i + len(a):]
    if local:
        f = f.replace("    SGHDICE dice;\n", f"    SGHDICE dice;\n    {local}\n", 1)
    return head + f


def after(x, **k):
    """x between the last return's block and the end."""
    return make((RET, RET + x + "\n"), **k)


def before(x, test=TEST, **k):
    """x between the second reads and the last test."""
    return make((SET, SET + x + "\n"), (TEST, test), **k)


def helper(call, body, sw="", test=None):
    return before(sw, test or f"spots0 == SPOTS_NONE || {call}", head=body + "\n\n")


G1 = "static int Num(unsigned char s) { return s; }"
G2 = "static int Num(unsigned char s) { int n = s; return n; }"
G3 = "static int Num(unsigned char s) { int n = s; switch (n) { case 0: break; } return n; }"
G4 = "static int IsNone(unsigned char s) { return s == SPOTS_NONE; }"
G5 = "static int IsNone(unsigned char s) { int n = s; if (n == SPOTS_NONE) { return 1; } return 0; }"
G6 = "static int IsNone(unsigned char a, unsigned char b) { return a == SPOTS_NONE || b == SPOTS_NONE; }"
G7 = "static int IsNone(SGHDICE *p) { return p->spots[0] == SPOTS_NONE || p->spots[1] == SPOTS_NONE; }"
OWN = "spots0 == SPOTS_NONE || (n = spots1) == SPOTS_NONE"
IF = f"        if ({TEST}) {{\n{RET}"
SWN = "switch (n) { case 0: break; }"


def nested(mid):
    return make((SET, SET + SW0), (IF, f"if (spots0 != SPOTS_NONE) {{ {mid} }} return; end: ;\n"), local="int n;")


# (kind, what it needs beside the plain text, {form: function})
KINDS = [
    ("plain text", "", {
        "as it reads": PLAIN, "spots1 read first": make((SET, "spots1 = aSots.spots[1]; spots0 = aSots.spots[0];\n")),
        "constant on the left": make((TEST, "SPOTS_NONE == spots0 || SPOTS_NONE == spots1")),
        "spots1 tested first": make((TEST, "spots1 == SPOTS_NONE || spots0 == SPOTS_NONE")),
        "spots1 declared first": make((FIRST, "    unsigned char spots1 = aSots.spots[1];\n    unsigned char spots0 = aSots.spots[0];\n")),
        "members in the test": make((SET, ""), (TEST, "aSots.spots[0] == SPOTS_NONE || aSots.spots[1] == SPOTS_NONE")),
        "both different or else return": make((IF, "if (spots0 != SPOTS_NONE && spots1 != SPOTS_NONE) { } else { return; }\n")),
        "two tests with a return each": make((IF, "if (spots0 == SPOTS_NONE) { return; } if (spots1 == SPOTS_NONE) { return; }\n"))}),
    ("qualifiers", "", {
        "volatile aSots": make(("    SGHDICE aSots", "    volatile SGHDICE aSots")), "volatile spots0 and spots1": make((FIRST, FIRST.replace("unsigned", "volatile unsigned"))),
        "volatile spots0": make((FIRST, FIRST.replace("unsigned", "volatile unsigned", 1))), "volatile spots1": make((FIRST, FIRST.replace("    unsigned char spots1", "    volatile unsigned char spots1"))),
        "const pGmInfo": make(("    SGHINFO *pGmInfo", "    SGHINFO *const pGmInfo"))}),
    ("assignments in the test", "", {
        "both": make((SET, ""), (TEST, "(spots0 = aSots.spots[0]) == SPOTS_NONE || (spots1 = aSots.spots[1]) == SPOTS_NONE")),
        "spots1": make(("        spots1 = aSots.spots[1];\n", ""), (TEST, "spots0 == SPOTS_NONE || (spots1 = aSots.spots[1]) == SPOTS_NONE"))}),
    ("the record returned by value", "variable", {
        "a second record": make((CALL, "aSots1 = sghDice_GetDiceSpotsList();\n"), (SET, SET.replace("aSots", "aSots1")), local="SGHDICE aSots1;"),
        "copied to a second record": make((CALL, CALL + "aSots1 = aSots;\n"), (SET, SET.replace("aSots", "aSots1")), local="SGHDICE aSots1;"),
        "assigned to itself": make((CALL, CALL + "aSots = aSots;\n")),
        "into dice": make((CALL, "dice = sghDice_GetDiceSpotsList();\n"), (SET, SET.replace("aSots", "dice"))),
        "called twice": make((CALL, CALL + CALL))}),
    ("a variable for the value", "variable", {
        "set in the test": before("", OWN, local="int n;"), "set ahead of it": before("n = spots1;", "spots0 == SPOTS_NONE || n == SPOTS_NONE", local="int n;"),
        "with an emptied switch ahead": before(SW0, OWN, local="int n;"),
        "with an emptied switch on it": make((TEST, OWN), (RET, RET + SWN), local="int n;"),
        "member of a struct": before("", OWN.replace("n =", "u.n ="), local="struct { int n; } u;"), "an array of one": before("", OWN.replace("n =", "u[0] ="), local="int u[1];"),
        "tests in two ifs": nested("n = spots1; if (n != SPOTS_NONE) { goto end; }")}),
    ("a variable, a label, and two emptied switches", "variable, label, 2 switches", {"tests in two ifs": nested(f"n = spots1; {SWN} if (n != SPOTS_NONE) {{ goto end; }}")}),
    ("a loop over the members", "variable", {"for": make((SET, ""), (IF, "for (n = 0; n < 2; n++) { if (aSots.spots[n] == SPOTS_NONE) { return; } }\n"), local="int n;")}),
    ("an expanded helper", "helper", {
        "returns its argument": helper("Num(spots1) == SPOTS_NONE", G1), "a local": helper("Num(spots1) == SPOTS_NONE", G2), "a local and an emptied switch": helper("Num(spots1) == SPOTS_NONE", G3),
        "makes the test": helper("IsNone(spots1)", G4), "a local and two returns": helper("IsNone(spots1)", G5),
        "makes both tests": helper("", G6, test="IsNone(spots0, spots1)"), "takes the record": helper("", G7, test="IsNone(&aSots)")}),
    ("an emptied switch ahead of the test", "switch", {"on spots0": before(SW0), "on spots1": before(SW0.replace("spots0", "spots1")), "the landed switch": before(SWITCH)}),
    ("that switch and a helper", "helper, switch", {
        "returns its argument": helper("Num(spots1) == SPOTS_NONE", G1, SW0), "a local": helper("Num(spots1) == SPOTS_NONE", G2, SW0),
        "makes the test": helper("IsNone(spots1)", G4, SW0), "a local and two returns": helper("IsNone(spots1)", G5, SW0)}),
    ("that switch and a helper with a local and a switch", "helper, local, 2 switches", {"returns its argument": helper("Num(spots1) == SPOTS_NONE", G3, SW0)}),
    ("behind the return: no switch", "statements", {
        "if": after("if (spots0 == spots1) { }"), "if and else": after("if (spots0 > spots1) { } else { }"),
        "a ladder of three": after("if (spots0 > spots1) { } else if (spots0 < spots1) { } else { }"),
        "three ifs nested": after("if (spots0 != spots1) { if (spots0 > spots1) { if (spots1 == 1) { } } }"),
        "a value read twice in the inner": after(f"if (spots0 == spots1) {{ if ({NOW} == 1) {{ }} else if ({NOW} == 2) {{ }} else {{ }} }}"),
        "?:": after(f"(spots0 > spots1) ? {NOW} : {TYPE}[0];"), "goto": after(f"if (spots0 == spots1) {{ if ({NOW} == 1 || {NOW} == 2) {{ goto end; }} }} end: ;"),
        "do with a break": after(f"do {{ if (spots0 > spots1) {{ break; }} {TWICE} }} while (0);"),
        "a dead variable": after("if (spots0 > spots1) { n = 0; } else { n = 1; }", local="int n;")}),
    ("behind the return: a switch, nothing read twice in it", "switch", {
        "one case": after("switch (spots0 - spots1) { case 0: break; }"), "two cases": after("switch (spots1) { case 0: break; case 1: break; }"),
        "a switch in a switch": after(f"switch (spots0 - spots1) {{ case 0: switch ({NOW}) {{ case SGH_PLAYER_1: break; case SGH_PLAYER_2: break; }} break; }}"),
        "in both arms of an if": after("if (spots0 == spots1) {{ {0} }} else {{ {0} }}".format(f"switch ({TYPE}[{NOW}]) {{ case 0: break; case 1: break; }}"))}),
    ("behind the return: a switch, something read twice in it, not both dice outside it", "switch", {
        "no die": after(f"switch ({TYPE}[0]) {{ case 0: {TWICE} }}"), "spots0": after(f"switch (spots0) {{ case 0: {TWICE} }}"), "spots1": after(f"switch (spots1) {{ case 0: {TWICE} }}"),
        "both only inside": after(f"switch ({NOW}) {{ case 0: if (spots0 > spots1) {{ break; }} else if (spots0 < spots1) {{ break; }} }}")}),
    ("behind the return: a switch, something read twice in it, both dice on the way", "switch", {
        "the landed one": after(SWITCH), "with two ifs": after(f"switch (spots0 - spots1) {{ case 0: if ({NOW} == SGH_PLAYER_1) {{ break; }} if ({NOW} == SGH_PLAYER_2) {{ break; }} }}"),
        "on the sum": after("switch (spots0 + spots1) { case 7: if (spots0 - spots1 == 1 || spots0 - spots1 == 2) { break; } }"),
        "in an if": after(f"if (spots0 != spots1) {{ switch ({NOW}) {{ case SGH_PLAYER_1: if ({TYPE}[0] == 0 || {TYPE}[0] == 1) {{ break; }} }} }}"),
        "a die in an if and one in the switch": after("if (spots0) { switch (spots1) { case 1: if (spots0 > spots1 + spots1) { break; } } }"),
        "a switch in a switch": after(f"switch (spots0) {{ case 0: switch (spots1) {{ case 0: {TWICE} }} }}"),
        "one after the other": after(f"switch (spots0) {{ case 0: {TWICE} }} switch (spots1) {{ case 0: {TWICE} }}"),
        "else of the test": make((RET, "            return;\n        } else {\n" + SWITCH + "        }\n"))}),
    ("the same switch elsewhere", "switch", {"ahead of the return": make(("            return;", SWITCH + "            return;")), "behind the whole if": PLAIN[:-3] + "\n" + SWITCH + "}\n"}),
]


# ---------------------------------------------------------------- compile and compare

def run(texts, builds=(ip.B38, B52)):
    """{name: function text (with what stands ahead of it)} -> {name: [(the function's words or None, its listed locals)] or a message}"""
    def one(kv):
        out = []
        for b in builds:
            exe = b if isinstance(b, Path) else ip.CC / b / "mwccps2.exe"
            path, msg = ip.Tree({SRC: HEAD + kv[1] + TAIL}).compile(SRC, ("-g",), exe)
            if not path.exists():
                return kv[0], msg[-160:]
            out.append((line_check.Obj(path), pp.locals_of(path).get(FN, [])))
            path.unlink()
        return kv[0], out
    return collections.OrderedDict(ip.many(one, texts.items()))


def off(obj, words):
    """How far the function is from these words: 0, a count of words, or a length."""
    if FN not in obj.funcs:
        return "missing"
    if obj.same_code(FN, words):
        return "0"
    sec, at, size = obj.funcs[FN]
    n = size // 4
    return f"{n} words" if size != len(words) else "other words"


def part_image():
    """What .symtab, .line and .debug say."""
    base = ip.Base.get()
    lo, words, _ = base.file(SRC)[FN]
    unit = next(u for p, u in base.dump.files.items() if p.replace("\\", "/").endswith(SRC.removeprefix("src")))
    die, lines = next((d, n) for d, n in dd.functions(base.dump, unit) if d.name() == FN)
    at = collections.OrderedDict()
    for n, a in lines:
        if n:
            at.setdefault(n, a - lo)
    have, last = sorted(at), max(at)


    def names_of(d):
        return [x for k in d.kids for x in ([k.name()] if k.tag == dd.LOCAL_VAR else names_of(k))]
    load = max(n for n in have if at[n] <= 0xE0 and n < last and at[n] > 0xD0)
    return [Row(FN, "length", f"{len(words) // 4} words", "fact"), Row("locals", ".debug, in order", ", ".join(names_of(die)), "fact"),
            Row("the second call", ".line", f"line {load}, with the load of spots[0] at +e0", "fact"),
            Row("the last test, its return, the end", ".line", ", ".join(f"line {n} at +{at[n]:x}" for n in have if n > load), "fact"),
            Row("lines without code", ".line", ", ".join(f"{a + 1} to {b - 1}" for a, b in zip(have, have[1:]) if a >= load and b - a > 1), "fact")]


# What is read in the optimiser. (address, the bytes there, what they do)
READ = [
    (0x525F28, "8910", "label chaining: a jump to an emptied block now goes to the label behind it"),
    (0x525F2A, "30c0", "and the pass answers: nothing changed"),
    (0x4D4A5E, "08c3", "the clean-up loop collects the passes' answers"),
    (0x4D4B45, "84db", "and stops when all said: nothing changed"),
]
# The same pass, but it answers for that change: the two jumps for `no such label` go to the plain return.
ANSWER = {0x525F23: (0x06, 0x13), 0x525F27: (0x02, 0x0F), 0x525F2A: (0x30, 0xB0), 0x525F2B: (0xC0, 0x01)}


def part_compiler():
    b = bytearray(ip.EXE.b)
    rows = [Row(f"0x{a:x}", "its code", says, "read" if b[ip.EXE.off(a):ip.EXE.off(a) + len(h) // 2].hex() == h else "UNTESTED") for a, h, says in READ]
    makers = [r for r in pp.part_makers() if r.item == "0x531b60"]
    rows += [Row(r.item, r.test, "CommonSubs: a value read twice gets a variable, set at its first computation", r.verdict) for r in makers]
    for a, (old, new) in ANSWER.items():
        if b[ip.EXE.off(a)] != old:
            return rows + [Row(f"0x{a:x}", "its code", "another", "UNTESTED")]
        b[ip.EXE.off(a)] = new
    d = ip.WORK / "answers"
    shutil.copytree(ip.CC / ip.B38, d)
    (d / "mwccps2.exe").write_bytes(b)
    words = ip.Base.get().file(SRC)[FN][1]
    texts = {"the plain text": PLAIN, "the landed text": after(SWITCH), "an if, a switch, a sum": KINDS[-2][2]["a die in an if and one in the switch"]}
    got = run(texts, (ip.B38, d / "mwccps2.exe"))
    for k, v in got.items():
        if isinstance(v, str):
            rows.append(Row(k, "a compiler whose chaining answers", v, "UNTESTED"))
            continue
        say = [off(o, words) for o, _ in v]
        good = say[1] != "0" and (say[0] == "0") == (k != "the plain text")
        rows.append(Row(k, "the compiler; the same with a chaining that answers", f"{say[0]}; {say[1]}".replace("0;", "equal;"), "as predicted" if good else "OPEN"))
    return rows


def judge(v, words, land):
    """(what one form gives, whether it fits)"""
    if isinstance(v, str):
        return "ERROR: " + v, False
    say = off(v[0][0], words)
    more = [x for x in v[0][1] if x not in land[0][1]]
    if say != "0":
        return say, False
    s, a, n = land[1][0].funcs[FN][0], *land[1][0].funcs[FN][1:]
    if not v[1][0].same_code(FN, s["bytes"][a:a + n]):
        return "equal, not under 3.0b52", False
    return (f"equal, but lists {', '.join(more)}", False) if more else ("EQUAL", True)


def part_kinds():
    words = ip.Base.get().file(SRC)[FN][1]
    texts = collections.OrderedDict(((c, k), t) for c, _, forms in KINDS for k, t in forms.items())
    got = run({**texts, "land": after(SWITCH)})
    land, rows = got.pop("land"), []
    if isinstance(land, str):
        return [Row(SRC, "compile", land, "UNTESTED")]
    for c, needs, forms in KINDS:
        says, fits, bad = collections.OrderedDict(), 0, False
        for k in forms:
            s, fit = judge(got[c, k], words, land)
            says.setdefault(s, []).append(k)
            fits, bad = fits + fit, bad or s.startswith(("ERROR", "missing"))
        verdict = "UNTESTED" if bad else ("fits, needs: " + needs if needs else "OPEN") if fits else "no"
        rows.append(Row(c, f"{len(forms)} forms, 2 builds", "; ".join(f"{s}: {', '.join(k)}" for s, k in says.items()), verdict))
    return rows


def part_file():
    """The landed text whole, and with each piece of the switch taken out."""
    base = ip.Base.get().file(SRC)
    path, msg = ip.Tree().compile(SRC, ("-g",))
    if not path.exists():
        return [Row(SRC, "compile", msg[-160:], "UNTESTED")]
    obj, n = line_check.Obj(path), 0
    path.unlink()
    n = sum(f in obj.funcs and obj.same_code(f, base[f][1]) for f in base)
    rows = [Row("as landed", "the file's functions", f"{n} of {len(base)} equal the image", "equal" if n == len(base) else "OPEN")]
    body = TWICE
    cut = collections.OrderedDict([
        ("no switch", PLAIN), ("an if for the switch", after(f"if (spots0 - spots1 == 0) {{ {body.replace('{ break; }', '{ }')} }}")),
        ("a case without the if", after("switch (spots0 - spots1) { case 0: break; }")),
        ("an if without the break", after(f"switch (spots0 - spots1) {{ case 0: {body.replace('{ break; }', '{ }')} }}")),
        ("the player read once", after(f"switch (spots0 - spots1) {{ case 0: if ({NOW} == SGH_PLAYER_1) {{ break; }} }}")),
        ("without spots0", after(f"switch (spots1) {{ case 0: {body} }}")), ("without spots1", after(f"switch (spots0) {{ case 0: {body} }}"))])
    for k, v in run(cut, (ip.B38,)).items():
        say = v if isinstance(v, str) else off(v[0][0], base[FN][1])
        rows.append(Row(k, FN, say, "UNTESTED" if isinstance(v, str) else "OPEN" if say == "0" else "breaks"))
    return rows


# ---------------------------------------------------------------- output

def main(argv):
    write, check = "--write" in argv, "--check" in argv
    parts = [a for a in argv if not a.startswith("-")] or list(PARTS)
    if set(parts) - set(PARTS) or ((write or check) and len(parts) < len(PARTS)):
        sys.exit(__doc__)
    if ip.hashlib.sha1(ip.EXE.b).hexdigest() != ip.COMPILER:
        sys.exit(f"sghmode_proof: {ip.EXE.path} is not the compiler this was read from")
    (ip.WORK / "tree").mkdir(parents=True)
    try:
        got = {p: globals()["part_" + p]() for p in parts}
    finally:
        shutil.rmtree(ip.WORK)
    old = text = DOC.read_text() if write or check else ""
    for p, rows in got.items():
        print(f"== {p}: {ip.count(rows)}")
        if not (write or check):
            for r in rows:
                print("  " + " | ".join(map(ip.cell, r)))
        text = re.sub(rf"(<!-- {p} -->\n).*?(<!-- /{p} -->)", lambda m: m[1] + ip.count(rows) + "\n\n" + ip.table(rows) + "\n" + m[2], text, flags=re.S)
    if write:
        DOC.write_text(text)
    bad = sum(r.verdict in ("UNTESTED", "OPEN") for v in got.values() for r in v)
    if check and text != old:
        print("sghmode_proof: docs/SGHMODE_PROOF.md does not say what this run gives")
        bad += 1
    print("sghmode_proof: " + ("OK" if not bad else f"{bad} rows fail"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
