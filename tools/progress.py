#!/usr/bin/env python3
"""progress.py: docs/<slug>/progress.json and PROGRESS.md.

Counts what tracked source produces, read from the link: a function of
config/functions.<slug>.txt is matched when the link map puts an object's
`.text` over it (tools/kuon_elf.py `Link`). The bytes between the objects'
sections are the linker's: the alignment the command file and the objects ask
for (zeros), and the one word other than zero the command file writes, the
segment's address. The tool stops when such a gap holds anything else. The
bytes of the content tables config/data.<slug>.txt names are counted apart:
their values come from the user's ELF. Refuses to write anything unless
build/<slug>/kuon.elf exists and passes the target's gate (`aug2`: the loaded
segment equals the base's; `usa`: the whole file has the base's SHA-1), so the
figures are only ever those of a tree that passes it. The JSON is what
docs/index.html (the GitHub Pages dashboard) reads.
"""
from __future__ import annotations

import hashlib
from elftools.elf.elffile import ELFFile
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_data_inc  # noqa: E402
import kuon_version  # noqa: E402
from kuon_elf import Link, base_image  # noqa: E402


def node(name, fs, **extra):
    return {"name": name, "matched_funcs": sum(f["matched"] for f in fs), "total_funcs": len(fs),
            "matched_bytes": sum(f["size"] for f in fs if f["matched"]),
            "total_bytes": sum(f["size"] for f in fs), **extra}


