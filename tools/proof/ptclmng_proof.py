#!/usr/bin/env python3
"""ptclmng_proof.py: which texts form an object's address ahead of a loop, for the five uses in PtclMng.c?

    ptclmng_proof.py [part ...]     run the parts (default: all), print one verdict per row
    ptclmng_proof.py --write        run all and fill the tables of docs/PTCLMNG_PROOF.md
    ptclmng_proof.py --check        run all and fail when the tables of the document differ

Parts: image, makers, classes, file.

The compiler is read and run as in inline_proof.py, pinned by its SHA-1. The
fact watched is where MRX1's address is formed (IN PLACE, or AHEAD of the
function's first loop) and whether the text adds a name to the locals `.debug`
lists. FITS is what the image shows: ahead, and nothing listed. Every form says
what it needs beside the plain argument; a form that fits and needs nothing
is OPEN, and OPEN fails the run, as does a maker of temporaries that has no
reading here (UNTESTED).
"""
from __future__ import annotations

import collections
import re
import shutil
import struct
import sys
from pathlib import Path

sys.path[:0] = [str(Path(__file__).resolve().parent), str(Path(__file__).resolve().parent.parent)]
import debug_dump as dd  # noqa: E402
import inline_proof as ip  # noqa: E402
import line_check  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402

DOC = ip.ROOT / "docs/PTCLMNG_PROOF.md"
SRC = "src/Seimei/src/sfx/PtclMng.c"
B52 = "mwcps2-3.0b52-030722"
Row = ip.Row
FIVE = ("__SFX_ActDefault", "__SFX_ActSprite", "__SFX_ActConnectedSprite", "__SFX_ActAnimSprite", "__SFX_ActAnimSprite2")
TWO = ("__SFX_ActSprite2", "__SFX_ActTracer")
CAST = "(sceVu0FVECTOR *)(int)MRX1"
TOP = "        if (!p_ptcl_top)\n"
PARTS = ("image", "makers", "classes", "file")


# ---------------------------------------------------------------- what an object says

def locals_of(path):
    """{function: [names of its parameters and locals, as .debug lists them]}. An object has a .debug section a function,
    and its sibling references are not linked yet: the entries are read one after the other, a function's follow it."""
    with open(path, "rb") as f:
        parts = [s.data() for s in ELFFile(f).iter_sections() if s.name == ".debug"]
    out, now = {}, None
    for data in parts:
        d, pos = dd.Dump.__new__(dd.Dump), 0
        d.debug, d.raw = data, collections.Counter()
        while pos + 4 <= len(data):
            size = struct.unpack_from("<I", data, pos)[0]
            if size >= 8:
                tag, name = struct.unpack_from("<H", data, pos + 4)[0], d.attributes(pos + 6, pos + size).get(dd.A_NAME, "")
                if tag in (dd.SUB, dd.GLOBAL_SUB):
                    now = out.setdefault(name, [])
                elif tag in (dd.PARAM, dd.LOCAL_VAR) and now is not None:
                    now.append(name)
            pos += max(size, 4)
    return out


def first_loop(words):
    """Offset of the first instruction that a branch goes back to."""
    back = []
    for i, w in enumerate(words):
        if w >> 26 in (1, 4, 5, 6, 7, 20, 21, 22, 23):
            to = i + 1 + ((w & 0xFFFF) ^ 0x8000) - 0x8000
            if to <= i:
                back.append(4 * to)
    return min(back, default=None)


