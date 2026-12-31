#!/usr/bin/env python3
"""progress.py: docs/<slug>/progress.json and PROGRESS.md.

Counts what tracked source produces: a function of
config/functions.<slug>.txt is matched when a `.text` row of
config/matched.<slug>.txt covers it. Refuses to write anything unless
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
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kuon_version  # noqa: E402
from gen_link import base_image, read_matched  # noqa: E402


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
    rows = read_matched(p["matched"])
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
                cur = "src/Seimei/" + path.split("/Seimei/", 1)[1] if "/Seimei/" in path else None
            elif cur and line.split():
                try:
                    tu_of[int(line.split()[0], 16)] = cur
                except ValueError:
                    pass

    # What no source claims yet is published by name and file only when the
    # target says so (docs/DECISIONS.md D7: the symbol table is not tracked).
    if not kuon_version.DISCS[slug].get("publish_unmatched_names"):
        claimed = [(r[0], r[1]) for r in read_matched(p["matched"]) if r[2] == ".text"]
        names = {a: n for a, n in names.items() if any(lo <= a < hi for lo, hi in claimed)}
        tu_of = {}

    def owner(addr):
        return next((r[3] for r in rows if r[0] <= addr < r[1] and r[2] == ".text"), None)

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
        parts = src.split("/")
        groups.setdefault(parts[1] if len(parts) > 2 else "src", []).append(
            node("/".join(parts[2:]) or parts[-1], fs, path=src, funcs=fs))
    programmers = []
    for g, tus in sorted(groups.items()):
        fs = [f for t in tus for f in t["funcs"]]
        programmers.append(node(g, fs, tus=tus))
    if loose:
        tus = [node(f"{b:#010x}-{b + 0xFFFF:#010x}", fs, path="", funcs=fs) for b, fs in sorted(loose.items())]
        programmers.append(node("unassigned", [f for t in tus for f in t["funcs"]], tus=tus,
                                note="functions no source file claims yet, by address range"))

    def covered(a, b):
        return sum(min(r[1], b) - max(r[0], a) for r in rows if r[0] < b and r[1] > a)

    spans = {"code": (lo, hi), "data": (hi, file_end), "bss": (file_end, mem_end)}
    sections = {k: [covered(a, b), b - a] for k, (a, b) in spans.items()}
    mf = sum(f["matched"] for pr in programmers for t in pr["tus"] for f in t["funcs"])
    mb = sum(f["size"] for pr in programmers for t in pr["tus"] for f in t["funcs"] if f["matched"])
    tb = sum(n for _, n in funcs)
    data = {
        "schema": 2, "version": slug,
        "totals": {
            "matched_funcs": mf, "total_funcs": len(funcs), "stub_funcs": len(funcs) - mf,
            "matched_bytes": mb, "total_bytes": tb,
            "sections": sections,
            "extracted": {k: v[1] - v[0] for k, v in sections.items() if k != "bss"},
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
    for k, (m, t) in sections.items():
        md.append(f"| {k} range from source | {m} | {t} | {100 * m / t:.2f} % |")
    md += ["", listed + " Everything not from source is written from the user's own ELF "
           "at build time.", "", "| directory | functions | bytes |", "|---|---:|---:|"]
    for pr in programmers:
        md.append(f"| {pr['name']} | {pr['matched_funcs']} / {pr['total_funcs']} | "
                  f"{pr['matched_bytes']} / {pr['total_bytes']} |")
    (p["docs"] / "PROGRESS.md").write_text("\n".join(md) + "\n")
    print(f"progress: {mf} / {len(funcs)} functions, {mb} / {tb} code bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
