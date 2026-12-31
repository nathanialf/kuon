# Targets

| slug | branch | disc | boot ELF | size | SHA-1 of the file |
|---|---|---|---|---:|---|
| `aug2` | `main` | preview build of 2004-08-02, `VER = 1.00` | `SLUS_210.07` | 5678284 | `7124b436f61ebbe5944e4b50b7d4c04475711c11` |
| `usa` | `usa` | USA retail, SLUS-21007, `VER = 1.02` | `SLUS_210.07` | 1409200 | `daaee74780e8294dd27f06c8649a1d08a141734b` |
| `pal` | `pal`, no source yet | PAL retail, SLES-53411, `VER = 1.01` | `SLES_534.11` | 1434928 | `bd495fc0bb5b905b2459ac2441622d19c33bad42` |

`main` rebuilds the preview build by the maintainer's ruling of 2026-12-30
(`docs/DECISIONS.md` D7). The `SYSTEM.CNF` of `aug2` and `usa` reads `BOOT2 =
cdrom0:\SLUS_210.07;1` (read by `tools/extract_elf.py`). The retail disc's
volume date is 2004-09-21.

## The gate

| slug | what is compared |
|---|---|
| `aug2` | the loaded segment: address, size in memory, every byte (`"gate": "segment"` in `tools/kuon_version.py`, `tools/check_elf.py`) |
| `usa`, `pal` | the whole file's SHA-1 |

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

`pal` is known and not started: its branch holds its configuration and no
source. Every other known version is under "Known versions". The FromSoftware
IRX modules on the disc (`FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX`,
`FSMFSTRM.IRX`) are candidates too. `usa` is to join `main` with its
differences inline in the shared files as `VERSION_<SLUG>` blocks, never a
per-target copy (D7, `docs/FINISHING.md` F12), and so is any later target.

## The PAL ELF (`pal`)

Read from the disc and the ELF 2026-12-31 (`tools/extract_elf.py`,
`tools/survey_elf.py`, `readelf`). The ELF is stripped: `.symtab` and
`.strtab` are there and empty, as in `usa`, and there is no `.debug` or
`.line`. Its `.comment` is the linker's string, the same in all three ELFs.

| | `pal` | `usa` |
|---|---|---|
| loaded segment, in the file | 0x100000, 0x15e300 bytes | 0x100000, 0x157e80 bytes |
| end in memory | 0xa6aa00 | 0xa63980 |
| code | 0x100000 to 0x22140c | 0x100000 to 0x21c8ec |
| `_gp` | 0x265f70 | 0x25faf0 |
| functions (the same scan) | 3863 | 3856 |
| SDK archives named in the image | the nine of `docs/SURVEY.md`, all 2800 | the same |

Functions paired in address order, with operands that relocation changes
masked (jump and branch targets, `lui`, and load, store and `addiu` offsets
not on `$sp`; so a changed constant in one of those does not show):

| pair | functions | paired | equal | paired, different | only in the first | only in the second |
|---|---|---:|---:|---:|---:|---:|
| `usa`, `pal` | 3856, 3863 | 3802 | 3618 | 184 | 54 | 61 |
| `aug2`, `pal` | 3853, 3863 | 3796 | 3600 | 196 | 57 | 67 |
| `aug2`, `usa` | 3853, 3856 | 3850 | 3829 | 21 | 3 | 6 |

The order is the same. Functions are left unpaired when their text is less
than 55 % alike, so most of the "only" columns are functions that exist in
both ELFs and were changed or compiled differently; the counts differ by 7.
Everything below 0x12f000 (the SDK and the C runtime) has the same opcodes at
the same addresses as in `usa`.

**The game's compiler is not the other targets'.** The 164 game sources on
`main` were compiled with each build of decompme/compilers that takes them,
with `main`'s flags, and each function of 12 instructions or more compared
with each ELF under the same masks (970 functions):