def address_of(path, name="MRX1"):
    """{function: (offsets where the high half of the object's address is loaded, offset of the first loop)}"""
    with open(path, "rb") as f:
        elf = ELFFile(f)
        secs, syms = list(elf.iter_sections()), list(elf.get_section_by_name(".symtab").iter_symbols())
        rel = collections.defaultdict(list)
        for s in secs:
            if s["sh_type"] == "SHT_REL":
                rel[s["sh_info"]] += [r["r_offset"] for r in s.iter_relocations()
                                      if r["r_info_type"] == 5 and syms[r["r_info_sym"]].name == name]
        out = {}
        for y in syms:
            if y["st_info"]["type"] == "STT_FUNC" and isinstance(y["st_shndx"], int):
                lo, n = y["st_value"], y["st_size"]
                words = [w for w, in struct.iter_unpack("<I", secs[y["st_shndx"]].data()[lo:lo + n])]
                out[y.name] = [a - lo for a in rel[y["st_shndx"]] if lo <= a < lo + n], first_loop(words)
    return out


# ---------------------------------------------------------------- parts

def part_image():
    """The seven uses in the image. The landed object's relocations say where the address is, once its code is the image's."""
    base, rows = ip.Base.get(), []
    path, msg = ip.Tree().compile(SRC, ("-g",))
    if not path.exists():
        return [Row(SRC, "compile", msg[-120:], "UNTESTED")]
    code, obj, at = base.file(SRC), line_check.Obj(path), address_of(path)
    path.unlink()
    unit = next(u for p, u in base.dump.files.items() if p.replace("\\", "/").endswith(SRC.removeprefix("src")))
    dies = {d.name(): (d, lines) for d, lines in dd.functions(base.dump, unit)}

    def pointers(die):
        """[locals, those that are a pointer to a number, a vector or nothing]"""
        n = [0, 0]
        for k in die.kids:
            if k.tag == dd.LOCAL_VAR:
                t = base.dump.decl(base.dump.typeof(k), "x")
                n = [n[0] + 1, n[1] + ("*" in t and "struct" not in t)]
            n = [a + b for a, b in zip(n, pointers(k))]
        return n
    for f in (*FIVE, *TWO):
        lo, words, _ = code[f]
        d, lines = dies[f]
        if f not in obj.funcs or not obj.same_code(f, words):
            rows.append(Row(f, "code of the landed text", "differs", "UNTESTED"))
            continue
        offs, loop = at[f]
        line = [max((a, n) for n, a in lines if n and a <= lo + o)[1] for o in offs]
        test = max((a, n) for n, a in lines if n and a <= lo + loop)[1]
        ahead = all(o < loop for o in offs)
        rows.append(Row(f, "address of MRX1", f"at +{', +'.join(f'{o:x}' for o in offs)}, line {', '.join(map(str, line))}; the first loop starts at +{loop:x}, line {test}; "
                        "{1} of {0} locals could hold it".format(*pointers(d)), "AHEAD" if ahead else "IN PLACE"))
    return rows


# The places that make a temporary `@N` (callers of 0x476ec0), by function. What each does was read; `classes` tests it.
PASSES = {
    0x4FE6E0: "linearising: a value inside one expression, beside it", 0x4FE7F0: "the same", 0x4FE8C0: "the same", 0x4FE980: "the same",
    0x4FEB40: "the same", 0x4FEC40: "the same", 0x4FED10: "the same", 0x4FEDE0: "the same", 0x5002B0: "the same",
    0x524230: "assignments put in series: beside the assignment", 0x524350: "the same",
    0x526840: "SCALARIZATION: one variable for each member of a local struct. The struct leaves the list: see `local struct`",
    0x52AFD0: "INVARIANT EXPRESSIONS: ahead of the loop, for an expression the filter 0x4d5320 takes",
    0x52D2B0: "unrolling: counts of the loop's control", 0x52D3D0: "the same", 0x52D5A0: "the same", 0x52D7B0: "the same",
    0x52F000: "the same", 0x52F4F0: "the same",
    0x531B60: "CommonSubs: an expression of the same filtered list, beside its first computation",
    0x533100: "SplitLifetimes: the second and later lives of a listed local. The local stays listed",
    0x533CA0: "regeneration: inside one expression", 0x535E60: "the same", 0x536920: "the same", 0x5369E0: "the same",
    0x537E50: "OptimizeNonRegAccesses: the value of an object in memory, loaded ahead of the loop. An address is a value only of a pointer variable: a load",
    0x538FE0: "strength reduction: address + counter, stepped in the loop. The image's temporary is never changed",
}


