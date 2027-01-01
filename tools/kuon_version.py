"""Target slug and per-target paths for the Kuon tools.

Five targets are known: `aug2`, the preview build of 2004-08-02, `usa`, the
USA retail disc SLUS-21007 (on both discs SYSTEM.CNF names the boot ELF
`SLUS_210.07`), `pal`, the European disc SLES-53411 (`SLES_534.11`), `jpn`, the
Japanese disc SLPS-25329 (`SLPS_253.29`), and `kor`, the Korean disc SLKA-25171
(`SLKA_251.71`). A target is configured when config/sha1sums.<slug>.txt exists
and no `held` below names what it waits for: `aug2`, `usa`, `pal` and `kor` on
branch `main`, from the same sources (VERSION_<SLUG> blocks, tools/version_text.py).
`jpn` is there too and held (docs/DECISIONS.md D7, docs/TARGETS.md).
`VERSION=<slug>` picks one, otherwise the first configured in VERSIONS order.
Another target (another region, the disc's IRX modules) joins by adding its
slug here and its config files, with its differences inline in the shared
sources as VERSION_<SLUG> blocks.
"""
from __future__ import annotations

import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VERSIONS = ("aug2", "usa", "pal", "jpn", "kor")

# image: the file (or symlink) the user puts under baserom/.
DISCS = {
    # The preview build dated 2004-08-02 (its ELF carries the symbol table
    # and Metrowerks' debug sections). gate "segment": the loaded segment has
    # to be equal, and "beyond_segment" every other part of the file but the
    # rows of config/open.<slug>.txt (tools/whole_file.py; docs/DECISIONS.md D7,
    # "The gate on the whole file").
    "aug2": {
        "region": "preview build of 2004-08-02",
        "product": "SLUS-21007",
        "image": "Kuon_Aug2.bin",
        "text": (0x100000, 0x21C634),
        "gate": "segment", "beyond_segment": True, "publish_unmatched_names": True,
        # With the symbol table, the debug information and the relocations.
        "ldflags": "-g",
        # The developer's compiler process had compiled this file before it
        # compiled the rest (tools/compile_game.py; docs/DECISIONS.md, "The
        # developer's compiler process").
        "compiled_before": ("Seimei/src/MiniGame/sgh/sghKoma.c",),
        # The directory that is the repository's root here, as .debug names it (C:\\cs4\\Seimei\\src\\...).
        "source_root": "C:\\cs4",
    },
    "usa": {
        "region": "USA retail",
        "product": "SLUS-21007",
        "image": "Kuon_USA.iso",
        # Where compiled code lies in the one loaded segment, [lo, hi): from
        # the segment's start to the end of the last function a `jal`
        # reaches (docs/SURVEY.md). VU microcode and data follow.
        "text": (0x100000, 0x21C8EC),
        # Stripped: the names and types of the content tables come from this
        # target's ELF (tools/gen_data_inc.py).
        "described_by": "aug2",
        # A new compiler process, which compiled this file once more after the
        # rest (the same record).
        "compiled_again": ("Seimei/src/MiniGame/sgh/sghKoma.c",),
        # Without a symbol table and without names of the output sections
        # (docs/DECISIONS.md D2).
        "ldflags": "-keeplocal off",
    },
    "pal": {
        "region": "PAL retail",
        "product": "SLES-53411",
        "image": "Kuon_PAL.iso",
        # Not the build of the others: the bytes of 60 functions say so
        # (docs/TARGETS.md, "The PAL ELF").
        "compiler": "mwcps2-3.0b52-030722",
        "text": (0x100000, 0x22140C),
        # The process had compiled this file before, as aug2's had.
        "compiled_before": ("Seimei/src/MiniGame/sgh/sghKoma.c",),
        # As usa's.
        "described_by": "aug2",
        "ldflags": "-keeplocal off",
    },
    # The build of `aug2` and `usa` in both: 65 of the 66 functions that
    # separate it from pal's (docs/TARGETS.md, "The Japanese and Korean ELFs").
    "jpn": {
        "region": "Japanese retail",
        "product": "SLPS-25329",
        "image": "Kuon_JPN.iso",
        "text": (0x100000, 0x219994),
        "described_by": "aug2",  # stripped, as `usa`
        # Not a configured target while this line stands (docs/DECISIONS.md,
        # "`jpn` on `main`, held by one function"). Its text is in the tree;
        # `VERSION=jpn tools/build.sh gate` builds it and fails.
        "held": "RhrCheckHit (Seimei/src/Rta.c) differs",
        # A new compiler process, as `usa`. Its link order is another than the
        # rest's, the order it was compiled in is not: SetScreenPointLight of
        # Title.c shows that no helper call of SfxFileIO.c came before it, which
        # this ELF links in front of Title.c (tools/compile_game.py).
        "compiled_in_order_of": "aug2",
        "ldflags": "-keeplocal off",
    },
    "kor": {
        "region": "Korean retail",
        "product": "SLKA-25171",
        "image": "Kuon_KOR.iso",
        "text": (0x100000, 0x21BA64),
        "described_by": "aug2",
        # The process of `aug2` (the same record: four functions show it).
        "compiled_before": ("Seimei/src/MiniGame/sgh/sghKoma.c",),
        "ldflags": "-keeplocal off",
    },
}

def tree_versions() -> list[str]:
    """The targets whose text and configuration are in the tree, the held ones too."""
    return [v for v in VERSIONS if (ROOT / "config" / f"sha1sums.{v}.txt").exists()]


def configured_versions() -> list[str]:
    """The targets `gate-all` builds."""
    return [v for v in tree_versions() if "held" not in DISCS[v]]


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

# The compiler words of config/flags.<slug>.txt that are an mwccps2 build: the
# target's own, and the build a prebuilt library was made with.
MWCC = {"mwcc": COMPILER, "mwcc52": "mwcps2-3.0b52-030722"}


def paths(slug: str | None = None) -> dict[str, Path]:
    s = slug or version()
    return {
        "slug": s,
        "image": ROOT / "baserom" / DISCS[s]["image"],
        "baseelf": ROOT / "baserom" / s / "baseelf.elf",
        "sha1sums": ROOT / "config" / f"sha1sums.{s}.txt",
        "link_order": ROOT / "config" / f"link_order.{s}.txt",
        "lcf": ROOT / "config" / f"link.{s}.lcf",
        "open": ROOT / "config" / f"open.{s}.txt",
        "functions": ROOT / "config" / f"functions.{s}.txt",
        "flags": ROOT / "config" / f"flags.{s}.txt",
        "build": ROOT / "build" / s,
        "elf": ROOT / "build" / s / "kuon.elf",
        "map": ROOT / "build" / s / "kuon.elf.xMAP",
        "docs": ROOT / "docs" / s,
        "wibo": ROOT / "tools" / "cc" / "wibo",
        "mwcc": ROOT / "tools" / "cc" / COMPILER / "mwccps2.exe",
        "mwld": ROOT / "tools" / "cc" / COMPILER / "mwldps2.exe",
    }


if __name__ == "__main__":
    import sys

    p = paths()
    if sys.argv[1:] == ["needs"]:  # the targets whose ELF this one's build reads
        print(p["slug"], DISCS[p["slug"]].get("described_by", ""))
    else:
        print(p[sys.argv[1]] if len(sys.argv) > 1 else p["slug"])
