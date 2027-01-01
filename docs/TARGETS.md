# Targets

| slug | branches | disc | boot ELF | size | SHA-1 of the file |
|---|---|---|---|---:|---|
| `aug2` | `main`, `aug2` | preview build of 2004-08-02, `VER = 1.00` | `SLUS_210.07` | 5678284 | `7124b436f61ebbe5944e4b50b7d4c04475711c11` |
| `usa` | `main`, `usa` | USA retail, SLUS-21007, `VER = 1.02` | `SLUS_210.07` | 1409200 | `daaee74780e8294dd27f06c8649a1d08a141734b` |
| `pal` | `main`, `pal` | PAL retail, SLES-53411, `VER = 1.01` | `SLES_534.11` | 1434928 | `bd495fc0bb5b905b2459ac2441622d19c33bad42` |
| `jpn` | `main`, `jpn` | Japanese retail, SLPS-25329, `VER = 1.10` | `SLPS_253.29` | 1394992 | `da035f4d0075fa441ebb2a202e1d7785f40b5769` |
| `kor` | `main`, `kor` | Korean retail, SLKA-25171, `VER = 1.01` | `SLKA_251.71` | 1404592 | `681ff3bb7e34d5c147d1d99aea4a01cf01a223e8` |

`main` rebuilds the preview build by the maintainer's ruling of 2026-12-30
(`docs/DECISIONS.md` D7), and `usa`, `pal`, `jpn` and `kor` from the same sources (F12). Each target
also has a branch that builds it alone (`README.md`, "Targets and branches"). The `SYSTEM.CNF` of `aug2` and `usa` reads `BOOT2 =
cdrom0:\SLUS_210.07;1` (read by `tools/extract_elf.py`). The retail disc's
volume date is 2004-09-21.

## The gate

| slug | what is compared |
|---|---|
| `aug2` | the loaded segment: address, size in memory, every byte; then every other part of the file but the rows of `config/open.aug2.txt` (`"gate": "segment"` and `"beyond_segment"` in `tools/kuon_version.py`; `tools/check_elf.py`, `tools/whole_file.py`) |
| `usa`, `pal`, `jpn`, `kor` | the whole file's SHA-1 |

The rebuilt `aug2` file differs from the base outside the loaded segment in the rows of
`config/open.aug2.txt`, which the gate prints with their reasons: the numbers in
the compiler's symbol names and what hangs on them, the place of 56 symbols, the
order of the type records and the type records of `Rta.c`. Everything else, the
headers, `.line`, `.relmain`, `.reginfo`, `.comment`, the symbols and the debug
records of the other 208 files, is compared on every build
(`docs/DECISIONS.md`, "The gate on the whole file"; `docs/aug2/WHOLE_FILE.md`).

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
| the game and the libraries in its tree, `Seimei/` | `mwccps2.exe`, 3.0 build 38, `-Op -opt level=4 -str readonly -inline auto,deferred,bottomup -enum min`, with `-pragma "cats off"`, and `-g` for the game | decompme/compilers `mwcps2-3.0b38-030307`; D1, D8, `config/flags.aug2.txt` |
| FromSoftware's libraries below `src/`, but for `fscconv`; `src/fslib/fsmmo/` shows the build | `mwccps2.exe`, 3.0 build 52, the game's flags without `-g` | decompme/compilers `mwcps2-3.0b52-030722`; `docs/DECISIONS.md`, "The movie message library was built with a later CodeWarrior" |
| linker | `mwldps2.exe`, whose banner reads 3.0 build 25 | the same archive; D2 |
| loader | wibo 1.3.0 (`wibo-i686`) | https://github.com/decompals/wibo |
| SDK libraries | `ee-gcc` 2.9-991111, `-G 0 -O2` | decompme/compilers `ee-gcc2.9-991111-01`; D3 |
| libgraph, libdma, libmpeg, libcdvd, libdev, the kernel patch code | the same compiler with the 2.10-ee-001003-1 assembler, `-O2`, with `-G 0` for libcdvd and the patch code | D3b; `config/flags.aug2.txt` |
| C runtime (libc, libm, libgcc) | `ee-gcc` 2.96-ee-001003-1, `-O2 -g`; libc and libm with `-G 0`, libm with `-fno-builtin` | decompme/compilers `ee-gcc2.96`; D3a |
| `src/fslib/fscconv/` | `ee-gcc` 2.96-ee-001003-1, `-O2` | `config/flags.aug2.txt` |
| `crt0.s` | `asm_r5900_elf.exe`, `-nodebug` | the game's CodeWarrior archive; D3 |
| `Seimei/vu1/`, the VU1 programs | `dvp-as` 2.45.1, no options | https://github.com/ps2dev/binutils-gdb, the commit pinned in `tools/setup.sh`; `docs/MATCH_VU.md` |