def part_makers():
    """The optimiser's makers of temporaries, by a scan of the compiler's calls; and the one list that three of them share."""
    b, lo, hi = ip.EXE.b, 0x401000, 0x53C000
    calls = collections.defaultdict(list)
    for a in range(lo, hi):
        o = ip.EXE.off(a)
        if b[o] == 0xE8:
            calls[a + 5 + struct.unpack_from("<i", b, o + 1)[0]].append(a)
    starts = sorted(t for t in calls if lo <= t < hi)
    import bisect
    owner = lambda a: starts[bisect.bisect_right(starts, a) - 1]  # noqa: E731
    found = collections.defaultdict(list)
    for a in calls[0x476EC0]:
        # The optimiser (Iro*.c) lies between these; the rest is the front end, which names temporaries of
        # its own (calls that return a struct, C++, exceptions, the asm statement) and moves nothing.
        if 0x4FE000 <= a < 0x516000 or 0x51A000 <= a < 0x53C000:
            f = max((p for p in PASSES if p <= a), default=0)
            found[f if f and a - f < 0xC00 and owner(a) <= a else owner(a)].append(a)
    rows = [Row(f"0x{f:x}", "makes a temporary at " + " ".join(f"0x{a:x}" for a in found.get(f, ())), PASSES.get(f, "not read"),
                "read" if f in PASSES and f in found else "UNTESTED") for f in sorted({*found, *PASSES})]
    fill = calls[0x51F3F0]
    rows.append(Row("the list of expressions (0x5b4144)", "calls of its one append, 0x51f3f0", " ".join(f"0x{a:x}" for a in fill),
                    "one" if len(fill) == 1 else "UNTESTED"))
    leaf = b[ip.EXE.off(0x43B990):ip.EXE.off(0x43B990) + 3]
    rows.append(Row("the filter's answer for a bare object (0x43b990)", "its code", "return 0" if leaf == b"\x30\xc0\xc3" else leaf.hex(),
                    "never" if leaf == b"\x30\xc0\xc3" else "UNTESTED"))
    return rows


PRE = """typedef float FV[4]; typedef FV FM[4]; typedef struct { float x, y, z, w; } VS; typedef struct { FV *p; float a; } BOX;
extern QUAL FM MRX1; extern FM M2; extern void rot(FM a, FM b, float c), use(FV *), rotv(FM a, volatile FM b, float c); extern int cond(int a); extern rotk();
extern FV *G; static FV *Unit(void) { FV *p = (FV *)MRX1; return p; } static FV *Unit0(void) { return (FV *)MRX1; } static FV *Pass(FV *p) { return p; }
static void Set(FV **pp) { *pp = (FV *)MRX1; } static FV *const CP = (FV *)MRX1; static FV *SP = (FV *)MRX1; enum { ZERO };
"""


def loop(body="rot(m, MRX1, v);", decl="", pre="", init="", tail="", cond="cond(i)"):
    return (f"void t(int n, float v)\n{{\n    int i; {decl}\n    FM m;\n\n    {pre}\n    for (i = 0{', ' + init if init else ''}; i < n; i++) {{\n"
            f"        if ({cond}) {{ {body} }}\n        {tail}\n    }}\n}}\n")


def arg(x, **k):
    return loop(f"rot(m, {x}, v);", **k)


def with_p(x, **k):
    return arg("p", decl="FV *p;", **{a: b.replace("$", x) for a, b in k.items()})


