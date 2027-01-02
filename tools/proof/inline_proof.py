#!/usr/bin/env python3
"""inline_proof.py: is the keyword `inline` the only way to what the image shows?

    inline_proof.py [part ...]     run the parts (default: all), print one verdict per row
    inline_proof.py --write        run all and fill the tables of docs/INLINE_PROOF.md
    inline_proof.py --check        run all and fail when the tables of the document differ

Parts: image, binary, pragmas, keywords, options, structures, builds, linker, files, alpha, hit, typed, minimal.

Every inventory is read from the compiler (pinned by SHA-1), from its -help or
from the image, never typed here. What is typed here is how an item with an
argument is tried; an item of an inventory without a test is a row UNTESTED,
and any such row fails the run. The sources are the tree's: the C files that
config/flags.aug2.txt compiles with the game's row. Scratch: build/proof/.

Two facts are watched. (i) EXPANSION: in the small source below the compiler's
automatic inliner leaves M (28 instructions of asm, 3 operands) and S (20
statements) as calls; a row shows M or S when they are expanded. (ii) BINDING:
h, called through a table, is GLOBAL and its string is `@<n>`; a row shows B13
when h gets symbol binding 13, STR when the string is `@STRING@h...`.

A third stands in the tables of the game's sources, column "Types in `.debug`":
a plain function lists the record and array types of the parameters and locals
it uses in its file's debug information even when every call is expanded, one
with the keyword lists none. So a type that a form adds and the image's list
lacks says the function was not written in that form (`type_witness`). Part
alpha rests on it alone: the bytes of case E are the same without the keyword.

The image is `aug2`'s, but for part hit (case F), whose bytes are `jpn`'s, and
part typed (cases G and H), which reads all five: it needs build/<slug>/ of every
target, as tools/build.sh gate-all leaves them.
"""
from __future__ import annotations

import collections
import functools
import hashlib
import itertools
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from elftools.elf.elffile import ELFFile  # noqa: E402

import counter_check  # noqa: E402
import debug_dump as dd  # noqa: E402
import file_report  # noqa: E402
import kuon_version  # noqa: E402
import line_check  # noqa: E402
import version_text  # noqa: E402
from kuon_elf import read_link_order  # noqa: E402
from gen_ninja import read_flags  # noqa: E402

ROOT = Path(kuon_version.ROOT)
WORK, DOC = ROOT / f"build/proof/{os.getpid()}", ROOT / "docs/INLINE_PROOF.md"
B38 = "mwcps2-3.0b38-030307"
PATHS = dict(kuon_version.paths())
FLAGS = read_flags(PATHS["flags"])


def row_of(src):
    """(compiler, flags) of a source's row without `-g`, which adds debug sections and changes no code."""
    word, flags = next(f for p, f in FLAGS if src.startswith(p))
    return word, [f for f in shlex.split(flags) if f != "-g"]


GAME_ROW = row_of("Seimei/x")
ROW = GAME_ROW[1]
CC = ROOT / "tools/cc"
PARTS = ("image", "binary", "pragmas", "keywords", "options", "structures", "builds", "linker", "files", "alpha", "hit", "typed", "minimal")
Row = collections.namedtuple("Row", "item test result verdict types", defaults=("",))
KEYWORD = re.compile(r"(?m)^[^/*#]*\b(?:__)?inline(?:__)?\b")


def many(f, items, n=max(2, (os.cpu_count() or 4) - 1)):
    with ThreadPoolExecutor(n) as ex:
        return list(ex.map(f, items))


# ---------------------------------------------------------------- the small source

def product():
    """The 28 instructions of the 4x4 product, as the VU manual's column form gives them."""
    m = [f"lqc2 $vf{i + 1}, 0x{i}0(%1)" for i in range(4)] + [f"lqc2 $vf{22 + i}, 0x{i}0(%2)" for i in range(4)]
    for i in range(22, 26):
        m += [f"vmulax.xyzw ACC, $vf1, $vf{i}x", f"vmadday.xyzw ACC, $vf2, $vf{i}y",
              f"vmaddaz.xyzw ACC, $vf3, $vf{i}z", f"vmaddw.xyzw $vf{i}, $vf4, $vf{i}w"]
    return m + [f"sqc2 $vf{22 + i}, 0x{i}0(%0)" for i in range(4)]


MUL = product()
ASM = 'asm("' + "\\n".join(MUL) + '" : : "r"(o), "r"(a), "r"(b));'
M, S = "void M(float *o, float *a, float *b)", "void S(int *o)"
MB, SB = "{ " + ASM + " }", "{ " + " ".join(f"o[{i}] = k({i});" for i in range(20)) + " }"
H, HB = "void h(int a)", '{ p("text"); k(a); }'
DECL = "extern int k(int), j(int); extern void p(const char *); extern int I;\n"
USE = "void u(float *x, int *y) { M(x, x, x); S(y); M(x, x, x); S(y); }\n"
TAB = "void (*tab[2])(int) = {h, h};\nvoid v(void) { tab[I](1); }\n"


def source(m="static " + M + " " + MB, s="static " + S + " " + SB, h=H + " " + HB, top="", mid="", end="", use=USE, tab=TAB):
    return f"{top}{DECL}{m}\n{s}\n{h}\n{mid}{use}{tab}{end}"


class Obj:
    """What one compile gave: .ok, .msg, .funcs {name: (binding, code)}, .calls, .strings, .language."""

    def __init__(self, path, msg=""):
        self.ok, self.msg = path is not None and path.exists(), msg
        self.funcs, self.calls, self.strings, self.binds, self.language, self.place = {}, {}, [], {}, set(), {}
        self.ok = self.ok and path.read_bytes()[:4] == b"\x7fELF"
        if not self.ok:
            return
        with open(path, "rb") as f:
            elf = ELFFile(f)
            table = elf.get_section_by_name(".symtab")
            if table is None:
                self.ok = False
                return
            secs, syms = list(elf.iter_sections()), list(table.iter_symbols())
            rel = collections.defaultdict(dict)
            for s in secs:
                if s["sh_type"] in ("SHT_REL", "SHT_RELA"):
                    for r in s.iter_relocations():
                        rel[s["sh_info"]][r["r_offset"]] = syms[r["r_info_sym"]].name
            for s in syms:
                self.binds[s.name] = s["st_info"]["bind"][4:]
                if s.name.startswith("@STRING@"):
                    self.strings.append(s.name)
                if s["st_info"]["type"] == "STT_FUNC" and isinstance(s["st_shndx"], int):
                    i, lo, n = s["st_shndx"], s["st_value"], s["st_size"]
                    code = secs[i].data()[lo:lo + n]
                    self.funcs[s.name], self.place[s.name] = (s["st_info"]["bind"][4:], code), (i, lo)
                    self.calls[s.name] = [x for a, x in rel[i].items() if lo <= a < lo + n]  # a call or an address
            for s in secs:
                if s.name == ".debug":
                    d = dd.Dump.__new__(dd.Dump)
                    d.debug, d.raw, d.at = s.data(), collections.Counter(), {}
                    self.language |= {u.at.get(dd.A_LANGUAGE) for u in d.tree()}


def small(text, extra=(), files=(), build=B38, ext="c", row=None, exe=None, pre=(), first=()):
    """Compile a small source (and its headers) in a directory of its own."""
    t = Path(tempfile.mkdtemp(dir=WORK / "small"))
    try:
        (t / f"m.{ext}").write_text(text)
        for n, x in dict(files).items():
            (t / n).write_text(x)
        exe = exe or CC / build / "mwccps2.exe"
        env = {**os.environ, "MWCIncludes": "."}
        run = lambda a: subprocess.run([str(CC / "wibo"), str(exe), *a], cwd=t, env=env, capture_output=True,  # noqa: E731
                                       text=True, errors="replace", timeout=60)
        for a in pre:
            run([*(row or ROW), "-I-", *a])
        out = ("-o", "m.o") if not first else ()
        r = run(["-c", *(row or ROW), "-I-", "-cwd", "source", *extra, *out, *first, f"m.{ext}"])
        return Obj(t / "m.o", " ".join((r.stdout + r.stderr).split()))
    except subprocess.TimeoutExpired:
        return Obj(None, "no end")
    finally:
        shutil.rmtree(t)


def named(d, n):
    """An entry of a C or a mangled C++ name."""
    return next((v for k, v in d.items() if k == n or k.startswith(n + "__")), None)


def seen(o):
    """The marks of one object: the set of M, S, B13, STR; None when the compiler refused."""
    if not o.ok:
        return None
    out = {"B13"} if any(v[0] == "LOPROC" for k, v in o.funcs.items() if re.match(r"h\b|h__", k)) else set()
    out |= {"STR"} if o.strings else set()
    code, calls = named(o.funcs, "u"), named(o.calls, "u")
    if code:  # what M and S do, found in u itself: lqc2 (or the call of j), the call of k
        if any(w[0] >> 26 == 0x36 for w in struct.iter_unpack("<I", code[1])) or any(re.match(r"j(__|$)", c) for c in calls):
            out.add("M")
        if any(re.match(r"k(__|$)", c) for c in calls):
            out.add("S")
    return out


def island(sig, body, n=1):
    """A definition in the body of a class, in the middle of a C file: C++ makes such a function inline by itself."""
    return f"{sig};\n#pragma cplusplus on\nextern \"C\" {{\nclass C{n} {{\n    friend {sig}\n{body}\n}};\n}}\n#pragma cplusplus off\n"


NOASM = "static " + M + " { *o = *a; " + "j(2); " * 28 + "}"


def attempt(make):
    """One trial; where a setting refuses the asm, the same with M in C (then M says what S says)."""
    marks = seen(make("static " + M + " " + MB))
    return marks if marks is not None else seen(make(NOASM))


def summary(item, trials):
    """trials: [(where, marks or None)] -> Row. A trial's marks are compared with the plain source: none."""
    hit, refused = collections.defaultdict(list), 0
    for where, marks in trials:
        if marks is None:
            refused += 1
        for x in marks or ():
            hit[x].append(where)
    n = len(trials)
    if not n:
        return Row(item, "none", "", "UNTESTED")
    few = lambda v: ", ".join(v[:8]) + (f" and {len(v) - 8} more" if len(v) > 8 else "")  # noqa: E731
    text = "; ".join(f"{k}: {few(list(dict.fromkeys(v)))}" for k, v in sorted(hit.items()))
    kinds = [w for w, on in (("EXPANDS", {"M", "S"} & set(hit)), ("BINDS", {"B13", "STR"} & set(hit))) if on]
    return Row(item, f"{n} compiles" + (f", {refused} without an object" if refused else ""), text or "-",
               " ".join(kinds) or ("no effect" if refused < n else "no object"))


# ---------------------------------------------------------------- the compiler's own inventories

class Exe:
    """mwccps2.exe 3.0b38: sections, strings and tables."""
    TEXT, RDATA, DATA = (0x401000, 0x400), (0x53E000, 0x13C800), (0x540000, 0x13CC00)

    def __init__(self):
        self.path = CC / B38 / "mwccps2.exe"
        self.b = self.path.read_bytes()

    def off(self, v):
        va, o = self.TEXT if v < 0x53E000 else self.RDATA if v < 0x540000 else self.DATA
        return v - va + o

    def text(self, v):
        if not 0x53E000 <= v < 0x573E20:
            return None
        o = self.off(v)
        t = self.b[o:self.b.find(b"\0", o)]
        return t.decode() if 0 < len(t) < 48 and all(32 < c < 127 for c in t) and self.b[o - 1] == 0 else None

    def loaded(self, lo, hi):
        """Strings whose addresses the code from lo to hi loads."""
        out = []
        for a in range(lo, hi):
            if self.b[self.off(a) - 1] in (0x68, *range(0xB8, 0xC0), 0x06, 0x07):
                t = self.text(struct.unpack_from("<I", self.b, self.off(a))[0])
                if t and t not in out and not t.endswith(".c"):
                    out.append(t)
        return out

    def switches(self):
        """The on/off pragmas: a table of (name, id), 6 bytes each, which `__option` reads too."""
        out, v = [], 0x55C108
        while (t := self.text(struct.unpack_from("<I", self.b, self.off(v))[0])):
            out.append(t)
            v += 6
        return out

    def keywords(self):
        i = self.b.index(b"CPrepTokenizer.c\0")
        return [t.decode() for t in re.split(rb"\0+", self.b[i:self.b.index(b"__int128\0", i) + 8])[1:]]

    def intrinsics(self):
        return sorted({t.decode() for t in re.findall(rb"__I_\w+", self.b)})


EXE = Exe()


# ---------------------------------------------------------------- parts