`tools/setup.sh` puts all of it into `tools/cc/` (untracked;
`docs/BUILDING.md`, "The toolchain").

The game's row is inferred. The image records no compiler version and no
options: its `.comment` is written by the linker, and the producer attribute
in `.debug` has no version (D8, "Status of D1 and D8"). The row is the one
that reproduces the bytes; D8 has the measured table of what each setting is
needed for.

### `usa`

The same tools and the same rows (`config/flags.usa.txt`), without the game's
`-g`. All 3856 functions come out equal under them. What each setting is
needed for is measured in `docs/DECISIONS.md`, "`usa` on `main`".
Three things are the target's own (`tools/kuon_version.py`): the compiler
process had compiled nothing before the game and compiled `sghKoma.c` once more
at the end; the linker has `-keeplocal off` in place of `-g`; and the
types and names of the content tables come from `aug2`'s ELF, since this one
has none, so building `usa` needs both discs. What the two ELFs differ in is in
`docs/usa/DIFFERENCES.md`.

### `pal`

The same rows (`config/flags.pal.txt`), without the game's `-g`, under another
build of the compiler: 3.0b52 for the game as well as for `src/fslib/fsmmo/`.
All 3863 functions come out equal and the whole file has the disc's SHA-1. With
3.0b38 for the game 136 of them differ, with 3.0b50 two, `MyActCrouch` and
`FontReplaceUnicode` (`docs/DECISIONS.md`, "`pal` on `main`"). The compiler's process is `aug2`'s
(`sghKoma.c` before the game), the linker's `-keeplocal off` is `usa`'s, and the
types and names of the content tables come from `aug2`'s ELF, so building `pal`
needs both discs. What it differs in is in `docs/pal/DIFFERENCES.md`.

### `kor`

The same tools and the same rows (`config/flags.kor.txt`), without the game's
`-g`. All 3842 functions come out equal under them and the whole file has the
disc's SHA-1. The build is 3.0b38: with 3.0b52 for the game, 126 of the
functions differ (`docs/DECISIONS.md`, "`kor` on `main`"). The compiler's process
is `aug2`'s (`sghKoma.c` before the game), the linker's `-keeplocal off` is
`usa`'s, and the types and names of the content tables come from `aug2`'s ELF, so
building `kor` needs both discs. What it differs in is in
`docs/kor/DIFFERENCES.md`.

### `jpn`