SWITCH = "switch (((int *)m)[0]) { case 0: break; case 1: break; }"
# (class, what it needs beside the plain argument, {form: text})
CLASSES = [
    ("plain text", "", {
        "MRX1": arg("MRX1"), "&MRX1[0]": arg("&MRX1[0]"), "*&MRX1": arg("*&MRX1"), "(FV *)&MRX1[0][0]": arg("(FV *)&MRX1[0][0]"),
        "(void *)": arg("(void *)MRX1"), "(char *)": arg("(FV *)(char *)MRX1"), "const FV *": arg("(FV *)(const FV *)MRX1"),
        "*(FM *)": arg("*(FM *)MRX1"), "a member of a struct at it": arg("(FV *)&((VS *)MRX1)->x"), "a function without a prototype": loop("rotk(m, MRX1, v);"),
        "no test round the call": arg("MRX1", cond="1")}),
    ("a zero the compiler sees at once", "", {
        "+ 0": arg("MRX1 + 0"), "enumerator": arg("MRX1 + ZERO"), "sizeof": arg("MRX1 + (sizeof(int) - 4)"), "i - i": arg("MRX1 + (i - i)"),
        "0 * i": arg("MRX1 + 0 * i"), "i & 0": arg("MRX1 + (i & 0)"), "?:": arg("MRX1 + (i ? 0 : 0)"), "(int)0.0f": arg("MRX1 + (int)0.0f")}),
    ("one variable zero", "", {"MRX1 + k": arg("MRX1 + k", decl="int k = 0;"), "&MRX1[k]": arg("&MRX1[k]", decl="int k = 0;"),
                               "&MRX1[k + j]": arg("&MRX1[k + j]", decl="int k = 0, j = 0;")}),
    ("OptimizeNonRegAccesses", "", {
        "a global pointer read": arg("G"), "a static pointer read": arg("SP"), "a static const pointer read": arg("CP"),
        "a static pointer in the function": arg("p", decl="static FV *const p = (FV *)MRX1;"),
        "a global set and read in the loop": loop("G = (FV *)MRX1; rot(m, G, v);"),
        "an element read": loop("m[0][0] += MRX1[0][0];", cond="n & i")}),
    ("a loop that calls nothing", "a loop without a call", {"address stored in a global": loop("m[0][0] += v; G = (FV *)MRX1;", cond="n & i")}),
    ("CommonSubs", "", {"two uses": arg("MRX1", tail="rot(m, MRX1, v);"), "two uses in one test": loop("rot(m, MRX1, v); rot(m, MRX1, v);"),
                        "three uses": loop("rot(m, MRX1, v); rot(m, MRX1, v); use(MRX1);"), "compared and used": loop("if (G != MRX1) rot(m, MRX1, v);")}),
    ("strength reduction", "a counter added to the address", {"MRX1 + i": arg("MRX1 + i"), "&MRX1[i]": arg("&MRX1[i]"), "an index stepped by n": arg("MRX1 + k", decl="int k = 0;", tail="k += n;")}),
    ("SplitLifetimes, a listed pointer", "variable", {
        "p in the for": with_p("MRX1", init="p = $"), "p before the for": with_p("MRX1", pre="p = $;"),
        "p with two lives": with_p("MRX1", pre="p = M2; use(p); p = $;"), "p used again after": with_p("MRX1", init="p = $", tail="").replace("    }\n}\n", "    }\n    p = M2; use(p);\n}\n"),
        "p set through its address": with_p("MRX1", init="Set(&p)")}),
    ("an expanded helper", "", {"Unit(), a local": arg("Unit()"), "Unit0(), none": arg("Unit0()"), "a parameter": arg("Pass(MRX1)")}),
    ("a pointer from a helper", "variable", {"p = Unit()": with_p("Unit()", init="p = $"), "p = Unit0()": with_p("Unit0()", init="p = $"),
                                             "p = Unit0(), emptied switch": loop("rot(m, p, v); " + SWITCH, decl="FV *p;", init="p = Unit0()"), "p = MRX1, emptied switch": loop("rot(m, p, v); " + SWITCH, decl="FV *p;", init="p = MRX1")}),
    ("a pointer from a helper with a local, and an emptied switch", "variable, helper, switch", {"p = Unit()": loop("rot(m, p, v); " + SWITCH, decl="FV *p;", init="p = Unit()")}),
    ("a local struct in the loop", "", {"set beside the call": loop("BOX b; b.p = MRX1; rot(m, b.p, v);")}),
    ("a local struct set ahead of the loop", "variable, type", {
        "one member, in the for": arg("b.p", decl="struct { FV *p; } b;", init="b.p = MRX1"), "one member, before the for": arg("b.p", decl="struct { FV *p; } b;", pre="b.p = MRX1;"),
        "two members": arg("b.p", decl="BOX b;", init="b.p = MRX1"), "an array of one": arg("b[0]", decl="FV *b[1];", pre="b[0] = MRX1;")}),
    ("two variable zeros", "variable", {"&MRX1[k][j]": arg("(FV *)&MRX1[k][j]", decl="int k = 0, j = 0;")}),
    ("a variable zero on a cast pointer", "variable", {"(VS *)MRX1 + k": arg("(FV *)((VS *)MRX1 + k)", decl="int k = 0;"), "difference of equal pointers": loop("{ FV *q = m; rot(m, MRX1 + (q - m), v); }")}),
    ("an integer conversion", "conversion", {"(int)": arg("(FV *)(int)MRX1"), "(unsigned int)": arg("(FV *)(unsigned int)MRX1"),
                                             "(long)": arg("(FV *)(long)MRX1"), "& 0xffffffff": arg("(FV *)((unsigned int)MRX1 & 0xffffffff)")}),
    ("an implicit conversion", "", {"int k = MRX1": arg("(FV *)k", decl="int k = MRX1;"), "a parameter of type int": arg("H(MRX1)").replace("void t(", "static FV *H(int a) { return (FV *)a; }\nvoid t(", 1)}),
]
VOLATILE = {"MRX1": arg("MRX1"), "&MRX1[0]": arg("&MRX1[0]"), "MRX1 + 0": arg("MRX1 + 0"), "(FV *)MRX1": arg("(FV *)MRX1"), "(FV *)&MRX1[0]": arg("(FV *)&MRX1[0]"),
            "(FV *)(MRX1 + 0)": arg("(FV *)(MRX1 + 0)"), "(FV *)&MRX1[k]": arg("(FV *)&MRX1[k]", decl="int k = 0;"), "a volatile parameter": loop("rotv(m, MRX1, v);"),
            "a volatile parameter, + 0": loop("rotv(m, MRX1 + 0, v);"), "Unit()": arg("Unit()")}