@functools.cache
def image_symbols():
    with open(PATHS["baseelf"], "rb") as f:
        return [(s.name, s["st_info"]["type"][4:], s["st_info"]["bind"][4:], s["st_value"], s["st_size"])
                for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols()]


def part_image():
    """The witnesses in the image: every symbol with a binding that plain C does not give, every unit's language."""
    dump, own = Base.get().dump, {}
    for path, unit in dump.files.items():
        for d, _ in dd.functions(dump, unit):
            own[d.at[dd.A_LOW]] = path.replace("\\", "/").split("/")[-1]
    odd = collections.Counter()
    for n, kind, bind, lo, _ in image_symbols():
        if bind not in ("LOCAL", "GLOBAL", "WEAK") or n.startswith("@STRING"):
            odd[f"{bind} {kind} " + (f"in {own.get(lo)}" if kind == "FUNC" else n)] += 1
    rows = [Row(k, "symbol table", f"{v} symbols", "witness") for k, v in sorted(odd.items())]
    want = [0b110110 << 26] * 8 + [0b010010 << 26] * 16 + [0b111110 << 26] * 4
    for path, unit in sorted(dump.files.items()):
        hits = collections.Counter()
        for d, _ in dd.functions(dump, unit):
            lo, hi = d.at[dd.A_LOW], d.at[dd.A_HIGH]
            w = [x[0] >> 26 << 26 for x in struct.iter_unpack("<I", Base.get().data[lo - Base.get().vaddr:hi - Base.get().vaddr])]
            hits[d.name()] = sum(w[i:i + 28] == want for i in range(len(w) - 27))
        n = sum(hits.values())
        if n:
            rows.append(Row("the 28 instructions of the product in " + path.replace("\\", "/").split("/")[-1], ".text",
                            f"{n} times in {sum(v > 0 for v in hits.values())} functions", "witness"))
    lang = collections.Counter((u.at.get(dd.A_LANGUAGE), u.at.get(dd.A_PRODUCER)) for u in dump.units)
    rows += [Row(f"language {a}, producer {b!r}", ".debug", f"{n} units", "all units" if len(lang) == 1 else "MIXED")
             for (a, b), n in lang.items()]
    return rows


# Every place of the compiler that can set the bit a symbol gets binding 13 for (0x20000 of the word at +0x10),
# and every place that can let a call be expanded. Found by a scan of all instructions; what each is, was read.
WRITERS = {
    0x4314E5: "the test `static or inline`, taken when the keyword's bit 0x10 is set", 0x431525: "its twin",
    0x4348C1: "a derived object of class 0x103 (C++)", 0x44787A: "static member of a class template (C++)",
    0x45679C: "virtual table (C++)", 0x461475: "a string inside an inline function: names it @STRING@",
    0x461B7D: "a derived object of class 0x103 (C++)", 0x463F89: "virtual table (C++)",
    0x477D4C: "a static local of an inline function", 0x49F587: "template instance (C++)",
    0x49F9D1: "template instance (C++)", 0x49FC56: "template instance (C++)", 0x4E2FE8: "class template (C++)",
    0x4F4641: "run-time type data (C++)", 0x4A4043: "back end, another word", 0x506C5D: "optimiser, another word",
    0x425AE9: "a constant of the command-line driver", **{a: "a constant in the table of instructions (mips.c)" for a in (
        0x4A5783, 0x4A57D4, 0x4A582E, 0x4A585F, 0x4A5887, 0x4A9028, 0x4A9052, 0x4A907C, 0x4A90A6)},
    **{a: "a returned constant (MIPSSimulation.c)" for a in (0x4C2D77, 0x4C2D97, 0x4C2DD2, 0x4C2E01)},
    **{a: "a register mask (RegisterInfo.c)" for a in (0x4C9E27, 0x4C9E66)}}


def part_binary():
    r = subprocess.run(["objdump", "-d", "-M", "intel", str(EXE.path)], capture_output=True, text=True, errors="replace")
    code = [(int(m[1], 16), m[2], m[3]) for m in re.finditer(
        r"(?m)^\s*([0-9a-f]+):\t(?:[0-9a-f]{2} )+\s*\t(\S+) *(.*)$", r.stdout)]
    found, limit, flag, dont = set(), [], [], []
    for a, op, arg in code:
        m = re.search(r"(?:,|^)0x([0-9a-f]+)$", arg)
        v = int(m[1], 16) if m else 0
        if op in ("or", "mov", "push", "add", "xor", "bts") and v & 0x20000 and v < 0x400000 and "ds:" not in arg:
            found.add(a)
        if op == "or" and v & 2 and v < 256 and re.search(r"BYTE PTR \[e..\+0x12\]", arg):
            found.add(a)
        if op == "mov" and re.match(r"(WORD PTR )?ds:0x5b51ba,", arg):
            limit.append(a)
        if op == "or" and re.search(r"\+0x16\],0x800$", arg):
            flag.append(a)
        if op in ("call",) and arg.startswith("0x4536e0"):
            dont.append(a)
    rows = [Row(f"0x{a:x}", "scan for writers of bit 0x20000", WRITERS.get(a, "not classified"),
                "read" if a in WRITERS else "UNTESTED") for a in sorted(found | set(WRITERS))
            if a in found or a in WRITERS]
    hx = lambda l: " ".join(f"0x{a:x}" for a in l)  # noqa: E731
    rows += [Row("the automatic limit (word 0x5b51ba)", "all writers", hx(limit),
                 "start value and one pragma" if limit == [0x41FBB5, 0x44102B] or len(limit) == 2 else "UNTESTED"),
             Row("the mark `take automatically` (0x800)", "all writers", hx(flag), "one" if flag == [0x46A54D] else "UNTESTED"),
             Row("the maker of @STRING@ names (0x4536e0)", "all callers", hx(dont), "one" if dont == [0x461495] else "UNTESTED")]
    # The traps: the same compiler with a breakpoint at each writer that C could reach.
    traps = [a for a in WRITERS if WRITERS[a].startswith(("the ", "its ", "a string", "a static")) or "C++" in WRITERS[a]]

    def trapped(at):
        b = bytearray(EXE.b)
        for a in at:
            b[EXE.off(a)] = 0xCC
        p = WORK / ("trap_" + hashlib.sha1(repr(at).encode()).hexdigest()[:8] + ".exe")
        p.write_bytes(b)
        return p
    allx = trapped(traps)
    laid = Tree()
    has = {s for s in landed() if laid.has_keyword(s)}
    tree = [s for s in landed() if s not in has]
    bad = [s for s in many(lambda s: s if not laid.compile(s, exe=allx)[0].exists() else None, tree) if s]
    rows.append(Row("a trap at every writer above", "every landed game source without the keyword, headers included",
                    f"{'all' if not bad else len(tree) - len(bad)} compile, {len(bad)} reach a trap", "never reached" if not bad else "REACHED"))
    plain, kw = source(), source(h="inline " + H + " " + HB)
    rows.append(Row("a trap at every writer above", "the small source, plain / with `inline` on h",
                    " / ".join("compiles" if small(x, exe=allx).ok else "reaches a trap" for x in (plain, kw)), "read"))
    for a in traps:
        rows.append(Row(f"a trap at 0x{a:x} alone", "the small source with `inline` on h",
                        "compiles" if small(kw, exe=trapped([a])).ok else "reaches the trap", "read"))
    for p in WORK.glob("trap_*.exe"):
        p.unlink()
    return rows


def placed(line, back="", row_option=None):
    """[(where, marks)] of one pragma line at every place a text can hold it."""
    m, s, h = "static " + M + " " + MB, "static " + S + " " + SB, H + " " + HB
    push, pop = "#pragma push\n" + line, "#pragma pop\n"
    if back:
        push, pop = line, back
    out = []
    if row_option:
        out.append(("command line", attempt(lambda x: small(source(x), row_option))))
    out += [
        ("top of the file", attempt(lambda x: small(source(x, top=line)))),
        ("a header", attempt(lambda x: small(source(x, top='#include "a.h"\n'), files={"a.h": line}))),
        ("round the callee", attempt(lambda x: small(source(push + x, s, h + "\n" + pop)))),
        ("round the caller", attempt(lambda x: small(source(x, use=push + USE + pop, tab=push + TAB + pop)))),
        ("in the callee", attempt(lambda x: small(source(x.replace("{ ", "{\n" + line, 1), s.replace("{ ", "{\n" + line, 1), h.replace("{ ", "{\n" + line, 1))))),
        ("last line", attempt(lambda x: small(source(x, end=line)))),
        ("round prototypes", attempt(lambda x: small(source(x, top=f"{push}static {M}; static {S}; {H};\n{pop}"))))]
    return out


# Pragmas that take an argument: the lines to try. {n}: a number in turn.
NUMBERS = ("0", "1", "8", "20", "32", "255", "1000", "32767")
ARGS = {
    "smart": ["inline_depth(smart)"], "list": [], "reset": [], "on": [], "off": [], "defined": [],
    "align": [f"options align={k}" for k in ("native", "mac68k", "power", "packed", "reset")],
    "options": ["options align=native"], "optimization_level": [f"optimization_level {i}" for i in range(5)],
    "once": ["once", "once on"], "notonce": ["notonce"], "unused": ["unused(a)", "unused", "unused a"],
    "template_depth": ["template_depth(64)"], "inline_depth": [f"inline_depth({i})" for i in (*range(0, 9), 1000)],
    "inline_max_size": [f"inline_max_size({n})" for n in NUMBERS],
    "inline_max_total_size": [f"inline_max_total_size({n})" for n in (*NUMBERS, "1000000")],
    "inline_max_auto_size": [f"inline_max_auto_size({n})" for n in NUMBERS],
    "opt_pointer_analysis_mode": [f"opt_pointer_analysis_mode {n}" for n in ("0", "1", "2", "conservative", "context_insensitive")],
    "segment": ["segment text2"], "push": ["push"], "pop": ["push\n#pragma pop"], "parameter": ["parameter h"],
    "overload": ["overload void h(int)"], "mark": ["mark text"], "precompile_target": ['precompile_target "a.mch"'],
    "message": ['message "text"'], "opt_full_unroll_limit": [f"opt_full_unroll_limit {n}" for n in NUMBERS[:6]],
    "opt_unroll_count": [f"opt_unroll_count {n}" for n in NUMBERS[:6]],
    "opt_unroll_instr_count": [f"opt_unroll_instr_count {n}" for n in NUMBERS[:6]],
    "exception_terminate": ["exception_terminate"], "exception_arrayinit": ["exception_arrayinit"],
    "exception_magic": ["exception_magic"], "SOMReleaseOrder": ["SOMReleaseOrder(h)"],
    "SOMClassVersion": ["SOMClassVersion(h, 1, 1)"], "SOMMetaClass": ["SOMMetaClass(h, h)"],
    "SOMCallStyle": ["SOMCallStyle OIDL", "SOMCallStyle IDL"], "BeginErrorCheck": ["BeginErrorCheck"],
    "EndErrorCheck": ["EndErrorCheck"], "pack": ["pack(1)", "pack(push, 1)", "pack(8)", "pack()"],
    "cgswitch": ["cgswitch 1", "cgswitch(1, 1)"], "processor": ["processor r5900", "processor generic"],
    "maxtempforblkmv": [f"maxtempforblkmv {n}" for n in ("0", "1", "4", "8")],
    "vu0_register_number": [f"vu0_register_number {n}" for n in ("0", "32")],
    "section": ["section R \".rodata\"", "section code_type \".text2\"", "section sconst_type begin\n#pragma section sconst_type end",
                "section \".text2\" begin", "section automatic"],
    "define_section": [f"define_section {k} \".x{k}\" {a} RX" for k in ("xsect",) for a in (
        "", "near_absolute", "far_absolute", "near_code", "far_code", "near_data", "far_data", "text16")]}


def part_pragmas():
    names = EXE.switches()
    jobs = [(n, v) for n in names for v in ("on", "off", "reset")]
    done = many(lambda j: placed(f"#pragma {j[0]} {j[1]}\n", row_option=("-pragma", f"{j[0]} {j[1]}")), jobs)
    got = collections.defaultdict(list)
    for (n, v), t in zip(jobs, done):
        got[n] += [(f"{v}, {w}", m) for w, m in t]
    rows = [summary(n, got[n]) for n in names]
    more = [n for n in dict.fromkeys(EXE.loaded(0x440000, 0x442400) + EXE.loaded(0x438F00, 0x439700))]
    for n in more:
        if n not in ARGS:
            rows.append(Row(n, "none", "not in ARGS", "UNTESTED"))
            continue
        trials = []
        for line in ARGS[n]:
            for w, m in placed(f"#pragma {line}\n", row_option=("-pragma", line.split("\n")[0])):
                trials.append((f"{line.splitlines()[0]}, {w}", m))
        rows.append(summary(n, trials) if trials else Row(n, "a value, not a pragma", "tried with the names it belongs to", "no effect"))
    return rows