The same tools and the same rows (`config/flags.jpn.txt`), without the game's
`-g`. All 3842 functions come out equal under them and the whole file has the
disc's SHA-1. The build is 3.0b38: with 3.0b52 for the game, 121 functions differ
for 1, measured before the last function was matched (`docs/DECISIONS.md`, "`jpn` on
`main`, held by one function"). What it differs in is in `docs/jpn/DIFFERENCES.md`.
Building it needs `aug2`'s disc too.

## Other targets

Every other known version is under "Known versions". The FromSoftware
IRX modules on the disc (`FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX`,
`FSMFSTRM.IRX`) are not targets (maintainer, 2027-01-01): the scope is ICO's, the boot ELF, and
ICO does not build the IOP module of its own disc either. They were surveyed
(`docs/IRX.md`): made with CodeWarrior's IOP compiler, which is not at hand. `aug2`, `jpn` and `kor` carry them with their symbol tables
("Known versions"). `usa`, `pal`, `jpn` and `kor` have joined `main`, their
differences inline in the shared files as `VERSION_<SLUG>` blocks, never a
per-target copy (D7, `docs/FINISHING.md` F12); any later target joins the same
way.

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
`tools/kuon_version.py` names 3.0b52. The whole file has settled the build and the
flags since ("Toolchain", `pal`), as far as the archive's builds go: that it is
not a later 3.0 one the archive does not have is unverified.

## The Japanese and Korean ELFs (`jpn`, `kor`)

Read from the discs and the ELFs 2026-12-31 (`tools/extract_elf.py`,
`tools/survey_elf.py`, `readelf`). Both are stripped like `usa` and `pal`:
`.symtab` and `.strtab` are there and empty, no `.debug`, no `.line`, the same
linker string in `.comment`.

| | `jpn` | `kor` |
|---|---|---|
| loaded segment, in the file | 0x100000, 0x154700 bytes | 0x100000, 0x156c80 bytes |
| end in memory | 0xa3e100 | 0xa41a80 |
| code | 0x100000 to 0x219994 | 0x100000 to 0x21ba64 |
| `_gp` | 0x25c2f0 | 0x25e8f0 |
| functions (the same scan) | 3842 | 3842 |
| SDK archives named in the image | the nine of `docs/SURVEY.md`, all 2800 | the same |

Paired by the method of "The PAL ELF", with the older ELF first:

| pair | functions | paired | equal | paired, different | only in the first | only in the second |
|---|---|---:|---:|---:|---:|---:|
| `jpn`, `kor` | 3842, 3842 | 3798 | 3657 | 141 | 44 | 44 |
| `jpn`, `aug2` | 3842, 3853 | 3788 | 3572 | 216 | 54 | 65 |
| `jpn`, `usa` | 3842, 3856 | 3792 | 3572 | 220 | 50 | 64 |
| `jpn`, `pal` | 3842, 3863 | 3734 | 3435 | 299 | 108 | 129 |
| `kor`, `aug2` | 3842, 3853 | 3836 | 3727 | 109 | 6 | 17 |
| `kor`, `usa` | 3842, 3856 | 3841 | 3714 | 127 | 1 | 15 |
| `kor`, `pal` | 3842, 3863 | 3786 | 3505 | 281 | 56 | 77 |

**`jpn` is linked in another order.** The other four have one order. In `jpn`
the functions up to 0x169be0 follow it (but for `pc.c`, below) and most of the game's files after that
do not; paired strictly in address order only 2634 of its functions find
`kor`'s. Its rows above are therefore paired after its functions were put in
the other ELF's order by the equal functions that occur once in each, and what
was left by equal text, then by likeness. Laid over `aug2`'s file names, `jpn`
still has its functions in blocks of one source file: 193 of the 198 files seen
are one block. Two functions of libkernl's `pc.c`, at 0x10d498 in the others,
are at 0x1fe1b0 among the game's files.

**The SDK is the same.** Below 0x12f000 `kor` has the opcodes of `aug2`, `usa`
and `pal` at the same addresses; what differs is two stack addresses in the
exception handlers, which differ between every two ELFs. `jpn` has
the same code (compared to 0x12e000), 0x80 lower from 0x10d540 on because of
`pc.c`.

**In order of time** by the boot ELF's file time: `jpn` 2004-02-13, `kor`
2004-04-16, `aug2` 2004-08-02, `usa` 2004-09-01, `pal` 2005-06-17. The equal
functions follow it: each ELF is closest to a neighbour in time and, to either
side, the number falls or stays level with the distance (`jpn` with `kor` 3657, `aug2` and `usa` 3572,
`pal` 3435; `kor` with `aug2` 3727, `usa` 3714, `pal` 3505). The closest pair of
all is `aug2` and `usa`, 3829. So `kor` stands between `jpn` and `aug2`, and
the new link order came between February and April 2004. Of `aug2`'s functions
that `kor` lacks, eight are the option menu's `MI_*_LangType` and one is
`ChangeLanguageSound`, by `aug2`'s names.

**The game's compiler is that of `aug2` and `usa`.** The measurement of "The PAL
ELF" repeated for all five with the 172 game sources `main` had by then (1169
functions of 12 instructions or more; 1165 to 1173 under 3.0.1):

