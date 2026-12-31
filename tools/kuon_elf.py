"""What the tools read from the base ELF, from the link order and from the link.

The base (baserom/<slug>/baseelf.elf, the user's own file): its loaded segment
and its symbol table. No step of the link reads it. The tools that do are
gen_data_inc.py (the values the repository does not hold), check_elf.py (the
gate) and the reports.

The link: config/link_order.<slug>.txt lists the sources in link order, and
build/<slug>/kuon.elf.xMAP is the map mwldps2 writes beside the ELF. With the
objects it says which source each address comes from (`Link`).
"""
from __future__ import annotations

import bisect
import re

from elftools.elf.elffile import ELFFile

import kuon_version

ADDR_NAME = re.compile(r"^(?:FUN|D)_([0-9a-fA-F]{8})$")
MAP_ROW = re.compile(r"  ([0-9A-F]{8}) [0-9A-F]{8} (\S+) +(.*?)\t\((.*)\)$")


def read_link_order(slug=None):
    """The sources of config/link_order.<slug>.txt, in link order."""
    path = kuon_version.paths(slug)["link_order"]
    out = [s for line in path.read_text().splitlines() if (s := line.split("#")[0].strip())]
    twice = sorted({s for s in out if out.count(s) > 1})
    if twice:
        raise SystemExit(f"{path.name}: listed twice: {', '.join(twice)}")
    return out


def obj_path(build, source):
    return build / "obj" / (source.replace("/", "__").rsplit(".", 1)[0] + ".o")


def base_image(elf_path):
    """(vaddr, file bytes, memory end, .reginfo) of an ELF's one loaded segment."""
    with open(elf_path, "rb") as f:
        e = ELFFile(f)
        seg = next(s for s in e.iter_segments() if s["p_type"] == "PT_LOAD" and s["p_filesz"])
        reg = e.get_section_by_name(".reginfo").data()
        return seg["p_vaddr"], seg.data(), seg["p_vaddr"] + seg["p_memsz"], reg


def base_symbol_sets(elf_path):
    """(globals, statics) of the base ELF's own symbol table: name -> address,
    and name -> every address a static of that name has."""
    glob, loc = {}, {}
    with open(elf_path, "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        for sym in (tab.iter_symbols() if tab else ()):
            if not sym.name or sym["st_info"]["type"] not in ("STT_FUNC", "STT_OBJECT", "STT_NOTYPE"):
                continue
            if not isinstance(sym["st_shndx"], int):
                continue
            if sym["st_info"]["bind"] == "STB_LOCAL":
                loc.setdefault(sym.name, set()).add(sym["st_value"])
            else:
                glob[sym.name] = sym["st_value"]
    return glob, loc


def base_symbols(elf_path):
    """name -> address from the base ELF's own symbol table (the preview
    build's has one; the retail ELF is stripped). A global name wins; a static's
    name is used only when one address carries it. Nothing of that table is
    tracked (docs/LEGAL.md)."""
    glob, loc = base_symbol_sets(elf_path)
    out = {n: next(iter(a)) for n, a in loc.items() if len(a) == 1}
    out.update(glob)
    return out


class Link:
    """Where the link put each object's sections: `ranges` holds
    (lo, hi, section, source), sorted. An object's section is placed by any of its
    symbols the map lists; one without any was stripped by the linker."""

    def __init__(self, p):
        path = p["map"]
        if not path.exists():
            raise SystemExit(f"{path} is missing: build first (tools/build.sh gate)")
        self.placed = placed = {}  # (object, symbol) -> addresses
        for line in path.read_text(errors="replace").splitlines():
            m = MAP_ROW.match(line)
            if m:
                placed.setdefault((m[4], m[3].rstrip()), set()).add(int(m[1], 16))
        ranges = set()
        for src in read_link_order(p["slug"]):
            o = obj_path(p["build"], src)
            with open(o, "rb") as f:
                e = ELFFile(f)
                starts, common = {}, set()
                for sym in e.get_section_by_name(".symtab").iter_symbols():
                    if sym["st_shndx"] == "SHN_COMMON":
                        common |= {(a, a + sym["st_size"]) for a in placed.get((o.name, sym.name), ())}
                    if not isinstance(sym["st_shndx"], int):
                        continue
                    name = sym.name or (e.get_section(sym["st_shndx"]).name
                                        if sym["st_info"]["type"] == "STT_SECTION" else "")
                    at = {a - sym["st_value"] for a in placed.get((o.name, name), ())}
                    if at:  # a name the object has twice leaves several places; another symbol decides
                        starts[sym["st_shndx"]] = starts.get(sym["st_shndx"], at) & at or at
                ranges |= {(lo, hi, "COMMON", src) for lo, hi in common}
                for i, at in starts.items():
                    sec = e.get_section(i)
                    if sec["sh_flags"] & 2 and sec["sh_size"]:
                        if len(at) != 1:
                            raise SystemExit(f"{path.name}: {src}: no one place for section {i} ({sec.name})")
                        lo = next(iter(at))
                        ranges.add((lo, lo + sec["sh_size"], sec.name, src))
        self.ranges = sorted(ranges)
        for a, b in zip(self.ranges, self.ranges[1:]):
            if a[1] > b[0]:
                raise SystemExit(f"{path.name}: {a[3]} {a[2]} and {b[3]} {b[2]} overlap at {b[0]:#x}")
        self.starts = [r[0] for r in self.ranges]

    def owner(self, addr):
        """The source the byte at addr comes from, or None: the linker wrote it."""
        i = bisect.bisect_right(self.starts, addr) - 1
        return self.ranges[i][3] if i >= 0 and addr < self.ranges[i][1] else None

    def covered(self, lo, hi):
        """How many bytes of [lo, hi) come from objects."""
        return sum(max(0, min(b, hi) - max(a, lo)) for a, b, _, _ in self.ranges)

    def gaps(self, lo, hi):
        """The ranges of [lo, hi) no object fills."""
        at = lo
        for a, b, _, _ in self.ranges:
            if at < a and at < hi:
                yield at, min(a, hi)
            at = max(at, b)
        if at < hi:
            yield at, hi
