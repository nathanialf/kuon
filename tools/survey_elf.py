#!/usr/bin/env python3
"""survey_elf.py: the base ELF's function table and map.

A base with a symbol table (`aug2`) names its functions: the list is every
function symbol with a size, and the count of `jal` targets is the only thing
taken from the code. A stripped base (`usa`) has no table, so there the
function boundaries are read from the code: a function begins where a `jal` in the text lands, or where the fill after the
previous function ends; it ends at the delay slot of a `jr ra` or an
unconditional `j`/`b` that no conditional branch seen since the function
began jumps past. Zero words between functions are the linker's alignment
fill and belong to no function. That is a scan, not a proof: a boundary the
scan gets wrong is corrected when the function is matched, since the compiled
function has its real extent.

    survey_elf.py            write config/functions.<slug>.txt (<addr> <size>)
    survey_elf.py --md       also write docs/SURVEY.md (aug2) or docs/<slug>/SURVEY.md
"""
from __future__ import annotations

import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from elftools.elf.elffile import ELFFile  # noqa: E402

import kuon_version  # noqa: E402
from kuon_elf import base_image  # noqa: E402


def scan(words, vaddr, lo, hi):
    targets = set()
    for w in words[(lo - vaddr) // 4:(hi - vaddr) // 4]:
        if w >> 26 == 3:
            t = (w & 0x3FFFFFF) << 2
            if lo <= t < hi:
                targets.add(t)
    funcs, a = [], lo
    while a < hi:
        if words[(a - vaddr) // 4] == 0:
            a += 4
            continue
        start, reach = a, a
        while a < hi:
            w = words[(a - vaddr) // 4]
            op, rs, rt = w >> 26, (w >> 21) & 31, (w >> 16) & 31
            branch = op in (4, 5, 6, 7, 20, 21, 22, 23) or (op == 1 and rt in (0, 1, 2, 3, 16, 17, 18, 19)) \
                or (op in (16, 17, 18) and rs == 8)
            if branch:
                t = a + 4 + (struct.unpack("<h", struct.pack("<H", w & 0xFFFF))[0] << 2)
                always = op == 4 and rs == rt
                if not always or t > a:
                    reach = max(reach, t)
                if always and reach <= a + 4:
                    a += 8
                    break
            elif (w == 0x03E00008 or op == 2) and reach <= a + 4:
                a += 8
                break
            a += 4
            if a in targets and reach < a:
                break
        funcs.append((start, a - start))
    return funcs, targets


def main() -> int:
    p = kuon_version.paths()
    lo, hi = kuon_version.DISCS[p["slug"]]["text"]
    vaddr, image, mem_end, reg = base_image(p["baseelf"])
    words = struct.unpack("<%dI" % (len(image) // 4), image)
    funcs, targets = scan(words, vaddr, lo, hi)
    with open(p["baseelf"], "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        table = sorted((s["st_value"], s["st_size"]) for s in (tab.iter_symbols() if tab else ())
                       if s["st_info"]["type"] == "STT_FUNC" and s["st_size"])
    if table:
        # The base names its own functions: its table is the list, not the scan.
        funcs = table
    source = "symbol table" if table else "code (a scan; see the tool)"
    out = [f"# config/functions.{p['slug']}.txt: <address> <size>, hex. Written by tools/survey_elf.py",
           f"# from the base ELF's {source}. Names live in the sources."]
    out += [f"{a:08x} {n:x}" for a, n in funcs]
    p["functions"].write_text("\n".join(out) + "\n")
    code = sum(n for _, n in funcs)
    print(f"survey: {len(funcs)} functions, {code} bytes of code in {lo:#x}-{hi:#x}; "
          f"{len(targets)} distinct jal targets")
    if "--md" in sys.argv:
        gp = struct.unpack("<I", reg[20:24])[0]
        strings = sorted(set(m.group().decode() for m in re.finditer(rb"[A-Za-z0-9_]+\.(?:c|h|cpp|s)\b", image)))
        libs = sorted(set(m.group().decode() for m in re.finditer(rb"PsIIlib\w+ *\d{4}", image)))
        sizes = collections.Counter(min(n // 4, 10000) for _, n in funcs)
        small = sum(v for k, v in sizes.items() if k <= 16)
        md = f"""# Survey of the base ELF ({p['slug']})

Written by `tools/survey_elf.py --md` from the user's own base ELF. Every
number here is that tool's output; nothing is copied from the disc.

| | |
|---|---|
| file size | {p['baseelf'].stat().st_size} bytes |
| loaded segment | {vaddr:#x} to {vaddr + len(image):#x} in the file, to {mem_end:#x} in memory |
| `_gp` (`.reginfo`) | {gp:#x} |
| code | {lo:#x} to {hi:#x} |
| functions ({'symbol table' if table else 'scan'}) | {len(funcs)} |
| code bytes in functions | {code} |
| distinct `jal` targets | {len(targets)} |
| functions of 16 instructions or fewer | {small} |

## SDK archives named in the image

{chr(10).join('- `' + s + '`' for s in libs)}

## Source file names in the image's strings

{chr(10).join('- `' + s + '`' for s in strings)}

## Section layout

The ELF has one loaded section (the linker's `main` segment, `docs/DECISIONS.md`
D2), so the original objects' sections are not delimited. Known cuts: code
ends at {hi:#x}; the file's data ends at {vaddr + len(image):#x}; from there to
{mem_end:#x} is zero-initialised (`.sbss` first: the gp-relative loads the
matched functions make land just past the file's data).
"""
        # The first target's survey is the one the other documents cite.
        at = p["docs"] if p["slug"] != kuon_version.VERSIONS[0] else kuon_version.ROOT / "docs"
        at.mkdir(parents=True, exist_ok=True)
        (at / "SURVEY.md").write_text(md)
    return 0


if __name__ == "__main__":
    sys.exit(main())
