# The IOP modules

FromSoftware's four IOP modules, `FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX` and
`FSMFSTRM.IRX`, were targets for part of 2027-01-01 and are not targets now
(`docs/DECISIONS.md`, "The IOP modules are not targets"): the scope is the boot
ELF, as ICO's is. This is the survey made while they were.
**None is built. Their compiler is known, and the source this project uses has no build of it** ("The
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
modules is open, and only a compile can tell. By the last table below the code is
closest to the EE compilers from 3.0 of November 2001 to 3.0b52 of July 2003, and far
from 2.x and from the 3.0.1 builds of 2003 on.

### No package of decompme/compilers can make them (measured 2027-01-01)

The maintainer's source for the compiler is `decompme/compilers`, release
`compilers`, where `tools/setup.sh` gets its own. All 90 files of it were fetched and every
member read. What the modules need, and what is there:

| needed | in the release |
|---|---|
| a linker that writes `PlayStation2_IOP` into `.comment` | the string is in no member. `mwldps2.exe` has `PlayStation2` alone; the `MW MIPS C Compiler (2.4.1.01)` beside it is in the linker of every `mwcps2` package that has one |
| `.iopmod`, the module record of an IRX | in no member |
| a compiler for the R3000 | neither `R3000` nor the word `IOP` is in any Metrowerks program. None has a switch for it, below |
| an assembler for it (`asm_ps2_iop_r3000`) | only `asm_r5900_elf.exe` |
| the plugins by name (`ccps2iop`, `lnps2iop`) | in no member |

**The switches**, read from the option records in the programs (name, flags, values and help by
pointer) and then tried. The normal option set of `mwccps2.exe` has none for a
processor. A second set, which the switch `--gcc-compat` turns on, has `-mcpu` with the one value
`r5900`, `-mips` with `3` and `-mabi` with `64`; the help of `mwldps2.exe` lists none of them in either set. `-mcpu r3000`
gives the message "Unknown option 'r3000'; expected one of 'r5900'", and with it or
`-mips1` the object is byte for byte the one without, 64-bit moves and saves
included, in all 21 `mwcps2` packages, the four builds of 3.0b22 in
`ps2_compilers.tar.xz` and the 11 of `mwccpsp`. The 2.3 build of 1999
(`mwccmips.exe`) has no `--gcc-compat`.

**The other tools.** `eefixup.exe`, `eelibld.exe` and `eelibgen.exe` of the packages from 3.0.1b95 on are the postlinker
and the library tools for the EE's own loadable modules (`.erx`, `.eemod`). `iop-gcc` 2.8.1 and 2.95.2
are SCE's compiler. The repository's files, its README, the release notes and its 101 issues and pull requests
name no IOP package but those two (pull request 29).

**The packages**, with the draft of `FSSD.IRX` as the measure: functions of 18 that have
the modules' shape at `-O2`.

| package | SHA-256 | of 18 |
|---|---|---:|
| `mwccpsp_3.0.1_121.tar.gz` | `44836bb4d19fbe216b55fbd638420c000f7dd373c84493de0e732e85f81656af` | 5 |
| `mwccpsp_3.0.1_134.tar.gz` | `a4a00c2450ee2b6f7be29fc73470446994fcf2b1b1003b8ac34568f3358e1c99` | 5 |
| `mwccpsp_3.0.1_139.tar.gz` | `932bae1cdd95df8e1c593af14c19c90c21ad8e2662d6cc5e537269543d8bdd8f` | 5 |
| `mwccpsp_3.0.1_147.tar.gz` | `7b9c917d50f804617eb50897cb5b68e1f287f6f676f28078c04a9054b2e4586e` | 5 |
| `mwccpsp_3.0.1_151.tar.gz` | `168ee268ebd9a9dc756886c90b4fdd577b13b57ecad025c8b7d98acf47d3f76f` | 5 |
| `mwccpsp_3.0.1_180.tar.gz` | `2d4ff76e4e5c9bd938dbc627e4219583d6119bc4af30548df43e06221ab7b32b` | 6 |
| `mwccpsp_3.0.1_192.tar.gz` | `e68e0a281f90e0c5a96cd04defe01eabfad4b5592807bba983495fa07c1d55b3` | 6 |
| `mwccpsp_3.0.1_201.tar.gz` | `1bf4b06615f56e6ca5b78287e8fab5c7737f5cd5766d1df052829d737928dbc8` | 6 |
| `mwccpsp_3.0.1_205.tar.gz` | `ace61d4641fcdff55c08b7560c95915b20243f0f18023c3d4ce99fe37c5cdb00` | 6 |
| `mwccpsp_3.0.1_210.tar.gz` | `a8a0bf3a0ec3545f6578717516aad0f262a40dd1538a6e462b77efc29e79a969` | 6 |
| `mwccpsp_3.0.1_219.tar.gz` | `81a2a8664d779901f6fa2f298b663b4b0feeb1d7f6613fd14531f51e66926d78` | 6 |
| `mwcps2-2.3.3-000906.tar.gz` | `c2a4e463f8f7b324350d6bfb26d6daed83f4d5cb46df8b20dcfec8617b22ad5d` | 3 |
| `mwcps2-2.4-001213.tar.gz` | `0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e` | 3 |
| `mwcps2-3.0-011126.tar.gz` | `b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f` | 14 |
| `mwcps2-3.0.1-020123.tar.gz` | `72d823d85943c92ca13378e93d56ac1870298ccbfda0ef8a2efb9650692e968c` | 14 |
| `mwcps2-3.0.1b103-040528.tar.gz` | `a6db36760445e18da840bda70f3e7b97dc563ba421d13651c121e8867013c0c9` | 5 |
| `mwcps2-3.0.1b119-040914.tar.gz` | `5c6984d5d52f21b62b6bc9161749bde7bb14e136fbee41f0f4df7fcee7b06c13` | 5 |
| `mwcps2-3.0.1b145-050209.tar.gz` | `d021f7d02ab63da770c13dc246637276141321ca08221ee2333a7acadf82482b` | 5 |
| `mwcps2-3.0.1b151-050317.tar.gz` | `5050a211954f0828cf1c0f56333943407d20f7e85bc68b23e3c539bb5d8ee947` | 5 |
| `mwcps2-3.0.1b198-051011.tar.gz` | `436af8060249e7ea0aa2dfa98a86b4667ee3716b3384cca577c52c5b68e4934a` | 6 |
| `mwcps2-3.0.1b205-051227.tar.gz` | `456cdfc1894f20bcaecc627ff674222888f093c3ec37c91e4f0fe6baae3b5a9d` | 6 |
| `mwcps2-3.0.1b210-060308.tar.gz` | `456746b70862a744a0be75585a4e163a142111843661cbb7e483230dd85502c5` | 6 |
| `mwcps2-3.0.1b44-030325.tar.gz` | `90d99e3e6272369215b317548fe2626694aa1ead57cec0251f7343d266d9b0ed` | 5 |
| `mwcps2-3.0.1b51-030512.tar.gz` | `985fce55737848ce46c145cd357df247a3cd12d1c944d8cc325cfe46cde5a124` | 5 |
| `mwcps2-3.0.1b74-030811.tar.gz` | `5c14bea69f68cf46498a4eab3e18ea89aff289e6e12c613c55ff2d05b06dd23c` | 5 |
| `mwcps2-3.0.1b75-030916.tar.gz` | `f665dc6ce76f3551097a87cd1c36672d93cd23b10021ca412fbd23d38e3444d8` | 5 |
| `mwcps2-3.0.1b87-031208.tar.gz` | `3718581319518c9a3cece4ded2951a5e7828123c069c9bbc4d854e8b1c46b718` | 5 |
| `mwcps2-3.0.1b95-040309.tar.gz` | `6f9357a1e74b48e43466c8bcb7af9b1b3d69fa870eb9b37269708cd579351bbc` | 5 |
| `mwcps2-3.0.3-020716.tar.gz` | `63f89baae691403294724178efbcfc9e1b9ac48151536b6a321b17eb8f9970e5` | 14 |
| `mwcps2-3.0b38-030307.tar.gz` | `db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276` | 14 |
| `mwcps2-3.0b50-030527.tar.gz` | `74afc8c7cc13d129d3da205ebaed749a3f5eb789a321c7a669709f11d3d7c653` | 14 |
| `mwcps2-3.0b52-030722.tar.gz` | `5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5` | 14 |
| `ps2_compilers.tar.xz` | `f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a` | 3 (2.3-991202), 14 (the four of 3.0b22) |

`mwccpsp` writes 32-bit MIPS code for the PSP, in another ABI and with fewer of the
functions; it has no linker. `mwccarm.zip` and `mwcc_20_56.tar.gz` are for ARM.

**What is missing** is the pair `ccps2iop_mips.dll` and `lnps2iop_mips.dll` (with its
`.iopmod` postlink step), or a command-line build of them. Outside this release they are known only
in commercial installers in uploads to archive.org [a], which the maintainer has ruled
out with everything licence-locked; another project reports that the compiler plugin of 3.04
refuses to run without an IOP licence [b]. Nothing was downloaded from there.

Until the pair is at hand no linker of our own is written, because the real one comes with the compiler.
A module assembled from the user's own bytes would pass a SHA-1 gate and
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