def spelled(token):
    """[(where, marks)] of a token at every place of a declaration, for M, S and h."""
    def forms(sig, body, st):
        name = sig[5:]
        yield "before", f"{token} {st}{sig} {body}"
        if st:
            yield "after static", f"{st}{token} {sig} {body}"
        yield "before the name", f"{st}void {token} {name} {body}"
        yield "after the parameters", f"{st}{sig} {token} {body}"
        yield "on the prototype", f"{token} {st}{sig};\n{st}{sig} {body}"
        yield "behind the prototype", f"{st}{sig} {token};\n{st}{sig} {body}"
        yield "instead of static", f"{token} {sig} {body}"
        yield "on a later prototype", f"{st}{sig} {body}\n{token} {st}{sig};"
        if token not in ("static",):
            yield "with extern", f"extern {token} {sig} {body}"
    out = []
    for language in ((), ("-lang", "c99"), ("-lang", "c++")):
        mark = " ".join(language[1:]) or "c"
        for sig, body, st in ((M, MB, "static "), (S, SB, "static "), (H, HB, "")):
            for where, text in forms(sig, body, st):
                key = {"M": "m", "S": "s", "h": "h"}[sig[5]]
                base = attempt(lambda x, k=key, t=text, l=language: small(
                    source(**{**({"m": x} if k != "m" else {}), k: t}), l))
                out.append((f"{sig[5]} {where} ({mark})", base))
    return out


def part_keywords():
    words = EXE.keywords()
    args = [f"__declspec({a})" for a in EXE.loaded(0x432100, 0x4323C0)]
    args += [f'__declspec(section "{a}")' for a in ("text", "init", ".text2")]
    args += [f"__declspec({a})" for a in dict.fromkeys(EXE.loaded(0x49D060, 0x49D600)) if re.fullmatch(r"\w+", a)]
    for a in EXE.loaded(0x431900, 0x432100):
        args.append(f"__attribute__(({a}))")
        if a.strip("_") in ("aligned", "section", "mode", "function_summary"):
            args.append(f"__attribute__(({a}({ {'section': chr(34) + '.t2' + chr(34), 'mode': '__TI__'}.get(a.strip('_'), '16')})))")
    args += ["__attribute__((always_inline))", "__attribute__((weak))"]
    tokens = [*words, *dict.fromkeys(args), "static", "extern", "register", "auto", "const", "volatile"]
    tokens = list(dict.fromkeys(tokens))
    rows = many(lambda t: summary(f"`{t}`", spelled(t)), tokens)
    return rows


# Options of the compiler with an argument: what to try. Names not here are tried bare.
OPTION = {
    "help": [("-help",)], "v": [("-v",)], "maxerrors": [("-maxerrors", "5")], "maxwarnings": [("-maxwarnings", "5")],
    "msgstyle": [("-msgstyle", k) for k in ("mpw", "std", "gcc", "IDE", "parseable")],
    "cwd": [("-cwd", k) for k in ("proj", "source", "explicit", "include")], "D+": [("-DX=1",), ("-d", "X")],
    "ext": [("-ext", "o2")], "i-": [("-i-",), ("-I-",)], "I+": [("-I.",), ("-i", ".")], "ir": [("-ir", ".")],
    "o": [("-o", "m.o")], "precompile": [("-precompile", "a.mch")], "prefix": [("-prefix", "a.h")],
    "U+": [("-UX",), ("-u", "X")], "ansi": [("-ansi", k) for k in ("off", "on", "relaxed", "strict")],
    "char": [("-char", k) for k in ("signed", "unsigned")], "dialect": [("-lang", k) for k in ("c", "c++", "ec++", "c99")],
    "enum": [("-enum", k) for k in ("min", "int")], "fl": [("-flag", "auto_inline"), ("-flag", "no-dont_inline"), ("-flag", "always_inline")],
    "inline": [("-inline", ",".join(k)) for r in (1, 2, 3) for k in itertools.permutations(
        ("on", "smart", "none", "off", "auto", "noauto", "all", "deferred", "level=0", "level=8", "bottomup", "nobottomup"), r)
        if r < 3 or k[0] in ("on", "all", "auto")],
    "msext": [("-msext", k) for k in ("on", "off")], "pragma": [("-pragma", "inline_max_auto_size(32)"), ("-pragma", "auto_inline on")],
    "str": [("-str", ",".join(k)) for k in itertools.product(("reuse", "noreuse"), ("pool", "nopool"), ("readonly", "noreadonly"))],
    "w": [("-w", k) for k in ("off", "on", "all", "err", "notinlined", "cmdline")], "fp": [("-fp", k) for k in ("off", "single")],
    "O+": [("-O" + k,) for k in ("0", "1", "2", "3", "4", "p", "s", "4,p", "4,s")],
    "opt": [("-opt", k) for k in ("off", "on", "all", "full", "level=0", "level=1", "level=2", "level=3", "level=4", "intrinsics",
                                  "nointrinsics", "speed", "space", "level=4,speed", "level=4,space", "level=4,intrinsics", "display")],
    "sym": [("-sym", k) for k in ("off", "on", "full")], "sdatathreshold": [("-sdatathreshold", k) for k in ("0", "8", "64")]}


def option_names(tool):
    r = subprocess.run([str(CC / "wibo"), str(CC / B38 / tool), "-help", "all,obsolete,ignored,deprecated,meaningless,compatible"],
                       capture_output=True, text=True, errors="replace")
    text = r.stdout + r.stderr
    return [m[1].strip() for m in re.finditer(r"(?m)^  (-\S.*?) *(?:#.*)?$", text) if not m[1].startswith("---")]


def option_trials(name, table):
    """Argument lists for one line of the help: both forms of `-[no]x`, every `a | b`, every value named in OPTION."""
    first = name.split(" | ")[0].split()[0].lstrip("-")
    key = first.split("[")[0] or first
    if key in table:
        return table[key]
    if first.startswith("[no]"):
        k = re.sub(r"\[.*?\]", "", first[4:])
        return [("-" + k,), ("-no" + k,)]
    if re.search(r"\bon\|off\b", name):
        return [("-" + key, "on"), ("-" + key, "off")]
    if len(name.split()) == 1 or " |" in name:
        return [("-" + key,)]
    return []


def part_options():
    def one(name):
        trials = []
        for a in option_trials(name, OPTION):
            for w, extra in (("last", a),):
                trials.append((" ".join(a), attempt(lambda x: small(source(x), extra, files={"a.h": ""}))))
            if a[0] in ("-inline", "-opt", "-O4", "-str"):  # and in place of the row's own
                k = ROW.index(a[0]) if a[0] in ROW else None
                row = ROW[:k] + ROW[k + 2:] if k is not None else ROW
                trials.append((" ".join(a) + " instead", attempt(lambda x: small(source(x), a, row=row))))
        return summary(f"`{name}`", trials)
    return many(one, option_names("mwccps2.exe"))


EXT = '#ifdef __cplusplus\nextern "C" {\n#endif\n', "#ifdef __cplusplus\n}\n#endif\n"


def structures():
    """[(name, thunk giving an Obj, note)]: ways to write or to assemble the text."""
    m, s, h = "static " + M + " " + MB, "static " + S + " " + SB, H + " " + HB
    words = [0x4BC00000 + i for i in range(16)]
    body = lambda x: source(x, s, h)  # noqa: E731
    stm = [q.strip() + ";" for q in SB.strip("{} ").split(";") if q.strip()]
    blk = lambda a, b: "asm {\n" + "\n".join(MUL[a:b]).replace("$", "").replace("%0", "o").replace("%1", "a").replace("%2", "b") + "\n}"  # noqa: E731
    isl = lambda x, end="#pragma cplusplus off\n": "#pragma cplusplus on\nextern \"C\" {\n" + x + "\n}\n" + end  # noqa: E731
    out = {
        "K&R definitions": body(f"static void M(o, a, b) float *o, *a, *b; {MB}") .replace(H, "void h(a) int a;"),
        "definitions behind the caller": f"{DECL}static {M}; static {S}; {H};\n{USE}{TAB}{m}\n{s}\n{h}\n",
        "prototype static, definition without": f"{DECL}static {M}; static {S};\n{M} {MB}\n{S} {SB}\n{h}\n{USE}{TAB}",
        "global functions": source(M + " " + MB, S + " " + SB),
        "asm volatile": body(m.replace("asm(", "asm volatile(")),
        "asm, `;` between the instructions": body(m.replace("\\n", "; ")),
        "asm block": body(f"static {M} {{ {blk(0, 28)} }}"),
        "asm function": body(f"static asm {M} {{\n" + "\n".join(MUL).replace("$", "").replace("%0", "a0").replace("%1", "a1").replace("%2", "a2") + "\njr ra\nnop\n}"),
        "statement expression ({ })": body(f"static {M} {{ (void)({{ {ASM} 0; }}); }}"),
        "do { } while (0) in the body": body(f"static {M} {{ do {{ {ASM} }} while (0); }}"),
        "S as one comma expression": source(m, f"static {S} {{ " + ", ".join(q[:-1] for q in stm) + "; }"),
        "S as two small functions": source(m, f"static void S1(int *o) {{ {' '.join(stm[:10])} }}\nstatic void S2(int *o) {{ {' '.join(stm[10:])} }}\nstatic {S} {{ S1(o); S2(o); }}"),
        "M as three small functions": body(f"static void M1(float *a, float *b) {{ {blk(0, 8)} }}\nstatic void M2(void) {{ {blk(8, 21)} }}\nstatic void M3(float *o) {{ {blk(21, 28)} }}\nstatic {M} {{ M1(a, b); M2(); M3(o); }}"),
        "M with instruction intrinsics": body(f"static {M} {{ {blk(0, 8)} " + ", ".join(f"__I_word({w})" for w in words) + f"; {blk(24, 28)} }}"),
        "M and S as macros": f"{DECL}#define M(o, a, b) {{ {ASM} }}\n#define S(o) {SB}\n{h}\n{USE}{TAB}",
        "string as __FUNCTION__": source(h=H + " { p(__FUNCTION__); k(a); }"),
        "string in a static local": source(h=H + ' { static const char *t = "text"; p(t); k(a); }'),
        "string in a const array": source(h=H + ' { static const char t[] = "text"; p(t); k(a); }'),
        "h with a prototype in static and none after": source(top="static void h(int);\n"),
        "h weak by pragma": source(top="#pragma weak h\n"),
        "h named by asm(\"\")": source(top='void h(int) asm("h");\n'),
        "typedef of the function type": source(top="typedef void F(int); extern F h;\n"),
        "C++: member function in the class": isl(DECL + f"struct C {{ static {H} {HB} }};\nvoid (*tab[2])(int) = {{C::h, C::h}};"),
        "C++: friend in the class": isl(DECL + f"struct C {{ friend {H} {HB} }};\n{H};\n{TAB}"),
        "C++: function template": "#pragma cplusplus on\n" + DECL + f"template <class T> void h(T a) {{ p(\"text\"); k((int)a); }}\nvoid (*tab[2])(int) = {{h<int>, h<int>}};\n",
        "C++: unnamed namespace": isl(DECL + f"namespace {{ {H} {HB} }}\n{TAB}"),
        "C++: plain function": isl(DECL + h + "\n" + TAB),
        "C++ only inside a header, C after it": isl(DECL + f"struct C {{ friend {H} {HB} }};\n") + H + ";\n" + TAB}
    out["C++: friend in the class, all of it C++"] = out["C++: friend in the class"].replace("#pragma cplusplus off\n", "")
    jobs = [(k, lambda t=t: small(t, ("-g",))) for k, t in out.items()]
    a = {"a.h": DECL + m + "\n" + s + "\n" + h + "\n"}
    g = {"a.h": DECL + M + " " + MB + "\n" + S + " " + SB + "\n" + h + "\n"}
    lim = {"a.h": "#pragma push\n#pragma inline_max_auto_size(32)\n" + DECL + m + "\n" + s + "\n#pragma pop\n" + h + "\n"}
    inc = '#include "a.h"\n' + USE + TAB
    jobs += [("static functions in a header", lambda: small(inc, ("-g",), a)),
             ("global functions in a header", lambda: small(inc, ("-g",), g)),
             ("a .c file that includes another", lambda: small(inc.replace("a.h", "a.c"), ("-g",), {"a.c": a["a.h"]})),
             ("-prefix with a text header", lambda: small(USE + TAB, ("-g", "-prefix", "a.h"), a)),
             ("a header compiled first (.mch), -prefix", lambda: small(USE + TAB, ("-g", "-prefix", "a.mch"), {"a.pch": a["a.h"]}, pre=[("-precompile", "a.mch", "a.pch")])),
             ("a header compiled first (.mch), prototypes in it", lambda: small(source(), ("-g", "-prefix", "a.mch"), {
                 "a.pch": f"static {M}; static {S}; {H};\n"}, pre=[("-precompile", "a.mch", "a.pch")])),
             ("a header compiled first (.mch), the limit's pragma in it", lambda: small(source(), ("-g", "-prefix", "a.mch"), {
                 "a.pch": "#pragma inline_max_auto_size(32)\ntypedef int A;\n"}, pre=[("-precompile", "a.mch", "a.pch")])),
             ("the limit's pragma round them in a header", lambda: small(inc, ("-g",), lim)),
             ("-lang c++, extern \"C\"", lambda: small(EXT[0] + source() + EXT[1], ("-g", "-lang", "c++"))),
             ("after another file in one process, the limit's pragma in that one", lambda: small(source(), ("-g",), {
                 "a.c": "#pragma inline_max_auto_size(32)\n" + source()}, first=("a.c",))),
             ("after another file in one process, the keyword in that one", lambda: small(source(), ("-g",), {
                 "a.c": source("static inline " + M + " " + MB, "static inline " + S + " " + SB, "inline " + H + " " + HB)}, first=("a.c",))),
             ("after another file in one process, #pragma cplusplus on in that one", lambda: small(source(), ("-g",), {
                 "a.c": "#pragma cplusplus on\n" + source()}, first=("a.c",))),
             ("file name .cpp", lambda: small(EXT[0] + source() + EXT[1], ("-g",), ext="cpp")),
             ("file name .cp", lambda: small(source(), ("-g",), ext="cp")),
             ("file name .pch as a source", lambda: small(source(), ("-g",), ext="pch")),
             ("file name .C", lambda: small(source(), ("-g",), ext="C")),
             ("without -g", lambda: small(source())),
             ("the keyword (control)", lambda: small(source("static inline " + M + " " + MB, "static inline " + S + " " + SB, "inline " + H + " " + HB), ("-g",)))]
    return jobs


