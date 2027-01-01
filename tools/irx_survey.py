#!/usr/bin/env python3
"""irx_survey.py: FromSoftware's four IOP modules on the discs, measured.

Reads FSSD.IRX, FSSDIVAG.IRX, FSSDSYTH.IRX and FSMFSTRM.IRX from the IOP
directory of each of the user's own images under baserom/ and prints the tables
of docs/IRX.md: the files and which discs share them, sections, import and
export tables, and the functions of the older version paired with the newer
one's. Writes no file: nothing of a module is kept or tracked (docs/LEGAL.md).

    irx_survey.py              the tables (markdown)
    irx_survey.py --functions  also every function: address, size, what became of
                               it in the newer version (not for the tree)

The older version has a symbol table, which gives its functions. The newer has
none: a function of the older one is looked for, in the older one's order, as
the same words with the fields its relocations change masked out. What is left
of the newer one between two that were found is listed as the changed ranges.
"""
from __future__ import annotations

import hashlib
import io
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402

MODULES = ("FSSD.IRX", "FSSDIVAG.IRX", "FSSDSYTH.IRX", "FSMFSTRM.IRX")
EXPORT, IMPORT = 0x41C00000, 0x41E00000
RELOC = {2: "32", 4: "26", 5: "HI16", 6: "LO16"}
FIELD = {2: 0xFFFFFFFF, 4: 0x3FFFFFF, 5: 0xFFFF, 6: 0xFFFF}


