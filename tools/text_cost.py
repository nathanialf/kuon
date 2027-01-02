#!/usr/bin/env python3
"""text_cost.py: what a source's text costs the compiler's counter and heap, and what the base says it held.

    text_cost.py                  the headers of the game's files: cost, fit and place of each
    text_cost.py <header.h> ...   a header's records in text order with the base's order beside them
    text_cost.py --heads          per source: what its headers cost the counter in the base, and here
    text_cost.py --fit            what is short of that, and what the headers' macros and constants
                                  would cost as functions and as enumerations
    text_cost.py --costs <source.c> ...
                                  each function of a source, an SDK's too, in units: what a header would
                                  cost that held it `inline`
    text_cost.py --check          the cost model against our own build: exit 1 if it misses one
    text_cost.py --lost [<source.c> ...]
                                  the places inside the sources where the base counts more or less than we do

Two witnesses measure text that left no byte (docs/DECISIONS.md, "What a header
held"): the counter behind `@<n>` and `<name>$<n>`, and the place of a file's type
records in the compiler's heap, which is their order in `.debug`. `Text` reads a
source's headers as mwccps2 does and keeps both as it goes. Measured with every
allocation of 3.0b38 traced over the 209 game files, 833691 events without a
difference. In bytes of heap, rounded up to 8:

    a name lexed for the first time   its length + 12 (keywords, macros, parameters and members too;
                                      names in a macro's body at the #define; none in skipped text)
    #include                          the name as typed and the full path, each a name once; the full path
                                      + 1 every time; 0x130 when the file is read. A file with #pragma once
                                      costs its base name and 0x30 more, and nothing when named again by it
    #define                           0x10, a parameter 4; the body + 1, a parameter in it 2
    record, enumeration 0x18          tag 0x18; member 0x18, bit-field 0x28, enumerator 0x30
    pointer 0x10, array 0x18 a dimension, function 0x20, parameter 0x18 (an array or a function 0x28)
    typedef 0x20, variable or prototype 0x50 once, 8 more for a variable without extern
    a nameless member                 0x18 for each member inside it but one, at the end of the record

and of the counter, at file scope: a function with its body 3, 1 more when it returns a
record; a parameter 1, a record by value of more than 8 bytes 2 more; an enumeration
without a tag 1; a string of a static initialiser 1, unless an earlier one has its text
or it fills an array of characters; all else 0. In a body:

    local 1, used or not, static or not; with `const` and a constant 2; an enumeration 1
    initialised array or record, compound literal 2, the second is its image's number;
                          a compound literal 2 more at the function's end
    if 2, else 1, switch 1, each case, default and label 1
    while 4, do 3, for 3 and its condition 1; behind the body of a while, a do or a for with a condition 1
    && and || 1 each where they branch: at the top of a condition, behind ! and brackets
    a call that returns a record 2 at the function's end, none when a plain variable takes it
    operand of a GNU asm 2, a float one that qmtc2 reads 2 more
    an empty else, a default that only breaks, if (0) and the like: what they cost elsewhere
    0: calls, expressions, ?:, sizeof, return, break, blocks, empty statements, asm without operands

All this is counted while the source is read. Behind its last line the code of the functions is
made, from the last to the first, and the counter goes on: strings and jump tables are
numbered there, and a function expanded in another counts again at each expansion. What that
takes depends on the code, so there is no model of it here: compile a text and compare.

The report: `seen by` the files that read the header, `count` and `bytes` its
own text in the first of them (`-` bytes behind a function's body, whose heap is not
modelled), `own turn` the files in which its records stand in the base's order when
only the header as a whole may move, of those that use three or more. A file short
of that holds text the header lacks BETWEEN two records, or a record in the wrong
place. `one place` the files that one address in the heap satisfies, against the
headers of RULER, which stand at one address in every file. Records only: an array
of a basic type may be anyone's.

`--lost` lists the intervals between two numbered symbols (counter_check.py pairs them) that
differ: base less ours, our lines between the two (`+` the code made behind them,
too: the lines then run to the file's end), and the functions. The lines are those of
the target's own text, build/<slug>/tree/. A minus means that our text has what the developers' had not.
What a plus of few units can be is in the table above; the number never says which. It reads build/<slug>/kuon.elf and the user's own ELF;
the base's order goes to stdout and is never tracked. A REPORT, not a gate.
"""
from __future__ import annotations

import collections
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import counter_check  # noqa: E402
import debug_dump as dd  # noqa: E402
import kuon_version  # noqa: E402
import lost_text  # noqa: E402
from compile_game import GAME  # noqa: E402
from elftools.elf.elffile import ELFFile  # noqa: E402
from kuon_elf import obj_path  # noqa: E402
from version_text import target_tree  # noqa: E402

ROOT = str(kuon_version.ROOT)
BUCKETS, TURN = 1024, 4096  # the compiler's table of types: bits 2 to 11 of an address
START = (0x50 + 80616) % TURN  # of the first text of a file: the heap's first block here and what is in it
# the headers whose records stand at one address in all files of Seimei/src that read them
PREAMBLE = ("src/include/sce/eekernel.h", "src/include/sce/eestruct.h", "src/include/sce/libgraph.h", "src/include/sce/libvu0.h",
            "Seimei/src/Pad.h", "Seimei/src/Main.h", "Seimei/src/Model.h")
RULER = ("src/include/sce/eestruct.h", "Seimei/src/Pad.h", "Seimei/src/Main.h", "Seimei/src/Model.h")
# names the compiler knows before the first line, those that a source here uses
KNOWN = {"__FILE__", "__PTRDIFF_TYPE__", "__SIZE_TYPE__", "__builtin_args_info", "__builtin_next_arg", "__fixunsdfdi",
         "memcpy", "off", "pragma", "strcpy", "this"}
TOKEN = re.compile(r"""\s+|/\*.*?\*/|//[^\n]*|(?P<id>[A-Za-z_$][\w$]*)|(?P<num>\.?\d(?:[eEpP][+-]|[\w.])*)
    |(?P<str>L?"(?:\\.|[^"\\])*")|(?P<chr>L?'(?:\\.|[^'\\])*')
    |(?P<op>\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\#\#|.)""", re.S | re.X)
BYTES = {"char": 1, "short": 2, "long": 8, "double": 8}
BASIC = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned"}
QUALIFIERS = {"const", "volatile", "__extension__"}
ASSIGN = ("=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=")
STORAGE = {"extern", "static", "inline", "__inline__", "__inline", "register", "auto"}
Header = collections.namedtuple("Header", "path heap count")
Record = collections.namedtuple("Record", "heap part kind tag members where")
Row = collections.namedtuple("Row", "heap part where name kind ours base")
Cost = collections.namedtuple("Cost", "number count what line function")  # the counter before it, what it takes