def part_structures():
    def one(j):
        o = j[1]()
        r = summary(j[0], [("yes", seen(o))])
        if o.language and r.verdict != "no effect":
            r = r._replace(result=r.result + f"; language {','.join(str(x) for x in sorted(o.language, key=str))}")
        if not o.ok:
            r = r._replace(result=o.msg[-70:].replace("|", "/"))
        return r
    rows = many(one, structures())
    rows += many(lambda n: Row(f"`{n}`", "emits its own instruction only; its operands must be numbers for memory forms",
            f"{intrinsic(n)}", "no effect"), EXE.intrinsics())
    return rows


def intrinsic(n):
    """The first argument count at which an instruction intrinsic compiles with numbers, and with a pointer variable."""
    def ok(args):
        return small(f"void h(int *q, long a) {{ {n}({args}); }}\n").ok
    for c in range(5):
        if ok(", ".join(["1"] * c)):
            v = ok(", ".join(["1"] * (c - 1) + ["a"])) if c else True
            return f"{c} numbers; a variable as the last: {'taken' if v else 'refused'}"
    return "not with 0 to 4 numbers"


def builds():
    return sorted(p.name for p in CC.iterdir() if p.name.startswith("mwcps2-") and (p / "mwccps2.exe").exists())


def part_builds():
    m, s, h = "static " + M + " " + MB, "static " + S + " " + SB, H + " " + HB
    lim = "#pragma push\n#pragma inline_max_auto_size(32)\n", "#pragma pop\n"
    forms = {"plain": source(), "keyword": source("static inline " + M + " " + MB, "static inline " + S + " " + SB, "inline " + h),
             "`static inline` on h": source(h="static inline " + h), "limit pragma round the callees": source(lim[0] + m, s + "\n" + lim[1]),
             "always_inline on": source(top="#pragma always_inline on\n"), "inline_max_size(32767)": source(top="#pragma inline_max_size(32767)\n"),
             "weak": source(h="__declspec(weak) " + h), "friend in a C++ class": source(h=island(H, HB))}
    rows = []
    for b in builds():
        got = []
        for k, t in forms.items():
            r = seen(small(t, build=b))
            got.append(f"{k}: " + ("refused" if r is None else "+".join(sorted(r)) or "-"))
        rows.append(Row(b, f"{len(forms)} forms", "; ".join(got), "accepts the row" if "refused" not in got[0] else "refuses the row"))
    return rows


LINK = {"m": [("-m", "u")], "force_active": [("-force_active", "h")], "keep": [("-keep", "on"), ("-keep", "off")],
        "map": [("-map",), ("-map", "closure,unused")], "help": [("-help",)], "o": [("-o", "m.elf")], "L+": [("-L.",)],
        "l": [("-l.",)], "lr": [("-lr", ".")], "l+file": [("-L.", "-lx.a")], "library": [("-library",)], "maxerrors": [("-maxerrors", "5")], "maxwarnings": [("-maxwarnings", "5")],
        "msgstyle": [("-msgstyle", "gcc")], "dialect": [("-lang", "c"), ("-lang", "c++")], "sreceol": [("-sreceol", "unix")],
        "sreclength": [("-sreclength", "64")], "show": [("-show", "all")], "heapsize": [("-heapsize", "64")], "stacksize": [("-stacksize", "64")],
        "sdatathreshold": [("-sdatathreshold", "0"), ("-sdatathreshold", "8")], "og": [("m.o", "-og", "g,0x300000", "-ol", "x", "y.o")], "ol": [("-ol", "x", "m.o")], "romaddr": [("-romaddr", "0")],
        "sym": [("-sym", "on"), ("-sym", "off"), ("-sym", "full,elf")], "w": [("-w", "on"), ("-w", "off")], "v": [("-v",)]}


def linked(text, extra):
    """Bindings of the symbols of a linked file, or None."""
    t = Path(tempfile.mkdtemp(dir=WORK / "small"))
    try:
        (t / "m.c").write_text(text + "int k(int a) { return a; }\nint j(int a) { return a; }\nvoid p(const char *t) { I++; }\nint I;\n")
        w = str(CC / "wibo")
        subprocess.run([w, str(CC / B38 / "mwccps2.exe"), "-c", *ROW, "-I-", "-o", "m.o", "m.c"], cwd=t, capture_output=True)
        subprocess.run([w, str(CC / B38 / "mwldps2.exe"), "-library", "-o", "x.a", "m.o"], cwd=t, capture_output=True)
        (t / "y.c").write_text("int y(int a) { return a; }\n")
        subprocess.run([w, str(CC / B38 / "mwccps2.exe"), "-c", *ROW, "-I-", "-o", "y.o", "y.c"], cwd=t, capture_output=True)
        objs = [] if "m.o" in extra or "-lx.a" in extra else ["m.o"]
        subprocess.run([w, str(CC / B38 / "mwldps2.exe"), "-nostdlib", "-m", "v", *(() if "-o" in extra else ("-o", "m.elf")), *objs, *extra], cwd=t,
                       capture_output=True, timeout=60)
        if (t / "m.elf").exists() and (t / "m.elf").read_bytes()[:1] == b"!":  # a library: link from it
            (t / "m.elf").rename(t / "x.a")
            subprocess.run([w, str(CC / B38 / "mwldps2.exe"), "-nostdlib", "-m", "v", "-o", "m.elf", "x.a"], cwd=t, capture_output=True)
        o = Obj(t / "m.elf")
        return o if o.ok else None
    finally:
        shutil.rmtree(t)


def part_linker():
    def one(name):
        trials = []
        for a in option_trials(name, LINK):
            o = linked(source(), a)
            trials.append((" ".join(a), None if o is None else ({"B13"} if "LOPROC" in o.binds.values() else set()) | ({"STR"} if o.strings else set())))
        return summary(f"`{name}`", trials)
    rows = many(one, option_names("mwldps2.exe"))
    o = linked(source(h="inline " + H + " " + HB), ())
    rows.append(Row("the keyword's object (control)", "1 link", f"h {o.binds.get('h')}, {' '.join(o.strings)}", "kept by the linker"))
    return rows


# ---------------------------------------------------------------- the game's sources

GAME = {"SfxFormat.c": "sfx/", "SfxMng.c": "sfx/", "SfxCommon.c": "sfx/", "SfxDraw.c": "sfx/", "SfxFlicker.c": "sfx/",
        "SfxDomanString.c": "sfx/", "PtclMng.c": "sfx/", "SfxCommon.h": "sfx/", "SfxFormat.h": "sfx/", "Rta.c": "", "Rta.h": "",
        "DrawOT.c": "", "SfxTracer.c": "sfx/"}
HEADER = "Seimei/src/sfx/SfxCommon.h"
SFX = ["SfxMng.c", "SfxCommon.c", "SfxDraw.c", "SfxFlicker.c", "SfxDomanString.c", "PtclMng.c"]


def landed():
    """The C sources of the game's flags row; not the VU1 unit, the SDK or a library built apart."""
    return sorted({s for s in read_link_order()
                   if s.endswith(".c") and row_of(s) == GAME_ROW})


def where(name):
    return f"Seimei/src/{GAME[name]}{name}"


class Base:
    """The image: code, bindings and order of a source file's functions."""
    one = None

    @classmethod
    def get(cls):
        cls.one = cls.one or cls()
        return cls.one

    def __init__(self):
        self.dump = dd.Dump(PATHS["baseelf"])
        self.vaddr, self.data = line_check.base_image(PATHS["baseelf"])[:2]
        if isinstance(self.vaddr, (bytes, bytearray)):
            self.vaddr, self.data = self.data, self.vaddr
        self.bind = {(n, lo): b for n, k, b, lo, _ in image_symbols() if k == "FUNC"}

    def unit(self, src):
        tail = "/" + src
        return next(u for p, u in self.dump.files.items() if p.replace("\\", "/").endswith(tail))

    def file(self, src):
        unit, out = self.unit(src), {}
        for d, _ in dd.functions(self.dump, unit):
            lo, hi = d.at[dd.A_LOW], d.at[dd.A_HIGH]
            out[d.name()] = lo, self.data[lo - self.vaddr:hi - self.vaddr], self.bind[d.name(), lo]
        return dict(sorted(out.items(), key=lambda q: q[1][0]))


@functools.lru_cache(None)
def blocked_headers():
    return [str(h.relative_to(ROOT)) for h in (ROOT / "Seimei").rglob("*.h") if version_text.NAME.search(h.read_text(encoding="latin-1"))]


class Tree:
    """The tree's sources with any changed text laid over them."""

    def __init__(self, changed=(), slug="aug2"):
        self.over, self.slug = dict(changed), slug

    def text(self, src):
        p = ROOT / src
        # A source with version blocks is read as the target's own text of it.
        return self.over.get(src) or (version_text.target_text(p.read_text(encoding="latin-1"), self.slug) if p.exists() else None)

    def has_keyword(self, src, seen=None):
        """Whether the text, or a header of the game that it includes, defines a function with the keyword."""
        seen = set() if seen is None else seen
        t = strip(self.text(src) or "")
        seen.add(src)
        return bool(KEYWORD.search(t)) or any(
            self.has_keyword(h, seen) for m in re.finditer(r'(?m)^\s*#\s*include\s+"([^"]+)"', t)
            if (h := os.path.normpath(os.path.join(os.path.dirname(src), m[1]))) not in seen)

    def compile(self, src, extra=(), exe=None):
        over = self.over  # shared by the threads: never changed here
        if src not in over and version_text.NAME.search((ROOT / src).read_text(encoding="latin-1")):
            over = {**over, src: self.text(src)}
        if self.slug != "aug2":  # aug2 is what a header's blocks give without a name defined
            over = {**{h: self.text(h) for h in blocked_headers()}, **over}
        t = Path(tempfile.mkdtemp(dir=WORK / "tree"))
        (t / "build").symlink_to(ROOT / "build")

        def view(rel):
            (t / rel).mkdir()
            for x in (ROOT / rel).iterdir():
                r = f"{rel}/{x.name}"
                if any(c.startswith(r + "/") for c in over):
                    view(r)
                elif r not in over:
                    (t / r).symlink_to(x)
            for c, text in over.items():
                if os.path.dirname(c) == rel:
                    (t / c).write_text(text, encoding="latin-1")
        view("Seimei")
        view("src")
        r = subprocess.run([str(CC / "wibo"), str(exe or CC / B38 / "mwccps2.exe"), "-c", *ROW, *extra, "-I-", "-cwd", "source", "-ir",
                            "Seimei", "-i", "src/include", "-i", f"build/{self.slug}/inc",
                            "-o", "o.o", src], cwd=t, capture_output=True, text=True, errors="replace",
                           env={**os.environ, "MWCIncludes": "src/include"})
        o = t / "o.o"
        keep = WORK / "tree" / (t.name + ".o")
        if o.exists():
            shutil.move(o, keep)
        shutil.rmtree(t)
        return keep, " ".join((r.stdout + r.stderr).split())

    def differs(self, src):
        """{'bytes': [...], 'binding': [...], 'order': [...], 'string': [...]} against the image; or {'error': [...]}."""
        path, msg = self.compile(src)
        if not path.exists():
            return {"error": [msg[-120:]]}
        try:
            base, obj, o = Base.get().file(src), line_check.Obj(path), Obj(path)
        finally:
            path.unlink()
        out = {"bytes": [n for n, v in base.items() if n not in obj.funcs or not obj.same_code(n, v[1])],
               "binding": [n for n, v in base.items() if n in o.funcs and o.funcs[n][0] != v[2]]}
        mine = [n for n in sorted(o.place, key=o.place.get) if n in base]
        out["order"] = [] if mine == [n for n in base if n in mine] else ["function order"]
        text = self.text(src)
        want = [n for n, *_ in image_symbols() if n.startswith("@STRING@") and re.search(rf"\b{n[8:].split('__')[0]}\b", text)]
        out["string"] = [n for n in want if n not in o.strings] + [n for n in o.strings if n not in want]
        return {k: v for k, v in out.items() if v}


