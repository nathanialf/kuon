#!/usr/bin/env python3
"""names_report.py: which names of the tree the image gives, and which are derived.

    names_report.py          print the table of docs/NAMES.md and what is wrong
    names_report.py --check  the same; exit 1 when something is wrong or the table is not the file's
    names_report.py --write  write the table into docs/NAMES.md
    names_report.py --list   every derived name: file, line, kind, name

A report, not part of the gate (docs/FINISHING.md F13). It reads the tracked
sources and `aug2`'s ELF (`.symtab`, `.debug`); the document holds counts and
names of our own, nothing of the base (docs/LEGAL.md).

A definition at file scope (function, variable, type, member, enumerator, macro) or a
label is looked up in the base:

function, variable  `.symtab`; `.debug` for a variable the link removed; a string that
                is the function's name (`__FUNCTION__`)
record tag, enumerator, member  the types of `.debug`
typedef, macro, label  nowhere: neither table records them

One the base does not have is derived. It is marked when a comment with the
word `derived` stands on the lines of its definition, directly above it, above
the run of definitions without a blank line that it is in, or in the comment
that opens the file. Wrong is: a derived name without a mark, and a mark that
names a function, variable, tag or enumerator the base has.

Names of `src/sce/` that are Sony's public API, the C library's, libgcc's or
the assembler's are PUBLIC below: the reason a name there needs no mark.

Locals and parameters of the game are not marked one by one. The compiler
records those it kept in `.debug`, and `tools/build.sh report` compares them
(column `names`); one it kept nowhere has no record and its name is derived.
This tool counts them: those are the rows `local` and `parameter`.
"""
from __future__ import annotations

import bisect
import collections
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from elftools.elf.elffile import ELFFile  # noqa: E402

import debug_dump as dd  # noqa: E402
import kuon_version  # noqa: E402

ROOT = kuon_version.ROOT
DOC = ROOT / "docs/NAMES.md"
BEGIN, END = "<!-- names_report: begin -->\n", "<!-- names_report: end -->\n"
DERIVED = re.compile(r"\bderived\b", re.I)
ABOUT_NAMES = re.compile(r"\bnam(?:e|es|ed)\b[^;:]*\bderived\b|\bderived\b[^;:]*\bnames?\b|\bmacros[^.;]*\bderived\b", re.I | re.S)
FIELDS = re.compile(r"\bfields?\b|\bmembers?\b", re.I)
KEYWORDS = set("if while for switch return sizeof int char short float void unsigned signed static struct union enum "
               "typedef const volatile extern inline register long double do else case default goto break".split())
# Names another file of the disc or a message gives; the comment at each has the reason.
ELSEWHERE = {
    "MemCopy": "FSSD.IRX's symbol table",
    "CallRpcSyncWait": "a message in the image, `<CallRpcSyncWait> ...`",
    "_CallRpcSyncWait": "FSMFSTRM.IRX's symbol table",
    "_GetInfo": "FSSDIVAG.IRX's symbol table",
    "_LinkInfo": "FSSDIVAG.IRX's symbol table",
    "_UnlinkInfo": "FSSDIVAG.IRX's symbol table",
}
# Public names, by where they stand or how they are spelled.
PUBLIC_PATHS = re.compile(r"src/sce/(libc|libgcc|libm|crt)[/.0]|src/include/(sce/(sys/|math|fp-bit|libgcc2|libc_internal|"
                          r"locale|reent|stdarg|stddef|stdlib|stdio|string|ctype|errno|signal|unistd|tconfig|_G_|eeregs|ck01)|stdarg)")
PUBLIC_NAMES = re.compile(r"_?_?i?sce[A-Z]\w*|SCE_\w+|SCECd\w+|u_long128|NULL|FLT_MAX|size_t|t(?:GS|D)_\w+|SIF_\w+|SD_\w+|InfoMode\w+")


