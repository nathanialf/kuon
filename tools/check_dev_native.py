#!/usr/bin/env python3
"""
check_dev_native.py: refuse source that steers the compiler instead of
expressing what the code does.

The rule (CLAUDE.md, docs/MATCH.md): a committed function is what a
FromSoftware programmer would have written in 2003-2004 C for Metrowerks
CodeWarrior. A crutch is anything that emits no bytes of its own and exists
to change codegen. ICO's campaigns learned that the rule does not hold as
prose: register pins, empty asm barriers, `do { } while (0)` wrappers and
dead stores crept in as "ordinary C" and were retired later at a cost
larger than matching without them. So the checker is mechanical and runs in
the pre-commit hook on every staged source under Seimei/ and src/.

Refused, in the staged (or every tracked) source under Seimei/ and src/:
  1. inline assembly in any spelling: asm, __asm, __asm__, volatile or not.
     One form is not a crutch and passes: a statement whose whole template
     is a single instruction C cannot spell (MACHINE_ONLY: sync, ei, di),
     with no operand or clobber list, as in `__asm__ __volatile__("sync");`.
     It emits that instruction and nothing else, and a compiled function
     that holds one can only have been written that way (maintainer's
     ruling of 2026-12-28, docs/DECISIONS.md D6). A second form passes
     by the same reasoning (D6, 2026-12-30): one instruction C cannot
     spell whose value comes from or goes to a C expression
     (MACHINE_OPERAND: mfc0, mtc0, cache, cfc2, ctc2, and libgcc's multu),
     with its output and input operands and no clobber list. A clobber list, a second instruction,
     an empty template or file-scope assembly is still refused
  2. register pins: `register` storage class, `__asm__("reg")` on a variable
  3. attributes and pragmas that steer codegen: noinline, always_inline,
     flatten, optnone, optimize, hot, cold, noclone, used, naked,
     no_stack_protector, target, minsize, section; #pragma clang/GCC
     optimize|loop|unroll|inline; __builtin_expect, __builtin_assume,
     __builtin_unpredictable, __builtin_prefetch; `__declspec(...)`; and every
     `#pragma` other than `once`, `pack` and `options align` (Metrowerks'
     optimization_level, opt_*, dont_inline, inline_depth, auto_inline,
     peephole, scheduling, global_optimizer, optimize_for_size, push/pop
     and the rest change codegen per function or per file, which the flags
     rule forbids: flags are per prefix, config/flags.<slug>.txt)
  4. an empty `do { } while (0)` (or with only a null statement)
  5. `volatile` without a comment on the same line or the line above saying
     what the data model reason is (a value another thread or the hardware
     writes); the reason is the ruling that `volatile` is ordinary C. A
     cast of a literal address to a volatile pointer
     (`((volatile int *)0x10000010)`) is a hardware register by
     construction and needs no comment
  6. a symbol-name alias (`__asm__("name")` on a declaration) and
     `__attribute__((alias))`
  7. compiler-steering keywords through macros that hide them (the checker
     reads the preprocessed-looking text; a macro whose body carries one of
     the tokens above is refused where it is defined)

Allowed and not flagged: alignment (`alignas`, `__attribute__((aligned))`),
`static`, `const`, `#pragma once`, `#pragma pack` and
`#pragma options align` (layout facts, not codegen steers).

Exceptions live in tools/dev_native_allow.txt as
`<path> <count> `<line text>` <reason>`: the entry allows the lines of that
file whose text (stripped) is exactly the line text, and exactly <count> of
them. A file holding more matching lines than the count fails (a second site
needs its own ruling), and so does one holding fewer (a stale entry). An
allowed site is reported, never silent.

    check_dev_native.py              staged sources (pre-commit), else every tracked source
    check_dev_native.py <file>...    these files
    check_dev_native.py --self-test
"""
from __future__ import annotations

import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
ALLOW = REPO_ROOT / "tools" / "dev_native_allow.txt"
SRC_RE = re.compile(r"^(Seimei|src)/.*\.(c|cc|cpp|h|hpp|inc)$")