class Debug(dd.Dump):
    """The type entries of an object's `.debug`: one section per unit, references through relocations."""

    def __init__(self, path):
        with open(path, "rb") as f:
            elf = ELFFile(f)
            secs, syms = list(elf.iter_sections()), list(elf.get_section_by_name(".symtab").iter_symbols())
            at, data = {}, bytearray()
            for i, s in enumerate(secs):
                if s.name == ".debug":
                    at[i] = len(data)
                    data += s.data()
            for s in secs:
                if s["sh_type"] not in ("SHT_REL", "SHT_RELA") or s["sh_info"] not in at:
                    continue
                for x in s.iter_relocations():
                    y, o = syms[x["r_info_sym"]], at[s["sh_info"]] + x["r_offset"]
                    if y["st_shndx"] in at:
                        add = x["r_addend"] if x.is_RELA() else struct.unpack_from("<I", data, o)[0]
                        struct.pack_into("<I", data, o, (at[y["st_shndx"]] + y["st_value"] + add) & 0xFFFFFFFF)
        self.debug, self.raw, self.at = bytes(data), collections.Counter(), {}
        self.units = self.tree()


def types_of(dump, units):
    """The record, enumeration and array types that a source file's units list, by content, with their number."""
    view = file_report.Unit.__new__(file_report.Unit)
    view.dump = dump
    return collections.Counter(view.ty(dump.array(d)) if d.tag == dd.ARRAY else view.record(d)
                               for u in units for d in u.kids if d.tag == dd.ARRAY or d.tag in dd.KIND)


PLAIN = re.compile(r"(?m)^([ \t]*)static (?!inline\b)([^;={}#]*?\([^;{}]*\)[^;={}()]*\{)")


def quiet(text, tree):
    """Every function that is plain `static` in the tree's text with the keyword, so that the one in question alone can add a type."""
    own = {m[2].split("(")[0] for m in PLAIN.finditer(tree)}
    return PLAIN.sub(lambda m: f"{m[1]}static inline {m[2]}" if m[2].split("(")[0] in own else m[0], text)


def users_of(src):
    """The landed sources that include a header, through the game's other headers too; a source is its own user."""
    if not src.endswith(".h"):
        return [src]
    inc = lambda p: {m.lower() for m in re.findall(r'(?m)^\s*#\s*include\s+"(?:[^"]*/)?([^"/]+)"', p.read_text(encoding="latin-1"))}  # noqa: E731
    reach, near = {os.path.basename(src).lower()}, {h.name.lower(): inc(h) for h in (ROOT / "Seimei").rglob("*.h")}
    while more := {h for h, i in near.items() if i & reach} - reach:
        reach |= more
    return [s for s in landed() if inc(ROOT / s) & reach]


def type_witness(src, forms):
    """{form: what the image's type lists say}, for texts of `src` that spell a function otherwise than the tree does.
    Each text is compiled twice: as it is, and with the other static functions under the keyword (`quiet`). A record is
    listed once for all its users, so only the second shows what the one function adds; but there its own users are
    expanded too, and what it lists goes with them, so an array of its own shows in the first."""
    users, plain = users_of(src), Tree().text(src)
    jobs = [(k, u, q) for k in (None, *forms) for u in users for q in (True, False)]

    def listed(job):
        text = plain if job[0] is None else forms[job[0]]
        path, msg = Tree({src: quiet(text, plain) if job[2] else text}).compile(job[1], ("-g",))
        if not path.exists() and job[2] and "Out of memory" in msg:
            return None  # bottom-up off and every function with the keyword: the expansion does not end
        if not path.exists():
            raise SystemExit(f"inline_proof: {job[1]} does not compile with {job[0]}: {msg[-200:]}")
        dump = Debug(path)
        path.unlink()
        return types_of(dump, dump.units)
    got = dict(zip(jobs, many(listed, jobs)))
    base = {u: types_of(Base.get().dump, Base.get().unit(u)) for u in users}
    out = {}
    for k in forms:
        more = {(u, q): (got[k, u, q] or collections.Counter()) - got[None, u, q] for u in users for q in (True, False)}
        no = [u for u in users if any(base[u][t] <= got[None, u, q][t] for q in (True, False) for t in more[u, q])]
        yes = [u for u in users if (more[u, True] or more[u, False]) and u not in no]
        names = ", ".join(os.path.basename(u) for u in no or yes)
        out[k] = f"not this form: it adds a type the image lacks in {names}" if no else f"this form: the image has the type it adds in {names}" if yes else "silent"
    return out


def said(d):
    if not d:
        return "bytes, bindings and order equal"
    return "; ".join(f"{k}: {', '.join(v[:4])}{f' and {len(v) - 4} more' if len(v) > 4 else ''}" for k, v in d.items())


def beyond(d, known):
    """The differences that the plain keyword text does not have."""
    return {k: x for k, v in d.items() if (x := [n for n in v if n not in known.get(k, [])])}


def product_of(text):
    """(lo, hi, name, prefix) of the header's or file's definition that holds the 28 instructions."""
    for m in re.finditer(r"(?m)^((?:static )?(?:inline )?)void (\w+)\(", text):
        end = text.find("\n}\n", m.start()) + 3
        body = text[m.start():end]
        if body.count("vmulax") == 4 and body.count("sqc2") == 4 and body.count("lqc2") == 8:
            return m.start(), end, m[2], m[1]
    return None


def lines_of(definition):
    return [q.strip() for q in re.findall(r'\b(?:[ls]qc2|vm\w+\.xyzw)\b[^\n"\\]*', definition)]


CASTS = {"none": "%s", "cast": "(float (*)[4])(%s)", "const cast": "(const float (*)[4])(%s)", "void *": "(void *)(%s)",
         "element": "&(%s)[0][0]", "row": "(%s)[0]", "int": "(int)(%s)"}
SIG = "(float (*m0)[4], const float (*m1)[4], const float (*m2)[4])"


def product_forms(name, ins):
    """Every form of the product without the keyword and without a pragma: macros and splits into functions under the limit."""
    asm = 'asm("' + "\\n".join(ins) + '" : : '
    for a, b, c in itertools.product(CASTS, repeat=3):
        ops = ", ".join(f'"r"({CASTS[k] % v})' for k, v in ((a, "m0"), (b, "m1"), (c, "m2")))
        yield "macro", f"#define {name}(m0, m1, m2) {asm}{ops})\n"
    loc = "".join(f"{c}float (*_m{i})[4] = ({c}float (*)[4])({v}); " for i, (c, v) in enumerate((("", "a"), ("const ", "b"), ("const ", "c"))))
    ops = '"r"(_m0), "r"(_m1), "r"(_m2)'
    yield "macro with a block and locals", f"#define {name}(a, b, c) {{ {loc}{asm}{ops}); }}\n"
    yield "macro with do while", f"#define {name}(a, b, c) do {{ {loc}{asm}{ops}); }} while (0)\n"
    yield "macro with ({ })", f"#define {name}(a, b, c) (void)({{ {loc}{asm}{ops}); 0; }})\n"
    names = ("m0", "m1", "m2")
    for k in (2, 3, 4):
        for cuts in itertools.combinations(range(4, 28, 4) if k > 2 else range(8, 27), k):
            edge = [0, *cuts, 28]
            for gnu, spare, const in itertools.product((True, False), (False, True), ("const ", "")):
                fns, calls, unit = "", [], 0
                for i, (lo, hi) in enumerate(zip(edge, edge[1:])):
                    part = ins[lo:hi]
                    use = [q for q in range(3) if any(f"%{q}" in x for x in part) or (spare and i == 0)]
                    unit = max(unit, len(part) + (len(use) if gnu else 0))
                    text = "\n".join(part)
                    for j, q in enumerate(use):
                        text = text.replace(f"%{q}", f"@{j}" if gnu else names[q])
                    text = text.replace("@", "%")
                    body = 'asm("' + text.replace("\n", "\\n") + '"' + (" : : " + ", ".join(f'"r"({names[q]})' for q in use) if use else "") + ");" \
                        if gnu else "asm {\n" + text.replace("$", "") + "\n}"
                    par = ", ".join((const if q else "") + f"float (*{names[q]})[4]" for q in use) or "void"
                    fns += f"static void P{i}({par}) {{ {body} }}\n"
                    calls.append(f"P{i}({', '.join(names[q] for q in use)});")
                if unit <= 14:
                    top = SIG.replace("const ", const)
                    yield "split into functions", f"{fns}static void {name}{top} {{ {' '.join(calls)} }}\n"


def limited(definition):
    return "#pragma push\n#pragma inline_max_auto_size(32)\n" + re.sub(r"\binline ", "", definition) + "#pragma pop\n"


