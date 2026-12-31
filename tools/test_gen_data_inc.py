#!/usr/bin/env python3
"""test_gen_data_inc.py: self-test of tools/gen_data_inc.py's expr= and from= options
and of the strings a table points to.

    .venv/bin/python -I tools/test_gen_data_inc.py

The input is made up here (a four-row table, its function, its debug records);
nothing of a base ELF is read.
"""
from __future__ import annotations

import os
import struct
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import debug_dump as dd  # noqa: E402
import gen_data_inc as g  # noqa: E402

A0, A1, T0, T1, SP = 4, 5, 8, 9, 29
SOURCE, BASE, CODE, TABLE = "src/Seimei/src/Fake.c", 0x1000, 0x1000, 0x1100
FRAME, STEP, NUMBERS = 32, 12, [2, 0, 5, 2]  # a record of 12 bytes, `id` at offset 4
OPTS = {"image": "@7", "expr": "id:lpInfo->a_part[{k}].id", "from": "Fill:lhu/sh:20+4"}


def op(code, rs, rt, imm):
    return code << 26 | rs << 21 | rt << 16 | imm & 0xFFFF


def pair(row, k, reg=T0):
    return [op(0x25, A1, reg, 20 * k + 4), op(0x29, SP, reg, FRAME + STEP * row + 4)]


def code():
    return [w for row, k in enumerate(NUMBERS) for w in pair(row, k)]


def writer(words, image=None):
    """A Writer over a made-up image: `struct { int x; unsigned short id; float y; } a_part[4]`, a local of Fill."""
    def die(tag, name, **at):
        d = dd.Die(len(dump.at) + 1, tag, {dd.A_NAME: name, **{getattr(dd, k): v for k, v in at.items()}})
        dump.at[d.off] = d
        return d

    dump = dd.Dump.__new__(dd.Dump)
    dump.at, dump.funcs, dump.names = {}, [], {}
    record = die(dd.STRUCT, "PART", A_SIZE=STEP)
    record.kids = [die(dd.MEMBER, n, A_FUND=t, A_LOCATION=b"\4" + struct.pack("<I", o) + b"\7")
                   for n, t, o in (("x", 0x07, 0), ("id", 0x06, 4), ("y", 0x0E, 8))]
    local = die(dd.LOCAL_VAR, "a_part", A_USER=record.off,
                A_LOCATION=b"\2" + struct.pack("<I", SP) + b"\4" + struct.pack("<i", FRAME) + b"\7")
    fill = die(dd.GLOBAL_SUB, "Fill", A_LOW=CODE, A_HIGH=CODE + 4 * len(words))
    fill.kids = [local]
    unit = die(dd.UNIT, "Fake.c")
    unit.kids = [record, fill]
    dump.files = {SOURCE.replace("src/Seimei/", "C:\\cs4\\Seimei\\").replace("/", "\\"): [unit]}
    w = g.Writer.__new__(g.Writer)
    w.dump, w.base, w.relocs, w.reloc_at, w.symbols, w.run_time = dump, BASE, [], [], {}, {}
    rows = image or b"".join(struct.pack("<iHxxf", n - 1, 0, n / 2) for n in range(4))
    w.image = struct.pack(f"<{len(words)}I", *words).ljust(TABLE - BASE, b"\0") + rows
    w.resolve = lambda source, symbol, opts: (TABLE, ("array", 4, ("ref", record.off)))
    return w


class Expressions(unittest.TestCase):
    def refused(self, why, words=None, image=None, **opts):
        w = writer(words or code(), image)
        with self.assertRaisesRegex(g.Refused, why):
            w.text_of(SOURCE, "Fill.a_part", {**OPTS, **opts})

    def test_rows(self):
        _, text = writer(code()).text_of(SOURCE, "Fill.a_part", OPTS)
        self.assertEqual(text.splitlines()[1:], [
            f"{{{n - 1}, lpInfo->a_part[{k}].id, {n / 2}f}}," for n, k in enumerate(NUMBERS)])

    def test_without_the_option_the_constant_is_written(self):
        _, text = writer(code()).text_of(SOURCE, "Fill.a_part", {"image": "@7"})
        self.assertEqual(text.splitlines()[1], "{-1, 0, 0.0f},")

    def test_scheduled_code(self):
        """Pairs apart, another register's writes between them, the last load over its own base."""
        first, second = pair(0, 2), pair(1, 0, T1)
        words = [first[0], second[0], op(9, SP, A0, 0), first[1], second[1], *pair(2, 5), *pair(3, 2, A1)]
        _, text = writer(words).text_of(SOURCE, "Fill.a_part", OPTS)
        self.assertEqual([line.split("[")[1][0] for line in text.splitlines()[1:]], list("2052"))

    def test_refusals(self):
        spoiled = pair(3, 2)
        spoiled.insert(1, op(9, 0, T0, 1))
        self.refused("3 of 4 rows", code()[:-2])
        self.refused("3 of 4 rows", code()[:-2] + spoiled)
        self.refused("two lhu/sh pairs", code() + pair(3, 1))
        self.refused("not 4 \\+ k \\* 24", **{"from": "Fill:lhu/sh:24+4"})
        self.refused("share one base", code()[:-2] + [op(9, A1, A1, 8)] + pair(3, 2))
        self.refused("share one base", code()[:-2] + [3 << 26, 0] + pair(3, 2))
        self.refused("does not store the 2 bytes", **{"from": "Fill:lw/sw:20+4"})
        self.refused("no a_part on the stack", **{"from": "Other:lhu/sh:20+4"})
        self.refused("not a plain member", expr="no:f({k})")
        self.refused("one \\{k\\}", expr="id:f(1)")
        self.refused("want <function>", **{"from": "Fill:lhu:20"})
        self.refused("not 0 there", image=struct.pack("<iHxxf", 1, 9, 0) * 4)
        w = writer(code())
        with self.assertRaisesRegex(g.Refused, "go together"):
            w.text_of(SOURCE, "Fill.a_part", {"expr": OPTS["expr"]})


class Strings(unittest.TestCase):
    """A table of two pointers: one to the constant `@9` ("ab"), one null."""

    def table(self, element):
        w = writer([], struct.pack("<II", TABLE + 8, 0) + b"ab\0")
        w.relocs, w.reloc_at, w.symbols = [(TABLE, 1)], [TABLE], {1: (TABLE + 8, 3, "@9")}
        w.resolve = lambda source, symbol, opts: (TABLE, ("array", 2, ("ptr", element)))
        return w.text_of(SOURCE, "table", {})[1].splitlines()[1:]

    def test_the_declared_type_decides_the_cast(self):
        self.assertEqual(self.table(("fund", 0x01)), ['"ab",', "0,"])
        self.assertEqual(self.table(("fund", 0x14)), ['"ab",', "0,"])
        self.assertEqual(self.table(("fund", 0x02)), ['(signed char *)"ab",', "0,"])
        self.assertEqual(self.table(("fund", 0x03)), ['(unsigned char *)"ab",', "0,"])


if __name__ == "__main__":
    unittest.main()