RULES = [
    ("inline assembly", re.compile(r"(?<![A-Za-z0-9_])(__asm__|__asm|asm)\s*(volatile\s*|__volatile__\s*)?[\(\{]")),
    ("register pin", re.compile(r"(?<![A-Za-z0-9_])register\s+[A-Za-z_]")),
    ("codegen-steering attribute",
     re.compile(r"__attribute__\s*\(\(\s*(noinline|always_inline|flatten|optnone|optimize|hot|cold|noclone|used|naked|"
                r"no_stack_protector|target|minsize|section|alias|weak|noipa)\b")),
    ("codegen-steering attribute", re.compile(r"\[\[\s*(gnu|clang)::(noinline|always_inline|flatten|optnone|hot|cold|"
                                               r"minsize|section|optimize|noipa)\b")),
    ("codegen-steering pragma", re.compile(r"^\s*#\s*pragma\s+(clang|GCC)\s+(optimize|loop|unroll|inline|push_options|pop_options)\b")),
    ("codegen-steering pragma", re.compile(r"^\s*#\s*pragma\s+(unroll|nounroll|optimize|inline|forceinline|auto_inline|intrinsic|function)\b")),
    ("codegen-steering builtin", re.compile(r"__builtin_(expect|assume|unpredictable|prefetch|unreachable|assume_aligned)\s*\(")),
    ("empty do-while wrapper", re.compile(r"\bdo\s*\{\s*;?\s*\}\s*while\s*\(\s*0\s*\)")),
    ("symbol alias", re.compile(r"\)\s*(__asm__|asm)\s*\(\s*\"")),
    ("pragma (only once, pack and options align are layout facts)",
     re.compile(r"^\s*#\s*pragma\s+(?!once\b|pack\b|options\s+align\b)")),
    ("__declspec", re.compile(r"(?<![A-Za-z0-9_])__declspec\s*\(")),
    ("hidden forceinline", re.compile(r"(?<![A-Za-z0-9_])__forceinline(?![A-Za-z0-9_])")),
]
# Instructions no C statement produces. Grows only by ruling.
# Game code only (not SCE's or GCC's own sources under src/sce/): the image
# records no compiler options, so an `inline` keyword there is a guess about
# the developer's text that steers the inliner (maintainer, 2026-12-31).
GAME_INLINE_RE = re.compile(r"(?<![A-Za-z0-9_])(__inline__|__inline|inline)\s+(?!assembly|asm)[A-Za-z_]")

MACHINE_ONLY = ("sync", "sync.l", "sync.p", "ei", "di")
MACHINE_ONLY_RE = re.compile(r"(?<![A-Za-z0-9_])(__asm__|__asm|asm)\s*(volatile\s*|__volatile__\s*)?\(\s*\"\s*("
                             + "|".join(re.escape(m) for m in MACHINE_ONLY) + r")\s*\"\s*\)\s*;")
# Instructions no C statement produces that carry a C value: operands, never clobbers.
MACHINE_OPERAND = ("mfc0", "mtc0", "cache", "cfc2", "ctc2", "multu", "mfpc", "mtpc")
MACHINE_OPERAND_RE = re.compile(r"(?<![A-Za-z0-9_])(__asm__|__asm|asm)\s*(volatile\s*|__volatile__\s*)?\(\s*\"\s*("
                                + "|".join(MACHINE_OPERAND) + r")\s[^\";\\]*\"\s*:[^:;]*(:[^:;]*)?\)\s*;")
VOLATILE_RE = re.compile(r"(?<![A-Za-z0-9_])volatile(?![A-Za-z0-9_])")
HW_REGISTER_RE = re.compile(r"\(\s*volatile\s+[A-Za-z_][A-Za-z0-9_ ]*\*\s*\)\s*0x[0-9A-Fa-f]+")


def strip_strings(line: str) -> str:
    """Blank out string and char literals so a word inside one is not a hit."""
    return re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', lambda m: " " * len(m.group(0)), line)


ALLOW_RE = re.compile(r"^(\S+)\s+(\d+)\s+`([^`]+)`\s+(.+)$")


