#!/usr/bin/env python3
"""gen_stubs.py: what a target's link still takes from the user's own ELF.

A row of config/stubs.<slug>.txt names a part of the ELF no tracked source
gives. This tool writes it at build time as an object under
build/<slug>/stubs/, which the link gets behind the sources' objects. Nothing
of it is tracked (docs/LEGAL.md). One kind of row is known:

    .reginfo register-masks    the general and FPU register masks. The object
                               holds them and nothing else; the linker joins
                               them with those of the other objects.

A function or data that a target's sources do not give yet has no kind here:
no configured target has one. `aug2` may have no stub at all.
"""
from __future__ import annotations

import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from kuon_elf import base_image  # noqa: E402

KINDS = {(".reginfo", "register-masks"): "reginfo.o"}
NEVER = ("aug2",)
SHT_PROGBITS, SHT_SYMTAB, SHT_STRTAB, SHT_REGINFO = 1, 2, 3, 0x70000006
E_FLAGS = 0x20924000  # 5900, eabi64, mips3, as every object of the link


def read_stubs(slug):
    """[(section, what)] of config/stubs.<slug>.txt, none without the file."""
    path = kuon_version.paths(slug)["stubs"]
    rows = [tuple(w) for line in (path.read_text().splitlines() if path.exists() else ())
            if (w := line.split("#")[0].split())]
    if rows and slug in NEVER:
        raise SystemExit(f"{path.name}: {slug} is built from source alone")
    for r in rows:
        if r not in KINDS:
            raise SystemExit(f"{path.name}: {' '.join(r)}: not a kind of stub tools/gen_stubs.py knows")
    return rows


def objects(slug):
    return [kuon_version.paths(slug)["build"] / "stubs" / KINDS[r] for r in read_stubs(slug)]


def masks_object(reginfo):
    """A relocatable ELF with an empty .text and a .reginfo of these masks."""
    names = b"\0.text\0.reginfo\0.symtab\0.strtab\0.shstrtab\0"
    parts = [b"", reginfo[:20] + bytes(4), bytes(16), b"\0", names]
    kinds = [(b".text", SHT_PROGBITS, 6, 0, 0, 4, 0), (b".reginfo", SHT_REGINFO, 0, 0, 0, 4, 0),
             (b".symtab", SHT_SYMTAB, 0, 4, 1, 4, 16), (b".strtab", SHT_STRTAB, 0, 0, 0, 1, 0),
             (b".shstrtab", SHT_STRTAB, 0, 0, 0, 1, 0)]
    out, heads = bytearray(52), bytes(40)
    for data, (name, kind, flags, link, info, align, entry) in zip(parts, kinds):
        out += bytes(-len(out) % 4)
        heads += struct.pack("<10I", names.index(name + b"\0"), kind, flags, 0, len(out), len(data), link, info, align, entry)
        out += data
    out += bytes(-len(out) % 4)
    out[:52] = struct.pack("<16sHHIIIIIHHHHHH", b"\x7fELF\x01\x01\x01" + bytes(9), 1, 8, 1, 0, 0, len(out),
                           E_FLAGS, 52, 0, 0, 40, len(heads) // 40, 5)
    return bytes(out + heads)


def main() -> int:
    p = kuon_version.paths()
    for path in objects(p["slug"]):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(masks_object(base_image(p["baseelf"])[3]))
        print(f"gen_stubs: {path.relative_to(kuon_version.ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
