#!/usr/bin/env python3
"""check_elf.py: the rebuilt ELF against the base.

    check_elf.py --gate            the gate (ninja's last step)
    check_elf.py --report [ELF]    a report, not a gate: the whole file, header
                                   by header and section by section

config/sha1sums.<slug>.txt is the SHA-1 of the boot ELF on the user's disc.
The base has to have it, or nothing is compared. What is compared is the
target's `gate` in tools/kuon_version.py:

segment     `aug2`: the loaded segment of build/<slug>/kuon.elf equals the
            base's in address, end in memory and every byte. The base's symbol
            table and debug sections are not compared: what separates ours
            from them is in docs/DECISIONS.md, "The whole file against the
            base" (D7, docs/FINISHING.md F17).
whole file  every other target: build/<slug>/kuon.elf has the base's SHA-1.

On a mismatch the first differing bytes are reported by address (whole file:
by file offset, and by address inside the loaded segment), with the source
the link map says they come from.
"""
from __future__ import annotations

import collections
import hashlib
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402
from kuon_elf import Link, base_image  # noqa: E402


def symbols(elf):
    """A Counter of the symbols without their numbers: `@12`, `name$34` and
    `name.5` carry the compiler's own count."""
    out = collections.Counter()
    for s in elf.get_section_by_name(".symtab").iter_symbols():
        name = re.sub(r"^@.*|(?<=[.$])\d+$", "#", s.name)
        out[name, s["st_info"]["bind"][4:], s["st_info"]["type"][4:], s["st_value"], s["st_size"]] += 1
    return out


def report(p, path) -> int:
    with open(path, "rb") as f, open(p["baseelf"], "rb") as g:
        mine, base = ELFFile(f), ELFFile(g)
        for what, a, b in (("ELF header", mine.header, base.header),
                           *((f"program header {i}", x.header, y.header)
                             for i, (x, y) in enumerate(zip(mine.iter_segments(), base.iter_segments())))):
            diff = [f"{k} {a[k]}, want {b[k]}" for k in b if a[k] != b[k]]
            print(f"{what:<18}{'; '.join(diff) or 'equal'}")
        ours, theirs = ({s.name: s for s in e.iter_sections()} for e in (mine, base))
        for name in dict.fromkeys([*theirs, *ours]):
            if name not in ours or name not in theirs:
                print(f"{name:<18}{'absent' if name not in ours else 'not in the base'}")
                continue
            a, b = ours[name].data(), theirs[name].data()
            first = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            head = [f"{k} {ours[name][k]}, want {theirs[name][k]}" for k in ("sh_type", "sh_flags", "sh_addr", "sh_info", "sh_addralign", "sh_entsize")
                    if ours[name][k] != theirs[name][k]]
            print(f"{name or '(null)':<18}" + "; ".join(
                ["equal" if a == b else f"{len(a)} bytes, want {len(b)}, first difference at {first:#x}"] + head))
        a, b = symbols(mine), symbols(base)
        print(f"symbols without their numbers: {(a & b).total()} equal, {(a - b).total()} ours only, {(b - a).total()} the base's only")
        for sign, only in (("+", a - b), ("-", b - a)):
            for (name, bind, kind, value, size), n in sorted(only.items(), key=lambda x: x[0][3]):
                print(f"  {sign} {value:08x} {size:6} {bind:<6} {kind:<7} {name}")
    return 0


def main() -> int:
    p = kuon_version.paths()
    if sys.argv[1:2] == ["--report"]:
        return report(p, sys.argv[2] if len(sys.argv) > 2 else p["elf"])
    want = p["sha1sums"].read_text().split()[0]
    base = p["baseelf"].read_bytes()
    if hashlib.sha1(base).hexdigest() != want:
        print(f"gate: FAIL: {p['baseelf']} is not the target's base ELF (run tools/extract_elf.py)")
        return 1
    if not p["elf"].exists():
        print(f"gate: FAIL: {p['elf']} was not built")
        return 1
    mine = p["elf"].read_bytes()
    if kuon_version.DISCS[p["slug"]].get("gate") == "segment":
        bv, bimg, bend, _ = base_image(p["baseelf"])
        mv, mimg, mend, _ = base_image(p["elf"])
        got = hashlib.sha1(mimg).hexdigest()
        if (mv, mend, mimg) == (bv, bend, bimg):
            print(f"gate: OK [{p['slug']}] build/{p['slug']}/kuon.elf loaded segment SHA-1 {got} "
                  f"({len(mimg)} bytes at {mv:#x})")
            return 0
        print(f"gate: FAIL [{p['slug']}] loaded segment SHA-1 {got}, want {hashlib.sha1(bimg).hexdigest()}")
        if (mv, mend, len(mimg)) != (bv, bend, len(bimg)):
            print(f"gate: segment {mv:#x} file {len(mimg):#x} end {mend:#x}, "
                  f"want {bv:#x} file {len(bimg):#x} end {bend:#x}")
        link = Link(p)
        shown = 0
        for i in range(min(len(mimg), len(bimg))):
            if mimg[i] != bimg[i]:
                a = bv + i
                owner = link.owner(a) or "written by the linker"
                print(f"gate: differs at address {a:#010x} ({owner}): {mimg[i]:02x}, want {bimg[i]:02x}")
                shown += 1
                if shown == 8:
                    break
        return 1
    got = hashlib.sha1(mine).hexdigest()
    if got == want:
        print(f"gate: OK [{p['slug']}] build/{p['slug']}/kuon.elf SHA-1 {got} ({len(mine)} bytes)")
        return 0
    print(f"gate: FAIL [{p['slug']}] SHA-1 {got}, want {want}")
    if len(mine) != len(base):
        print(f"gate: size {len(mine)}, want {len(base)}")
    vaddr, image, _, _ = base_image(p["baseelf"])
    seg_off = base.index(image[:64])
    link = Link(p)
    shown = 0
    for i in range(min(len(mine), len(base))):
        if mine[i] != base[i]:
            where = f"file offset {i:#x}"
            if seg_off <= i < seg_off + len(image):
                a = vaddr + i - seg_off
                owner = link.owner(a) or "written by the linker"
                where += f", address {a:#010x} ({owner})"
            print(f"gate: differs at {where}: {mine[i]:02x}, want {base[i]:02x}")
            shown += 1
            if shown == 8:
                break
    return 1


if __name__ == "__main__":
    sys.exit(main())