| build | equal to `aug2` | equal to `usa` | equal to `pal` |
|---|---:|---:|---:|
| 3.0b38 (the other targets') | 969 | 967 | 878 |
| 3.0b50 | 907 | 905 | 937 |
| 3.0b52 | 906 | 904 | 938 |
| 3.0.1 (b44 to b119, eight builds) | 66 to 90 | 66 to 90 | 65 to 90 |

63 functions come out differently under 3.0b38 and 3.0b52: `pal` has 60 of
them as 3.0b52 writes them and none as 3.0b38 does. The other three, and 29
more, equal neither: their text changed, or something else did. One function
alone (`MyActCrouch`) tells 3.0b52 from 3.0b50. So `pal`'s row in
`tools/kuon_version.py` names 3.0b52. Unverified: that it is that build and not
a later 3.0 one the archive does not have, and that the flags are the same.

What is still needed before the first source lands on `pal`: names of
functions in `config/symbol_addrs.pal.txt` as sources call them (the ELF has
none), and a way for `tools/gen_data_inc.py` to take types from another
target's debug information, since it reads them from the target's own ELF.

## Known versions

Every release, preview and promotional disc found on 2026-12-31. "Read" facts
come from the disc images this project works from: `SYSTEM.CNF`, the volume
descriptor and the directory records, whose times carry the offset GMT+9.
Everything else has its source by letter. All are for PlayStation 2 and are
titled "Kuon" unless said otherwise. A fact marked *unverified* has one catalog
as its only source, or sources that disagree.

| region | title, publisher | product code | release date | format | languages | state here |
|---|---|---|---|---|---|---|
| Japan | 九怨 -kuon-, FromSoftware [a] | SLPS-25329 [b] | 2004-04-01 [a, b] | DVD-5 [b] | Japanese [b] | not held |
| Asia | Kuon, FromSoftware [c] | SCAJ-20078 [c] | 2004-04-01 [c], *unverified* | DVD-5 [c] | Japanese [c], *unverified* | not held |
| Korea | 구원, YBM Sisa.com [d, e] | SLKA-25171 [d] | 2004-06-24 [d, e] | DVD-5 [d] | Korean text, Japanese voices [d] | not held |
| preview | no title on the disc; publisher field `AGETEC` (read) | SLUS-21007 (read, from the boot file's name) | none; built 2004-08-02 (read, f) | DVD-R [f] | English text (read, the font's path in the ELF) | `aug2`, branch `main`: the main target |
| USA | Kuon, Agetec [g] | SLUS-21007 (read, g) | 2004-12-07 [f, h] or 2004-12-16 [g], *unverified* | DVD-5 [g] | English text (read); English and Japanese voices [g] | `usa`, branch `usa` |
| Europe | Kuon, Indie Games Productions and Nobilis [h, i] | SLES-53411 (read, i) | *unverified*, below | DVD-5 [i] | English, French, German text (read, i); English and Japanese voices [i] | `pal`, branch `pal`: ready, not started |
| Europe, promotional disc | Kuon, Indie Games Productions [j] | none given [j] | 2004 as cataloged [j], *unverified* | PAL PlayStation 2 DVD [j] | English [j] | not held; whether it holds the game, a demo or video is not stated |

What the held discs show, all read from them:

| | `aug2` | `usa` | `pal` |
|---|---|---|---|
| boot ELF, `VER` | `SLUS_210.07`, 1.00 | `SLUS_210.07`, 1.02 | `SLES_534.11`, 1.01 |
| `VMODE` | NTSC | NTSC | PAL |
| boot ELF's file time | 2004-08-02 11:48:47 | 2004-09-01 15:26:28 | 2005-06-17 23:18:31 |
| volume date | 2004-08-02 | 2004-09-21 | 2005-06-28 |
| volume size in bytes | 2094759936 | 2111406080 | 2896003072 |
| stripped | no | yes | yes |

Whether the discs not held have a stripped ELF, and what it is called, no
source says. By the three held discs the boot file is named after the product
code; that is an expectation, not a fact, for the others.

- **European release date.** The sources disagree: 2004-04-28 [i], 2005-06-17
  [f], 2006-04-14 [h]. The first is impossible for this disc, whose volume is
  dated 2005-06-28. The second is the day of the boot ELF on the disc.
- **The preview's name.** The file it circulates as is called "Kuon Alpha
  Preview", and [f] gives that as its label and "Preview" as the build's name.
  The disc itself says neither: not in its volume descriptor, file names,
  `SYSTEM.CNF` or boot ELF. What it says is `VER = 1.00`, publisher `AGETEC`,
  volume date 2004-08-02 and a boot ELF of that day, 30 days before the retail
  one. Of its other files only `ALL.BND` is of that day; the English movies are
  of 2004-07-24. So "alpha" is a label, and by date it is a late build.
- **Final Japanese build.** 2004-02-13 by [f], *unverified*. The Japanese
  movies on all three held discs are dated 2004-01-28 to 2004-03-16.
- **No playable demo and no reprint found.** No source found lists a trial
  version (体験版), a magazine disc with a playable Kuon, or a budget edition.
  The search was not exhaustive, so this is *unverified*. In June 2004 YBM let
  visitors play the game in its shop in Seoul [e]; no disc of that is cataloged.
- **Video only, not builds.** "Visual Preview Disc" FFSA VP018 [k], the disc
  shared with Nebula: Echo Night FFSA VP015 [l], FromSoftware's "DEMO用DVD"
  FFSA-VP0013 of 2003 with a Kuon chapter [m], and Dorimaga's DVD volume 3 of
  2004-02-13 [n]. They are DVD videos of promotional movies and have no ELF to
  rebuild, by their catalog entries.

Sources, read 2026-12-31:

- [a] https://game.watch.impress.co.jp/docs/20040409/kuon.htm
- [b] https://psxdatacenter.com/psx2/games2/SLPS-25329.html
- [c] https://psxdatacenter.com/psx2/games2/SCAJ-20078.html (it says itself
  that its barcode may be wrong)
- [d] https://psxdatacenter.com/psx2/games2/SLKA-25171.html
- [e] https://www.gamemeca.com/view.php?gid=49587
- [f] https://hiddenpalace.org/Kuon_(Aug_2,_2004_prototype)
- [g] https://psxdatacenter.com/psx2/games2/SLUS-21007.html
- [h] https://en.wikipedia.org/wiki/Kuon_(video_game)
- [i] https://psxdatacenter.com/psx2/games2/SLES-53411.html
- [j] https://library.gamehistory.org/repositories/2/archival_objects/17771
- [k] https://library.gamehistory.org/repositories/2/archival_objects/17772
- [l] https://library.gamehistory.org/repositories/2/archival_objects/17705
- [m] https://library.gamehistory.org/repositories/2/archival_objects/17855
- [n] https://library.gamehistory.org/repositories/2/archival_objects/17858

Redump's database did not answer on that day, so no row is checked against it.
These are catalog pages. This project gives no instructions for obtaining a
disc (`docs/LEGAL.md`).

## Another project on the same game

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
matching decompilation of this game. Its `config/kuon.yaml` records the
SHA-1 (`7124b436...`) and `gp_value` (0x25f4f0) of the `aug2` ELF, so its
base is this preview build (D7). Nothing is copied from it.