def up(n):
    return n + 7 & ~7


class End(Exception):
    """The source's first function or initialiser: the headers are over."""


class Text:
    """A source read to its first function: .heap and .count as they go, .records, .headers.
    With `whole` the source is read to its end, for the counter alone: .costs, a Cost for each step."""

    def __init__(self, source, tree, whole=False):
        self.source, self.tree, self.whole = source, tree, whole
        self.costs, self.strings, self.function, self.late = [], set(), "", 0
        # a record type's bytes (roughly), the functions that return one, the records whose strings fill arrays
        self.size, self.makers, self.texts = {}, set(), set()
        self.large, self.floats = 0, set()  # of a function: its parameters that are records by value, the float ones
        self.shared = False  # the function is `inline` without `static`: its strings and statics are the linker's
        self.dirs = [d for d, _, _ in os.walk(os.path.join(tree, "Seimei"))]
        self.dirs += [os.path.join(ROOT, "src/include"), os.path.join(ROOT, f"build/{kuon_version.version()}/inc"), os.path.join(ROOT, "src/include/sce"), os.path.dirname(source)]
        self.heap, self.count = 0, 1
        self.part = 0  # the bodies and initialisers so far: the place behind one is not known
        self.names, self.scope, self.objects, self.tags, self.once = set(KNOWN), set(), set(), {}, set()
        self.macros = {"__SIZE_TYPE__": (None, "unsigned int"), "__PTRDIFF_TYPE__": (None, "int")}
        self.typedefs = {}  # name -> what it is: "a" an array, "p" a pointer, "f" a function, "" else
        self.records, self.headers, self.arrays = [], {}, []
        self.stack, self.pending, self.token = [], [], None
        self.push(source)
        try:
            self.next()
            while self.token:
                self.declaration()
        except End:
            pass

    # ---- the heap ------------------------------------------------------
    def take(self, size):
        self.heap += size
        return self.heap - size

    def name(self, text):
        if text not in self.names:
            self.names.add(text)
            self.take(up(len(text) + 12))

    def enter(self, name):
        """A name into the scope's table."""
        self.take(8 if name in self.scope else 16)
        self.scope.add(name)

    # ---- the counter ---------------------------------------------------
    def line(self):
        """The line of the source the token read last ends on; 0 in a header."""
        if len(self.stack) > 1:
            return 0
        if not self.stack:
            return self.costs[-1].line if self.costs else 0
        _, text, at, *_ = self.stack[0]
        return text.count("\n", 0, at) + text.count("\1", 0, at) + 1

    def step(self, count, what):
        if count:
            self.costs.append(Cost(self.count, int(count), what, self.line(), self.function))
            self.count += int(count)

    # ---- files and tokens ----------------------------------------------
    def find(self, typed):
        for d in (os.path.dirname(self.source), *self.dirs):
            path = os.path.normpath(os.path.join(d, typed))
            if os.path.isfile(path):
                return path
        raise SystemExit(f"text_cost: {self.stack[-1][0]}: no {typed}")

    def full(self, path):
        """The name the compiler has for a file."""
        rel = os.path.relpath(path, self.tree if path.startswith(self.tree + os.sep) else ROOT)
        return "C:\\cs4\\" + rel.replace("/", "\\")

    def push(self, path):
        with open(path, encoding="latin-1") as f:
            self.stack.append([path, f.read().replace("\\\n", "\x01"), 0, [], True, [self.heap, self.count], self.part])

    def pop(self):
        """The header is over: its own text's cost, without what it includes."""
        path, *_, start, part = self.stack.pop()
        heap, count = self.heap - start[0], self.count - start[1]
        self.headers.setdefault(path, Header(path, None if self.part > part else heap, count))
        if self.stack:
            self.stack[-1][5][0] += heap
            self.stack[-1][5][1] += count

    def raw(self):
        """The next token of the text, its directives carried out."""
        while self.stack:
            f = self.stack[-1]
            text, at = f[1], f[2]
            while at < len(text):
                if text[at] in " \t\r\x01\f\n":
                    f[4] |= text[at] == "\n"
                    at += 1
                elif text.startswith("/*", at):
                    at = text.find("*/", at + 2) + 2 or len(text)
                elif text.startswith("//", at):
                    at = text.find("\n", at) if "\n" in text[at:] else len(text)
                else:
                    break
            f[2] = at
            if at >= len(text):
                self.pop()
                continue
            end = text.find("\n", at)
            end = len(text) if end < 0 else end
            if f[4] and text[at] == "#":
                line = text[at + 1:end]
                comment = line.rfind("/*")
                if comment >= 0 and "*/" not in line[comment:]:  # one that runs on
                    line = line[:comment]
                    end = text.find("\n", text.find("*/", end))
                f[2] = end
                self.directive(f, line.replace("\x01", " "))
                continue
            f[4] = False
            if not all(f[3]):
                f[2] = end
                continue
            m = TOKEN.match(text, at)
            f[2] = m.end()
            if m.lastgroup == "id":
                self.name(m[0])
            return m.lastgroup, m[0].replace("\x01", ""), frozenset()
        return None

    def read(self):
        return self.pending.pop(0) if self.pending else self.raw()

    def next(self):
        """The next token behind the macros; one is read ahead, as the compiler does."""
        while True:
            t = self.token = self.read()
            if t is None or t[0] != "id" or t[1] not in self.macros or t[1] in t[2]:
                return
            params, body = self.macros[t[1]]
            args = [[]]
            if params is not None:
                n = self.read()
                if n is None or n[1] != "(":
                    self.pending[:0] = [n] if n else []
                    return
                depth = 0
                while True:
                    n = self.read()
                    depth += (n[1] in "([{") - (n[1] in ")]}")
                    if depth < 0:
                        break
                    if n[1] == "," and not depth:
                        args.append([])
                    else:
                        args[-1].append(n)
            out = []
            if "##" in body:
                body = re.sub(r"\w+", lambda m: "".join(x[1] for x in args[params.index(m[0])])
                              if m[0] in (params or ()) and re.search(r"##\s*$", m.string[:m.start()]) else m[0], body)
                body = re.sub(r"\s*##\s*", "", body)
            for m in TOKEN.finditer(body):
                if params and m[0] in params:
                    i = params.index(m[0])
                    out += args[i] if i < len(args) else []
                elif m.lastgroup:
                    if m.lastgroup == "id":
                        self.name(m[0])
                    out.append((m.lastgroup, m[0], t[2] | {t[1]}))
            self.pending[:0] = out

    def directive(self, f, line):
        line = re.sub(r"//.*", "", re.sub(r"/\*.*?\*/", " ", line)).strip()
        m = re.match(r"([A-Za-z_]\w*)\s*(.*)$", line, re.S)
        if not m:
            return
        word, rest = m.groups()
        self.name(word)
        groups = f[3]  # True: read; False: left out; None: left out for good
        if word in ("if", "ifdef", "ifndef"):
            if not all(groups):
                groups.append(None)
            elif word == "if":
                groups.append(bool(self.condition(rest)))
            else:
                self.name(rest.split()[0])
                groups.append((rest.split()[0] in self.macros) == (word == "ifdef"))
        elif word == "else":
            groups[-1] = None if groups[-1] is None else not groups[-1]
        elif word == "elif":
            if groups[-1] is not None:
                groups[-1] = None if groups[-1] else bool(self.condition(rest))
        elif word == "endif":
            groups.pop()
        elif not all(groups):
            return
        elif word == "include":
            quote, typed = rest.strip()[0], rest.strip()[1:-1]
            if typed.lower() in self.once:
                return
            path = self.find(typed)
            full = self.full(path)
            self.name(quote + "$" + typed.lower())
            self.take(up(len(full) + 1))
            self.name(quote + full.lower())
            if path not in self.once:
                self.take(0x130)
                self.push(path)
        elif word == "pragma":
            for w in re.findall(r"[A-Za-z_]\w*", rest):
                self.name(w)
            if rest.split()[:1] == ["once"]:
                base = os.path.basename(f[0]).lower()
                self.name('"$' + base)
                self.take(0x30)
                self.once |= {f[0], base}
        elif word == "undef":
            self.name(rest.split()[0])
            self.macros.pop(rest.split()[0], None)
        elif word == "define":
            self.define(rest)

    def define(self, rest):
        m = re.match(r"([A-Za-z_$][\w$]*)(\(([^)]*)\))?", rest)
        self.name(m[1])
        params = None
        if m[2]:
            params = ["__VA_ARGS__" if x.strip() == "..." else x.strip() for x in m[3].split(",") if x.strip()]
            for x in params:
                self.name(x)
        self.take(up(0x10 + 4 * len(params or ())))
        body = re.sub(r"\s+", " ", rest[m.end():]).strip()
        kept, i = "", 0
        while i < len(body):
            j = i + 1
            if body[i] in "\"'":
                while body[j] != body[i]:
                    j += 2 if body[j] == "\\" else 1
                j += 1
                kept += body[i:j]
            elif body[i].isalpha() or body[i] in "_$":  # `f` of `1.0f` is a name too
                while j < len(body) and (body[j].isalnum() or body[j] in "_$"):
                    j += 1
                self.name(body[i:j])
                if params and body[i:j] in params:
                    kept = kept[:-1] if kept.endswith("#") and not kept.endswith("##") else kept
                    kept += "\2\2"
                else:
                    kept += body[i:j]
            else:
                kept += body[i]
            i = j
        if body:
            self.take(up(len(kept.replace("##", "")) + 1))
        self.macros[m[1]] = params, body

    def condition(self, text):
        for w in re.findall(r"[A-Za-z_]\w*", text):
            self.name(w)
        text = re.sub(r"defined\s*\(?\s*(\w+)\s*\)?", lambda m: str(int(m[1] in self.macros)), text)
        text = re.sub(r"[A-Za-z_]\w*", lambda m: (self.macros.get(m[0], (0, ""))[1] or "0"), text)
        text = re.sub(r"!(?!=)", " not ", text.replace("&&", " and ").replace("||", " or "))
        return eval(text, {"__builtins__": {}})  # noqa: S307 (our own headers' constant expressions)

    # ---- declarations --------------------------------------------------
    def at(self, *texts):
        return self.token is not None and self.token[1] in texts

    def eat(self, text):
        if not self.at(text):
            f = self.stack[-1] if self.stack else [self.source, "", 0]
            raise SystemExit(f"text_cost: {f[0]}:{f[1].count(chr(10), 0, f[2]) + 1}: {text!r} expected, not {self.token}")
        self.next()

    def skip(self, *ends):
        """To one of the ends, outside brackets."""
        depth = 0
        while depth or not self.at(*ends):
            depth += self.at("(", "[", "{") - self.at(")", "]", "}")
            self.next()

    def attributes(self):
        while self.at("__attribute__"):
            self.next()
            self.next()
            self.skip(")")
            self.next()

    def specifiers(self):
        """-> (what it is, storage words, members inside a record, an enumeration without a tag?, `void` alone?)"""
        got, words, inside, nameless, alone = None, set(), 0, False, False
        self.basic, self.record_type = None, None
        while self.token:
            text = self.token[1]
            if text in STORAGE or text == "typedef":
                words.add(text)
                self.next()
            elif text == "__attribute__":
                self.attributes()
            elif text in QUALIFIERS:
                self.next()
            elif text in BASIC:
                self.basic = text
                alone = text == "void" and got is None
                got = ""
                self.next()
            elif text in ("struct", "union"):
                inside = self.record(text)
                self.record_type = self.record_name
                got = "record"
            elif text == "enum":
                nameless = self.enumeration()
                got = ""
            elif got is None and text in self.typedefs:
                got = self.typedefs[text]
                self.record_type = text if text in self.size else None
                if got == "p":
                    self.take(0x10)
                self.next()
            else:
                break
        return got, words, inside, nameless, alone

    def record(self, kind):
        self.next()
        self.attributes()
        tag = None
        if self.token[0] == "id":
            tag = self.token[1]
            self.next()
        self.record_name = tag or f"<{self.heap}>"
        mine = self.record_name
        if tag is None or tag not in self.tags:
            heap = self.take(0x18)
            if tag:
                self.take(8)
                self.enter(tag)
                self.tags[tag] = heap
        else:
            heap = self.tags[tag]
        if not self.at("{"):
            return 0
        where = self.stack[-1][0]
        self.next()
        members, inside, more, sizes = [], 0, 0, []
        while not self.at("}"):
            got, _, sub, _, _ = self.specifiers()
            text = self.basic == "char" or self.record_type in self.texts
            while True:
                pointer = self.at("*")
                name, _, what = self.declarator()
                one = BYTES.get(self.basic, 4) if self.record_type is None else self.size.get(self.record_type, 0)
                sizes.append(4 if pointer or what in ("p", "f") else one * self.extent)
                if text and not pointer and (what == "a" or self.record_type):
                    self.texts.add(mine)
                if self.at(":"):
                    self.next()
                    sizes[-1] = int(self.token[1], 0) / 8 if self.token[1].isdigit() else 4
                    self.skip(",", ";")
                    self.take(0x10)
                self.attributes()
                self.take(0x18)
                if name:
                    members.append(name)
                    inside += 1
                elif got == "record":
                    inside += sub
                    more += max(sub - 1, 0)
                if not self.at(","):
                    break
                self.next()
            self.eat(";")
        self.take(0x18 * more)
        self.records.append(Record(heap, self.part, kind, tag, tuple(members), where))
        self.next()
        self.attributes()
        self.record_name = mine
        self.size[mine] = (max if kind == "union" else sum)(sizes, **({"default": 0} if kind == "union" else {}))
        return inside

    def enumeration(self):
        self.next()
        tag = None
        if self.token[0] == "id":
            tag = self.token[1]
            self.next()
        if not self.at("{"):
            return False
        heap, where, names = self.take(0x18), self.stack[-1][0], []
        if tag:
            self.take(8)
            self.enter(tag)
        self.next()
        while not self.at("}"):
            names.append(self.token[1])
            self.next()
            if self.at("="):
                self.skip(",", "}")
            self.take(0x20)
            self.enter(names[-1])
            if self.at(","):
                self.next()
        self.next()
        self.records.append(Record(heap, self.part, "enum", tag, tuple(names), where))
        return tag is None

    def declarator(self):
        """-> (name, parameters of a function, what the name is)"""
        pointers, name, inner, params = 0, None, None, None
        while self.at("*"):
            self.next()
            self.take(0x10)
            pointers += 1
            while self.at(*QUALIFIERS):
                self.next()
        if self.at("("):
            self.next()
            name, params, inner = self.declarator()
            self.eat(")")
        elif self.token[0] == "id":
            name = self.token[1]
            self.next()
        own = None
        if self.at("("):
            own = self.parameters()
            self.take(0x20)
        sizes, extent = 0, 1
        while self.at("["):
            self.next()
            extent *= int(self.token[1], 0) if self.token[1].isdigit() else 99
            self.skip("]")
            self.next()
            sizes += 1
        for _ in range(sizes):
            self.arrays.append((self.take(0x18), self.part, name, self.stack[-1][0] if self.stack else self.source))
        self.extent = extent
        return name, params if inner else own, inner or ("f" if own is not None else "a" if sizes else "p" if pointers else "")

    def parameters(self):
        self.next()
        out, large, floats = [], 0, set()
        while not self.at(")"):
            if self.at("..."):
                self.next()
                break
            got, _, _, _, alone = self.specifiers()
            pointer = self.at("*")
            if alone and self.at(")"):
                break
            record, real = self.record_type, self.basic == "float"
            name, _, what = self.declarator()
            large += not pointer and not what and self.size.get(record, 0) > 8
            floats |= {name} if real and not pointer and not what else set()
            if what in ("a", "f") or (got == "a" and not pointer and not what):
                self.take(0x10)
            self.take(0x18)
            out.append(name)
            if self.at(","):
                self.next()
        self.eat(")")
        self.large, self.floats = large, floats
        return out

    def declaration(self):
        if self.at(";"):
            self.next()
            return
        got, words, _, nameless, _ = self.specifiers()
        record = self.record_type
        while True:
            name, pointer = None, self.at("*")
            if not self.at(";"):
                name, params, what = self.declarator()
                self.attributes()
                if record and not pointer:
                    if "typedef" in words and not what:
                        self.size[name] = self.size.get(record, 0)
                        self.texts |= {name} if record in self.texts else set()
                    elif what == "f":
                        self.makers.add(name)
            if nameless:
                self.name(f"@enum${self.count}" + os.path.basename(self.source).replace(".", "_"))
                self.step(1, "enum")
                nameless = False
            if name is None:
                break
            if "typedef" in words:
                if name not in self.typedefs:
                    self.typedefs[name] = what or ("a" if got == "a" and not pointer else "")
                    self.take(0x10)
                    self.enter(name)
            else:
                if name not in self.objects:
                    self.objects.add(name)
                    self.take(0x40)
                    self.enter(name)
                if self.at("{", "="):
                    if len(self.stack) < 2 and not self.whole:
                        raise End
                    self.part += 1
                    if self.at("{"):
                        self.shared = "static" not in words and bool(words & {"inline", "__inline", "__inline__"})
                        self.body(name, len(params))
                        return
                    self.next()
                    self.initialiser(self.fills(what, pointer, record))
                elif params is None and "extern" not in words:
                    self.take(8)
            if not self.at(","):
                break
            self.next()
        self.next()

    def fills(self, what, pointer, record):
        """Whether the strings of an initialiser fill arrays of char."""
        return not pointer and (self.basic == "char" and what == "a" or record in self.texts)

    def initialiser(self, text=False):
        """Of a variable with static storage, or of a local aggregate; `text`: of an array of char,
        which a string fills. A string that an initialiser above has takes nothing."""
        depth, string = 0, ""
        while depth or not self.at(",", ";"):
            depth += self.at("(", "[", "{") - self.at(")", "]", "}")
            string += self.token[1] if self.token[0] == "str" else ""
            self.next()
            if string and not text and not (self.token and self.token[0] == "str"):
                self.step(string not in self.strings, "string")
                self.strings.add(string)
                string = ""

    # ---- a function's body: the counter alone --------------------------
    def body(self, name, params):
        self.names |= {"__func__", "__FUNCTION__", "__PRETTY_FUNCTION__"}
        self.function, self.late = name, 0
        self.step(3, "function " + name)
        self.step(params + (name in self.makers) + 2 * self.large, "parameters")
        self.next()
        outer = dict(self.typedefs)
        while not self.at("}"):
            self.statement()
        self.typedefs = outer
        self.step(self.late, "compound literals and records returned, at the end")
        self.function = ""
        self.next()

    def expression(self, *ends):
        """To one of the ends; gives the tokens."""
        depth, out = 0, []
        while depth or not self.at(*ends):
            depth += self.at("(", "[", "{") - self.at(")", "]", "}")
            closed = self.at(")")
            out.append(self.token[1])
            string = self.token[0] == "str"
            self.next()
            self.step(string and self.shared and not (self.token and self.token[0] == "str"), "string")
            if closed and self.at("{"):
                self.step(2, "compound literal")
                self.late += 2
            if out[-1] in self.makers and self.at("("):
                # a variable, or what stands at its start, takes the record as it comes
                self.late += 2 * (not re.fullmatch(r"\w+( \. \w+| \[ 0 \])* = \w+", " ".join(out)))
        return out

    def group(self):
        """The bracketed expression behind a keyword; gives what its && and || take."""
        self.next()
        self.next()
        tokens = self.expression(")")
        self.next()
        return logical(tokens)

    def statement(self):
        word = self.token[1]
        if word == ";":
            self.next()
        elif word == "{":
            outer = dict(self.typedefs)
            self.next()
            while not self.at("}"):
                self.statement()
            self.typedefs = outer
            self.next()
        elif word == "if":
            self.step(self.group(), "&& ||")
            self.step(2, "if")
            self.statement()
            if self.at("else"):
                self.step(1, "else")
                self.next()
                self.statement()
        elif word == "while":
            self.step(4, "while")
            more = self.group()
            self.statement()
            self.step(1 + more, "while, behind its body")
        elif word == "switch":
            self.group()
            self.step(1, "switch")
            self.statement()
        elif word == "for":
            self.step(3, "for")
            self.next()
            self.next()
            self.expression(";")
            self.next()
            tokens = self.expression(";")
            self.step(tokens != [], "for with a condition")
            self.next()
            self.expression(")")
            self.next()
            self.statement()
            self.step(tokens != [] and 1 + logical(tokens), "for, behind its body")
        elif word == "do":
            self.step(3, "do")
            self.next()
            self.statement()
            self.step(1 + self.group(), "do, behind its body")
            self.next()
        elif word in ("case", "default"):
            self.step(1, word)
            self.next()
            self.expression(":")
            self.next()
        elif word in ("asm", "__asm__"):
            self.next()
            while not self.at("("):
                self.next()
            self.next()
            part = depth = count = 0
            text = self.token[1]
            while depth or not self.at(")"):
                part += self.at(":") and not depth
                if self.token[1] in self.floats and depth == 1 and re.search(rf"qmtc2 %{count - 1}\b", text):
                    self.step(2, "a float in an integer register")
                operand = self.at("(") and not depth and part in (1, 2)
                self.step(2 * operand, "asm operand")
                count += operand
                depth += self.at("(") - self.at(")")
                self.next()
            self.next()
            self.next()
        elif word in BASIC | QUALIFIERS | STORAGE | {"struct", "union", "enum", "typedef"} or word in self.typedefs:
            self.local()
        else:
            if len(self.expression(";", ":")) == 1:
                self.step(self.at(":"), "label")
            elif self.at(":"):
                self.expression(";")
            self.next()

    def local(self):
        constant, kept = self.token[1] == "const", len(self.records)
        got, words, *_ = self.specifiers()
        record = self.record_type
        for r in self.records[kept:]:
            self.step(r.kind == "enum", "enum")
        while not self.at(";"):
            if self.at(","):
                self.next()
            pointer = self.at("*")
            name, params, what = self.declarator()
            self.attributes()
            if "typedef" in words:
                self.typedefs[name] = what or ("a" if got == "a" and not pointer else "")
            elif "extern" not in words and params is None:
                self.typedefs.pop(name, None)  # the variable hides a type of its name
                self.step(not self.shared or "static" not in words, ("static " if "static" in words else "local ") + name)
                if self.at("="):
                    self.next()
                    if "static" in words:
                        self.initialiser(self.fills(what, pointer, record))
                    else:
                        if self.at("{"):
                            self.initialiser(self.fills(what, pointer, record))
                            self.step(1, "its image")
                            continue
                        self.step((what or got) == "a" and self.token[0] == "str", "its image")
                        tokens = self.expression(",", ";")
                        constant = constant and not what and not got and not [t for t in tokens if (t[0].isalpha() or t[0] == "_") and t not in BASIC]
                        self.step(constant, "constant")
        self.next()