def small(text, build, qual=""):
    """(verdict of one small source, names it lists beside i, n, v, m) or the compiler's refusal."""
    d = ip.Path(ip.tempfile.mkdtemp(dir=ip.WORK / "small"))
    try:
        (d / "m.c").write_text(PRE.replace("QUAL", qual) + text)
        r = ip.subprocess.run([str(ip.CC / "wibo"), str(ip.CC / build / "mwccps2.exe"), "-c", *ip.ROW, "-g", "-I-", "-cwd", "source", "-o", "m.o", "m.c"],
                              cwd=d, capture_output=True, text=True, errors="replace", timeout=60, env={**ip.os.environ, "MWCIncludes": "."})
        if not (d / "m.o").exists():
            why = " ".join((r.stdout + r.stderr).replace("#", " ").split())
            return "REFUSED" if "illegal implicit conversion" in why else "ERROR: " + why[-160:]
        offs, start = address_of(d / "m.o")["t"]
        extra = sorted(set(locals_of(d / "m.o")["t"]) - set("invm"))
    finally:
        shutil.rmtree(d)
    if not offs:
        return "A LOAD"
    if not any(o < start for o in offs):
        return "IN PLACE"
    return f"AHEAD, listed ({', '.join(extra)})" if extra else "FITS"


def part_classes():
    jobs = [(c, needs, k, t, "") for c, needs, forms in CLASSES for k, t in forms.items()]
    jobs += [("MRX1 declared volatile", "", k, t, "volatile") for k, t in VOLATILE.items()]
    got = ip.many(lambda j: [small(j[3], b, j[4]) for b in (ip.B38, B52)], jobs)
    by, rows = collections.OrderedDict(), []
    for (c, needs, k, _, _), (a, b) in zip(jobs, got):
        by.setdefault((c, needs), []).append((k, a, b))
    for (c, needs), forms in by.items():
        says = collections.OrderedDict()
        for k, a, b in forms:
            says.setdefault(a if a == b else f"{a} (3.0b52: {b})", []).append(k)
        flat = [x for _, a, b in forms for x in (a, b)]
        if any(x.startswith("ERROR") for x in flat):
            verdict = "UNTESTED"
        elif "FITS" in flat:
            verdict = f"fits, needs: {needs}" if needs else "OPEN"
        else:
            verdict = "no"
        rows.append(Row(c, f"{len(forms)} forms, 2 builds", "; ".join(f"{v}: {', '.join(k)}" for v, k in says.items()), verdict))
    return rows


