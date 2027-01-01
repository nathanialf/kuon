# The IOP modules

FromSoftware's four IOP modules, `FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX` and
`FSMFSTRM.IRX`, are targets by the maintainer's ruling of 2027-01-01: the
developer's source and the developer's bytes, the gate the SHA-1 of each file.
**None is built yet. Their compiler is known and is not at hand** ("The
toolchain"), so there is no source, no gate and no target in the build for them.

The tables are the output of `tools/irx_survey.py`, which reads the modules from
the user's own disc images and keeps nothing. Everything else names its source.

## The files

| module | discs | file time | size | SHA-1 |
|---|---|---|---:|---|
| `FSSD.IRX` | `aug2`, `jpn`, `kor` | 2004-01-20 19:01:28 | 6240 | `2c43fd1316231e80212aa86dca54333da07c9f10` |
| `FSSD.IRX` | `usa`, `pal` | 2004-08-16 19:57:39 | 4464 | `a191c4872eef2cc4a7bb918c087abe4c3a5793e3` |
| `FSSDIVAG.IRX` | `aug2`, `jpn`, `kor` | 2004-02-10 03:14:30 | 35056 | `97fd7934b557104c83673601954968c9258b276e` |
| `FSSDIVAG.IRX` | `usa`, `pal` | 2004-08-16 18:51:41 | 29936 | `ab90d7b4ff2b360b6c0cf4b53bd8cb2bbf274cbe` |
| `FSSDSYTH.IRX` | `aug2`, `jpn`, `kor` | 2004-01-26 21:57:52 | 23248 | `c6708d2eeff51b2357a2942842ed16cc9219b27e` |
| `FSSDSYTH.IRX` | `usa`, `pal` | 2004-08-16 20:08:20 | 17712 | `b501fc22784e651d65423a45c0f68e1d1f4cb1b9` |
| `FSMFSTRM.IRX` | `aug2`, `jpn`, `kor` | 2004-02-12 21:20:58 | 51872 | `abc7d51692da9baaf871dc5623eb31d3b101ef58` |
| `FSMFSTRM.IRX` | `usa`, `pal` | 2004-08-16 18:53:20 | 42688 | `5e7fce56fd7dd6f85f463611b2884e2d795926cd` |

Two versions of each, and no third. `.data` and the symbols are in the next
table; "in memory" is the loaded segment with its zero-initialised data.

| module | version | `.text` | `.data` | in memory | symbols | relocations | functions |
|---|---|---:|---:|---:|---:|---|---:|
| `FSSD.IRX` | older | 2528 | 0 | 3936 | 65 | 32 11, 26 36, HI16 46, LO16 46 | 18 |
| `FSSD.IRX` | newer | 2528 | 16 | 3952 | 1 | 32 12, 26 36, HI16 46, LO16 46 |  |
| `FSSDIVAG.IRX` | older | 19568 | 1104 | 22480 | 178 | 32 15, 26 314, HI16 365, LO16 365 | 60 |
| `FSSDIVAG.IRX` | newer | 19568 | 1104 | 22480 | 1 | 32 15, 26 314, HI16 365, LO16 365 |  |
| `FSSDSYTH.IRX` | older | 11888 | 16 | 74240 | 180 | 26 193, HI16 222, LO16 222 | 84 |
| `FSSDSYTH.IRX` | newer | 11888 | 16 | 74240 | 1 | 26 194, HI16 222, LO16 222 |  |
| `FSMFSTRM.IRX` | older | 28288 | 1312 | 31616 | 300 | 32 33, 26 465, HI16 537, LO16 537 | 139 |
| `FSMFSTRM.IRX` | newer | 28128 | 1280 | 31424 | 1 | 32 33, 26 461, HI16 533, LO16 533 |  |

No module has debug sections or `.mdebug`. All have the same `.comment`, `MW MIPS C
Compiler (2.4.1.01)` and `PlayStation2_IOP`, and one loaded segment at address 0
with `.rel.text` (and `.rel.data` where data holds pointers) beside it
(`readelf -hlS`).

## Imports and exports

The numbers are the entries of each library's table.

| module | library, version: the entries' numbers |
|---|---|
| `FSSD.IRX`, older, imports | `sysmem` 1.1: 7 14; `intrman` 1.2: 17 18; `loadcore` 1.3: 6; `sifcmd` 1.1: 14 15 16 17 19 22; `thbase` 1.2: 4 6 20; `libsd` 1.5: 4 5; `modhsyn` 1.4: 4 8 |
| `FSSD.IRX`, older, exports | `fssd` 3.1: 11 entries |
| `FSSD.IRX`, newer, imports | `sysmem` 1.1: 7 14; `intrman` 1.2: 17 18; `loadcore` 1.3: 6; `sifcmd` 1.1: 14 15 16 17 19 22; `thbase` 1.2: 4 6 20; `libsd` 1.5: 4 5; `modhsyn` 1.4: 4 8 |
| `FSSD.IRX`, newer, exports | `fssd` 3.1: 11 entries |
| `FSSDIVAG.IRX`, older, imports | `sysmem` 1.1: 4 5 14; `intrman` 1.2: 17 18; `loadcore` 1.3: 5; `sysclib` 1.4: 14 29 42; `thbase` 1.2: 4 5 6 10 14 20 33 34 40 45; `thsemap` 1.1: 4 5 6 7 8 9 11; `libsd` 1.5: 5 7 8 9 10 11 12 17 19 26 27; `FsMFStrm` 1.1: 10 12 14 15 16 18 19 20 21 22; `fssd` 3.1: 4 5 8 9 |
| `FSSDIVAG.IRX`, older, exports | none |
| `FSSDIVAG.IRX`, newer, imports | `sysmem` 1.1: 4 5 14; `intrman` 1.2: 17 18; `loadcore` 1.3: 5; `sysclib` 1.4: 14 29 42; `thbase` 1.2: 4 5 6 10 14 20 33 34 40 45; `thsemap` 1.1: 4 5 6 7 8 9 11; `libsd` 1.5: 5 7 8 9 10 11 12 17 19 26 27; `FsMFStrm` 1.1: 10 12 14 15 16 18 19 20 21 22; `fssd` 3.1: 4 5 8 9 |
| `FSSDIVAG.IRX`, newer, exports | none |
| `FSSDSYTH.IRX`, older, imports | `sysmem` 1.1: 14; `intrman` 1.2: 6 7 17 18; `thbase` 1.2: 4 5 6 8 14 24 25 26 39; `thsemap` 1.1: 4 5 6 8 9; `timrman` 1.3: 4 6 20 22 23; `libsd` 1.5: 5 6 9 11 17 18 19 20 25; `modhsyn` 1.4: 5 6 7 9 10 12 14 15 17 18 19 22 23; `modmidi` 1.5: 4 5 6 7 8 11 13 20; `fssd` 3.1: 4 6; `modsein` 1.1: 4 |
| `FSSDSYTH.IRX`, older, exports | none |
| `FSSDSYTH.IRX`, newer, imports | `modmidi` 1.5: 4 5 6 7 8 11 13 20; `libsd` 1.5: 5 6 9 11 17 18 19 20 25; `modhsyn` 1.4: 5 6 7 9 10 12 14 15 17 18 19 22 23; `sysmem` 1.1: 14; `intrman` 1.2: 6 7 17 18; `thbase` 1.2: 4 5 6 8 14 24 25 26 39; `thsemap` 1.1: 4 5 6 8 9; `timrman` 1.3: 4 6 20 22 23; `modsein` 1.1: 4; `fssd` 3.1: 4 6 |
| `FSSDSYTH.IRX`, newer, exports | none |
| `FSMFSTRM.IRX`, older, imports | `sysmem` 1.1: 4 5 14; `intrman` 1.2: 17 18; `ioman` 1.4: 4 5 6 8; `loadcore` 1.3: 5 6 7; `sifcmd` 1.1: 14 15 16 17 18 19 22; `sifman` 1.1: 32; `stdio` 1.3: 4; `sysclib` 1.3: 12 27 29 30; `thbase` 1.2: 4 5 6 10 18 20 33; `thsemap` 1.1: 4 5 6 7 8 9; `timrman` 1.3: 4 6 10 20 22 23 24; `cdvdman` 1.1: 6 7 8 10 11 13 28 37 39 |
| `FSMFSTRM.IRX`, older, exports | `FsMFStrm` 1.1: 26 entries |
| `FSMFSTRM.IRX`, newer, imports | `cdvdman` 1.1: 6 7 8 10 11 13 28 37 39; `sysmem` 1.1: 4 5 14; `intrman` 1.2: 17 18; `ioman` 1.4: 4 5 6 8; `loadcore` 1.3: 5 6 7; `sifcmd` 1.1: 14 15 16 17 18 19 22; `sifman` 1.1: 32; `stdio` 1.3: 4; `sysclib` 1.4: 12 27 29 30; `thbase` 1.2: 4 5 6 10 18 20 33; `thsemap` 1.1: 4 5 6 7 8 9; `timrman` 1.3: 4 6 10 20 22 23 24 |
| `FSMFSTRM.IRX`, newer, exports | `FsMFStrm` 1.1: 26 entries |

`FSMFSTRM.IRX` and `FSSD.IRX` export to the other two: `FSSDIVAG.IRX` imports both,
`FSSDSYTH.IRX` imports `fssd`. In the older `FSSD.IRX` the export table stands in
front of the import tables, in the newer one at the end of `.text`; in the newer
`FSSDSYTH.IRX` and `FSMFSTRM.IRX` the import tables stand in another order. So the
objects were linked in another order. SCE's library code: none is linked in, the
symbol tables name only the module's own functions and the import stubs.

## The newer version against the older

A function counts as equal when every word is, with the fields its relocations
change left out, and the relocations are of the same kinds at the same places.

| module | functions | bytes of them | equal in the newer one | bytes | addresses in them | places they name | of these, at odds | the rest of the newer text |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `FSSD.IRX` | 18 | 2108 | 18 | 2108 | 82 | 39 | 0 | 0x0 to 0x154, 0x990 to 0x9e0 |
| `FSSDIVAG.IRX` | 60 | 18896 | 60 | 18896 | 679 | 177 | 0 | 0x0 to 0x294 |
| `FSSDSYTH.IRX` | 84 | 11148 | 83 | 10904 | 394 | 187 | 0 | 0x0 to 0x2e0, 0x320 to 0x410 |
| `FSMFSTRM.IRX` | 139 | 27372 | 137 | 26228 | 959 | 284 | 0 | 0x0 to 0x388, 0x4c0c to 0x4cb0, 0x6418 to 0x6754 |

298 of 301 functions are equal. The ranges left over are the import and export
tables and these three functions, all changed in their text (compared by
disassembly):

| function | older | newer | what changed |
|---|---:|---:|---|
| `ATick` (`FSSDSYTH.IRX`) | 244 | 240 | a test of one flag bit before a call is gone, an `else` with one more call is new |
| `_strm_Thread_Host` (`FSMFSTRM.IRX`) | 172 | 164 | its error message lost an argument, the size |
| `strm_Polling` (`FSMFSTRM.IRX`) | 972 | 820 | the handling of a read error near its start is gone |

The masked fields agree too: the calls and addresses in the equal functions, 2114
of them, name 687 places in the older version, and each has one counterpart in the
newer one, none shared ("at odds" counts the others). `FSSD.IRX` gained its module record (name and version,
`.data` and one pointer), which the other three had; `FSSDIVAG.IRX` has the same
layout in both. So one source with a few `VERSION_` blocks should give both, as
the boot ELF's does; that is an expectation until it is compiled.

The link changed as well: the field of `.iopmod` for the zero-initialised data is 0
in the older files and its size in the newer (0x710 in `FSSDIVAG.IRX`, whose
layout is otherwise the same), and the newer are stripped.

## The toolchain

**It is Metrowerks', not SCE's gcc.** What says so:

1. `.comment`, above. The EE linker writes the same string with `PlayStation2`
   (`readelf -p .comment` on the boot ELF; the string is in `mwldps2.exe`). It is the
   linker's and names no compiler build.
2. The names of the local symbols: `@<n>` for a string and `<name>$<n>` for
   `__FUNCTION__`, as Metrowerks writes them in `aug2`'s boot ELF.
3. The code. A draft of `FSSD.IRX` in C (not tracked: nothing proves it), compiled with this tree's EE compiler
   (3.0b38, `-O2 -sdatathreshold 0`) gives 14 of 18 functions instruction for
   instruction, registers included, once `nop`s, stack offsets, relocated fields and the EE's
   64-bit register moves and saves are set aside. The other four differ where the
   two ABIs do (arguments past the fourth, the register save area) or in
   register numbers and load order. `iop-gcc` 2.8.1 at `-O0` to `-O2` gives another
   loop form, jumps with `j` and another order.

**Flags, inferred.** The same draft has the shape of 6 of 18 functions at `-O0`, 13
at `-O1`, 14 at `-O2` and none at `-O3` or `-O4`, which fill delay slots. `FSSD.IRX`
fills none of its 97; `FSSDIVAG.IRX` fills 394 of 883, `FSSDSYTH.IRX` 270 of 532 and
`FSMFSTRM.IRX` 625 of 1331. So `FSSD.IRX` was built at `-O2`, or `-O1`, and the other three with
scheduling on. The modules do not share one set of flags.

**Which program.** CodeWarrior for PlayStation 2 compiles and links for the IOP with plugins of
its IDE: `ccps2iop_mips.dll`, `lnps2iop_mips.dll` and the assembler
`asm_ps2_iop_r3000.dll` [a]. That inventory lists four builds of the compiler,
by CRC-32: `228317F4` (releases 3.0, 3.01, 3.03), `EFB77F3E` (3.04), `34BC3221` (3.5
to 3.6) and `A8C68C9E` (3.8.1 to 3.9), and no command-line IOP compiler. Which one made these
modules is open, and only a compile can tell.

**Where it could come from.** Not from where `tools/setup.sh` takes its compilers:

- `decompme/compilers` (release `compilers`, 90 files, its list read 2027-01-01) has
  the EE command-line tools of these releases, and for the IOP only SCE's gcc. The help
  and the strings of the EE compiler and linker have no processor setting for the IOP.
- The plugins are known only inside the commercial installers, in uploads to
  archive.org [a]. Those are not a free or licensed source, one upload is named for
  SCE's SDKs, which `docs/LEGAL.md` forbids, and another project reports that the compiler
  plugin of 3.04 checks for an IOP licence and refuses to run without it [b].
  Nothing was downloaded from there, and no way round the licence was looked for.

What is needed is a copy of CodeWarrior for PlayStation 2 that the maintainer may
use, with its licence, or a command-line build of the IOP compiler in a source
like decompme's. The linker plugin comes with it, so no linker of our own was
written. A module assembled from the user's own bytes would pass a SHA-1 gate and
prove nothing, so none was added either. Turning the EE compiler's output into R3000
code is not an option: it rewrites compiler output (`CLAUDE.md`).

- [a] https://daniel-mccarthy.github.io/MW/
- [b] https://github.com/Fuuzetsu/tenchu-kurenai-decomp, `SOURCES.md`, "Sound driver
  compiler investigation"

## The work, once the compiler runs

The symbol tables name functions, not files. The groups below follow the
functions' prefixes and, for `FSMFSTRM.IRX`, the names of its EE half
(`src/fslib/fsmfstrm/`); the file names in italics are derived. Sizes are of
the older version's functions.

| module | part | functions | bytes | largest |
|---|---|---:|---:|---:|
| `FSSD.IRX` | *fssd* | 18 | 2108 | 384 |
| `FSSDIVAG.IRX` | *main*: requests, start, thread and semaphore helpers | 5 | 1052 | 828 |
| | *spummng*: the sound memory list; `Seimei/fslib/lib/fsspummng.c` is its EE counterpart (`docs/NAMES.md`) | 7 | 1760 | 612 |
| | *ivag*: the streams | 48 | 16084 | 2240 |
| `FSSDSYTH.IRX` | *main*: timer, packets, start | 21 | 1988 | 296 |
| | *rpc*: requests | 1 | 2044 | 2044 |
| | *hsyn* | 44 | 4252 | 500 |
| | *midi* | 18 | 2864 | 488 |
| `FSMFSTRM.IRX` | *rpc* | 6 | 1996 | 1236 |
| | *dma* | 15 | 4864 | 1260 |
| | *module* | 5 | 364 | 108 |
| | *mstrm* | 38 | 8212 | 884 |
| | *sbuf* | 16 | 3012 | 388 |
| | *strm* | 32 | 8168 | 972 |
| | *export*: one call each | 22 | 176 | 8 |
| | *timer* | 5 | 580 | 224 |

`FSSD.IRX` first: it is the smallest, and its bytes settle the compiler build,
the flags, the linker and the form of the import and export tables for all.
Then one worker a module, each the older version and then the newer.
Shared by all are the headers of SCE's IOP libraries (ours, by their public
names) and the exports of `FSSD.IRX`; `FSSDIVAG.IRX` also needs those of `FSMFSTRM.IRX`.