def logical(tokens):
    """The && and || of a condition that branch: those of its top, behind `!` and brackets."""
    while tokens and tokens[0] == "!" and closes(tokens, 1) == len(tokens) - 1:
        tokens = tokens[1:]
    if tokens and closes(tokens, 0) == len(tokens) - 1:
        return logical(tokens[1:-1])
    for words in (",", "?", *ASSIGN), ("||",), ("&&",):
        parts, depth = [[]], 0
        for t in tokens:
            depth += (t in "([{") - (t in ")]}")
            if t in words and not depth:
                parts.append([])
            else:
                parts[-1].append(t)
        if len(parts) > 1:
            return 0 if words[0] == "," else len(parts) - 1 + sum(map(logical, parts))
    return 0


def closes(tokens, at):
    """Where the bracket that opens at a place closes, or None."""
    depth = 0
    for i in range(at, len(tokens)):
        depth += (tokens[i] in "([{") - (tokens[i] in ")]}")
        if not depth:
            return i if i > at and tokens[at] == "(" else None
    return None


# ---- the two builds' type records ------------------------------------------
def below(die):
    for k in die.kids:
        yield k
        yield from below(k)


def targets(t):
    """The records a type points to."""
    while t[0] in ("ptr", "array"):
        if t[0] == "ptr" and t[1][0] == "ref":
            yield t[1][1]
        t = t[-1]