# ---------------------------------------------------------------- the file

def body(text, fn):
    m = [m for m in re.finditer(rf"(?m)^static void {fn}\([^;{{]*\)\n\{{\n", text)][-1]
    return m.end(), text.index("\n}\n", m.end())


def variants(text):
    """{name: text}: the landed file with its five uses written another way."""
    def each(use, decl="", init="", tail="", only=FIVE, head="", top=""):
        t = text
        for f in only:
            lo, hi = body(t, f)
            b = t[lo:hi].replace(CAST, use)
            if init:
                b = re.sub(r"(?m)^(    for \(\w+ = 0)", rf"\1, {init}", b, count=1)
            if decl:
                b = f"    {decl}\n" + b if "= " in decl else re.sub(r"\n\n", f"\n    {decl}\n\n", b, count=1)
            if tail and f != FIVE[0]:
                b = b.replace("        ptcl_num++;\n", f"        ptcl_num++;\n        {tail}\n", 1)
            if top:
                assert b.count(TOP) == 1, f
                b = b.replace(TOP, f"        {top}{TOP.strip()}\n")
            t = t[:lo] + b + t[hi:]
        at = body(t, "__SFX_InitDefault")[0]
        at = t.rindex("\n\n", 0, at) + 2
        return t[:at] + head + t[at:]
    out = collections.OrderedDict()
    out["as landed"] = text
    for f in FIVE:
        out[f"plain MRX1 in {f} alone"] = each("MRX1", only=(f,))
    out["plain MRX1 in the five"] = each("MRX1")
    t = text
    for f, use in zip(TWO, ("RotMatrixY(mrx, ", "RotMatrixZ(mrx, ")):
        lo, hi = body(text, f)
        assert use + "MRX1" in text[lo:hi], f
        out[f"the conversion in {f} too"] = t[:lo] + t[lo:hi].replace(use + "MRX1", use + CAST) + t[hi:]
    out["(unsigned int)"] = each(CAST.replace("(int)", "(unsigned int)"))
    out["a macro for the converted name"] = each("UNIT_MATRIX", head=f"#define UNIT_MATRIX ({CAST})\n")
    out["p_unit = MRX1 in the for"] = each("p_unit", "sceVu0FVECTOR *p_unit;", "p_unit = MRX1")
    get = "static sceVu0FVECTOR *Unit(void)\n{\n    sceVu0FVECTOR *p = MRX1;\n    return p;\n}\n\n"
    out["p_unit = Unit() in the for"] = each("p_unit", "sceVu0FVECTOR *p_unit;", "p_unit = Unit()", head=get)
    out["p_unit = Unit() in the for, an emptied switch in four"] = each(
        "p_unit", "sceVu0FVECTOR *p_unit;", "p_unit = Unit()", "switch (p_ptcl->cnt) { case 0: break; }", head=get)
    out["plain MRX1 in the five, an else after the loop's continue"] = each("MRX1", top="else ")
    out["p_unit = Unit() in the for, an else after the loop's continue"] = each("p_unit", "sceVu0FVECTOR *p_unit;", "p_unit = Unit()", head=get, top="else ")
    out["p_unit = Unit() in the for, if () continue; else if () continue; in four"] = each(
        "p_unit", "sceVu0FVECTOR *p_unit;", "p_unit = Unit()", "if (p_ptcl->cnt == 77) continue; else if (p_ptcl->cnt == 78) continue;", head=get)
    out["a local struct set in the for"] = each("unit.p", "struct { sceVu0FVECTOR *p; } unit;", "unit.p = MRX1")
    out["&MRX1[row][col], both 0"] = each("(sceVu0FVECTOR *)&MRX1[row][col]", "int row = 0, col = 0;")
    return out