def part_files():
    rows, tree = [], Tree()
    missing = [n for n in (*SFX, "SfxFormat.c", "Rta.c", "DrawOT.c") if tree.text(where(n)) is None]
    rows += [Row(n, "none", "the source is not in the tree", "UNTESTED") for n in missing]
    if missing:
        return rows
    # As written: only the keywords asked for.
    known = {}
    for n in (*SFX, "SfxFormat.c", "Rta.c", "DrawOT.c"):
        d = known[n] = tree.differs(where(n))
        rows.append(Row(n, "as written", said(d), "equal" if not d else "OPEN" if set(d) == {"bytes"} else "DIFFERS"))
    # Case A and B: every keyword-free form keeps binding 0, 1 or 2.
    for n in ("SfxFormat.c", "Rta.c"):
        t = tree.text(where(n))
        plain = re.sub(r"\binline ", "", t)
        for k, x in (("no keyword", plain), ("no keyword, the limit raised for the file", "#pragma inline_max_auto_size(1000)\n" + plain),
                     ("`static inline`", re.sub(r"(?<!static )\binline ", "static inline ", t)),
                     ("no keyword, each function a friend in a C++ class, #pragma cplusplus on and off round it", friends(t))):
            d = beyond(Tree({where(n): x}).differs(where(n)), known[n])
            rows.append(Row(n, k, said(d), "equal" if not d else "breaks"))
    # Case C.
    header = tree.text(HEADER)
    got = product_of(header)
    if not got:
        return rows + [Row("the product", "none", "no definition of 28 instructions in SfxCommon.h", "UNTESTED")]
    lo, hi, name, _ = got
    put = lambda x: Tree({HEADER: header[:lo] + x + header[hi:]})  # noqa: E731
    definition = header[lo:hi]
    spelled = (("no keyword", re.sub(r"\binline ", "", definition)), ("`inline` alone", re.sub(r"^static ", "", definition)),
                 ("no keyword, #pragma push, inline_max_auto_size(32), pop round it", limited(definition)),
                 ("no keyword, a friend in a C++ class, #pragma cplusplus on and off round it", island(
                     *re.match(r"(?s)(?:static )?(?:inline )?(void [^{/]*\))[^{]*(\{.*)", definition).groups())),
                 ("no keyword, the limit's pragma without pop", limited(definition).replace("#pragma pop\n", "")))
    types = type_witness(HEADER, {k: header[:lo] + x + header[hi:] for k, x in spelled})
    for k, x in spelled:
        ds = many(lambda n: beyond(put(x).differs(where(n)), known[n]), SFX)
        bad = [f"{n}: {', '.join(v)}" for n, d in zip(SFX, ds) for v in d.values()]
        rows.append(Row(f"{name}, 6 files", k, "; ".join(bad) or "every function as with the keyword", "breaks" if bad else "equal", types[k]))
    forms = list(product_forms(name, lines_of(definition)))

    def score(f):
        tree_ = put(f[1])
        ds = [beyond(tree_.differs(where(n)), known[n]) for n in ("SfxDraw.c", "SfxFlicker.c")]
        return f[0], ["does not compile"] if any("error" in d for d in ds) else [v for d in ds for x in d.values() for v in x]
    scores = collections.defaultdict(list)
    for (k, _), (_, bad) in zip(forms, many(score, forms)):
        scores[k].append(bad)
    for k, v in scores.items():
        best = min(v, key=len)
        rows.append(Row(f"{name}, SfxDraw.c and SfxFlicker.c", f"{k}: {len(v)} forms", f"{sum(not b for b in v)} equal; the nearest breaks {', '.join(best) or 'nothing'}",
                        "breaks" if best else "equal"))
    # The numbers in the compiler's local names (`@<n>`): an asm operand at the call site takes two, an argument none there.
    counter = counter_check.Base(PATHS["baseelf"])
    one_of = {k: x for k, x in reversed(forms) if k != "split into functions"}
    for k, x in (("the keyword", definition), ("the pragma", limited(definition)), *one_of.items()):
        t = put(x)
        counter_check.compile_g = lambda p, src, *a, t=t: t.compile(src, ("-g",))[0]
        problem, pairs, _ = counter_check.check(PATHS, counter, where("SfxFlicker.c"), shlex.join(ROW), False)
        steps = [f"{b.base - a.base}/{b.ours - a.ours}" for a, b in zip(pairs, pairs[1:])]
        same = not problem and len({q.base - q.ours for q in pairs}) == 1
        rows.append(Row("SfxFlicker.c, `@<n>`", k, problem or f"steps of the image/ours: {' '.join(steps)}", "equal" if same else "breaks"))
    # Do the landed files stay as they are with the header changed?
    files = [s for s in landed() if s not in map(where, SFX)]

    def objects(t):
        def one(s):
            p, _ = t.compile(s)
            if not p.exists():
                return None
            o = Obj(p)
            p.unlink()
            return {n: v for n, v in o.funcs.items() if n != name}
        return many(one, files)
    first = objects(Tree())
    for k, x in (("the keyword", definition), ("the pragma", limited(definition))):
        now = objects(put(x))
        n = sum(a is not None and a == b for a, b in zip(first, now))
        rows.append(Row("SfxCommon.h", f"{k}: the objects of the other landed game sources", "all equal" if n == len(files) else f"{n} of {len(files)} equal", "equal" if n == len(files) else "breaks"))
    # Case D.
    t = tree.text(where("DrawOT.c"))
    rows.append(Row("DrawOT.c", "its own product", "no keyword and no pragma in the file" if not re.search(r"\binline\b|inline_max", t) else "keyword",
                    "equal" if not known["DrawOT.c"] else "breaks"))
    headers = {str(h.relative_to(ROOT)) for h in (ROOT / "Seimei").rglob("*.h")}
    kw = [s for s in {*landed(), *headers} if KEYWORD.search(strip(tree.text(s) or ""))]
    rows.append(Row("every game source and header", "search for the keyword", ", ".join(sorted(os.path.basename(k) for k in kw)), "listed below"))
    return rows


# ---------------------------------------------------------------- case E

BUFFER = "strcpy(%s, (char *)__FILE__); SfxDbg_SetDebugMsg(0, \"Undefined Blending\", %s, 1224);"
MESSAGE = '    SFXDBG_SET_MSG(0, "Undefined Blending", 1224);\n'


def alpha_forms(t, header):
    """[(what is written in place of `static inline` on GetAlpha, {source: text})]: every other spelling of the
    function, of its use and of the message's buffer."""
    lo = t.index("static inline unsigned long GetAlpha(unsigned int type)")
    hi = t.index("\n}\n", lo) + 3
    fn = t[lo:hi].replace("static inline ", "static ", 1).replace(" /* derived names */", "")
    use = "PUT64(pPacket_, GetAlpha(s_rndr_stt.b.blend_type));"
    last = "    return GS_ALPHA(2, 2, 2, 0, 0);\n}\n"
    proto = "static unsigned int *_MakePacket_SetBlend(unsigned int *lpCurDMA_, unsigned short type_);\n"
    if fn.count(MESSAGE) != 1 or t.count(use) != 2 or not fn.endswith(last) or t.count(proto) != 1:
        raise SystemExit("inline_proof: GetAlpha is not the text that case E changes")
    src = where("SfxDraw.c")
    put = lambda x: {src: t[:lo] + x + t[hi:]}  # noqa: E731
    says = lambda x: put(fn.replace(MESSAGE, f"    {x}\n"))  # noqa: E731
    sets = lambda b, a="szFile": says(f"{{ {b} {BUFFER % (a, a)} }}")  # noqa: E731
    head = fn[:fn.index("\n{")]
    out = [("plain `static`", put(fn)), ("global", put(fn.replace("static ", "", 1))),
           ("plain, a prototype first", {src: (t[:lo] + fn + t[hi:]).replace(proto, proto + head + ";\n")}),
           ("plain, behind its users, a prototype first", {src: (t[:lo] + t[hi:]).replace(proto, proto + head + ";\n") + fn}),
           ("plain, the parameter declared the old way", put(fn.replace("(unsigned int type)", "(type) unsigned int type;"))),
           ("plain, the message in the `default` of the `switch`", put(fn.replace("    }\n" + MESSAGE, "    default:\n" + MESSAGE + "    }")))]
    body = fn[fn.index("    switch"):fn.index(last)]
    one = re.sub(r"return (GS_ALPHA\([^)]*\);)", r"uiAlpha = \1 break;", body).replace(
        "    }\n" + MESSAGE, "    default:\n" + MESSAGE + "        uiAlpha = GS_ALPHA(2, 2, 2, 0, 0);\n    }\n")
    flat = " ".join(one.split())
    out += [("plain, one variable for the result", put(f"{head}\n{{\n    unsigned long uiAlpha;\n{one}    return uiAlpha;\n}}\n")),
            ("plain, the message in a second plain function", put("static void UndefinedBlend(void)\n{\n" + MESSAGE + "}\n" + fn.replace(MESSAGE, "    UndefinedBlend();\n"))),
            ("no message", put(fn.replace(MESSAGE, "")))]
    out += [("plain, the buffer of a typedef of its own", {src: t[:lo] + "typedef char SFX_PATH[256];\n" + fn.replace(MESSAGE, f"    {{ SFX_PATH szFile; {BUFFER % ('szFile', 'szFile')} }}\n") + t[hi:]}),
            ("plain, the buffer `static`", sets("static char szFile[256];")),
            ("plain, the buffer in a record", sets("struct { char s[256]; } szFile;", "szFile.s")),
            ("plain, the buffer of two dimensions", sets("char szFile[1][256];", "szFile[0]")),
            ("plain, the buffer `unsigned char`", sets("unsigned char szFile[256];", "(char *)szFile")),
            ("plain, the buffer 16 quadwords", sets("u_long128 szFile[16];", "(char *)szFile")),
            ("plain, the buffer 4 matrices", sets("sceVu0FMATRIX szFile[4];", "(char *)szFile")),
            ("plain, the buffer a compound literal", sets("char *szFile = (char[256]){0};")),
            ("plain, the buffer a compound literal of the path", says('SfxDbg_SetDebugMsg(0, "Undefined Blending", (char[256]){__FILE__}, 1224);')),
            ("plain, the buffer from __alloca", sets("char *szFile = (char *)__alloca(256);"))]
    no = t[:lo] + t[hi:]
    out += [("a macro, ({ })", {src: no.replace(proto, proto + f"#define GetAlpha(type) ({{ unsigned long uiAlpha; {flat} uiAlpha; }})\n")}),
            ("a macro, do while", {src: no.replace(proto, proto + f"#define GET_ALPHA(uiAlpha, type) do {{ {flat} }} while (0)\n").replace(
                use, "{ unsigned long uiAlpha; GET_ALPHA(uiAlpha, s_rndr_stt.b.blend_type); PUT64(pPacket_, uiAlpha); }")}),
            ("written out at both uses", {src: no.replace(use, "{ unsigned long uiAlpha;\n" + one.replace("(type)", "(s_rndr_stt.b.blend_type)") + "PUT64(pPacket_, uiAlpha); }")})]
    buffer = "        char szFile[256]; "
    if header.count(buffer) != 1:
        raise SystemExit("inline_proof: SFXDBG_SET_MSG is not the text that case E changes")
    shared = header.replace(buffer, "        SFX_PATH szFile;  ").replace("#define SFXDBG_SET_MSG", "typedef char SFX_PATH[256];\n#define SFXDBG_SET_MSG")
    out.append(("plain, the buffer of the message macro of one typedef", {**put(fn), HEADER: shared}))
    return out, put, fn


def told(src, over):
    """What bytes, bindings, order and `.debug` of a source say against the image, over other texts."""
    t = Tree(over)
    d = t.differs(src)
    if "error" in d:
        return {"does not compile": d["error"]}
    path, _ = t.compile(src, ("-g",))
    dump = Debug(path)
    path.unlink()
    theirs = Base.get()
    a, b = types_of(dump, dump.units), types_of(theirs.dump, theirs.unit(src))

    def name(k):
        m = re.match(r"((?:\[\d+\])+)(\d+)$", k) if isinstance(k, str) else None
        return dd.FUND[int(m[2])][0] + m[1] if m else k if isinstance(k, str) else f"{k[0]} {k[1] or 'without a tag'}"
    d["types the image lacks"] = sorted(f"{name(k)}{f' ({n} times)' if n > 1 else ''}" for k, n in (a - b).items())
    d["types missing"] = [f"{name(k)}{f' ({n} times)' if n > 1 else ''}" for k, n in (b - a).items()]
    view = file_report.Unit.__new__(file_report.Unit)

    def names(dm, units):
        view.dump = dm
        return {f.name(): view.function(f)[0][0] for u in units for f in u.kids if f.tag in (dd.SUB, dd.GLOBAL_SUB)}
    x, y = names(dump, dump.units), names(theirs.dump, theirs.unit(src))
    d["locals"] = [f"{n} has {', '.join(k[1] for k in x[n] - y[n])}" for n in y if n in x and x[n] - y[n]]
    d["locals missing"] = [f"{n} lacks {', '.join(k[1] for k in y[n] - x[n])}" for n in y if n in x and y[n] - x[n]]
    return {k: v for k, v in d.items() if v}


def part_alpha():
    """Case E: GetAlpha of SfxDraw.c, whose message buffer the image shows in the bytes and not in `.debug`."""
    tree, src = Tree(), where("SfxDraw.c")
    t, header = tree.text(src), tree.text(HEADER)
    forms, put, fn = alpha_forms(t, header)
    text = lambda d: "; ".join(f"{k}: {', '.join(v[:4])}{f' and {len(v) - 4} more' if len(v) > 4 else ''}" for k, v in d.items()) or "nothing differs"  # noqa: E731

    def row(form):
        users = users_of(HEADER) if HEADER in form[1] else [src]
        bad = {u: d for u in users if (d := {k: x for k, v in told(u, form[1]).items() if (x := [n for n in v if n not in known.get(u, {}).get(k, [])])})}
        says_ = "; ".join((f"{os.path.basename(u)}: " if len(users) > 1 else "") + text(d) for u, d in bad.items()) or "nothing differs"
        return Row("GetAlpha", form[0], says_, "breaks" if bad else "REACHED")
    known = {u: told(u, {}) for u in users_of(HEADER)}
    known[src] = {}  # the file as landed has to be the image's
    rows = [Row("GetAlpha", "`static inline`, as landed", text(told(src, {})), "equal" if not told(src, {}) else "breaks"),
            Row("GetAlpha", "`inline` alone", text(d := told(src, put(fn.replace("static ", "inline ", 1)))), "equal" if not d else "breaks")]
    rows += many(row, forms)
    # The compiler's own switches round the plain function, and the friend: not C text, refused by check_dev_native.py.
    m = re.match(r"(?s)static ([^\n]*)\n(\{.*)", fn)
    d = told(src, put(island(m[1], m[2])))
    rows.append(Row("GetAlpha", "a friend in a C++ class, #pragma cplusplus on and off round it", text(d), "equal" if not d else "breaks"))
    names = [*EXE.switches(), "sym"]
    got = many(lambda j: told(src, put(f"#pragma {j[0]} {j[1]}\n{fn}#pragma {j[0]} reset\n")), jobs := [(n, v) for n in names for v in ("on", "off")])
    free = [f"{n} {v}" for (n, v), d in zip(jobs, got) if not d]
    rows.append(Row("GetAlpha", f"plain, a #pragma round it: {len(names)} switches, on and off", f"equal with: {', '.join(free) or 'none'}", "equal" if free else "breaks"))
    return rows