class Side:
    """A build's .debug: for a file the order of its records by what they say, each once."""

    def __init__(self, path):
        self.dump = dd.Dump(path)

    def units(self, source):
        return next((u for f, u in self.dump.files.items() if f.replace("\\", "/").endswith("/" + source)), ())

    def order(self, source):
        keys = [k for k, _ in lost_text.sequence(self.dump, source)]
        n = collections.Counter(keys)
        return {k: i for i, k in enumerate(keys) if n[k] == 1}

    def records(self, source):
        """({(kind, members): what it says}, {name of an array: what it says}, what a pointer leads to)"""
        memo, types, arrays, pointed = {}, {}, {}, set()
        dump = self.dump
        text = {}
        for u in self.units(source):
            for d in u.kids:
                if d.tag in lost_text.TYPES:
                    key = (dump.type_key(("ref", d.off), memo) if d.tag in (dd.ARRAY, dd.SUBTYPE) else dump.key(d.off, memo))
                    text[d.off] = f"{d.tag:x} {key}"
                    if d.tag in dd.KIND:
                        members = [e[0] for e in dump.enumerators(d)] if d.tag == dd.ENUM else [k.name() for k in d.kids if k.name()]
                        types[dd.KIND[d.tag], tuple(members)] = text[d.off]
        for u in self.units(source):
            for d in (u, *below(u)):
                if any(a in d.at for a in dd.TYPE_ATTRS):
                    t = dump.typeof(d)
                    pointed |= {text.get(o) for o in targets(t)}
                    if t[0] == "ref" and t[1] in text and text[t[1]].startswith(f"{dd.ARRAY:x} "):
                        arrays.setdefault(d.name(), text[t[1]])
                if d.tag == dd.ARRAY:
                    pointed |= {text.get(o) for o in targets(dump.array(d))}
        return types, arrays, pointed