| build | equal to `jpn` | `kor` | `aug2` | `usa` | `pal` |
|---|---:|---:|---:|---:|---:|
| 3.0b38 | 970 | 1080 | 1168 | 1166 | 1002 |
| 3.0b50 | 906 | 1016 | 1103 | 1101 | 1064 |
| 3.0b52 | 905 | 1015 | 1102 | 1100 | 1065 |
| 3.0.1 (b44 to b119, eight builds) | 70 to 93 | 70 to 93 | 70 to 93 | 70 to 93 | 69 to 93 |

66 functions come out differently under 3.0b38 and 3.0b52. `jpn` and `kor` each
have 65 of them as 3.0b38 writes them and none as 3.0b52 does; `pal` has none
and 63. `DrawGameOver` equals neither in `jpn` and `kor`. 3.0b38 and 3.0b50
differ in 65, of which `jpn` and `kor` have 64 and none. For `kor` the
whole file has settled the build and the flags since ("Toolchain", `kor`);
`DrawGameOver` was the bit order of `PADBIT`, in `jpn` too. For `jpn` each flag and
the build were varied over its functions with the same result ("Toolchain", `jpn`).

`jpn`'s addresses were found file by file, because of its order
(`config/link_order.jpn.txt`).

## Names for the other targets

`tools/relay_symbols.py <slug>` carries `aug2`'s names to a stripped target. It
masks exactly the operands `aug2`'s own relocation table lists and compares
every other bit, so "equal" is stricter here than in the tables above. Each row
has the class that placed it:

| class | what places it |
|---|---|
| `a` | a function equal after masking, whose text occurs once in each image; under 6 instructions also a reference or a neighbour that agrees |
| `b` | equal, but the text occurs more than once: placed by the calls and pointers of paired code or by its position between paired neighbours |
| `c` | the text differs: position between two class a neighbours of the same file, and the call graph |
| `c2` | the text differs and one side of its file has no class a neighbour: calls or pointers of paired code name it, in the file's order |
| `d` | a data object that the same relocated operand of a paired function, or the same pointer of a paired object, names in both images |

What no class places is listed as unpaired, not guessed. Sizes of data are
`aug2`'s, given only where the next object follows at the same distance.

