#!/usr/bin/env python3
"""extract_elf.py: read the boot ELF out of the user's own disc image.

Reads baserom/<image> (tools/kuon_version.py's DISCS), finds the file the
disc's SYSTEM.CNF BOOT2 line names, and writes it to
baserom/<slug>/baseelf.elf with SYSTEM.CNF beside it. The ELF's SHA-1 is
checked against config/sha1sums.<slug>.txt; a target with no such file gets
one written (the first extraction records the hash, and it is never edited
afterwards). Nothing this tool writes is tracked (docs/LEGAL.md).
"""
from __future__ import annotations

import hashlib
import re
import struct
import sys

import os

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import kuon_version


def read_file(f, name):
    """A root-directory file of an ISO9660 image with 2048-byte sectors
    (read directly: pycdlib refuses a disc whose UDF anchors it dislikes)."""
    f.seek(16 * 2048 + 156)
    lba, size = struct.unpack_from("<I4xI", f.read(34), 2)
    f.seek(lba * 2048)
    d, i = f.read(size), 0
    while i < len(d):
        n = d[i]
        if n == 0:
            i = (i // 2048 + 1) * 2048
            continue
        elba, esz = struct.unpack_from("<I4xI", d, i + 2)
        if d[i + 33:i + 33 + d[i + 32]] == name.encode("ascii"):
            f.seek(elba * 2048)
            return f.read(esz)
        i += n
    return None


def main() -> int:
    p = kuon_version.paths()
    image = p["image"]
    if not image.exists():
        disc = kuon_version.DISCS[p["slug"]]
        print(f"extract_elf: {image} not found. Copy or symlink your own dump of the "
              f"{disc['region']} disc ({disc['product']}) there.", file=sys.stderr)
        return 1
    with open(image, "rb") as f:
        cnf = read_file(f, "SYSTEM.CNF;1")
        if cnf is None:
            print("extract_elf: the image has no SYSTEM.CNF", file=sys.stderr)
            return 1
        m = re.search(rb"BOOT2\s*=\s*cdrom0:\\([^;\r\n]+)", cnf)
        if not m:
            print("extract_elf: SYSTEM.CNF has no BOOT2 line", file=sys.stderr)
            return 1
        boot = m.group(1).decode("ascii")
        elf = read_file(f, f"{boot};1")
        if elf is None:
            print(f"extract_elf: the image has no {boot}", file=sys.stderr)
            return 1
    sha = hashlib.sha1(elf).hexdigest()
    sums = p["sha1sums"]
    if sums.exists():
        want = sums.read_text().split()[0]
        if want != sha:
            print(f"extract_elf: {boot} SHA-1 {sha} is not the target's {want}; "
                  f"this is a different disc or a bad dump", file=sys.stderr)
            return 1
    else:
        sums.write_text(f"{sha}  build/{p['slug']}/kuon.elf\n")
        print(f"extract_elf: recorded {sha} in {sums.relative_to(kuon_version.ROOT)}")
    out = p["baseelf"]
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(elf)
    (out.parent / "SYSTEM.CNF").write_bytes(cnf)
    print(f"extract_elf: {boot} ({len(elf)} bytes, SHA-1 {sha}) -> {out.relative_to(kuon_version.ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
