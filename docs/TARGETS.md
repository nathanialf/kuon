# Targets

| slug | disc | boot ELF | size | SHA-1 |
|---|---|---|---:|---|
| `usa` | USA retail, SLUS-21007, `VER = 1.02` | `SLUS_210.07` | 1409200 | `daaee74780e8294dd27f06c8649a1d08a141734b` |

The disc's volume date is 2004-09-21 and its `SYSTEM.CNF` reads `BOOT2 =
cdrom0:\SLUS_210.07;1` (read by `tools/extract_elf.py`).

## The ELF

One loaded segment at 0x100000: 0x157e80 bytes in the file, 0x963980 in
memory (`docs/SURVEY.md`). Code runs from 0x100000 to 0x21c8ec, SDK
libraries first and the game after them; VU microcode and initialised data
follow to 0x257e80; the rest is zero-initialised. `_gp` is 0x25faf0. No
symbols.

## Toolchain

| part | tool | source |
|---|---|---|
| game compiler | `mwccps2.exe`, 3.0 build 38, `-O4,p` | decompme/compilers `mwcps2-3.0b38-030307`; D1 |
| linker | `mwldps2.exe`, 3.0 build 27 | the same archive; D2 |
| loader | wibo 1.3.0 (`wibo-i686`) | https://github.com/decompals/wibo |
| SDK libraries | `ee-gcc` 2.9-991111, `-G 0 -O2` (one function measured) | decompme/compilers `ee-gcc2.9-991111-01`; D3 |
| C runtime (libc, libm, libgcc) | `ee-gcc` 2.96-ee-001003-1, `-G 0 -O2 -g -fno-builtin` | decompme/compilers `ee-gcc2.96`; D3a |
| libgraph, libdma, libmpeg | `ee-gcc` 2.9-991111 with the 2.10-ee-001003-1 assembler, `-G 0 -O2` | D3b |

`tools/setup.sh` fetches all of it into `tools/cc/` (untracked).

## Other targets

None configured. Candidates, each its own slug when taken up: the Japanese
and European discs, and the FromSoftware IRX modules on this disc
(`FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX`, `FSMFSTRM.IRX`). A target joins
as ICO's did: differences inline in the shared files as `VERSION_<SLUG>`
blocks, never a per-target copy.

## Another project on the same game

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
matching decompilation of this game. Its `config/kuon.yaml` records a
different ELF SHA-1 (`7124b436...`) and `gp_value` (0x25f4f0) from this
target's, so its base file is not byte-identical to ours; which disc
revision it uses was not determined.
