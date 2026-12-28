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
import io
import re
import sys

import os

import pycdlib

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import kuon_version


def main() -> int:
    p = kuon_version.paths()
    image = p["image"]
    if not image.exists():
        disc = kuon_version.DISCS[p["slug"]]
        print(f"extract_elf: {image} not found. Copy or symlink your own dump of the "
              f"{disc['region']} disc ({disc['product']}) there.", file=sys.stderr)
        return 1
    iso = pycdlib.PyCdlib()
    iso.open(str(image))
    try:
        buf = io.BytesIO()
        iso.get_file_from_iso_fp(buf, iso_path="/SYSTEM.CNF;1")
        cnf = buf.getvalue()
        m = re.search(rb"BOOT2\s*=\s*cdrom0:\\([^;\r\n]+)", cnf)
        if not m:
            print("extract_elf: SYSTEM.CNF has no BOOT2 line", file=sys.stderr)
            return 1
        boot = m.group(1).decode("ascii")
        buf = io.BytesIO()
        iso.get_file_from_iso_fp(buf, iso_path=f"/{boot};1")
        elf = buf.getvalue()
    finally:
        iso.close()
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