def part_file():
    base = ip.Base.get().file(SRC)
    texts = variants((ip.ROOT / SRC).read_text(encoding="latin-1"))

    def one(kv):
        out = []
        for build in (ip.B38, B52):
            path, msg = ip.Tree({SRC: kv[1]}).compile(SRC, ("-g",), ip.CC / build / "mwccps2.exe")
            if not path.exists():
                return kv[0], msg[-160:]
            out.append((line_check.Obj(path), locals_of(path)))
            path.unlink()
        return kv[0], out
    got = collections.OrderedDict(ip.many(one, texts.items()))
    land = got["as landed"]
    if isinstance(land, str):
        return [Row(SRC, "compile", land, "UNTESTED")]
    late = {f: land[1][0].funcs[f] for f in base}
    late = {f: s["bytes"][a:a + n] for f, (s, a, n) in late.items()}
    rows = []
    for k, v in got.items():
        if isinstance(v, str):
            rows.append(Row(k, "compile", v, "UNTESTED"))
            continue
        bad = [f for f in base if f not in v[0][0].funcs or not v[0][0].same_code(f, base[f][1])]
        new = [f for f in base if f not in v[1][0].funcs or not v[1][0].same_code(f, late[f])]
        more = sorted({x for f in base for x in v[0][1].get(f, ()) if x not in land[0][1].get(f, ())})
        same = not bad and not new and not more
        text = f"{len(base) - len(bad)} of {len(base)} functions equal the image" + (f", not {', '.join(bad)}" if bad else "")
        text += f"; 3.0b52: {len(base) - len(new)} as the landed text" + (f"; adds to .debug: {', '.join(more)}" if more else "")
        breaks = "breaks" if bad else "adds a listed local" if more else "breaks 3.0b52"
        rows.append(Row(k, f"{len(base)} functions, 2 builds", text, "equal" if same else breaks))
    if rows[0].verdict != "equal" or any(r.verdict == "equal" for r in rows if r.item.startswith("plain")):
        rows.append(Row("the landed text", "equal, and each conversion needed", "not so", "OPEN"))
    return rows


# ---------------------------------------------------------------- output

def main(argv):
    write, check = "--write" in argv, "--check" in argv
    parts = [a for a in argv if not a.startswith("-")] or list(PARTS)
    if set(parts) - set(PARTS) or ((write or check) and len(parts) < len(PARTS)):
        sys.exit(__doc__)
    if ip.hashlib.sha1(ip.EXE.b).hexdigest() != ip.COMPILER:
        sys.exit(f"ptclmng_proof: {ip.EXE.path} is not the compiler this was read from")
    for d in ("small", "tree"):
        (ip.WORK / d).mkdir(parents=True)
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
        print("ptclmng_proof: docs/PTCLMNG_PROOF.md does not say what this run gives")
        bad += 1
    print("ptclmng_proof: " + ("OK" if not bad else f"{bad} rows fail"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