def load_allow(path: Path = ALLOW) -> list[tuple[str, int, str, str]]:
    """Entries `<path> <count> `<line text>` <reason>`; a malformed entry is an error."""
    out = []
    if path.exists():
        for n, line in enumerate(path.read_text().splitlines(), 1):
            s = line.strip()
            if not s or s.startswith("#"):
                continue
            m = ALLOW_RE.match(s)
            if not m:
                raise SystemExit(f"check_dev_native: {path.name}:{n}: malformed entry "
                                 "(want `<path> <count> `<line text>` <reason>`)")
            out.append((m.group(1), int(m.group(2)), m.group(3).strip(), m.group(4)))
    return out


def check_file(path: Path, rel: str, allow) -> list[str]:
    problems = []
    try:
        lines = path.read_text(errors="replace").split("\n")
    except OSError as e:
        return [f"{rel}: {e}"]
    in_block_comment = False
    prev_had_comment = False
    used = {}  # entry index -> lines it allowed
    for i, raw in enumerate(lines, 1):
        line = raw
        # drop comments (block comments may span lines)
        code = ""
        j = 0
        had_comment = False
        while j < len(line):
            if in_block_comment:
                k = line.find("*/", j)
                had_comment = True
                if k < 0:
                    j = len(line)
                    break
                in_block_comment = False
                j = k + 2
                continue
            if line.startswith("//", j):
                had_comment = True
                break
            if line.startswith("/*", j):
                in_block_comment = True
                had_comment = True
                j += 2
                continue
            code += line[j]
            j += 1
        # the one allowed asm statement, and only inside a function (indented)
        if raw[:1] in (" ", "\t"):
            code = MACHINE_ONLY_RE.sub(";", code)
            code = MACHINE_OPERAND_RE.sub(";", code)
        code = strip_strings(code)
        hits = []
        for name, rx in RULES:
            if rx.search(code):
                hits.append(name)
        if not rel.startswith(("src/sce/", "src/include/")) and GAME_INLINE_RE.search(code):
            hits.append("inline keyword in game code")
        if VOLATILE_RE.search(HW_REGISTER_RE.sub("", code)) and not (had_comment or prev_had_comment):
            hits.append("volatile without a reason in a comment on this line or the line above")
        if hits:
            k = next((k for k, (p, _, text, _) in enumerate(allow) if p == rel and raw.strip() == text), None)
            if k is not None:
                used.setdefault(k, []).append(i)
                for name in hits:
                    print(f"check_dev_native: ALLOWED {rel}:{i}: {name} ({allow[k][3]})")
            else:
                for name in hits:
                    problems.append(f"{rel}:{i}: {name}: {raw.strip()[:100]}")
        prev_had_comment = had_comment
    for k, (p, count, text, _) in enumerate(allow):
        if p != rel:
            continue
        sites = used.get(k, [])
        if len(sites) > count:
            problems.append(f"{rel}: {len(sites)} sites of `{text}` (lines {', '.join(map(str, sites))}) "
                            f"where tools/dev_native_allow.txt allows {count}: a new site needs its own ruling")
        elif len(sites) < count:
            problems.append(f"{rel}: {len(sites)} sites of `{text}` where tools/dev_native_allow.txt "
                            f"allows {count}: a stale entry (correct its count or remove it)")
    return problems


def staged_or_tracked() -> list[str]:
    try:
        staged = subprocess.run(["git", "diff", "--cached", "--name-only", "--diff-filter=ACMR"],
                                cwd=REPO_ROOT, capture_output=True, text=True, check=True).stdout.split()
    except subprocess.CalledProcessError:
        staged = []
    if staged:
        return [f for f in staged if SRC_RE.match(f)]
    tracked = subprocess.run(["git", "ls-files", "--", "Seimei", "src"], cwd=REPO_ROOT,
                             capture_output=True, text=True, check=True).stdout.split()
    return [f for f in tracked if SRC_RE.match(f)]