# ---------------------------------------------------------------- case F

HIT, CALLER = "RhrCheckHitParam", "RhrCheckHit"
SIZES = (64, 128, 200, 256, 300, 400, 1000)


def hit_forms(t):
    """[(what is written, text of Rta.c, whether the rules refuse it)]: the helper of the hit check spelled otherwise."""
    m = re.search(rf"(?ms)^static inline (int {HIT}\(.*?\))[^\n)]*\n(\{{\n.*?^\}}\n)", t)
    call = re.search(rf"hit = {HIT}\(([^;]*)\);", t)
    if not m or not call:
        return []
    sig, body = m[1], m[2]
    put = lambda x: t[:m.start()] + x + t[m.end():]  # noqa: E731
    plain = put(f"static {sig}\n{body}")

    def shapes(outer="static", inner="static", start=""):
        """One function a shape, called from the `switch`, as the tree had it before."""
        par = "float *new_pos, float *old_pos, struct _RHR_PARAM_ST *pParam, unsigned int mdl_handle, unsigned int buf_id, float rebound_k, int *pHit"
        fns = []

        def cut(c):
            fns.append(f"{inner} void Shape{c[1]}({par})\n{{\n{start if 'GetDist_' in c[2] else ''}{re.sub(r'\bhit = 1;', '*pHit = 1;', c[2])}}}\n")
            return f"    case {c[1]}:\n        Shape{c[1]}(new_pos, old_pos, pParam, mdl_handle, buf_id, rebound_k, &hit);\n        break;\n"
        b = re.sub(r"(?ms)^    case (\d+):\n    \{\n(.*?)^        break;\n    \}\n", cut, body)
        return put("".join(fns) + f"{outer} {sig}\n{b}")
    # The text of the helper in its caller: the parameters are the caller's own names, but for two.
    written = re.sub(r"\n    return hit;", "", re.sub(r"int hit = 0;", "hit = 0;", body))
    written = re.sub(r"\bpParam\b", "((struct _RHR_PARAM_ST *)pRhrParam)", re.sub(r"\bbuf_id\b", "s_RtaMng.buf_id", written))
    macro = put(f"#define {HIT}(hit) " + written.strip().replace("\n", " \\\n") + "\n").replace(call[0], f"{HIT}(hit);")
    out = [("`static inline`, as landed", t, False), ("`inline` alone", put(f"inline {sig}\n{body}"), False),
           ("plain `static`", plain, False), ("plain, not static", put(f"{sig}\n{body}"), False),
           ("written out in the caller", put("").replace(call[0], written), False), ("a macro", macro, False),
           ("one plain function a shape", shapes(), False), ("one function a shape, the keyword on these", shapes(inner="static inline"), False),
           ("one plain function a shape, the keyword on the helper", shapes("static inline"), False),
           ("one function a shape, the keyword on all three", shapes("static inline", "static inline"), False),
           ("`static inline`, the compiler's last-pass rule off: #pragma inline_bottom_up_once off", ("#pragma inline_bottom_up_once off\n" + t), True)]
    for k, x in (("one plain function a shape", shapes()), ("plain `static`, inline_max_auto_size(200)", "#pragma inline_max_auto_size(200)\n" + plain)):
        out += [(f"{k}, #pragma inline_depth({d})", (f"#pragma inline_depth({d})\n" + x), True) for d in range(9)]
        out += [(f"{k}, #pragma inline_max_size({n})", (f"#pragma inline_max_size({n})\n" + x), True) for n in SIZES]
    leaves = "sceVu0FMATRIX *GetMdlObjWMat(unsigned int, unsigned int, unsigned int);\nfloat GetDist_(const float *, const float *);\n"
    return out + [("one plain function a shape, the two called functions declared again in its block", shapes(start=leaves), True),
                  ("one plain function a shape, #pragma inline_bottom_up off, inline_depth(2)",
                   ("#pragma inline_bottom_up off\n#pragma inline_depth(2)\n" + shapes()), True),
                  ("a friend in a C++ class, #pragma cplusplus on and off round it", put(island(sig, body)), True)]


def image_file(slug, src):
    """{function: its bytes} of a source in a stripped image: the places are those of our link map, which the gate holds to the image."""
    p = kuon_version.paths(slug)
    if not p["map"].exists():
        raise SystemExit(f"inline_proof: build/{slug}/ is missing; VERSION={slug} tools/build.sh gate builds it")
    lo, data = line_check.base_image(p["baseelf"])[:2]
    if isinstance(lo, (bytes, bytearray)):
        lo, data = data, lo
    obj = src.replace("/", "__").removesuffix(".c") + ".o"
    return {m[3]: bytes(data[int(m[1], 16) - lo:int(m[1], 16) - lo + int(m[2], 16)]) for m in re.finditer(
        rf"(?m)^\s*([0-9A-F]{{8}}) ([0-9A-F]{{8}}) \.text\s+(\w+)\s+\({re.escape(obj)}\)", p["map"].read_text(errors="replace"))}


def part_hit():
    """Case F: the helper of the hit check, against `jpn`'s bytes and `aug2`'s bytes and types."""
    src = where("Rta.c")
    want = image_file("jpn", src)
    forms = {s: hit_forms(Tree(slug=s).text(src)) for s in ("jpn", "aug2")}
    if CALLER not in want or not forms["jpn"]:
        return [Row(HIT, "none", "the function or its helper was not found", "UNTESTED")]

    def bytes_of(i):
        path, msg = Tree({src: forms["jpn"][i][1]}, "jpn").compile(src)
        if not path.exists():
            return "does not compile: " + msg[-100:], None
        obj = line_check.Obj(path)
        path.unlink()
        bad = [n for n, b in want.items() if n not in obj.funcs or not obj.same_code(n, b)]
        size = obj.funcs[CALLER][2]
        return (f"{CALLER} {size} bytes, want {len(want[CALLER])}; " if CALLER in bad else "") + (
            f"differ: {', '.join(bad)}" if bad else f"all {len(want)} functions equal"), not bad
    numbers = range(len(forms["jpn"]))
    japan = many(bytes_of, numbers)
    preview = many(lambda i: said(Tree({src: forms["aug2"][i][1]}).differs(src)), numbers)
    good = [i for i in numbers if japan[i][1]]
    types = type_witness(src, {i: forms["aug2"][i][1] for i in {*good, 2, 6}})
    rows = []
    for i, (name, _, refused) in enumerate(forms["jpn"]):
        verdict = "UNTESTED" if japan[i][1] is None else "breaks" if not japan[i][1] or preview[i] != said({}) or types.get(i, "").startswith("not") \
            else "equal, refused" if refused else "equal"
        rows.append(Row(HIT, name, f"jpn: {japan[i][0]}; aug2: {preview[i]}", verdict, types.get(i, "")))
    return rows


# ---------------------------------------------------------------- cases G and H

MATRIX, WIND = "SetMdlObjWMat", "GetWindVec"
CRUTCH = "fits, refused: a crutch"


def helper_of(t, name):
    """(signature, body) of a `static inline` helper of Rta.c, and the text round it."""
    m = re.search(rf"(?ms)^static inline (void {name}\([^)]*\))[^\n]*\n(\{{\n.*?^\}}\n)", t)
    if not m:
        raise SystemExit(f"inline_proof: {name} is not the text that its case changes")
    return " ".join(m[1].split()), m[2], t[:m.start()], t[m.end():]


def change(text, *pairs):
    for a, b in pairs:
        if a not in text:
            raise SystemExit(f"inline_proof: cases G and H: not in the text: {a}")
        text = text.replace(a, b)
    return text


def as_macro(name, params, body):
    return f"#define {name}({params}) " + body.strip().replace("\n", " \\\n") + "\n"


def common_forms(t, name, local, other):
    """The forms that leave the helper's text alone, but for the keyword, its place and its local's declaration."""
    sig, body, pre, post = helper_of(t, name)
    put = lambda x: pre + x + post  # noqa: E731
    first = "static int s_stabilize_on = 0;\n"
    proto = change(pre, (first, f"{first}static {sig};\n"))
    behind = "typedef struct {\n    float m[4][4];\n} RHR_MATRIX;"
    plain = f"static {sig}\n{body}"
    return [("`static inline`, as landed", t, ""), ("`inline` alone", put(f"inline {sig}\n{body}"), "equal"),
            ("plain `static`", put(plain), ""), ("not static", put(f"{sig}\n{body}"), ""),
            ("plain, a prototype first", proto + plain + post, ""),
            ("plain, behind its users", proto + change(post, (behind, plain + behind)), ""),
            ("plain, at the end of the file", proto + post + plain, ""),
            ("plain, the local `register`", put(change(plain, (f"    {local}*", f"    register {local}*"))), ""),
            *other(sig, body, put),
            ("plain, #pragma sym off round it", put(f"#pragma sym off\n{plain}#pragma sym reset\n"), "equal, refused"),
            ("a friend in a C++ class, #pragma cplusplus on and off round it", put(island(sig, body)), "equal, refused")]