Measured 2026-12-31 (the tool's own counts; `aug2` has 3854 functions with
`crt0` counted as one, and 1097 objects with a name of the developer's):

| | `usa` | `kor` | `jpn` | `pal` |
|---|---:|---:|---:|---:|
| class `a` | 3079 | 2978 | 2865 | 2879 |
| class `b` | 755 | 731 | 684 | 724 |
| class `c` | 16 | 84 | 139 | 136 |
| class `c2` | 3 | 41 | 101 | 78 |
| functions of `aug2` unpaired | 1 | 20 | 65 | 37 |
| functions of the target unpaired | 1 | 6 | 51 | 44 |
| class `d`, named objects | 970 | 966 | 939 | 960 |
| calls and addresses of functions checked in equal functions | 15107 | 14273 | 12575 | 13509 |
| of these, pointing at another function than `aug2`'s | 0 | 0 | 0 | 0 |

No function or object is paired twice and none is out of its file's order. The
check of calls is independent for the class `a` rows of 6 instructions or more,
placed by their own text alone; the others are partly placed by those calls. On `usa` the relay can be
held against names found without it (byte equality with a build of known
source): of 577 rows of `config/symbol_addrs.usa.txt` (branch `usa` at `12c67cd`) 568 agree, 6 differ and 3
have no counterpart.

The equal functions (`a` and `b`) are the ones whose `aug2` source should carry
over as it is; for `pal`, whose compiler is another, most did, and where they
did not the text was corrected for all targets (`docs/DECISIONS.md`, "`pal` on
`main`"). The files
with the most functions that are not equal or not paired:

| target | files (functions not equal or not paired, of all) |
|---|---|
| `usa` | `menu_util.c` 12 of 308; one each in `MenuItem.c`, `KnMenuModel.c`, `KuonMenu.c`, `Main.c`, `Title.c`, `Blast.c`, `MenuTD.c`, and `tlbtrap.s` (unpaired) |
| `kor` | `MGPad.c` 32 of 71, `menu_util.c` 27 of 308, `GameFunc.c` 22 of 44, `sghPad.c` 10 of 14, `Msg.c` 9 of 9 |
| `jpn` | `MGPad.c` 52 of 71, `menu_util.c` 45 of 308, `GameFunc.c` 42 of 44, `TMKSpriteInit.c` 30 of 31, `sghMsg.c` 12 of 13 |
| `pal` | `TMKSpriteInit.c` 30 of 31, `menu_util.c` 25 of 308, `GameFunc.c` 22 of 44, `MGPad.c` 20 of 71, `Filter.c` 15 of 27 |

`tools/quick_diff.py` reads the table to compare one source with a stripped target
(`VERSION=<slug>`). The output goes to `build/relay/`, untracked. Written out in full it is most of
the preview build's symbol table at other addresses, and `docs/LEGAL.md` keeps
symbol tables out of the tree but for one ruled exception. So the bulk files are
not published; a name is tracked when landed source uses it
(`docs/DECISIONS.md`, "Rulings by the heuristic", 2).

## Known versions

Every release, preview and promotional disc found on 2026-12-31. "Read" facts
come from the disc images this project works from: `SYSTEM.CNF`, the volume
descriptor and the directory records, whose times carry the offset GMT+9.
Everything else has its source by letter. All are for PlayStation 2 and are
titled "Kuon" unless said otherwise. A fact marked *unverified* has one catalog
as its only source, or sources that disagree.

| region | title, publisher | product code | release date | format | languages | state here |
|---|---|---|---|---|---|---|
| Japan | 九怨 -kuon-, FromSoftware [a] | SLPS-25329 (read, b) | 2004-04-01 [a, b] | DVD-5 [b] | Japanese [b] | `jpn`, branch `main` |
| Asia | Kuon, FromSoftware [c] | SCAJ-20078 [c] | 2004-04-01 [c], *unverified* | DVD-5 [c] | Japanese [c], *unverified* | not held under this code; Redump gives it and SLPS-25329 one entry with one image, `jpn`'s [o] |
| Korea | 구원, YBM Sisa.com [d, e]; publisher field `YBMSISA.COM` (read) | SLKA-25171 (read, d) | 2004-06-24 [d, e] | DVD-5 [d] | Korean text, Japanese voices [d] | `kor`, branch `main` |
| preview | no title on the disc; publisher field `AGETEC` (read) | SLUS-21007 (read, from the boot file's name) | none; built 2004-08-02 (read, f) | DVD-R [f] | English text (read, the font's path in the ELF) | `aug2`, branch `main`: the main target |
| USA | Kuon, Agetec [g] | SLUS-21007 (read, g) | 2004-12-07 [f, h] or 2004-12-16 [g], *unverified* | DVD-5 [g] | English text (read); English and Japanese voices [g] | `usa`, branch `main` |
| Europe | Kuon, Indie Games Productions and Nobilis [h, i] | SLES-53411 (read, i) | *unverified*, below | DVD-5 [i] | English, French, German text (read, i); English and Japanese voices [i] | `pal`, branch `main` |
| Europe, promotional disc | Kuon, Indie Games Productions [j, p] | SLES-53411, the retail code [p]; none given in [j] | 2004 as cataloged [j], *unverified*; the label has a 1997-2005 notice [p] | PAL PlayStation 2 DVD [j, p] | English [j] | not held; see below |

What the held discs show, all read from them:

| | `jpn` | `kor` | `aug2` | `usa` | `pal` |
|---|---|---|---|---|---|
| boot ELF, `VER` | `SLPS_253.29`, 1.10 | `SLKA_251.71`, 1.01 | `SLUS_210.07`, 1.00 | `SLUS_210.07`, 1.02 | `SLES_534.11`, 1.01 |
| `VMODE` | NTSC | NTSC | NTSC | NTSC | PAL |
| boot ELF's file time | 2004-02-13 04:48:14 | 2004-04-16 18:26:05 | 2004-08-02 11:48:47 | 2004-09-01 15:26:28 | 2005-06-17 23:18:31 |
| volume date | 2004-02-13 | 2004-04-26 | 2004-08-02 | 2004-09-21 | 2005-06-28 |
| volume size in bytes | 1684045824 | 1684897792 | 2094759936 | 2111406080 | 2896003072 |
| publisher field | `FROMSOFTWARE` | `YBMSISA.COM` | `AGETEC` | `AGETEC` | `INDIE GAMES` |
| stripped | yes | yes | no | yes | yes |

**The other files** (names, sizes, times and SHA-1 compared 2026-12-31). All
five have the same 15 files under `IOP/` by name, `DUMMY2.OUT` (536870912
bytes), `ALL.BND` and five Japanese movies; `aug2`, `usa` and `pal` add four
English movies, `pal` eleven more. No disc has a map file, a source file or
anything else left over, by its directory.

- Eleven of the 15 `IOP/` files are equal on all five and Sony's. The four of
  FromSoftware come in two versions. `jpn`, `kor` and `aug2` have the older one
  (2004-01-20 to 2004-02-12), **not stripped**: `.symtab` has 300 entries in
  `FSMFSTRM.IRX`, 65 in `FSSD.IRX`, 178 in `FSSDIVAG.IRX` and 180 in
  `FSSDSYTH.IRX`. `usa` and `pal` have the one of 2004-08-16, stripped. No
  module has debug sections.
- `jpn` has its own, earlier files of four movies (`MID`, `ENDING00` to
  `ENDING02`, 2004-01-28); the other four discs share the one of 2004-03-15 and
  2004-03-16. `OPENING.PSS` is equal on all five.
- So `jpn` holds nothing for the decompilation that `aug2` lacks, except its
  own earlier ELF.

Whether the discs not held have a stripped ELF, and what it is called, no
source says. By the five held discs the boot file is named after the product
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
- **The promotional disc.** Its label [p], a photograph, no image: "PROMO ONLY -
  NOT FOR RESALE" in several languages, SLES-53411 with the number 1501224
  beside it (the last seven digits of a retail barcode [q]), PAL, DVD-ROM, USK
  16, "Library programs (c) 1997-2005 Sony Computer Entertainment Inc.", "Made
  in Austria". The retail code and the 2005 notice point to a promotional
  pressing of the full PAL game, not a demo. That is an inference, *unverified*;
  whether its boot ELF is `pal`'s is unknown.
- **Final Japanese build.** 2004-02-13 by [f], and by the disc: ELF 04:48:14,
  `ALL.BND` 07:28:44, volume of that day. Its `VER` is 1.10; no catalog found
  lists a 1.00.
- **Redump** has one entry per retail disc [o, q, r, s], each "Original", and
  no reprint, other version, preview or promotional disc of Kuon. The SHA-1 of
  each held retail image is the one it gives (`kor`'s compared with the
  libretro copy of its data [t]).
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
- [o] http://redump.org/disc/24212/ (SCAJ-20078 and SLPS-25329, version 1.10)
- [p] https://archive.org/details/kuon-eu-promo (one photograph)
- [q] http://redump.org/disc/16517/ (SLES-53411, version 1.01)
- [r] http://redump.org/disc/33621/ (SLUS-21007, version 1.02)
- [s] http://redump.org/discs/quicksearch/guwon/ (SLKA-25171, version 1.01) and
  http://redump.org/discs/quicksearch/kuon/ (the other three)
- [t] https://github.com/libretro/libretro-database/blob/master/metadat/redump/Sony%20-%20PlayStation%202.dat

These are catalog pages. This project gives no instructions for obtaining a
disc (`docs/LEGAL.md`).

## Another project on the same game

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
matching decompilation of this game. Its `config/kuon.yaml` records the
SHA-1 (`7124b436...`) and `gp_value` (0x25f4f0) of the `aug2` ELF, so its
base is this preview build (D7). Nothing is copied from it.
