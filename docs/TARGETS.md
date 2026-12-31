# Targets

| slug | branch | disc | boot ELF | size | SHA-1 of the file |
|---|---|---|---|---:|---|
| `aug2` | `main` | preview build of 2004-08-02, `VER = 1.00` | `SLUS_210.07` | 5678284 | `7124b436f61ebbe5944e4b50b7d4c04475711c11` |
| `usa` | `usa` | USA retail, SLUS-21007, `VER = 1.02` | `SLUS_210.07` | 1409200 | `daaee74780e8294dd27f06c8649a1d08a141734b` |

`main` rebuilds the preview build by the maintainer's ruling of 2026-12-30
(`docs/DECISIONS.md` D7). Both discs' `SYSTEM.CNF` read `BOOT2 =
cdrom0:\SLUS_210.07;1` (read by `tools/extract_elf.py`). The retail disc's
volume date is 2004-09-21.

## The gate

| slug | what is compared |
|---|---|
| `aug2` | the loaded segment: address, size in memory, every byte (`"gate": "segment"` in `tools/kuon_version.py`, `tools/check_elf.py`) |
| `usa` | the whole file's SHA-1 |

The whole `aug2` file cannot be the gate while stubs exist, because a stub
carries no symbol, line or debug record (D7). Whole-file equality is a
finishing ticket (`docs/FINISHING.md` F17).

## The ELFs

| | `aug2` | `usa` |
|---|---|---|
| loaded segment, in the file | 0x100000, 0x157880 bytes | 0x100000, 0x157e80 bytes |
| end in memory | 0xa63380 | 0xa63980 |
| code | 0x100000 to 0x21c634 | 0x100000 to 0x21c8ec |
| `_gp` | 0x25f4f0 | 0x25faf0 |
| symbols | `.symtab`, `.debug`, `.line`, `.relmain` | none |

Sources: `docs/SURVEY.md` on each branch and `readelf -S`. In both, the SDK
libraries come first and the game after them; VU microcode and initialised
data follow the code; the rest is zero-initialised.

`aug2`'s `.debug` names 209 source files under `C:\cs4\Seimei\` (D7), with
each function's parameters, locals and lines. The code under `src/sce/` and
`src/fslib/` has no debug information in the ELF (`tools/line_check.py`); for
it there are only the symbol table's names.

## Toolchain (`aug2`)

| part | tool | source |
|---|---|---|
| game and FromSoftware's libraries | `mwccps2.exe`, 3.0 build 38, `-O4,p -opt nointrinsics -str readonly -inline auto,deferred,bottomup -enum min` | decompme/compilers `mwcps2-3.0b38-030307`; D1, D8 |
| linker | `mwldps2.exe`, whose banner reads 3.0 build 25 | the same archive; D2 |
| loader | wibo 1.3.0 (`wibo-i686`) | https://github.com/decompals/wibo |
| SDK libraries | `ee-gcc` 2.9-991111, `-G 0 -O2` | decompme/compilers `ee-gcc2.9-991111-01`; D3 |
| libgraph, libdma, libmpeg, libcdvd, libdev, the kernel patch code | the same compiler with the 2.10-ee-001003-1 assembler, `-G 0 -O2` | D3b; `config/flags.aug2.txt` |
| C runtime (libc, libm, libgcc) | `ee-gcc` 2.96-ee-001003-1, `-G 0 -O2 -g -fno-builtin` | decompme/compilers `ee-gcc2.96`; D3a |
| `src/fslib/fscconv/` | `ee-gcc` 2.96-ee-001003-1, `-G 0 -O2` | `config/flags.aug2.txt` |
| `crt0.s` | `asm_r5900_elf.exe`, `-gnu` | the same CodeWarrior archive; D3 |

`tools/setup.sh` fetches all of it into `tools/cc/` (untracked).

The game's row is inferred. The image records no compiler version and no
options: its `.comment` is written by the linker, and the producer attribute
in `.debug` has no version (D8, "Status of D1 and D8"). The row is the one
that reproduces the bytes; D8 has the measured table of what each setting is
needed for. On `usa` the game's row is `-O4,p -str readonly`
(`config/flags.usa.txt` there); D8 says it is still to be measured the same
way.

## Other targets

None configured. Candidates, each its own slug when taken up: the Japanese
and European discs, and the FromSoftware IRX modules on the disc
(`FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX`, `FSMFSTRM.IRX`). `usa` is to
join `main` with its differences inline in the shared files as
`VERSION_<SLUG>` blocks, never a per-target copy (D7, `docs/FINISHING.md`
F12).

## Another project on the same game

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
matching decompilation of this game. Its `config/kuon.yaml` records the
SHA-1 (`7124b436...`) and `gp_value` (0x25f4f0) of the `aug2` ELF, so its
base is this preview build (D7). Nothing is copied from it.
