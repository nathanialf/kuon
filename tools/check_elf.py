#!/usr/bin/env python3
"""check_elf.py: the rebuilt ELF against the base.

    check_elf.py --gate            the gate (ninja's last step)
    check_elf.py --report [ELF]    a report, not a gate: tools/file_report.py

config/sha1sums.<slug>.txt is the SHA-1 of the boot ELF on the user's disc.
The base has to have it, or nothing is compared. What is compared is the
target's `gate` in tools/kuon_version.py:

segment     `aug2`: the loaded segment of build/<slug>/kuon.elf equals the
            base's in address, end in memory and every byte. With
            `beyond_segment` the rest of the file is compared too, part by part
            (tools/whole_file.py): headers, sections, symbols, relocations, line
            tables and debug records. What is not equal yet is a row of
            config/open.<slug>.txt; the rows are printed on every run. Any other
            difference fails, and so does a row that has become equal.
whole file  every other target: build/<slug>/kuon.elf has the base's SHA-1.

On a mismatch the first differing bytes are reported by address (whole file:
by file offset, and by address inside the loaded segment), with the source
the link map says they come from.
"""
from __future__ import annotations

import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from kuon_elf import Link, base_image  # noqa: E402


def main() -> int:
    p = kuon_version.paths()
    if sys.argv[1:2] == ["--report"]:
        import file_report
        return file_report.main()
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
            if kuon_version.DISCS[p["slug"]].get("beyond_segment"):
                import whole_file
                errors, still_open, equal = whole_file.compare(p)
                for line in still_open:
                    print(f"gate: open [{p['slug']}] {line}")
                if errors:
                    print(f"gate: FAIL [{p['slug']}] the loaded segment is equal, the rest of the file is not:")
                    for line in errors[:12]:
                        print(f"gate: {line}")
                    if len(errors) > 12:
                        print(f"gate: and {len(errors) - 12} more")
                    return 1
                print(f"gate: equal beyond the segment, but for the {len(still_open)} open rows: {equal}")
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