def self_test() -> int:
    bad = [
        'int f(int x) { __asm__(""); return x; }',
        'int f(int x) { asm volatile("" ::: "memory"); return x; }',
        'register int r asm("rax") = 0;',
        'register int r = 0;',
        '__attribute__((noinline)) void g();',
        '[[gnu::always_inline]] inline void g();',
        '#pragma clang optimize off',
        '#pragma unroll',
        'if (__builtin_expect(x, 0)) {}',
        'do { } while (0);',
        'do { ; } while (0);',
        'void h() __asm__("real_name");',
        'volatile int counter;',
        '__forceinline int q();',
        '    __asm__ __volatile__("sync" : : : "memory");',
        '    __asm__("sync; nop");',
        '    __asm__("addu $2, $3, $4");',
        '__asm__("sync");',
        '#define SYNC() __asm__ __volatile__("sync")',
        '#pragma optimization_level 2',
        '#pragma dont_inline on',
        '#pragma push',
        '__declspec(section ".text") void k(void);',
        'inline int add(int a, int b) { return a + b; }',
        'static inline int one(void) { return 1; }',
    ]
    good = [
        'struct alignas(16) V { float x[4]; };',
        'typedef float V4 __attribute__((aligned(16)));',
        '/* the IOP writes this handle */ volatile int handle;',
        '// written by the audio thread\nvolatile int ready;',
        '#pragma once',
        '#pragma pack(1)',
        '    __asm__ __volatile__("sync");',
        '    __asm__("ei");',
        '#define GS_CSR ((volatile unsigned long *)0x12001000)',
        '#pragma options align=packed',
        'const char *s = "asm(\\"\\") inside a string is text";',
        'do { step(); } while (0);',
        'static int plain(int x) { return x * 2; }',
    ]
    import tempfile
    ok = True
    with tempfile.TemporaryDirectory() as d:
        for i, text in enumerate(bad):
            p = Path(d) / f"bad{i}.cpp"
            p.write_text(text + "\n")
            if not check_file(p, f"src/t/bad{i}.cpp", []):
                print(f"self-test: NOT refused: {text}")
                ok = False
        for i, text in enumerate(good):
            p = Path(d) / f"good{i}.cpp"
            p.write_text(text + "\n")
            r = check_file(p, f"src/t/good{i}.cpp", [])
            if r:
                print(f"self-test: wrongly refused: {text} -> {r}")
                ok = False
        # an entry allows its count of exact lines: one site passes, a second
        # (or none) fails, and a line that only starts with the text is not allowed
        barrier = '__asm__ __volatile__("" ::: "memory");'
        entry = [("src/t/a.h", 1, barrier, "ruling")]
        for text, want_ok in [(barrier, True), (barrier + "\n" + barrier, False), ("int x;", False),
                              (barrier[:-1] + " // more", False)]:
            p = Path(d) / "a.h"
            p.write_text(text + "\n")
            r = check_file(p, "src/t/a.h", entry)
            if bool(r) == want_ok:
                print(f"self-test: allow count wrong for {text!r} -> {r}")
                ok = False
    print("check_dev_native: self-test", "OK" if ok else "FAILED")
    return 0 if ok else 1


def main(argv=None) -> int:
    argv = sys.argv[1:] if argv is None else argv
    if argv == ["--self-test"]:
        return self_test()
    files = argv or staged_or_tracked()
    allow = load_allow()
    problems = []
    for f in files:
        p = REPO_ROOT / f
        if p.is_file():
            problems += check_file(p, f, allow)
    if problems:
        print("check_dev_native: REFUSED", file=sys.stderr)
        for pr in problems:
            print(f"  {pr}", file=sys.stderr)
        print("  A construct that emits no bytes and exists to steer the compiler is a crutch;\n"
              "  find the source shape instead (docs/MATCH.md, 'Crutches'). A ruled exception\n"
              "  goes in tools/dev_native_allow.txt with its reason.", file=sys.stderr)
        return 1
    print(f"check_dev_native: OK ({len(files)} source file(s))")
    return 0


if __name__ == "__main__":
    sys.exit(main())
