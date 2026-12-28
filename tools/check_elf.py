#!/usr/bin/env python3
"""check_elf.py --gate: the rebuilt ELF against the base.

The gate is whole-file: build/<slug>/kuon.elf has the SHA-1 recorded in
config/sha1sums.<slug>.txt, which is the SHA-1 of the boot ELF on the user's
disc (tools/extract_elf.py checks that). On a mismatch the first differing
bytes are reported by file offset and, inside the loaded segment, by address,
with the claimed range (config/matched.<slug>.txt) that holds them.
"""
from __future__ import annotations

import hashlib
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from gen_link import base_image, read_matched  # noqa: E402


def main() -> int:
    p = kuon_version.paths()
    want = p["sha1sums"].read_text().split()[0]
    base = p["baseelf"].read_bytes()
    if hashlib.sha1(base).hexdigest() != want:
        print(f"gate: FAIL: {p['baseelf']} is not the target's base ELF (run tools/extract_elf.py)")
        return 1
    if not p["elf"].exists():
        print(f"gate: FAIL: {p['elf']} was not built")
        return 1
    mine = p["elf"].read_bytes()
    got = hashlib.sha1(mine).hexdigest()
    if got == want:
        print(f"gate: OK [{p['slug']}] build/{p['slug']}/kuon.elf SHA-1 {got} ({len(mine)} bytes)")
        return 0
    print(f"gate: FAIL [{p['slug']}] SHA-1 {got}, want {want}")
    if len(mine) != len(base):
        print(f"gate: size {len(mine)}, want {len(base)}")
    vaddr, image, _, _ = base_image(p["baseelf"])
    seg_off = base.index(image[:64])
    rows = read_matched(p["matched"])
    shown = 0
    for i in range(min(len(mine), len(base))):
        if mine[i] != base[i]:
            where = f"file offset {i:#x}"
            if seg_off <= i < seg_off + len(image):
                a = vaddr + i - seg_off
                owner = next((r[3] for r in rows if r[0] <= a < r[1]), "a stub or linker fill")
                where += f", address {a:#010x} ({owner})"
            print(f"gate: differs at {where}: {mine[i]:02x}, want {base[i]:02x}")
            shown += 1
            if shown == 8:
                break
    return 1


if __name__ == "__main__":
    sys.exit(main())