def entries(f, lba, size):
    """(name, sector, size, is a directory, time) of an ISO 9660 directory."""
    f.seek(lba * 2048)
    d, i = f.read(size), 0
    while i < len(d):
        n = d[i]
        if n == 0:
            i = (i // 2048 + 1) * 2048
            continue
        at, length = struct.unpack_from("<I4xI", d, i + 2)
        y, mo, da, h, mi, s = d[i + 18:i + 24]
        yield (d[i + 33:i + 33 + d[i + 32]].decode("latin-1").split(";")[0], at, length,
               bool(d[i + 25] & 2), f"{1900 + y}-{mo:02}-{da:02} {h:02}:{mi:02}:{s:02}")
        i += n


def modules_of(image):
    with open(image, "rb") as f:
        f.seek(16 * 2048 + 156)
        lba, size = struct.unpack_from("<I4xI", f.read(34), 2)
        iop = next((e for e in entries(f, lba, size) if e[0] == "IOP" and e[3]), None)
        for name, at, length, _, time in entries(f, *iop[1:3]) if iop else ():
            if name in MODULES:
                f.seek(at * 2048)
                yield name, time, f.read(length)


class Module:
    def __init__(self, data):
        self.elf = e = ELFFile(io.BytesIO(data))
        load = next(s for s in e.iter_segments() if s["p_type"] == "PT_LOAD")
        self.memory = load["p_memsz"]
        self.sections = {s.name: s for s in e.iter_sections()}
        text = self.sections[".text"]
        self.text = text["sh_size"]
        self.words = struct.unpack(f"<{self.text // 4}I", text.data())
        self.relocs, self.counts = {}, {}
        for name in (".rel.text", ".rel.data"):
            if name in self.sections:
                raw = self.sections[name].data()
                for off, info in struct.iter_unpack("<II", raw):
                    self.counts[info & 255] = self.counts.get(info & 255, 0) + 1
                    if name == ".rel.text":
                        self.relocs[off] = info & 255
        self.masked = [w & ~FIELD.get(self.relocs.get(4 * i), 0) for i, w in enumerate(self.words)]
        self.imports, self.exports = self.tables()
        syms = list(self.sections[".symtab"].iter_symbols())
        self.symbols = len(syms)
        self.functions = sorted((s["st_value"], s["st_size"], s.name) for s in syms
                                if s["st_info"]["type"] == "STT_FUNC")

    def tables(self):
        imports, exports = [], []
        for i, w in enumerate(self.words):
            if w not in (EXPORT, IMPORT) or self.words[i + 1]:
                continue
            name = struct.pack("<2I", *self.words[i + 3:i + 5]).rstrip(b"\0").decode("ascii")
            version = f"{self.words[i + 2] >> 8}.{self.words[i + 2] & 255}"
            j, found = i + 5, []
            if w == IMPORT:
                while self.words[j] == 0x03E00008:  # jr ra; its delay slot holds the entry's number
                    found.append(self.words[j + 1] & 0xFFFF)
                    j += 2
                imports.append((name, version, found))
            else:
                while 4 * j in self.relocs:
                    found.append(self.words[j])
                    j += 1
                exports.append((name, version, found))
        return imports, exports


def pair(old, new):
    """[(address, size, name, address in the newer one or None)], in order."""
    rows, at = [], 0
    for lo, size, name in old.functions:
        want, hit = old.masked[lo // 4:(lo + size) // 4], None
        for i in range(at, len(new.masked) - len(want) + 1):
            if new.masked[i:i + len(want)] == want and all(
                    old.relocs.get(lo + 4 * k) == new.relocs.get(4 * (i + k)) for k in range(len(want))):
                hit = i
                break
        # A short text occurs more than once: taken only where the last one ended.
        if hit is not None and size < 24 and hit != at:
            hit = None
        rows.append((lo, size, name, None if hit is None else 4 * hit))
        if hit is not None:
            at = hit + len(want)
    return rows


def places(m, lo, size):
    """What the relocated fields of a function name: (offset in it, address)."""
    high = 0
    for a in range(lo, lo + size, 4):
        kind, w = m.relocs.get(a), m.words[a // 4]
        if kind == 4:
            yield a - lo, (w & 0x3FFFFFF) * 4
        elif kind == 5:
            high = (w & 0xFFFF) << 16
        elif kind == 6:
            yield a - lo, high + ((w & 0xFFFF) ^ 0x8000) - 0x8000


def compare_places(old, new, rows):
    """(fields compared, places the older ones name, those without one counterpart of their own)."""
    fields, there, back = 0, {}, {}
    for lo, size, _, hit in rows:
        for (_, a), (_, b) in zip(places(old, lo, size), places(new, hit, size)) if hit is not None else ():
            fields += 1
            there.setdefault(a, set()).add(b)
            back.setdefault(b, set()).add(a)
    return fields, len(there), sum(len(b) > 1 or len(back[min(b)]) > 1 for b in there.values())


def main() -> int:
    found, where = {}, {}
    for slug in kuon_version.VERSIONS:
        image = kuon_version.paths(slug)["image"]
        if not image.exists():
            print(f"irx_survey: {image} not found: left out", file=sys.stderr)
            continue
        for name, time, data in modules_of(image):
            key = (name, hashlib.sha1(data).hexdigest())
            found[key] = (time, data)
            where.setdefault(key, []).append(slug)
    versions = {n: sorted((k for k in found if k[0] == n), key=lambda k: found[k][0]) for n in MODULES}
    mods = {k: Module(v[1]) for k, v in found.items()}

    print("| module | discs | file time | size | SHA-1 |\n|---|---|---|---:|---|")
    for n in MODULES:
        for k in versions[n]:
            print(f"| `{n}` | {', '.join(f'`{s}`' for s in where[k])} | {found[k][0]} | {len(found[k][1])} | `{k[1]}` |")
    print("\n| module | version | `.text` | `.data` | in memory | symbols | relocations | functions |\n"
          "|---|---|---:|---:|---:|---:|---|---:|")
    for n in MODULES:
        for which, k in zip(("older", "newer"), versions[n]):
            m = mods[k]
            rel = ", ".join(f"{RELOC.get(t, t)} {c}" for t, c in sorted(m.counts.items()))
            print(f"| `{n}` | {which} | {m.text} | {m.sections['.data']['sh_size']} | {m.memory} | {m.symbols} "
                  f"| {rel} | {len(m.functions) or ''} |")
    print("\n| module | library, version: the entries' numbers |\n|---|---|")
    for n in MODULES:
        for which, k in zip(("older", "newer"), versions[n]):
            m = mods[k]
            for kind, rows in (("imports", m.imports), ("exports", m.exports)):
                text = "; ".join(f"`{lib}` {v}: " + (f"{len(x)} entries" if kind == "exports" else
                                                     " ".join(map(str, x))) for lib, v, x in rows)
                print(f"| `{n}`, {which}, {kind} | {text or 'none'} |")
    print("\n| module | functions | bytes of them | equal in the newer one | bytes "
          "| addresses in them | places they name | of these, at odds | the rest of the newer text |\n"
          "|---|---:|---:|---:|---:|---:|---:|---:|---|")
    for n in MODULES:
        if len(versions[n]) != 2:
            continue
        old, new = (mods[k] for k in versions[n])
        rows = pair(old, new)
        same = [r for r in rows if r[3] is not None]
        gaps, at = [], 0
        for _, size, _, hit in same + [(0, 0, "", new.text)]:
            if any(new.words[at // 4:hit // 4]):
                gaps.append(f"{at:#x} to {hit:#x}")
            at = hit + size
        print(f"| `{n}` | {len(rows)} | {sum(r[1] for r in rows)} | {len(same)} | {sum(r[1] for r in same)} "
              f"| {' | '.join(map(str, compare_places(old, new, rows)))} | {', '.join(gaps)} |")
        if "--functions" in sys.argv[1:]:
            for lo, size, name, hit in rows:
                print(f"    {lo:#07x} {size:6} {name:36} {'changed' if hit is None else format(hit, '#07x')}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