def main() -> int:
    p = kuon_version.paths()
    slug = p["slug"]
    want = p["sha1sums"].read_text().split()[0]
    segment = kuon_version.DISCS[slug].get("gate") == "segment"
    whole = p["elf"].exists() and hashlib.sha1(p["elf"].read_bytes()).hexdigest() == want
    if segment:
        ok = p["elf"].exists() and base_image(p["elf"])[:3] == base_image(p["baseelf"])[:3]
    else:
        ok = whole
    if not ok:
        print(f"progress: build/{slug}/kuon.elf does not pass the gate; nothing written", file=sys.stderr)
        return 1
    lo, hi = kuon_version.DISCS[slug]["text"]
    vaddr, image, mem_end, _ = base_image(p["baseelf"])
    file_end = vaddr + len(image)
    link = Link(p)
    funcs = [(int(a, 16), int(n, 16)) for a, n in
             (l.split() for l in p["functions"].read_text().splitlines() if l and l[0] != "#")]

    # The preview build names its functions and their source files itself:
    # the names come from the base's symbol table, the files from the debug
    # information (baserom/<slug>/debug/tu_map.txt, `tools/build.sh debug`).
    # A stripped base has neither and its functions are FUN_<address>.
    names, tu_of = {}, {}
    with open(p["baseelf"], "rb") as f:
        tab = ELFFile(f).get_section_by_name(".symtab")
        for sym in (tab.iter_symbols() if tab else ()):
            if sym["st_info"]["type"] == "STT_FUNC" and sym.name:
                names.setdefault(sym["st_value"], sym.name)
    own_table = bool(names)  # the list's source in survey_elf.py; a stripped base can keep an empty .symtab
    tu_map = p["baseelf"].parent / "debug" / "tu_map.txt"
    if tu_map.exists():
        cur = None
        for line in tu_map.read_text().splitlines():
            if line and not line[0].isspace():
                path = line.split("  ")[0]
                cur = "Seimei/" + path.split("/Seimei/", 1)[1] if "/Seimei/" in path else None
            elif cur and line.split():
                try:
                    tu_of[int(line.split()[0], 16)] = cur
                except ValueError:
                    pass

    # What no source claims yet is published by name and file only when the
    # target says so (docs/DECISIONS.md D7: the symbol table is not tracked).
    if not kuon_version.DISCS[slug].get("publish_unmatched_names"):
        claimed = [(r[0], r[1]) for r in link.ranges if r[2] == ".text"]
        names = {a: n for a, n in names.items() if any(lo <= a < hi for lo, hi in claimed)}
        tu_of = {}

    # A stripped base: a function has the name of the source that gives its bytes.
    if not own_table:
        for (_, name), at in link.placed.items():
            for a in at:
                if lo <= a < hi and name[0] != "." and name not in ("gcc2_compiled.", "__gnu_compiled_c"):
                    names.setdefault(a, name)

    owner = link.owner

    by_src, loose = {}, {}
    for addr, size in funcs:
        src = owner(addr)
        f = {"name": names.get(addr, f"FUN_{addr:08x}"), "addr": f"0x{addr:08X}", "size": size, "section": ".text",
             "matched": src is not None}
        if src or addr in tu_of:
            by_src.setdefault(src or tu_of[addr], []).append(f)
        else:
            loose.setdefault(addr & ~0xFFFF, []).append(f)
    groups = {}
    for src, fs in sorted(by_src.items()):
        parts = src.removeprefix("src/").split("/")
        groups.setdefault(parts[0] if len(parts) > 1 else "src", []).append(
            node("/".join(parts[1:]) or parts[-1], fs, path=src, funcs=fs))
    programmers = []
    for g, tus in sorted(groups.items()):
        fs = [f for t in tus for f in t["funcs"]]
        programmers.append(node(g, fs, tus=tus))
    if loose:
        tus = [node(f"{b:#010x}-{b + 0xFFFF:#010x}", fs, path="", funcs=fs) for b, fs in sorted(loose.items())]
        programmers.append(node("unassigned", [f for t in tus for f in t["funcs"]], tus=tus,
                                note="functions no source file claims yet, by address range"))

    spans = {"code": (lo, hi), "data": (hi, file_end), "bss": (file_end, mem_end)}
    for a, b in link.gaps(vaddr, file_end):
        if b - a > 256 or any(image[a - vaddr:b - vaddr].replace(struct.pack("<I", vaddr), bytes(4))):
            print(f"progress: {a:#x}-{b:#x} comes from no object and is not the linker's fill", file=sys.stderr)
            return 1
    linker = {k: b - a - link.covered(a, b) for k, (a, b) in spans.items()}
    tables = gen_data_inc.extents(slug)
    tables = {k: sum(max(0, min(hi, b) - max(lo, a)) for lo, hi in tables) for k, (a, b) in spans.items()}
    sections = {k: [b - a - tables[k], b - a] for k, (a, b) in spans.items()}
    mf = sum(f["matched"] for pr in programmers for t in pr["tus"] for f in t["funcs"])
    mb = sum(f["size"] for pr in programmers for t in pr["tus"] for f in t["funcs"] if f["matched"])
    tb = sum(n for _, n in funcs)
    data = {
        "schema": 2, "version": slug,
        "totals": {
            "matched_funcs": mf, "total_funcs": len(funcs), "stub_funcs": len(funcs) - mf,
            "matched_bytes": mb, "total_bytes": tb,
            "sections": sections,
            "linker": linker,
            "extracted": {k: n for k, n in tables.items() if k != "bss"},
            "nobits_sections": ["bss"],
            "gate": "segment" if segment else "file",
            "elf_sha1_identical": whole,
        },
        "programmers": programmers,
    }
    p["docs"].mkdir(parents=True, exist_ok=True)
    (p["docs"] / "progress.json").write_text(json.dumps(data, separators=(",", ":")) + "\n")
    disc = kuon_version.DISCS[slug]
    if segment:
        gate = (f"the loaded segment of `build/{slug}/kuon.elf` equals the base's: {len(image)} bytes at "
                f"{vaddr:#x}, SHA-1 `{hashlib.sha1(image).hexdigest()}`")
    else:
        gate = f"`build/{slug}/kuon.elf` SHA-1 `{want}`"
    if own_table:
        listed = ("The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals "
                  "are that table's.")
    else:
        listed = ("The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the "
                  "totals are that scan's.")
    md = [f"# Progress: {disc['region']} ({disc['product']})", "",
          f"Written by `tools/progress.py` on a tree that passes the gate ({gate}).", "",
          "| | matched | total | |", "|---|---:|---:|---:|",
          f"| functions | {mf} | {len(funcs)} | {100 * mf / len(funcs):.2f} % |",
          f"| code bytes in functions | {mb} | {tb} | {100 * mb / tb:.2f} % |"]
    md += ["", listed, "", "| bytes of the segment | objects | linker | content tables | total |", "|---|---:|---:|---:|---:|"]
    for k, (m, t) in sections.items():
        md.append(f"| {k} | {m - linker[k]} | {linker[k]} | {tables[k]} | {t} |")
    md += ["", "`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words "
           f"`config/link.{slug}.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF "
           f"at build time (`config/data.{slug}.txt`; the strings such a table points to are counted under objects). "
           "Nothing else of the segment comes from that ELF.", "", "| directory | functions | bytes |", "|---|---:|---:|"]
    for pr in programmers:
        md.append(f"| {pr['name']} | {pr['matched_funcs']} / {pr['total_funcs']} | "
                  f"{pr['matched_bytes']} / {pr['total_bytes']} |")
    (p["docs"] / "PROGRESS.md").write_text("\n".join(md) + "\n")
    print(f"progress: {mf} / {len(funcs)} functions, {mb} / {tb} code bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