class File:
    """One source: its headers' records with their place in our heap and in both builds' orders."""

    def __init__(self, source, tree, ours, base):
        self.source, self.text = source, Text(os.path.join(tree, source), tree)
        types, arrays, pointed = ours.records(source)
        mine, theirs = ours.order(source), base.order(source)
        self.rows = {}  # what the record says -> (place in the heap, header, name, place in ours, in the base)
        seen = set()
        alike = collections.Counter((r.kind, r.members) for r in self.text.records)  # two such records are not told apart
        for heap, part, kind, tag, members, where in self.text.records:
            self.add(types.get((kind, members)) if alike[kind, members] == 1 else None, heap, part, where, tag or (members[0] if members else "-"), kind, mine, theirs, pointed, seen)
        with open(self.text.source, encoding="latin-1") as f:
            own = set(re.findall(r"^\w[^;=(]*?(\w+)\[", f.read(), re.M))  # a variable has the type of its last declaration
        for heap, part, name, where in self.text.arrays:
            key = arrays.get(name) if name not in own else None
            if key and ("struct" in key or "union" in key):
                self.add(key, heap, part, where, f"{name}[]", "", mine, theirs, pointed, seen)

    def add(self, key, heap, part, where, name, kind, mine, theirs, pointed, seen):
        if key in mine and key in theirs and key not in pointed and key not in seen and where != self.text.source:
            self.rows[key] = Row(heap, part, where, name, kind, mine[key], theirs[key])
        seen.add(key)

    def of(self, header):
        """A header's records in the base's order; of one cut by a function's body the longer part."""
        rows = [r for r in self.rows.values() if r.where == header]
        part = collections.Counter(r.part for r in rows).most_common(1)
        return sorted((r for r in rows if r.part == part[0][0]), key=lambda r: r.base)