def matrix_forms(t):
    """Case G: [(what is written, text of Rta.c, the verdict if it is equal)]."""
    init = "    struct _mdlmng *lpMdlMng = (struct _mdlmng *)mdl_handle;\n"
    test = "    if (lpMdlMng == NULL)\n    {\n        return;\n    }\n"
    cast = "((struct _mdlmng *)mdl_handle)"
    use = re.compile(rf"{MATRIX}\(s_RtaMng\.mdl_handle, pRtaTable->mdl_obj_id,\s*s_RtaMng\.buf_id, ([^;]*)\);")
    par = {"m": "unsigned int mdl_handle", "o": "unsigned int object_id", "b": "unsigned int buf_id", "t": "sceVu0FMATRIX mat"}
    arg = {"m": "s_RtaMng.mdl_handle", "o": "pRtaTable->mdl_obj_id", "b": "s_RtaMng.buf_id"}

    def calls(text, args):
        out, n = use.subn(lambda m: f"{MATRIX}({args(m[1])});", text)
        if n != 4:
            raise SystemExit(f"inline_proof: {MATRIX} has {n} calls that case G can change, not 4")
        return out

    def other(sig, body, put):
        bare = change(body, (init, ""), ("lpMdlMng == NULL", "mdl_handle == 0"), ("lpMdlMng->", f"{cast}->"))
        plain = lambda b, s=sig: put(f"static {s}\n{b}")  # noqa: E731
        void = f"static void {MATRIX}("
        none = change(test, ("lpMdlMng == NULL", "mdl_handle == 0"))
        switch = bare[bare.index("    switch"):bare.rindex("}")]
        local = lambda d, *p: plain(change(body, (init, f"    {d}\n"), *p))  # noqa: E731
        through = ("lpMdlMng->", "((struct _mdlmng *)lpMdlMng)->")
        out = [("plain, the local `const`", plain(change(body, ("struct _mdlmng *lp", "struct _mdlmng *const lp"))), ""),
               ("plain, the local set in a statement of its own", local("struct _mdlmng *lpMdlMng;\n\n    lpMdlMng = (struct _mdlmng *)mdl_handle;"), ""),
               ("plain, the local in a block behind the test", plain(change(bare, (none, none + "    {\n" + init))[:-2] + "    }\n}\n"), "")]
        for p in itertools.permutations("mobt"):
            o = calls(put(f"{void}{', '.join(par[c] for c in p)})\n{bare}"), lambda mat: ", ".join(mat if c == "t" else arg[c] for c in p))  # noqa: B023
            out.append((f"plain, no local, parameters in the order {', '.join(par[c].split()[-1] for c in p)}", o, ""))
        manager = change(bare, ("mdl_handle", "s_RtaMng.mdl_handle"), ("(buf_id)", "(s_RtaMng.buf_id)"))
        nested = f"static {sig.replace(MATRIX, 'CopyMdlObjWMat')}\n{{\n{switch}}}\n"
        out += [("plain, no local, the test on the cast", plain(change(bare, ("mdl_handle == 0", f"{cast} == NULL"))), ""),
                ("plain, no local, the `switch` inside the `if`", plain(f"{{\n    if (mdl_handle)\n    {{\n{switch}    }}\n}}\n"), ""),
                ("plain, no local, returns `int`", put(f"static {sig.replace('void', 'int', 1)}\n{change(bare, ('return;', 'return 0;'))[:-2]}    return 1;\n}}\n"), ""),
                ("plain, no local, `int mdl_handle`", plain(bare, sig.replace("unsigned int mdl_handle", "int mdl_handle")), ""),
                ("plain, no local, reads s_RtaMng itself", calls(put(f"{void}unsigned int object_id, sceVu0FMATRIX mat)\n{manager}"), lambda m: f"pRtaTable->mdl_obj_id, {m}"), ""),
                ("two nested plain helpers, the test in the outer one",
                 put(f"{nested}static {sig}\n{{\n{none}    CopyMdlObjWMat(mdl_handle, object_id, buf_id, mat);\n}}\n"), ""),
                ("plain, the pointer from a plain function that returns it",
                 put(f"static struct _mdlmng *GetMdlMng(unsigned int mdl_handle)\n{{\n    return (struct _mdlmng *)mdl_handle;\n}}\nstatic {sig}\n{change(bare, (cast, 'GetMdlMng(mdl_handle)'))}"), ""),
                ("plain, parameter `struct _mdlmng *`", calls(plain(change(body, (init, "")), sig.replace("unsigned int mdl_handle", "struct _mdlmng *lpMdlMng")),
                                                              lambda m: f"(struct _mdlmng *)s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id, s_RtaMng.buf_id, {m}"), ""),
                ("plain, parameter `void *`, cast at each use", calls(plain(bare, sig.replace("unsigned int mdl_handle", "void *mdl_handle")),
                                                                      lambda m: f"(void *)s_RtaMng.mdl_handle, pRtaTable->mdl_obj_id, s_RtaMng.buf_id, {m}"), CRUTCH),
                ("plain, local `unsigned int`, cast at each use", local("unsigned int lpMdlMng = mdl_handle;", ("lpMdlMng == NULL", "lpMdlMng == 0"), through), CRUTCH),
                ("plain, local `void *`, cast at each use", local("void *lpMdlMng = (void *)mdl_handle;", through), CRUTCH),
                ("plain, local `sceVu0FMATRIX **`, the members by number", local("sceVu0FMATRIX **lpMdlMng = (sceVu0FMATRIX **)mdl_handle;",
                                                                                ("lpMdlMng->lpObjMat", "lpMdlMng[4]"), ("lpMdlMng->lpShadowMat", "lpMdlMng[5]")), CRUTCH),
                ("a macro with the local", put(as_macro(MATRIX, "mdl_handle, object_id, buf_id, mat", change(body, (test, "    if (lpMdlMng != NULL)\n")))), "")]
        return out
    return common_forms(t, MATRIX, "struct _mdlmng ", other)


def wind_forms(t):
    """Case H, the same."""
    decl, get, use = "    BLAST_MNG *lpBlast;\n", "lpBlast = GetFirstBlastDir();", "lpBlast->Dir"

    def other(sig, body, put):
        plain = lambda *p: put(f"static {sig}\n{change(body, *p)}")  # noqa: E731
        block = re.search(r"        lpBlast = GetFirstBlastDir\(\);\n        if \(lpBlast\)\n", body)
        if not block:
            raise SystemExit(f"inline_proof: {WIND} is not the text that case H changes")
        through = (use, "((BLAST_MNG *)lpBlast)->Dir")
        return [("plain, the local in the block that uses it", plain((decl, ""), (f"        {get}", f"        BLAST_MNG *{get}")), ""),
                ("plain, no local, the function called twice", plain((decl, ""), (block[0], "        if (GetFirstBlastDir())\n"), (use, "GetFirstBlastDir()->Dir")), ""),
                ("plain, local `float *` to the member", plain((decl, "    float *lpBlast;\n"), (use, "lpBlast"), (get, "lpBlast = GetFirstBlastDir()->Dir;")), ""),
                ("plain, local `void *`, cast at its use", plain((decl, "    void *lpBlast;\n"), through), CRUTCH),
                ("plain, local `unsigned int`, cast at its use", plain((decl, "    unsigned int lpBlast;\n"), (get, "lpBlast = (unsigned int)GetFirstBlastDir();"), through), CRUTCH),
                ("a macro with the local", put(as_macro(WIND, "wind_vec, pos, id", body)), "")]
    return common_forms(t, WIND, "BLAST_MNG ", other)


def part_typed():
    """Cases G and H: the helpers of Rta.c with a typed local, against aug2's bytes, types and locals and the other images' bytes."""
    src, slugs = where("Rta.c"), ("usa", "pal", "jpn", "kor")
    want = {s: image_file(s, src) for s in slugs}
    rows = []
    for name, forms in ((MATRIX, matrix_forms), (WIND, wind_forms)):
        texts = {s: forms(Tree(slug=s).text(src)) for s in ("aug2", *slugs)}

        def elsewhere(job):
            slug, i = job
            path, msg = Tree({src: texts[slug][i][1]}, slug).compile(src, exe=CC / kuon_version.DISCS[slug].get("compiler", B38) / "mwccps2.exe")  # pal's is 3.0b52
            if not path.exists():
                return [f"does not compile: {msg[-100:]}"]
            obj = line_check.Obj(path)
            path.unlink()
            return [n for n, b in want[slug].items() if n not in obj.funcs or not obj.same_code(n, b)]
        numbers = range(len(texts["aug2"]))
        here = many(lambda i: told(src, {src: texts["aug2"][i][1]}), numbers)
        jobs = [(s, i) for s in slugs for i in numbers]
        there = dict(zip(jobs, many(elsewhere, jobs)))
        for i in numbers:
            what, _, equal = texts["aug2"][i]
            said_ = [f"{k}: {', '.join(v[:4])}{f' and {len(v) - 4} more' if len(v) > 4 else ''}" for k, v in here[i].items()]
            said_ += [f"{s}: {', '.join(there[s, i])}" for s in slugs if there[s, i]]
            rows.append(Row(name, what, "; ".join(said_) or "nothing differs", "breaks" if said_ else equal or ("equal" if not i else "REACHED")))
    return rows


def strip(t):
    return re.sub(r"/\*.*?\*/|//[^\n]*", " ", t, flags=re.S)


def friends(text):
    """The text with each keyword gone and each of its functions in a C++ class instead."""
    n = itertools.count(1)
    protos = []
    for m in list(re.finditer(r"(?m)^#define (\w+)\(([^)]*)\)((?:.*\\\n)+.*\n)", text)):
        k = re.search(r"\binline (void \w+_)##(\w+)(\([^)]*\))", re.sub(r"\\\n", " ", m[3]))
        if k:
            at = [p.strip() for p in m[2].split(",")].index(k[2])
            for u in re.findall(rf"(?m)^{m[1]}\(([^)]*)\)\n", text):
                protos.append(f"{k[1]}{u.split(',')[at].strip()}{' '.join(k[3].split())};\n")
            text = re.sub(rf"(?m)^{m[1]}\([^)]*\)\n", lambda u: f"#pragma cplusplus on\nextern \"C\" {{\nclass C{next(n)} {{\n{u[0]}}};\n}}\n"
                          "#pragma cplusplus off\n", text)
            text = text.replace(m[0], m[0].replace("inline ", "friend "))
    text = re.sub(r"(?ms)^(?:static )?inline ([^;{]*?\))[^;{)]*?(\{.*?^\}\n)", lambda m: island(m[1], m[2], next(n)), text)
    at = [m.end() for m in re.finditer(r"(?m)^#include.*\n", text)][-1]
    return text[:at] + "".join(protos) + text[at:]


def keyword_sites(text):
    """[(function, text without that one keyword)], through the file's own macros that define functions."""
    out = []
    for m in re.finditer(r"(?m)^((?:static )?)inline ([^;{#]*?\b(\w+)\()", text):
        out.append((m[3], text[:m.start()] + m[1] + m[2] + text[m.end():]))
    for m in re.finditer(r"(?m)^#define (\w+)\(([^)]*)\)((?:.*\\\n)+.*\n)", text):
        k = re.search(r"\binline ([^(]*?)(\w+_)##(\w+)\(", m[3])
        if not k:
            continue
        other = m[0].replace(m[1], m[1] + "_PLAIN", 1).replace("inline ", "", 1)
        at = [p.strip() for p in m[2].split(",")].index(k[3])
        for u in re.finditer(rf"(?m)^{m[1]}\(([^)]*)\)\n", text[m.end():]):
            a, b = m.end() + u.start(), m.end() + u.end()
            out.append((k[2] + u[1].split(",")[at].strip(), text[:m.end()] + other + text[m.end():a] + text[a:b].replace(m[1], m[1] + "_PLAIN") + text[b:]))
    return out


def part_minimal():
    """Remove the keyword from each function that has it, one at a time, and name what breaks."""
    tree, rows = Tree(), []
    for n in sorted(GAME):
        t = tree.text(where(n))
        if t is None or not re.search(r"\binline\b", strip(t)):
            continue
        users = SFX if n.endswith(".h") else [n]
        known = {u: tree.differs(where(u)) for u in users}

        def one(site):
            ds = {u: beyond(Tree({where(n): site[1]}).differs(where(u)), known[u]) for u in users}
            bad = "; ".join(f"{u}: {said(d)}" if len(users) > 1 else said(d) for u, d in ds.items() if d)
            return Row(f"{n}: {site[0]}", "keyword removed here alone", bad or "nothing breaks", "needed" if bad else "NOT NEEDED")
        sites = keyword_sites(t)
        types = type_witness(where(n), dict(sites))
        rows += [r._replace(types=types[k], verdict="needed" if types[k].startswith("not this form") else r.verdict)
                 for r, (k, _) in zip(many(one, sites), sites)]
        if len(sites) != len(re.findall(r"(?m)^[^/*#\n]*\binline\b", strip(t))) and not any("##" in q for q in t.splitlines()):
            rows.append(Row(n, "count of keywords", "a keyword was not found by the test", "UNTESTED"))
    return rows or [Row("no game source has the keyword", "search", "", "nothing to ask for")]


# ---------------------------------------------------------------- output

def cell(x):
    return " ".join(str(x).replace("|", "/").split())


def table(rows):
    head = ["Item", "Test", "Result", "Verdict", "Types in `.debug`"][:5 if any(r.types for r in rows) else 4]
    return "\n".join([f"| {' | '.join(head)} |", f"| {' | '.join('---' for _ in head)} |",
                      *(f"| {' | '.join(map(cell, r[:len(head)]))} |" for r in rows)])


def count(rows):
    c = collections.Counter(r.verdict for r in rows)
    return f"{len(rows)} rows, {c['UNTESTED']} untested: " + ", ".join(f"{v} {k}" for k, v in sorted(c.items(), key=lambda q: (-q[1], q[0])))


def main(argv):
    write, check = "--write" in argv, "--check" in argv
    parts = [a for a in argv if not a.startswith("-")] or list(PARTS)
    if (set(parts) - set(PARTS)) or ((write or check) and len(parts) < len(PARTS)):
        sys.exit(__doc__)
    if hashlib.sha1(EXE.b).hexdigest() != COMPILER:
        sys.exit(f"inline_proof: {EXE.path} is not the compiler this was read from")
    for d in ("small", "tree"):
        (WORK / d).mkdir(parents=True)
    try:
        got = {p: globals()["part_" + p]() for p in parts}
    finally:
        shutil.rmtree(WORK)
    text = DOC.read_text() if write or check else ""
    old = text
    for p, rows in got.items():
        print(f"== {p}: {count(rows)}")
        if not (write or check):
            for r in rows:
                print("  " + " | ".join(map(cell, r)).removesuffix(" | "))
        text = re.sub(rf"(<!-- {p} -->\n).*?(<!-- /{p} -->)", lambda m: m[1] + count(rows) + "\n\n" + table(rows) + "\n" + m[2], text, flags=re.S)
    if write:
        DOC.write_text(text)
    bad = sum(r.verdict in ("UNTESTED", "NOT NEEDED", "REACHED", "MIXED") for v in got.values() for r in v)
    if check and text != old:
        print("inline_proof: docs/INLINE_PROOF.md does not say what this run gives")
        bad += 1
    print("inline_proof: " + ("OK" if not bad else f"{bad} rows fail"))
    return 1 if bad else 0


COMPILER = "3666fadc0b90884012eeb21b57f092d98d6d909d"

if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