def comments(text):
    return [(m.start(), m.end()) for m in
            re.finditer(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|/\*.*?\*/|//[^\n]*', text, re.S) if m[0][0] == "/"]


def blank(match):
    return re.sub(r"[^\n]", " ", match if isinstance(match, str) else match[0])


def kuon_elf_strings(path):
    elf = ELFFile(open(path, "rb"))
    return b"\0".join(seg.data() for seg in elf.iter_segments() if seg["p_type"] == "PT_LOAD")


class Base:
    """The names `aug2`'s ELF records."""

    def __init__(self):
        p = kuon_version.paths("aug2")
        dump = dd.Dump(p["baseelf"])
        self.symbols = {re.sub(r"\$.*|@.*", "", s.name) for s in
                        ELFFile(open(p["baseelf"], "rb")).get_section_by_name(".symtab").iter_symbols()}
        # what `__FUNCTION__` left: a string that is a function's name and nothing else
        segment = kuon_elf_strings(p["baseelf"])
        self.strings = {m[1].decode() for m in re.finditer(rb"(?<=\0)([A-Za-z_]\w{4,})(?=\0)", segment)}
        self.tags, self.members, self.enumerators, self.locals = set(), set(), set(), {}
        for raw, units in dump.files.items():
            path = raw.replace("\\", "/").split("/cs4/", 1)[1]
            for die in (d for u in units for d in u.kids):
                if die.tag in (dd.GLOBAL_VAR, dd.LOCAL_VAR):
                    self.symbols.add(die.name())
                elif die.tag in (dd.STRUCT, dd.UNION):
                    self.tags.add(die.name())
                    self.members |= {k.name() for k in die.kids if k.tag == dd.MEMBER}
                elif die.tag == dd.ENUM:
                    self.tags.add(die.name())
                    self.enumerators |= {n for n, _ in dump.enumerators(die)}
                elif die.tag in (dd.SUB, dd.GLOBAL_SUB):
                    self.locals[path, die.name()] = {k.name() for k in walk(die)}

    def has(self, kind, name):
        return name in {"function": self.symbols | self.strings, "variable": self.symbols, "record or enumeration tag": self.tags,
                        "member": self.members, "enumerator": self.enumerators}.get(kind, ())


def walk(die):
    for k in die.kids:
        yield k
        yield from walk(k)


Def = collections.namedtuple("Def", "path line kind name version marked")
Owned = collections.namedtuple("Owned", "first last")


def declared(text):
    """The names a declaration without its initialiser declares."""
    text = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", " ", text)
    out, part, depth = [], "", 0
    for ch in text + ",":
        depth += (ch in "([{") - (ch in ")]}")
        if ch == "," and depth <= 0:
            pointer = re.search(r"\(\s*\*+\s*(\w+)", part)
            plain = re.search(r"(\w+)\s*(?:\[.*\]\s*)?(?::\s*\w+\s*)?$", part.split("=")[0].strip(), re.S)
            m = pointer or plain
            if m and m[1] not in KEYWORDS and not m[1].isdigit():
                out.append(m[1])
            part = ""
        else:
            part += ch
    return out


def definitions(path, text, types):
    """[(first offset, last offset, kind, name, function)] of a C source or header."""
    code = list(text)
    for s, e in comments(text):
        code[s:e] = blank(text[s:e])
    code = re.sub(r'"(?:\\.|[^"\\\n])*"', lambda m: '"' + " " * (len(m[0]) - 2) + '"', "".join(code))
    out = [(m.start(), m.end(), "macro" if m[2] else "constant", m[1], None) for m in
           re.finditer(r"(?m)^[ \t]*#[ \t]*define[ \t]+(\w+)\b(\()?(?=[^\n]*\S)(?:[^\n\\]|\\\n|\\.)*", code)
           if m[2] or code[m.end(1):m.end()].strip()]
    code = re.sub(r"(?m)^[ \t]*#(?:[^\n\\]|\\\n|\\.)*", blank, code)
    code = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", blank, code)
    stack, start, opened, function, parens, inside = [], 0, 0, None, 0, []
    i, n = 0, len(code)
    while i < n:
        ch = code[i]
        parens += (ch == "(") - (ch == ")")
        if ch not in "{};:" or parens > 0 and ch != "{" and ch != "}" or parens > 0 and not (stack and stack[-1] == "init"):
            i += 1
            continue
        head = code[start:i]
        first = start + len(head) - len(head.lstrip())
        text_ = head.strip()
        top = stack[-1] if stack else "file"
        word = re.match(r"\w*", text_)[0]
        if ch == ":":
            if top in ("function", "block") and re.fullmatch(r"\w+", text_) and text_ != "default":
                out.append((first, i, "label", text_, function))
                start = i + 1
            i += 1
            continue
        if top == "init":
            stack += ["init"] if ch == "{" else []
            if ch == "}":
                stack.pop()
            i += 1
            continue
        if ch == "{":
            tag = re.match(r"(?:typedef\s+|static\s+|const\s+)*(struct|union|enum)\b\s*(\w*)$", text_)
            if tag:
                stack.append("enum" if tag[1] == "enum" else "record")
                opened = first if top != "record" else opened
                if tag[2]:
                    out.append((first, i, "record or enumeration tag", tag[2], function))
            elif top == "record":
                stack.append("record")
            elif re.search(r"=\s*(\([^()]*(\([^()]*\))?[^()]*\)\s*)?$", text_) or parens > 0:
                stack.append("init")
                i += 1
                continue
            elif top == "file":
                stack.append("function")
                m = re.search(r"(\w+)\s*\(", text_)
                function = m[1] if m else None
                if m:
                    out.append((first, i, "function", m[1], None))
                    for name in declared(text_[m.end():text_.rfind(")")]):
                        if name not in ("void",):
                            out.append((first, i, "parameter", name, function))
            else:
                stack.append("block")
        elif ch == "}":
            closed = stack.pop() if stack else "file"
            if closed == "enum":
                for m in re.finditer(r"(?:^|,)\s*(\w+)[^,]*", head):
                    at = start + m.start(1)
                    inside.append(len(out))
                    out.append((at, start + m.end(1), "enumerator", m[1], function))
            if closed in ("record", "enum"):
                end = code.find(";", i)
                tail = code[i + 1:end]
                outer = stack[-1] if stack else "file"
                is_typedef = outer == "file" and code[opened:opened + 7] == "typedef"
                for name in declared(tail) if tail.strip() else ():
                    kind = "typedef" if is_typedef else "member" if outer == "record" else \
                        "variable" if outer == "file" else "local"
                    if kind == "member":
                        inside.append(len(out))
                    out.append((i, end, kind, name, function))
                    if is_typedef:
                        out[-1] = (opened, end, kind, name, function)
                i = end
                if outer != "record":
                    for k in inside:
                        out[k] += (Owned(opened, end),)
                    inside = []
            if not stack:
                function = None
        elif text_:
            if word == "typedef":
                out += [(first, i, "typedef", x, function) for x in declared(text_[7:])]
            elif top == "record":
                for x in declared(text_):
                    inside.append(len(out))
                    out.append((first, i, "member", x, function))
            elif word in types and not (top == "file" and re.match(r"[^=]*\w\s*\(", text_) and not re.match(r"[^=(]*\(\s*\*", text_)) \
                    and not re.fullmatch(r"(struct|union|enum)\s+\w+", text_):
                kind = "variable" if top == "file" else "local"
                out += [(first, i, kind, x, function) for x in declared(text_)]
        start = i + 1
        i += 1
    return out


def scan():
    base = Base()
    listed = subprocess.run(["git", "-C", str(ROOT), "ls-files", "Seimei", "src"], capture_output=True, text=True, check=True)
    texts = {f: (ROOT / f).read_text(encoding="latin1") for f in listed.stdout.split() if f.endswith((".c", ".h"))}
    types = KEYWORDS - set("if while for switch return sizeof do else case default goto break typedef extern".split())
    for t in texts.values():
        types |= set(re.findall(r"^\}\s*(?:__attribute__\s*\(\(.*?\)\)+\s*)?(\w+)\s*(?:__attribute__.*)?;", t, re.M))
        types |= set(re.findall(r"typedef[^;{]*?(\w+)(?:\[[^]]*\])*\s*(?:__attribute__[^;]*)?;", t))
    # a static function may share its name with another file's: which of the two the base has, it does not say
    at_file_scope = collections.defaultdict(set)
    for f, t in texts.items():
        for m in re.finditer(r"(?m)^\w[\w \t*]*?(\w+)\([^;{}]*\)[^;{}()]*\{", t):
            at_file_scope[m[1]].add(f)
    found, wrong = [], []
    for path, text in texts.items():
        lines = text.split("\n")
        starts = [0]
        for line in lines:
            starts.append(starts[-1] + len(line) + 1)
        line_of = lambda at: bisect.bisect_right(starts, at) - 1  # noqa: E731
        spans = [(line_of(s), line_of(e - 1), text[s:e]) for s, e in comments(text)]
        says = [(a, z, c) for a, z, c in spans if DERIVED.search(c)]
        whole = next((c for a, z, c in says[:1] if a <= 1 and ABOUT_NAMES.search(c)), "")
        # the parts a file's opening comment covers
        covers = set()
        if whole:
            for words, kinds in ((r"\btypes?\b", ("typedef", "record or enumeration tag")), (r"\bmacros?\b", ("macro", "constant")),
                                 (r"\bmembers\b|\bfields?\b", ("member",)), (r"\benumerators?\b|\btypes\b", ("enumerator",)), (r"\bvariables\b", ("variable",)),
                                 (r"\bfunctions? names?\b|^[^.]*functions, |\bits functions,", ("function",))):
                if re.search(words, whole):
                    covers |= set(kinds)
            covers |= {("function", w) for w in re.findall(r"\w+", whole)}
        version, versions = [], []
        for line in lines:
            m = re.match(r"\s*#\s*(ifdef|ifndef|if|else|endif)\b(.*)", line)
            if m:
                if m[1] == "endif":
                    version[-1:] = []
                elif m[1] == "else":
                    version[-1:] = ["not (" + version[-1] + ")"]
                else:
                    version.append(("not " if m[1] == "ifndef" else "") + m[2].strip())
            versions.append(any("VERSION_" in v for v in version))
        alone = [(s, z, c) for s, z, c in says if re.match(r"\s*/\*", lines[s]) and
                 not re.sub(r"/\*.*?\*/", "", "\n".join(lines[s:z + 1]), flags=re.S).strip()]

        def above(at):
            while at > 0 and re.match(r"\s*#\s*(if|else)", lines[at - 1]):
                at -= 1
            return next((c for _, z, c in alone if z == at - 1), None)

        defs = definitions(path, text, types)
        first_lines = {line_of(d[0]) for d in defs if d[2] not in ("local", "parameter", "member", "enumerator")}

        def heading(at, kind):
            """The comment above a definition, or above the run without a blank line that it is in."""
            own = above(at)
            top = at
            while top > 0 and lines[top - 1].strip():
                top -= 1
                if top in first_lines and above(top) and re.search(r"names", above(top)):
                    return above(top)
                if re.search(r"names", next((c for s, z, c in alone if s == top), "")):
                    return next(c for s, z, c in alone if s == top)
            return own or ""

        def on_name(c, first, last, kind, name):
            """Whether a mark is on this name and not on another of the line: a function's stands behind its
            parameters, an enumerator's directly behind it."""
            at = text.find(c, first)
            if kind == "function":
                closed = first + text[first:last].rfind(")")
                while text.count("(", first, closed + 1) - text.count(")", first, closed + 1) > 0:
                    closed += 1
                return at > closed and not re.search(r"[;)]", text[closed + 1:at])
            return kind != "enumerator" or not re.search(r"[A-Za-z}]", text[last:at])

        for first, last, kind, name, function, *owner in defs:
            if name in KEYWORDS:
                continue
            a, z = line_of(first), line_of(last)
            if kind in ("local", "parameter"):
                known = base.locals.get((path, function))
                if known is None or name in known or name in base.symbols:
                    continue
            on = [c for s, e, c in says if s in (a, z) or e in (a, z) or kind == "function" and a <= s <= z or
                  kind in ("macro", "constant") and s == a]
            if kind == "typedef":
                on = [c for s, e, c in says if s == z or s == a and not FIELDS.search(c)]
            if base.has(kind, name) or path.startswith("src/") and name in base.symbols:
                own = [c for c in on if re.fullmatch(r"/\*\s*derived name\s*\*/", c) and on_name(c, first, last, kind, name)]
                if kind != "member" and own and len(at_file_scope[name]) < 2:
                    wrong.append(f"{path}:{a + 1}: {kind} {name} is marked derived and the base has it")
                continue
            if name in ELSEWHERE:
                continue
            if owner:
                a2, z2 = line_of(owner[0].first), line_of(owner[0].last)
                on += [c for s, e, c in says if (s in (a2, z2) or e == a2 - 1) and
                       (kind == "member" and (s == z2 or FIELDS.search(c)) or re.search(r"names|enumerators", c))]
                on += [heading(a2, kind)] if re.search(r"names", heading(a2, kind)) else []
            marked = bool(on) or bool(heading(a, kind)) or kind in covers or (kind, name) in covers
            if name in ("NULL", "FLT_MAX") or path.startswith("src/") and (PUBLIC_PATHS.match(path) or PUBLIC_NAMES.fullmatch(name)):
                marked = None
            found.append(Def(path, a + 1, kind, name, versions[a], marked))
        # a prototype or the other target's copy of the definition can carry the mark
        have = {(d.kind, d.name) for d in found if d.path == path and d.marked} | {
            ("function", m[1]) for m in re.finditer(r"(\w+)\([^;{}]*\);[ \t]*/\* derived names? \*/", text)}
        found = [d._replace(marked=True) if d.path == path and d.marked is False and (d.kind, d.name) in have else d for d in found]
    return found, wrong


REASONS = (
    ("function", "never emitted: its calls are expanded in place and `.symtab` has only what was linked; or a later version's"),
    ("variable", "a later version's own; an array sized at compile time; a kernel patch's, linked as bytes without symbols"),
    ("record or enumeration tag", "in a file without `.debug` (`src/`), or no emitted function used the record"),
    ("typedef", "`.debug` has the record without a name when it had no tag: a typedef's name is not recorded"),
    ("member", "the record is in a file without `.debug` (`src/`), or in none the base's `.debug` lists"),
    ("enumerator", "the enumeration is not in `.debug`: no function the base has used its type"),
    ("constant", "`#define` names are gone after the preprocessor"),
    ("macro", "the same, with parameters"),
    ("local", "the compiler records a local it kept; one it removed or an expanded function's is nowhere"),
    ("parameter", "an expanded function's, or one the compiler dropped"),
    ("label", "no table records a label"),
)
KINDS = [k for k, _ in REASONS]


def area(path):
    parts = path.split("/")[:-1]
    if parts[0] == "Seimei":
        return "/".join(parts[:3])
    return "src/include" if parts[1] == "include" else "/".join(parts[:3])


def table(found):
    """The part of docs/NAMES.md between the markers."""
    count = collections.Counter((area(d.path), d.kind) for d in found if d.marked is not None)
    version = collections.Counter(d.kind for d in found if d.marked is not None and d.version)
    public = collections.Counter(d.kind for d in found if d.marked is None)
    out = ["| Directory | " + " | ".join(KINDS) + " |", "|---|" + "---:|" * len(KINDS)]
    for a in sorted({a for a, _ in count}):
        out.append(f"| `{a}` | " + " | ".join(str(count[a, k] or "") for k in KINDS) + " |")
    out += ["| **all** | " + " | ".join(str(sum(n for (_, k2), n in count.items() if k2 == k)) for k in KINDS) + " |", "",
            "| Kind | Derived | of these in a version's text | Public | Why it stays |", "|---|---:|---:|---:|---|"]
    out += [f"| {k} | {sum(n for (_, k2), n in count.items() if k2 == k)} | {version[k]} | {public[k]} | {why} |" for k, why in REASONS]
    return "\n".join(out) + "\n"


def main() -> int:
    args = sys.argv[1:]
    if args not in ([], ["--check"], ["--write"], ["--list"]):
        print(__doc__)
        return 2
    found, wrong = scan()
    if args == ["--list"]:
        for d in found:
            if d.marked is not None:
                print(f"{d.path}:{d.line}: {d.kind} {d.name}" + (" (version text)" if d.version else ""))
        return 0
    wrong += [f"{d.path}:{d.line}: {d.kind} {d.name} is derived and has no mark" for d in found
              if d.marked is False and d.kind not in ("local", "parameter", "label")]
    new = table(found)
    text = DOC.read_text()
    head, rest = text.split(BEGIN)
    old, tail = rest.split(END)
    if args == ["--write"]:
        DOC.write_text(head + BEGIN + new + END + tail)
    elif old != new:
        wrong.append(f"{DOC.relative_to(ROOT)}: the table is not this tree's; run tools/names_report.py --write")
    print(new)
    print("\n".join(wrong) if wrong else "names_report: OK, every derived name is marked and no mark is on a name the base has")
    return bool(wrong)


if __name__ == "__main__":
    sys.exit(main())