def rising(values):
    return all(a <= b for a, b in zip(values, values[1:]))


def outside(rows):
    """The records that no turn of the header as a whole puts in the base's order."""
    return len(rows) - max(lost_text.longest([(r.heap - t.heap) % TURN for r in rows]) for t in rows)


def spans(values):
    out = []
    for v in values:
        if out and v == out[-1][1] + 8:
            out[-1][1] = v
        else:
            out.append([v, v])
    return " ".join(f"{a}-{b}" for a, b in out)


def run(values):
    """The places of a longest rising run."""
    best = []
    for i, v in enumerate(values):
        n, k = max(((best[k][0], k) for k in range(i) if values[k] <= v), default=(0, None))
        best.append((n + 1, k))
    at = max(range(len(best)), key=lambda i: best[i][0], default=None)
    out = set()
    while at is not None:
        out.add(at)
        at = best[at][1]
    return out


def check(files):
    """The model's places against the order of our own build. A record may stand earlier than its
    place: a pointer that a function's body makes leads to it, and writes it first."""
    count = early = bad = 0
    for f in files:
        rows = sorted((r for r in f.rows.values() if not r.part), key=lambda r: r.ours)
        place = [(START + r.heap) % TURN for r in rows]
        kept = run(place)
        count += len(rows)
        for i in set(range(len(rows))) - kept:
            behind = min((k for k in kept if k > i), default=None)
            if behind is not None and place[i] > place[behind]:
                early += 1
            else:
                bad += 1
                print(f"{f.source}: {rows[i].name} is not where the model has it, {place[i]}")
    print(f"text_cost: {count} records of the headers of {len(files)} files: {count - early - bad} stand in our build's .debug "
          f"where the model has them, {early} earlier by a pointer, {bad} elsewhere")
    return 1 if bad else 0


def numbers(sources, tree, build):
    """The model's numbers against the names of our own objects: every image, static and
    __FUNCTION__, and nothing else below the count at the source's end."""
    bad = count = 0
    for source in sources:
        text = Text(os.path.join(tree, source), tree, True)
        named, images = {}, set()
        for c, after in zip(text.costs, [*text.costs[1:], None]):
            if c.what.startswith("static "):
                named[c.number] = c.what.removeprefix("static ")
            elif c.what.startswith("function "):
                named[c.number + 1 + (after.count if after and after.what == "parameters" else 0)] = "__FUNCTION__"
            elif c.what in ("its image", "string"):
                images.add(c.number)
            elif c.what == "compound literal":
                images.add(c.number + 1)
        with open(obj_path(build, source), "rb") as f:
            names = [x.name for x in ELFFile(f).get_section_by_name(".symtab").iter_symbols()]
        for name in names:
            n = counter_check.number(name)
            if n is None:
                continue
            count += 1
            if n < text.count and not (n in images if name.startswith("@") else named.get(n) == name.rsplit("$", 1)[0]):
                bad += 1
                print(f"{source}: {name} is not where the model has it")
            elif n >= text.count and not name.startswith("@"):
                bad += 1
                print(f"{source}: {name} is behind the model's end, {text.count}")
    print(f"text_cost: {count} numbered symbols of our {len(sources)} objects, {bad} where the model has none")
    return 1 if bad else 0


def intervals(p, sources, tree):
    """[(source, base less ours, kind, lines, functions)] of the intervals between two numbered symbols."""
    base, out = counter_check.Base(p["baseelf"]), []
    for source in sources:
        problem, rows, facts = counter_check.check(p, base, source, "", True)
        if problem:
            raise SystemExit(f"text_cost: {source}: {problem}")
        costs = Text(os.path.join(tree, source), tree, True).costs if len(rows) > 1 else []
        with open(os.path.join(tree, source), encoding="latin-1") as f:
            last = len(f.readlines())

        def line(number):
            return next(c.line for c in costs if c.number <= number < c.number + c.count)

        for a, b in zip(rows, rows[1:]):
            kind = a.phase if a.phase == b.phase else "both"
            lines = "code" if kind == "codegen" else f"{line(a.ours)}-{line(b.ours) if kind == 'parse' else f'{last}+'}"
            functions = counter_check.between(facts["order"], a, b) or f"between {b.owner} and {a.owner}"
            out.append((source, (b.base - a.base) - (b.ours - a.ours), kind, lines, functions))
    return out


def lost(p, sources, tree):
    """The intervals that differ."""
    total = collections.Counter()
    for source, by, kind, lines, functions in intervals(p, sources, tree):
        total[kind, (by > 0) - (by < 0)] += 1
        if by:
            print(f"{source.removeprefix('Seimei/'):<32}{by:>+6}  {lines:<12} {functions}")
    for kind, what in ("parse", "text"), ("codegen", "code"), ("both", "text and code"):
        print(f"text_cost: intervals of {what}: {total[kind, 0]} equal, {total[kind, 1]} where the base has more, {total[kind, -1]} where it has less")


