"""Target slug and per-target paths for the Kuon tools.

Three targets are known: `aug2`, the preview build of 2004-08-02, `usa`, the
USA retail disc SLUS-21007 (on both discs SYSTEM.CNF names the boot ELF
`SLUS_210.07`), and `pal`, the European disc SLES-53411 (`SLES_534.11`). A
target is configured when config/sha1sums.<slug>.txt exists: `aug2` on branch
`main`, `usa` on branch `usa`, `pal` on branch `pal`, which holds no source yet
(docs/DECISIONS.md D7, docs/TARGETS.md).
`VERSION=<slug>` picks one, otherwise the first configured in VERSIONS order.
Another target (another region, the disc's IRX modules) joins by adding its
slug here and its config files, with its differences inline in the shared
sources as VERSION_<SLUG> blocks.
"""
from __future__ import annotations

import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ("aug2", "usa", "pal")

# image: the file (or symlink) the user puts under baserom/.
DISCS = {
    # The preview build dated 2004-08-02 (its ELF carries the symbol table
    # and Metrowerks' debug sections). gate "segment": the loaded segment
    # is compared, not the whole file (docs/DECISIONS.md D7).
    "aug2": {
        "region": "preview build of 2004-08-02",
        "product": "SLUS-21007",
        "image": "Kuon_Aug2.bin",
        "text": (0x100000, 0x21C634),
        "gate": "segment", "publish_unmatched_names": True,
    },
    "usa": {
        "region": "USA retail",
        "product": "SLUS-21007",
        "image": "Kuon_USA.iso",
        # Where compiled code lies in the one loaded segment, [lo, hi): from
        # the segment's start to the end of the last function a `jal`
        # reaches (docs/SURVEY.md). VU microcode and data follow.
        "text": (0x100000, 0x21C8EC),
    },
    "pal": {
        "region": "PAL retail",
        "product": "SLES-53411",
        "image": "Kuon_PAL.iso",
        # Not the build of the other two: the bytes of 60 functions say so
        # (docs/TARGETS.md, "The PAL ELF").
        "compiler": "mwcps2-3.0b52-030722",
        "text": (0x100000, 0x22140C),
    },
}

def configured_versions() -> list[str]:
    return [v for v in VERSIONS if (ROOT / "config" / f"sha1sums.{v}.txt").exists()]


def version() -> str:
    v = os.environ.get("VERSION")
    if v:
        if v not in VERSIONS:
            raise SystemExit(f"kuon_version: unknown VERSION={v} (known: {', '.join(VERSIONS)})")
        return v
    conf = configured_versions()
    return conf[0] if conf else VERSIONS[0]


# The compiler build and the linker (tools/setup.sh fetches them; docs/DECISIONS.md
# D1, D2), unless the target's row of DISCS names its own.
COMPILER = DISCS[version()].get("compiler", "mwcps2-3.0b38-030307")


def paths(slug: str | None = None) -> dict[str, Path]:
    s = slug or version()
    return {
        "slug": s,
        "image": ROOT / "baserom" / DISCS[s]["image"],
        "baseelf": ROOT / "baserom" / s / "baseelf.elf",
        "sha1sums": ROOT / "config" / f"sha1sums.{s}.txt",
        "matched": ROOT / "config" / f"matched.{s}.txt",
        "functions": ROOT / "config" / f"functions.{s}.txt",
        "symbols": ROOT / "config" / f"symbol_addrs.{s}.txt",
        "flags": ROOT / "config" / f"flags.{s}.txt",
        "build": ROOT / "build" / s,
        "elf": ROOT / "build" / s / "kuon.elf",
        "docs": ROOT / "docs" / s,
        "wibo": ROOT / "tools" / "cc" / "wibo",
        "mwcc": ROOT / "tools" / "cc" / COMPILER / "mwccps2.exe",
        "mwld": ROOT / "tools" / "cc" / COMPILER / "mwldps2.exe",
    }


if __name__ == "__main__":
    import sys

    p = paths()
    print(p[sys.argv[1]] if len(sys.argv) > 1 else p["slug"])