def detail(files, name):
    """A header's records in text order; the base's order pooled over the files, from the header's first record on."""
    header = next((h for f in files for h in f.text.headers if h.endswith("/" + name.removeprefix("./"))), None)
    if header is None:
        raise SystemExit(f"text_cost: no game file includes {name}")
    place, wins, label, users = {}, collections.Counter(), {}, collections.Counter()
    for f in files:
        mine = f.of(header)
        rows = sorted(((k, r) for k, r in f.rows.items() if r in mine), key=lambda x: x[1].heap)
        users.update(k for k, _ in rows)
        if len(rows) < 2:
            continue
        for k, r in rows:
            place.setdefault(k, r.heap - rows[0][1].heap)
            label.setdefault(k, r.name)
        first = rows[0][1].base
        cycle = [k for k, _ in sorted(rows, key=lambda x: (x[1].base < first, x[1].base))]
        wins.update((a, b) for i, a in enumerate(cycle) for b in cycle[i + 1:])
    score = {a: sum(wins[a, b] > wins[b, a] for b in place) for a in place}
    rank = {k: i for i, k in enumerate(sorted(place, key=lambda k: -score[k]))}
    print(f"{os.path.relpath(header, ROOT)}: bytes behind its first used record, the same by {TURN}, place in the base, files")
    for k in sorted(place, key=place.get):
        print(f"{place[k]:8}{place[k] % TURN:6}{rank[k]:5}{users[k]:5}  {label[k]}")


def report(files, tree):
    def short(path):
        return os.path.relpath(path, tree if path.startswith(tree + os.sep) else ROOT)

    seen = collections.defaultdict(list)
    for f in files:
        for h in f.text.headers.values():
            seen[h.path].append(f)
    place = ruler(files, tree, short)
    print(f"{'header':<44}{'seen by':>8}{'count':>6}{'bytes':>7}{'outside':>12}{'one place':>12}  at")
    for path, fs in sorted(seen.items(), key=lambda x: (-len(x[1]), x[0])):
        used = [r for r in (f.of(path) for f in fs) if len(r) > 2]
        good, n, at = one_place(fs, path, place) if short(path) not in RULER else (0, 0, "the ruler")
        costs = [f.text.headers[path] for f in fs]
        heap = next((h.heap for h in costs if h.heap is not None), "-")
        print(f"{short(path):<44}{len(fs):>8}{costs[0].count:>6}{heap:>7}"
              f"{f'{sum(map(outside, used))} of {sum(map(len, used))}' if used else '-':>12}{f'{good} of {n}' if n else '-':>12}  {at}")
    held = [v for v in ([v for _, v in ruled(f, place)] for f in files) if len(v) > 1]
    print(f"text_cost: with one address for each of the {len(RULER)} ruler headers {sum(map(rising, held))} of {len(held)} files "
          f"have their records in the base's order, {sum(len(v) - lost_text.longest(v) for v in held)} of {sum(map(len, held))} records are outside it")


def ruler(files, tree, short):
    """{what a record of a RULER header says: its address in the base}. The headers are read one
    behind the other, as the one header that every file includes first would read them, and each
    one's turn is climbed to the best fit."""
    probe = os.path.join(tree, os.pardir, "text_cost.c")
    with open(probe, "w", encoding="ascii") as f:
        f.write("".join(f'#include "{h.split("/", 2)[-1]}"\n' for h in PREAMBLE) + "int end;\n")
    text = Text(probe, tree)
    at = {(r.where, r.kind, r.tag or r.members[0]): r.heap for r in reversed(text.records)}
    at |= {(where, "", f"{name}[]"): heap for heap, _, name, where in reversed(text.arrays)}
    own, groups = {}, collections.Counter()
    for f in files:
        keys = []
        for k, (_, _, where, name, kind, _, there) in f.rows.items():
            if short(where) in RULER and (where, kind, name) in at:
                # the tag of a GIF packet stands apart from the registers in front of it
                own[k] = "GIF tag" if name == "NLOOP" else short(where), at[where, kind, name]
                keys.append((there, k))
        if len(keys) > 1:
            groups[tuple(k for _, k in sorted(keys))] += 1

    def wrong(turn):
        n = 0
        for keys, c in groups.items():
            v = [(own[k][1] + turn[own[k][0]]) % TURN for k in keys]
            n += c * sum(a > b for i, a in enumerate(v) for b in v[i + 1:])
        return n

    best, heads = None, sorted({h for h, _ in own.values()})
    for start in range(0, TURN, 512):
        turn = {h: (start + i * 1024) % TURN for i, h in enumerate(heads)}
        for step in (64, 64, 8, 8):
            for h in heads:
                turn[h] = min(range(turn[h] % step, TURN, step), key=lambda t: wrong({**turn, h: t}))
        if best is None or wrong(turn) < wrong(best):
            best = turn
    return {k: (o + best[h]) % TURN for k, (h, o) in own.items()}


def ruled(f, place):
    return sorted((f.rows[k].base, place[k]) for k in f.rows if k in place)


def one_place(files, header, place):
    """(files that the best address serves, files that can tell, that address' span)"""
    good, n = collections.Counter(), 0
    for f in files:
        mine, marks = f.of(header), ruled(f, place)
        if not mine or len(marks) < 4 or not rising([v for _, v in marks]):
            continue
        n += 1
        head = min(r.heap for r in f.text.records if r.where == header and r.part == mine[0].part)
        spaces = [(r.heap - head, max((v for i, v in marks if i < r.base), default=0),
                   min((v for i, v in marks if i > r.base), default=TURN)) for r in mine]
        good.update(t for t in range(0, TURN, 8) if all(low <= (at + t) % TURN <= high for at, low, high in spaces))
    top = max(good.values(), default=0)
    return top, n, spans([t for t in sorted(good) if good[t] == top]) if n > 3 and top else ""


def measured(p, tree):
    """Per source: (is the first number of the codegen phase, the base's units, ours, its own text, source, owner, headers)"""
    sources, done = counter_check.compare(p, [])
    rows = []
    for s in sources:
        if done[s][1]:
            first, text = done[s][1][0], Text(os.path.join(tree, s), tree)
            rows.append((first.phase != "parse", first.base - first.ours + text.count - 1, text.count - 1,
                         first.ours - text.count, s, first.owner, sorted(text.headers)))
    return sorted(rows)


def heads(p, tree):
    """What the headers of a source cost the counter: the base's first paired number less what our text
    counts from the end of the headers to there. Text of the source that the base has more of in front of
    that symbol adds to it, text it has elsewhere takes away. Behind the last line's text (`codegen`) the
    code of the functions behind the symbol is in it too, so that figure is at most the headers'."""
    print(f"{'source':<44}{'base':>6}{'ours':>6}{'own text':>10}  the first numbered symbol's owner")
    for late, base, ours, own, s, owner, _ in measured(p, tree):
        print(f"{s:<44}{base:>6}{ours:>6}{own:>10}  {owner}{' (codegen: at most)' if late else ''}")
    return 0


MACRO = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)\(([^)]*)\)((?:[^\n\\]|\\.)*)", re.M | re.S)
CONSTANT = re.compile(r"\s*#\s*define\s+\w+\s+\(?-?(0x[0-9a-fA-F]+|\d+)\)?\s*(/\*.*)?$")
WORDS = {"if": 2, "else": 1, "for": 5, "while": 5, "do": 4, "switch": 1, "case": 1, "default": 1, "&&": 1, "||": 1}


def other_form(path):
    """What a header would cost more with each function-like macro a function (at most: 3, the parameters, the
    body's statements and locals) and each run of constants an enumeration without a tag."""
    with open(path, encoding="latin-1") as f:
        text = re.sub(r"/\*.*?\*/", "", f.read(), flags=re.S)
    macros = 0
    for _, parameters, body in MACRO.findall(text):
        macros += 3 + sum(bool(x.strip()) for x in parameters.split(","))
        macros += sum(WORDS.get(w, 0) for w in re.findall(r"\w+|&&|\|\|", body))
        macros += len(re.findall(r"\b(?:char|int|float|sceVu0F\w+) +\w+ *[;\[=]", body)) + 4 * len(re.findall(r"\) *\{\w", body))
    runs = [bool(CONSTANT.match(line)) for line in text.split("\n")]
    return macros, sum(a and not b for a, b in zip(runs, [*runs[1:], False]))


# two sources whose headers here are nearly the same, or the nearest there are: the least of a group and one of the next
STEPS = (("P004Thk", "E044Act"), ("Event0041", "Event0033"), ("Event0041", "Event0032"), ("E044Act", "Event0001"),
         ("Event0032", "Event0002"), ("Event0032", "Event0031"), ("Event0032", "Event0008"), ("DepthAlpha", "Mirror"),
         ("DepthAlpha", "Model"), ("Mirror", "Anim"), ("Mirror", "Draw"), ("Mirror", "Shadow"), ("E044Act", "E032Act"),
         ("Event0032", "Event0006"), ("Event0008", "Event0010"))


def fit(p, tree):
    """Can what is short of the base be the headers' own macros and constants in the other form? Per file and per step."""
    rows = {s: (base - ours, headers) for late, base, ours, _, s, _, headers in measured(p, tree) if not late}
    form = {h: other_form(h) for _, headers in rows.values() for h in headers}
    most = lambda headers: [sum(form[h][i] for h in headers) for i in (0, 1)]  # noqa: E731
    print(f"{'header':<44}{'as functions':>13}{'as enumerations':>17}")
    for h in sorted(form, key=lambda h: (-sum(form[h]), h)):
        if any(form[h]):
            print(f"{os.path.relpath(h, tree if h.startswith(tree + os.sep) else ROOT):<44}{form[h][0]:>13}{form[h][1]:>17}")
    print(f"\n{'source':<44}{'short':>6}{'functions':>11}{'enumerations':>14}{'left':>6}")
    for s, (short, headers) in sorted(rows.items(), key=lambda r: r[1][0]):
        print(f"{s:<44}{short:>6}{most(headers)[0]:>11}{most(headers)[1]:>14}{short - sum(most(headers)):>6}")
    print(f"\n{'step':<44}{'short':>6}{'functions':>11}{'enumerations':>14}{'left':>6}  by what the second reads and the first does not")
    for a, b in STEPS:
        (low, first), (high, second) = rows[f"Seimei/src/{a}.c"], rows[f"Seimei/src/{b}.c"]
        more = [h for h in second if h not in first]
        names = " ".join(os.path.basename(h) for h in more if any(form[h]))
        print(f"{a + ' -> ' + b:<44}{high - low:>6}{most(more)[0]:>11}{most(more)[1]:>14}{high - low - sum(most(more)):>6}  {names or '-'}")
    return 0


def functions(named, tree):
    """The units of each function of a source, its helpers that the base's .symtab does not name marked."""
    with open(kuon_version.paths()["baseelf"], "rb") as f:
        linked = {s.name for s in ELFFile(f).get_section_by_name(".symtab").iter_symbols() if s["st_info"]["type"] == "STT_FUNC"}
    for s in named:
        cost = collections.Counter()
        for c in Text(os.path.join(tree if s.startswith("Seimei/") else ROOT, s), tree, whole=True).costs:
            if c.line and c.function:
                cost[c.function] += c.count
        held = [n for n in cost if n in linked]
        print(f"{s}: {len(held)} functions of .symtab, {sum(cost[n] for n in held)} units; with {len(cost) - len(held)} helpers {sum(cost.values())}")
        print("   ", " ".join(f"{n}{'' if n in linked else ' (helper)'} {c}" for n, c in cost.items()))
    return 0


def main() -> int:
    args = sys.argv[1:]
    if any(a.startswith("-") and a not in ("--check", "--heads", "--fit", "--costs", "--lost") for a in args):
        print(__doc__)
        return 2
    p = kuon_version.paths()
    tree = str(target_tree(p["slug"], GAME))
    if "--heads" in args:
        return heads(p, tree)
    if "--fit" in args:
        return fit(p, tree)
    if "--costs" in args:
        return functions([os.path.relpath(os.path.abspath(a), ROOT) for a in args if a != "--costs"], tree)
    ours, base = Side(p["elf"]), Side(p["baseelf"])
    sources = [f.replace("\\", "/") for f in ours.dump.files]
    sources = ["Seimei/" + s.split("/Seimei/", 1)[1] for s in sources if "/Seimei/" in s]
    if "--lost" in args:
        named = [os.path.relpath(os.path.abspath(a), ROOT) for a in args if a != "--lost"]
        lost(p, named or sources, tree)
        return 0
    files = [File(s, tree, ours, base) for s in sources]
    if "--check" in args:
        return check(files) | numbers(sources, tree, p["build"])
    for a in args:
        detail(files, a)
    if not args:
        report(files, tree)
    return 0


if __name__ == "__main__":
    sys.exit(main())
