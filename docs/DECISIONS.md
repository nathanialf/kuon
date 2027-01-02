# Decisions

Each decision states what was measured, how to measure it again, and what
stays open. A decision changes only on new measurements over the region it
covers, never on one function's diff.

## Index (2026-12-31)

Rulings are kept as they were written, in the order they were made within a
section, so an early paragraph can be replaced by a later one. This table
says which one stands. It decides nothing itself. A passage that a later one
replaced carries a line `> Superseded <date> by <where>: ...` directly after
it.

| subject | stands | replaced or narrowed |
|---|---|---|
| Target, branches, gate | D7: `aug2` on `main`, gate on the loaded segment and, by "The gate on the whole file" (2027-01-01), on the rest of the file but the rows of `config/open.aug2.txt`; `usa`, `kor`, `pal` and `jpn` beside it on `main` ("`usa` on `main`", "`kor` on `main`", "`pal` on `main`", "`jpn` on `main`, held by one function", all 2026-12-31), gate on the whole file | D2 "the gate is the whole file": `usa` only |
| Branch per target | "A branch per target" (2027-01-01) | D7 "one branch per version" while a version is matched |
| Names | D7 and "D7 amended" (2026-12-31, under D8): the image's names everywhere; the table untracked except the names in the progress data; "Names and removed variables: the last pass", 1 and 2 (names from the IOP drivers, tags before typedefs) | D4 "named by address": `usa` only. Its rule on other projects stands |
| Game compiler and flags | D8, "Status of D1 and D8", "the measured table"; "Each element of the game row" and "`bottomup` and the link alignments" (2026-12-31): inferred, 3.0b38, the row of `config/flags.aug2.txt`; `-g` and `cats off` by "The whole file against the base" and "Rulings on the whole file" | D1's flags are the `usa` row; `Sec.c` as "the proof" (D8): evidence only; D8's `level=3` was replaced by `bottomup`, its `-O4,p -opt nointrinsics` by `-Op -opt level=4` |
| Compiler process | "The developer's compiler process" (2026-12-31): one process in link order, which had compiled `sghKoma.c` before | "The compiler process carries state from file to file": its open study is this record |
| Link | "The command file is tracked" (2026-12-31); D2; under D8 "D2, link" (`.rodata` on 8, stripped symbols) and "D2 link fact, `.sbss`" (on 4) | D2 on stubs and `FORCE_ACTIVE`, "The generated command file has the developer's structure" on what the tool writes: the matching branches only |
| The SDK's second reading | "The SDK is defined twice in the link" (2027-01-02), `aug2` only | "The gate on the whole file", 5 |
| SDK compilers | D3, D3a, D3b; the rows of libdev, fscconv and kpatch under "Records added 2026-12-31" | D3 "Open"; D3a "Open", the `multu` members: accepted in D6 |
| `crt0` | "D3, `crt0` settled": CodeWarrior's assembler | "D3, open: `crt0`" |
| Assembly | D6: the `gcc2_compiled.` marker test, the operand forms, the VU0 statements, SDK statements with a row (several instructions and clobbers, `src/sce/` only) | D6 "one instruction, no clobber list" for marked SDK objects; D6 "Not accepted: `libkernl/cache.c`" was about ICO's file-scope assembly; the file has since landed as C |
| Kernel patch code | "D6 corrected": C, built at build time, 2.9 compiler with the 2.10 assembler | the paragraph before it, "written as assembly source" |
| `inline` in game code | refused but for 33 definitions: "The bar for an `inline` exception", "Rulings by the heuristic", 1, "`RhrCheckHitParam` is the 31st" (2026-12-31) and "`SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd" (2027-01-02); `docs/INLINE_PROOF.md` | "D6, the `inline` keyword in game code"; its withdrawal, "Open: the `inline` keyword" and "`inline`: no more asking", as far as the 33 go; "Rta.c: two helpers stay typed and open" |
| Prebuilt libraries | "The movie message library was built with a later CodeWarrior", "The prebuilt libraries are whole" (2026-12-31) | |
| VU1 programs | "VU1 microprograms are source" (2026-12-31) | |
| Publishing | D5; of names, "D7 amended" and "Rulings by the heuristic", 2 | |
| Initialised data | constants in code are typed, content tables are generated ("Constants in code are typed", 2026-12-31) | "in doubt, generate" (a supervisor's instruction of the same day) |
| Whole file | "The gate on the whole file" (2027-01-01), "Rulings on the whole file", "Layout follows the base's line rows; counters stay a measure" (2026-12-31) | "The whole file against the base": its table is of that day, `docs/aug2/WHOLE_FILE.md` is the state |
| Witnesses | line table and counter: reports, not gates ("Records added 2026-12-31"); type records too ("Rulings on the whole file", 3) | |
| Crutches | "What a crutch is; claims may be dropped for the right code" (2026-12-31) | |
| Steering the inliner | nothing is added ("Records added 2026-12-31") | |
| Functions the link removed | "Link-removed functions: only what a witness fixes" and its amendment (2026-12-31) | "Rulings by the heuristic", 3 |
| Variables the link removed | "Stripped data is a finishing matter"; "Names and removed variables: the last pass", 3 (2026-12-31) | "without an initialiser" in the first |
| Alignment on a typedef | "Alignment written on a type's typedef" (2026-12-31) | |
| Derived text without bytes | "Rulings by the heuristic", 4 and 5; "The sound author's compiled-out debug message" and "The sound files landed"; "FontReplaceUnicode landed"; "PtclMng.c landed"; "The prototype has every function from source" (2026-12-31) | the earlier records on `PtclMng.c`; "Three one-function holds" |
| Audit | "The audit's second pass: the ties" (2027-01-02), "The audit's first pass: what was removed" (2026-12-31); `docs/AUDIT.md` | the counts and texts it names in "The sound files landed", "FontReplaceUnicode landed" and "What was left of `.debug`" |
| Where the sources stand | "`Seimei/` stands at the root" (2026-12-31) | "Planned: `src/Seimei/` moves to `Seimei/`" |
| IOP modules | "The IOP modules are not targets" (2027-01-01); `docs/IRX.md` | "The IOP modules wait for their compiler" |
| Open | D3b on libkernl's assembler | "Open: functions the base calls and the row expands": all nine files have landed (`config/link_order.aug2.txt`), by the records under "Derived text without bytes" |

## D1 The game's compiler: Metrowerks mwccps2 3.0 build 38, `-O4,p`

Measured 2026-12-28 on twelve small game functions (0x132270, 0x132290,
0x1325f0, 0x132600, 0x132610, 0x138b50, 0x138ba0, 0x13a370, 0x13a380,
0x13a390, 0x141e00, 0x148810), each written as C and compiled by fifteen
public builds from decompme/compilers
(https://github.com/decompme/compilers/releases) at `-O0` to `-O4`, then
compared with the base at its address with relocated fields masked.

| build | banner | equal of 12 at `-O4,p` |
|---|---|---:|
| 2.4-001213 | 2.4 Engineering Build 0017 | 8 |
| 3.0-011126, 3.0.1-020123, 3.0.3-020716 | 3.0, 3.0.1, 3.0.3 | 10 |
| 3.0b38-030307, 3.0b50-030527, 3.0b52-030722 | 3.0 build 38, 50, 52 | 11 |
| 3.0.1b44 to 3.0.1b119 (eight builds) | 3.0.1 build 44 to 119 | 8 |

Ten of the twelve are now `src/unknown/FUN_*.c`, so the table can be run
again by compiling those files with each build. `-O0`, `-O1` and `-O2`
match none; `-O3` and `-O4,s` on build 52, and `-O4,p` on the 3.0 to 3.0.3
releases, lose 0x132610, whose
jump-table targets and loop head the base aligns with `nop`, which only
`-O4,p` on builds 38 to 52 reproduces. The twelfth function (0x13a390) is
not matched by any build: a source shape not found yet, not evidence about
the compiler.

- Chosen: `mwcps2-3.0b38-030307`, `-O4,p` (`tools/kuon_version.py`,
  `config/flags.usa.txt`). Until 2026-12-30 the tree used build 52, a
  choice among three builds that tied.
  > Superseded 2026-12-31 by D8 "`-opt nointrinsics` joins the row": on `aug2` the build is the same and the flags are the `src/` row of `config/flags.aug2.txt`; `-O4,p` alone describes `usa`.
- Settled 2026-12-30 by `FUN_00134d00` (a `switch` over cases 3 to 10):
  the base biases the jump-table index with `addi v0,v0,-3` (0x134d30).
  The same source compiled by all fifteen builds at `-O4,p` gives `addi`
  under 2.4, 3.0, 3.0.1, 3.0.3, 3.0b38 and 3.0.1b44, and `addiu` under
  3.0b50, 3.0b52 and 3.0.1b51 to 3.0.1b119. Build 38 is the only one
  that both aligns jump-table targets with `nop` (above) and emits
  `addi`. Under build 38 the function is equal to the base
  (`tools/quick_diff.py`) and every row claimed at that date still
  passes the gate. To measure again: compile a claimed source holding
  such a table with each build and read the instruction after the bound
  check.
- `-str readonly` (2026-12-30). Measured under build 38 at `-O4,p`: a
  string literal of 8 bytes or fewer goes to `.sdata` and is reached
  through `gp`; with `-str readonly` it goes to `.rodata` and is reached
  with `lui`/`addiu`. In the base the short literals a scan of the game
  code found (eight, among them 0x2536d8 from `FUN_0013ab40`, 0x253d28
  from `FUN_0014fb80`, 0x255cc0 from `FUN_001c3ed0`) sit among the jump
  tables and are all reached with `lui`/`addiu`; none through `gp`
  (worker's scan, not repeated by the supervisor). With the flag,
  `FUN_0014fb80`'s literal takes the base's addressing and every row
  claimed at that date passes the gate. Not yet shown by a claimed
  function that holds such a literal; the first one landed is the proof.
  > Superseded 2026-12-31 by D8 "Status of D1 and D8" and "the measured table": the flag is inferred, not proven; without it 102 of 115 `aug2` files stay equal.
- Open: other flags (`-inline`, `-sdatathreshold`, `-fp`, `-str reuse`
  and `pool`) are at their defaults and unmeasured.
  > Superseded 2026-12-31 by D8 "the measured table", for `aug2`: `-inline` and `-str readonly,pool` are measured; `-sdatathreshold`, `-fp` and `-str reuse` have no entry there and stay unmeasured.
- The ELF's `.comment`, `MW MIPS C Compiler (2.4.1.01)`, does not name the
  compiler: every `mwldps2.exe` from 2.4 to 3.0.1b119 holds that string
  (`strings`), and objects from build 52 carry `(3.0.0)`. The linker writes
  it.
- Independent agreement: the Mulberry project builds the same ELF's game
  code with `mwcps2-3.0b52-030722 -O4,p`, which the measurement above
  does not support for this target's ELF (its base file differs,
  `docs/TARGETS.md`)
  (https://github.com/weirdbeardgame/Mulberry, `configure.py`). Its other
  flags are its own and were not adopted.

## D2 The link: mwldps2 with a generated linker command file

Measured 2026-12-28: one object holding the base's loaded bytes, linked by
`mwldps2.exe` from builds 38, 50 and 52 with `-nostdlib -keeplocal off
-main _start` and a command file placing it in a segment `main` at
0x100000 followed by `heap`, gives a file whose SHA-1 is the base's
(`daaee74780e8294dd27f06c8649a1d08a141734b`): ELF header, program headers,
the empty `.symtab` and `.strtab`, the unnamed section headers, `.comment`
and `.reginfo` included. So the developer's link is reproducible and the
gate is the whole file from the first commit.

> Superseded 2026-12-30 by D7: on `aug2` the gate is the loaded segment (address, memory size, every byte); the whole file is the gate on `usa` only.

- `-keeplocal off` is what empties the symbol table and the output
  sections' names. Without it the file is 148 bytes longer.
- `.reginfo` is the union of the inputs' register masks, and its `gp` word
  is the command file's `_gp` (0x25faf0).
- Scaffolding while stubs exist (`tools/gen_link.py`,
  `docs/FINISHING.md`): the linker strips whatever nothing refers to, and
  stub bytes refer to nothing, so each stub defines `stub_<addr>` and the
  command file lists those and every symbol the sources define under
  `FORCE_ACTIVE`; the first stub carries the base's register masks; `_gp`
  is a constant. Each goes when the range it covers is source.
  (`-nodead` is not used: with it the linker refuses an ee-gcc object's
  empty `.data` and `.bss` as "referenced but not written".)
  > Superseded 2026-12-30 by D8 "D2, link": on `aug2` a variable the sources define and the base's symbol table lacks is not listed under `FORCE_ACTIVE`.
- Open: the developer's own command file (segment names, how `_gp`, the
  stack and the heap were set) is not recoverable from the ELF beyond what
  the bytes fix.
  > Corrected 2026-12-31: it is Metrowerks' own PS2 command file with the
  > stack and heap changed ("`bottomup` and the link alignments" and "The
  > generated command file has the developer's structure", below). `_gp` is
  > no longer a constant.

## D3 Libraries: SCE's archives are ee-gcc objects, linked as they are

Measured 2026-12-28. The image names SDK 2.8.0 archives (libkernl,
libcdvd, libdma, libgraph, libipu, libmc, libpad, libsdr, libvu0;
`docs/SURVEY.md`). A census against ICO's finished build
(`ico/build/pal/ico.syms.elf`, SDK 2.2.x, ee-gcc) found 101 of its
functions in this image equal with only call targets masked and 238 with
address immediates masked, all SDK, libc, libmpeg and libipu.

- `sceGsSyncV` (0x1010b8): the ICO project's source for it
  (`src/sce/libgraph/graph011.c`), compiled by ee-gcc 2.9-991111 with `-G 0
  -O2`, is equal to the base, and the ee-gcc object links through
  `mwldps2` beside Metrowerks objects with the gate green. So the library
  region is rebuilt with ee-gcc under the `src/sce/` prefix
  (`config/flags.usa.txt`).
- A second pass compiled all 153 C members of ICO's `sce/` tree with the
  same compiler and flags and searched this image for each (2026-12-28):
  237 of 805 functions are present, and for 19 members the whole `.text`
  is. Six text-only members found exactly once were landed with
  `sceGsSyncV`'s (libgraph `graph004`, `graph005`, `graph009`,
  `graph010`; `libipu.c`; libpkt `vifpk027`), gate green.
  libgraph `graph006`, `graph007` and `graph016` followed under D6.
  Held: `libkernl/cache.c` (D6); `graph029` (three candidate addresses);
  two libc members (need the libc prefix's `-fno-builtin` row and
  headers); five members that carry data sections (each needs its data
  placed).
  > Superseded 2026-12-30 by commit 5d8c55b and D3a: `libkernl/cache.c` has landed as C and libc has its own row; `graph029` is still not in the tree.
- Open: these functions do not fix the compiler release or flags of an
  SDK 2.8.0 archive (ICO's 2.2.x archives were 2.9-991111; SCE moved to
  later ee-gcc releases), nor the assembler. Each archive is measured as
  its functions land. The libc at 0x124000 and up (ICO's `strlen`,
  `strcmp`, `atoi`, `_Bfree` are found there) is not yet attributed.
  > Superseded 2026-12-30 by D3a and D3b: the C runtime is ee-gcc 2.96, and the assembler is measured per archive.
- A library function's name is a fact when its bytes equal a build of
  source that carries the name. The callees a matched function names
  (`sceGsGetGParam`, `VSync`, `VSync2` in `config/symbol_addrs.usa.txt`)
  are named by that call site and become facts when they are matched
  themselves.

## D3a The C runtime is ee-gcc 2.96-ee-001003-1 newlib and libgcc, `-G 0 -O2 -g -fno-builtin`

Measured 2026-12-30, 0x11dbe8 to 0x12e400 (first read as starting at 0x11ee58; libm begins earlier) and the runtime's .rodata,
.data and one common word. Rows (`config/flags.usa.txt`):

    src/sce/libc/   eegcc296 -G 0 -O2 -g -fno-builtin
    src/sce/libm/   eegcc296 -G 0 -O2 -g -fno-builtin
    src/sce/libgcc/ eegcc296 -G 0 -O2 -g -fno-builtin

Landed 2026-12-30 with the tools changes below; gate green on `main` under the game compiler of D1.

### It is not Metrowerks' runtime

First pass: ICO's 88 C members of libc, libm and libgcc (83 with a
`.text`), unmodified, compiled by each candidate and searched for in the
base with relocated fields masked. Whole `.text` found / functions found:

| compiler, flags | members of 83 | functions |
|---|---|---|
| mwccps2 3.0b52 `-O4,p` | 5 of 82 compiled | 1/73 |
| ee-gcc 2.9-991111 `-G 0 -O2 -fno-builtin` | 4 | 8/167 |
| 2.9-990721, same flags | 3 | 7/167 |
| 2.95.2-273a / 2.95.3-114 / 2.95.3-136 | 2 / 2 of 75 / 3 of 75 | 1/167, 1/131, 4/131 |
| 3.2-030926 / 3.2-040921 | 2 / 2 | 6/176 each |
| 2.96-ee-001003-1 `-G 0 -O2 -fno-builtin` | 41 | 96/167 |
| **2.96 `-G 0 -O2 -g -fno-builtin`** | **44** | **103/167** |

3.2-030210-beta2 did not run here and is unmeasured. Only releases in
github.com/decompme/compilers were available; a release between them that
is not published there is unmeasured.

### Each flag, on the corrected sources

78 members with a `.text`, each at its one placed address, one flag
changed at a time (`loo.py`, output in `loo.txt`):

| flags | equal | lost |
|---|---|---|
| 2.96 `-G 0 -O2 -g -fno-builtin` | 78 | |
| without `-g` (or `-g1`) | 71 | _floatdidf, _fixunsdfdi, _fixdfdi, mprec, dtoa, strtod, vfprintf |
| without `-fno-builtin` | 75 | ef_rem_pio2, sf_atan, ef_atan2 |
| without `-G 0` | 46 | |
| `-O1` / `-O3` / `-Os` | 0 / 70 / 30 | |
| with `-fno-strict-aliasing` | 68 | |
| 2.9-991111 `-G 0 -O2` (the `src/sce/` row) | 3 | 23 of the 75 lost do not compile there (`__builtin_va_list`) |

This table is not independent of the choice: the sources were corrected
against the 2.96 row. The first table is the independent evidence.
`-fno-builtin` is shown only by libm members; for libc and libgcc it is
undetermined and carried for uniformity.

### What the archive is

A later newlib than ICO's, configured for the EE's FPU: no Inf, NaN or
denormal floats, `_IEEE_LIBM` wrappers, `FLT_ROUNDS` 0, a 64-bit
`rand_next` in the reent record, and a `%f` scan that counts leading
zeroes. libgcc's fp-bit is one member per entry point and truncates.

### Tools changes the rows needed

- `gen_ninja.py`, `quick_diff.py`: a second ee-gcc word, `eegcc296`.
- `quick_diff.py`: merge `.rel.text` and `.rela.text`. 2.96's assembler
  writes an empty `.rela.text`, which replaces the relocation map, so every
  2.96 function with a relocation reads as different.
- `gen_link.py`: accept an unclaimed section that no relocation and no
  global symbol reaches (seven libm members emit such a `.rodata`; the
  linker strips it, and the base does not have it).
- `setup.sh`: fetch ee-gcc2.96.tar.xz from decompme/compilers.

### To measure it again

Compile the members under `src/sce/libc`, `libm` and `libgcc` with each
candidate compiler and flag set and compare each with the base at its row
(`tools/quick_diff.py`); the whole set, not one member.

### Open

- `_muldi3` 0x121be0, `_divdi3` 0x121c58, `_moddi3` 0x1222f0,
  `_udivdi3` 0x122980, `_umoddi3` 0x122f00: equal only with longlong.h's
  `multu` statement with operands. D6 admits an instruction C cannot spell;
  C spells `multu` as a widening product, and that was compiled and
  differs. A ruling is needed; their sources are held out of the tree.
  > Superseded 2026-12-30 by D6 "The test the preview build gives": the `multu` statement with operands is accepted and all five members have rows in `config/matched.aug2.txt`.
- `__ieee754_asinf` 0x11f280: right size, one register choice (x in $f12)
  open.
  > Superseded 2026-12-30 by its row in `config/matched.aug2.txt`: `src/sce/libm/math/ef_asin.c` has landed and is gated.
- Whether the SDK's other archives are also 2.96: not measured here.
  > Superseded 2026-12-30 by D3b: the whole 2.96 toolchain loses landed members in the nine archives measured there, so those are not 2.96.

## D3b The assembler of libgraph, libdma and libmpeg: 2.10-ee-001003-1

Measured 2026-12-30 over every `src/sce` member landed at that date and
eleven held ones, each compiled by cc1 2.9-991111 with `-G 0 -O2` and
assembled three ways: A, its own as (2.9-ee-991111); B, the as of the 2.96
release (2.10-ee-001003-1, from decompme/compilers `ee-gcc2.96`); C, the
whole 2.96 toolchain.

- C loses landed members in every archive measured (libcdvd, libgraph,
  libipu, libkernl, libmc, libmpeg, libpad, libpkt, libvu0).
- libgraph, libdma, libmpeg: B loses no landed member and makes nine held
  files equal (all of `libdma.c`, `sceGsExecStoreImage`, `_sysbitNext`,
  `sceMpegInit`, `_setDefaultQM`, `_waitIpuIdle`, `_waitIpuIdle64`,
  `_ipuVdec`, `_waitBdecOut`), each of which under A misses only an
  instruction the base holds in a branch delay slot. Rows:
  `src/sce/libgraph/`, `src/sce/libdma/`, `src/sce/libmpeg/` use
  `eegcc_as210` (`config/flags.usa.txt`; `tools/gen_ninja.py` gives the
  2.9 driver the other assembler with `-B`). The supervisor repeated one
  case (`sceGsExecStoreImage` equal under the row) and the whole gate; the
  per-member table is the worker's.
- libkernl stays on A: `sceSifResetIop` (0x115e18) is equal under A and
  not under B. One function; either the archive's assembler differs or
  that source is not the original's. Open.
- libcdvd: B, added the same day (`src/sce/libcdvd/`). With the
  library's handles declared `volatile` (threads create and reset them
  while others read them) all 31 compiled functions are equal under B,
  `sceCdRead` and `FUN_0011be18` included; under A five are not
  (`sceCdRead`, `sceCdNcmdDiskReady`, `sceCdStream`, `sceCdMmode`,
  `sceCdReadClock`). Worker's measurement; the gate was repeated on main.
- libkernl has a second case for A: `_printf`'s `c.eq.s; nop; bc1f` is
  produced under A and not under B (worker's small test).
- libipu, libpkt, libvu0, libmc, libpad: A and B tie on what is landed;
  they stay on A until a member separates them.
- Not separated: whether the assembler is exactly 2.10-ee-001003-1 or a
  release between it and 2.9-991111 that the public archive lacks.

## D4 Names

The ELF is stripped and the disc ships no map. Functions and data are named
by address until a string in the image or byte equality with a build of
known source names them (`CLAUDE.md`, "Names"). Names from other
decompilation projects are not imported.

> Superseded 2026-12-31 by D7 and "D7 amended": on `aug2` every function, variable and source file carries the name the image gives; naming by address holds on `usa` only, and the rule on other projects stands on both.

What was read from Mulberry (https://github.com/weirdbeardgame/Mulberry),
2026-12-28, and nothing else: its README, `configure.py` (compiler build,
flags, that it links with `mwldps2` and a command file), the first forty
lines of `config/SLUS_210.07.inc.lcf` (the `MEMORY` and `SECTIONS` layout:
a `main` and a `heap` segment), the first seventy lines of
`config/kuon.yaml` (its SHA-1, `gp_value`, section order) and the totals of
`config/report.json`. No source file, symbol list or function name of its
was read or copied. D1 and D2 rest on this tree's own measurements; Mulberry
is cited there as agreement only.

## D6 Assembly in SCE's members

Ruling (maintainer, 2026-12-28): assembly is accepted only where it is the
developer-native form and the code was not written in C.

- Accepted: a statement whose whole template is one instruction C cannot
  spell, with no operand or clobber list (`__asm__ __volatile__("sync");`).
  `sceGsSetDefDrawEnv`, `sceGsSetDefClear` and `sceGsSetDefStoreImage` are
  compiled C (ee-gcc reproduces every other instruction from C) holding one
  `sync`, which no C statement produces. Measured: without the statement
  `graph006` and `graph007` lose exactly that instruction and nothing else
  changes. ICO's `graph016` spelled it with a `"memory"` clobber; the
  object is identical without the clobber, so it is not carried.
  `tools/check_dev_native.py` allows this one form (`MACHINE_ONLY`).
- Accepted (2026-12-30, on the maintainer's standard that the form is
  whatever the developer must have written): a statement whose whole
  template is one instruction C cannot spell and whose value comes from
  or goes to a C expression (`mfc0`, `mtc0`, `cache`), with its output
  and input operands and no clobber list, in a function shown to be
  compiled C. The reasoning is the `sync` ruling's: the surrounding
  function is compiler output, no C statement produces the instruction,
  and its result lands in a register the compiler allocated, which only
  an operand can express. A worker reported `SyncDCache`, `iSyncDCache`
  and `libkernl/intr.c` equal to the base in this form; that is the
  worker's measurement and each lands only through the gate.
  `tools/check_dev_native.py` allows this form (`MACHINE_OPERAND`).
  Unverified: that SCE's source spelled it inline rather than through a
  macro; the bytes cannot tell the two apart.
  > Superseded 2026-12-31 by "SDK objects with the marker" below: in `src/sce/` a statement may hold several instructions and a clobber list, one allow-file row per site; one instruction without clobbers is the form that needs no row.
- The test the preview build gives (2026-12-30, the maintainer's
  standard: would the developer have written it that way?). ee-gcc's cc1
  stamps a local symbol `gcc2_compiled.` into every object it compiles,
  and the preview build's symbol table keeps it (176 of them). So in that
  image an SDK or runtime object WITH the marker was compiled from C, and
  one WITHOUT it was assembled from an assembly source. Measured over the
  952 SDK and runtime functions below 0x12e620: 153 lie in objects without
  the marker: the kernel's system-call table (`ResetEE` to
  `GetMemorySize`), the TLB handlers (`_InitTLB`, `_kTLBException`, ...)
  and the string and memory routines (`memchr`, `memcmp`, `memcpy`,
  `memmove`, `memset`, `strcat`, `strchr`, `strcmp`, `strcpy`, ...).
  Rulings that follow:
  - An object without the marker is an assembly source and is written as
    one (`.s`, assembled by the archive's assembler). The ICO disc's own
    listing names the string routines' sources as newlib
    `machine/r5900/*.S`, which agrees.
  - An object with the marker is C. Where its bytes hold an instruction
    the C of that compiler does not produce there, the developer wrote the
    one-instruction statement with operands: `cfc2`/`ctc2` (COP2 control
    registers; C cannot spell them) and libgcc's `multu` (the multiply
    macro of GCC's own `longlong.h`, the source the runtime was built
    from; plain C was compiled and differs, the statement is equal). No
    clobber list, one instruction.
    > Superseded 2026-12-31 by "SDK objects with the marker" below: under `src/sce/` only, several instructions and a clobber list are accepted with an allow-file row per site.
  - `_sceSDC`, `SyncDCache`, `DIntr` and `sceGsSyncPath` are in marked
    objects, so they are C; ICO's file-scope assembly for the cache
    functions stays refused.
- Game code, VU0 blocks (2026-12-30). Where the preview build's `.debug`
  gives a function C parameters, locals and a compiler-made frame, and its
  `.line` table gives each coprocessor-2 instruction of a run its own
  source line, the developer wrote those instructions, one per line,
  inside a C function: inline assembly is the developer-native form
  there. First case: `Math_GetDist` (`MathUtil.c`, 0x13b920): ten VU0
  instructions on lines 133 to 142, a local `float ret[4]`, `return
  ret[0]` on line 146. A worker's opcode scan finds such instructions in
  47 functions of 10 game files. Accepted form: one inline-assembly
  statement holding exactly the instructions the line table shows, its C
  operands as inputs or outputs, no clobber list. Each site is a row of
  `tools/dev_native_allow.txt` naming the function and the line range that
  attests it; `tools/check_dev_native.py` refuses any other. Open: the
  spelling. A GCC-style statement with `"r"` operands is equal; a
  Metrowerks `asm { }` block naming the parameter `v1` is not (the
  assembler reads the register). Whole-file equality of `.line` will
  decide between spellings that give the same bytes.
- The same rule covers a leaf with no frame (2026-12-30): a frame is
  not the test, the compiler's hand around the statement is. In
  `fslib/lib/fslibvu0.c` the functions have C parameters in `.debug`, the
  compiler scheduled each body's last store into the return's delay slot,
  and `fsvu0_ScaleVector` (0x14aa20) has on ONE line the compiler's own
  move of a float parameter to a general register for the statement's
  operand. It also covers the 128-bit `lq`/`sq` pair of
  `fsvu0_CopyVectorF` (0x14ab30, line 50), which C of this compiler does
  not produce and which names its scratch register in the text, as the
  bytes do.
- SDK objects with the marker (2026-12-31). Such an object was compiled
  from Sony's C, so bytes in it that ee-gcc produces from no C (a system
  call in the middle of a function, a read or write of `gp`, a short VU0
  or multimedia run) were an inline-assembly statement in that C. The
  statement is accepted there, as many instructions as the bytes show and
  with the clobber list equality needs (`sifrpc.c`'s `_request_end` is
  equal only with a `"memory"` clobber: evidence of the original's list).
  Each site is a row of `tools/dev_native_allow.txt` naming the function.
  This is for `src/sce/` only; game code keeps the line-table rule above.
  An object WITHOUT the marker is never written this way: it is a `.s`.
- Not accepted: `libkernl/cache.c` as ICO has it, with `_sceSDC`,
  `SyncDCache`, `_sceIDC` and `InvalidDCache` typed as file-scope assembly.
  `SyncDCache` and `InvalidDCache` have the shape of compiled C (a frame,
  callee-saved registers, calls to `DIntr`, `_sceSDC` and `EIntr`), so
  that they were written in assembly is not shown; the bytes are equal
  but the source form is not established. They stay stubs until they are
  matched as C or evidence of an assembly source is found. Their names
  remain in `config/symbol_addrs.usa.txt` (byte equality with ICO's build).
  > Superseded 2026-12-30 by commit 5d8c55b: `src/sce/libkernl/cache.c` has landed as C, with one-instruction statements; the refusal of ICO's file-scope assembly stands.

## D5 Publishing

Local only until 2026-12-30, when the maintainer ruled that the public
GitHub repository be created (https://github.com/nathanialf/kuon) and
`main` pushed. Pages is not enabled by that ruling: the workflow and
dashboard are in the tree and are checked by assembling `_site/` locally
until the maintainer says otherwise.

## D7 The main target is the preview build of 2004-08-02

Ruling (maintainer, 2026-12-30): `main` rebuilds the boot ELF of the
preview build dated 2004-08-02 (`SLUS_210.07`, 5678284 bytes, SHA-1
`7124b436f61ebbe5944e4b50b7d4c04475711c11`, `VER = 1.00`; slug `aug2`).
The USA retail ELF (slug `usa`) is on the branch `usa`, one branch per
version, to be joined as `VERSION_<SLUG>` blocks (`docs/FINISHING.md` F12).

> Superseded 2026-12-31 by "`usa` on `main`, from the shared sources": it has joined.

Measured 2026-12-30 (`readelf`, `tools/survey_elf.py`):

- The ELF is not stripped: a `.symtab` with 3853 function symbols (each
  with a size) and 1937 object symbols, Metrowerks' `.debug` and `.line`
  sections naming 209 source files under `C:\cs4\Seimei\` (`src`,
  `src\sfx`, `src\menu`, `src\Sound`, `src\MiniGame`, `fslib\lib`),
  and a `.relmain` relocation section. So names, the file each function
  belongs to and its line numbers are facts of the image. `src/unknown/`
  and address names are not needed on this target.
- One loaded segment at 0x100000, 0x157880 bytes in the file (the retail
  ELF's is 0x157e80), `_gp` 0x25f4f0, code to 0x21c634.
- The gate is the loaded segment: its address, memory size and every byte
  (`tools/check_elf.py`, `"gate": "segment"` in `tools/kuon_version.py`).
  The whole file cannot be the gate while stubs exist, because a stub
  carries no symbol, line or debug record. Whole-file equality (symbol
  table, `.debug`, `.line`, `.relmain`) is the end state and a finishing
  ticket.
  > Superseded 2027-01-01 by "The gate on the whole file": nothing is a stub any
  more and the gate goes beyond the segment.
- The symbol table is read from the user's own ELF at build time
  (`tools/gen_link.py` `base_symbols`); it is not tracked.
  > Superseded 2026-12-31 by "D7 amended": the table itself stays untracked, and the one ruled exception is each function's name, address, size and file in `docs/aug2/progress.json` (`docs/LEGAL.md`).
- 151 SDK and C-runtime sources matched on the retail ELF produce the
  same bytes here at this ELF's addresses (185 rows, gate green). The
  rest are on `usa` until ported.
- This ELF's SHA-1 and `_gp` are the ones the Mulberry project's
  configuration records (D4), so that project's base is this build. The
  rule stands: nothing is copied from it.
- D1 (compiler build 3.0b38, `-O4,p -str readonly`) was measured on the
  retail ELF and is not yet measured on this one.
  > Superseded 2026-12-31 by D8 "the measured table": build and flags are measured on 115 files of this ELF, and remain inferred.

## D8 The game's flags on aug2: `-inline auto,deferred`

> Superseded 2026-12-31 by D8 "`-opt nointrinsics` joins the row": the row is now `-O4,p -opt nointrinsics -str readonly -inline auto,deferred,bottomup -enum min` (`config/flags.aug2.txt`); the title and the paragraphs below record the steps to it.

Measured 2026-12-30 on the preview build's `.debug` and `.line` (a
worker's count, not repeated by the supervisor): in all 209 game source
files the functions lie in the image in the reverse of their source-line
order; 2426 of 2444 adjacent pairs fall, and the 18 that rise are all in
`sfx/SfxFormat.c` from line 387 on (unexplained, open). Mechanism,
measured by the worker and repeated by the supervisor on a two-function
file under build 3.0b38 `-O4,p -str readonly`: without the flag the object
holds the functions in source order; with `-inline deferred` it holds them
reversed. So the `src/` row of `config/flags.aug2.txt` carries
`-inline deferred`, and a source file is written in its line order.

- The compiler's help says deferred inlining also lets a function inline
  one defined after it, so the flag can change code as well as order. The
  retail work saw both signs without measuring a flag (data constants in
  reverse of text order; a function inlining a later one); the `usa`
  branch's row is to be measured the same way.
- Not tried: whether another option reverses the order. The first whole
  game file landed under the row is its proof.
  > Superseded 2026-12-31 by "Status of D1 and D8": a file that lands supports the row and does not prove it; the row is inferred.
- D1's build (3.0b38) and `-O4,p -str readonly` are still unmeasured on
  this ELF until that file lands.
  > Superseded 2026-12-31 by "the measured table" below: both are measured on 115 files.

- `auto` joined the row the same day. A worker measured on
  `src/Sound/Sec.c`: `ChangeLanguageSound` (0x1a8e10) holds the bodies of
  four global functions defined earlier in the file; under
  `-inline deferred` alone the compiler calls them (29 instructions), under
  `-inline auto,deferred` the function is equal to the base (98
  instructions) and the object's `.rodata` literals take the base's order.
  Its count over the image: only 5 functions under 156 bytes are ever
  called from inside their own file. The supervisor measured that
  `auto,deferred` keeps the reversed order and keeps two other files equal
  (`Spirit.c`, `SandEffect.c`, six functions, in scratch); it could not
  repeat the `Sec.c` result (the worker's file was mid-edit). The gate on
  `Sec.c` is the proof.
  > Superseded 2026-12-31 by "Status of D1 and D8" below: the gate on `Sec.c` is evidence for `auto`, not proof; the row is inferred.

- `-enum min` joined the row the same day. Measured by the supervisor over
  the whole `.debug` section: all 67 enumeration types have a byte size of
  1 (59) or 2 (8); none is 4, which the compiler's default (`-enum int`)
  would give. A worker measured the consequence: records holding enum
  members have the packed offsets in the base (`lib/libaio.c`'s record is
  4656 bytes, 4664 without the flag, and its members are read with `lbu`),
  `AioInit` and `AioCmdSync` are equal only with the flag, and
  `Sound/Sec.c` needs no cast with it.
- `Sound/Sec.c` (nine functions, with its `.rodata`) is the first whole
  game file gated under the row: the proof for the build of D1
  (3.0b38), `-O4,p -str readonly` and `-inline auto,deferred` on this ELF.
  > Superseded 2026-12-31 by "Status of D1 and D8" below: `Sec.c` is evidence for the build and the flags, not proof; both are inferred from bytes and never attested.

- Inline depth: `level=3` joined the row the same day, as the smallest
  setting that fits, with the question open. A worker measured on
  `fslib/lib/fslibsd.c`: `fssdInit` (0x1481a0) and
  `fssdRequireIopToEeRpc` hold, attributed by the line table to ONE source
  line each, the whole body of `fssdCallRpcVoid` including the wait loop
  that function itself inlines (two levels). With the depth at its default
  the inner level stays a call (39 instructions against the base's 64);
  with `level=3`, 4, 5, 8 or with `bottomup` the function is equal;
  `level=2` and `all` are not; `level=1` loses four matched functions.
  The supervisor gated all 48 game files landed at that date under
  `level=2`, `level=3`, `level=8` and `bottomup`: every one passes under
  each, so nothing landed separates them. Open: which of `level=3` to 8
  or `bottomup` the developer set; a function that separates them is
  evidence for this decision and is reported, not worked around.
  > Superseded 2026-12-30 by the next paragraph: the depth is `bottomup`, not `level=3`.

- Inline depth settled the same day: `bottomup`, replacing `level=3`.
  A worker measured `E003Thk.c` and `E011Thk.c`: `CheckE003StayState`
  (0x201640) is 0x110 bytes in the base and calls `CheckE003RollState`;
  under `auto,deferred` alone or with `level=3`, 5 or 8 the compiler
  expands the callee (0x3a0 bytes); with `bottomup` it calls it, and all
  fourteen functions of the two files are equal. `fslibsd.c`'s two-level
  case fits `bottomup` as well. The supervisor gated every game file
  landed at that date under `bottomup` (all pass). The row is
  `-O4,p -str readonly -inline auto,deferred,bottomup -enum min`.
  > Superseded 2026-12-31 by "`-opt nointrinsics` joins the row" below: the row also has `-opt nointrinsics`.

- D2, link (2026-12-30, preview build). Two facts of the developer's link
  that the generated command file now follows. (1) A variable the sources
  define and the base's symbol table lacks was stripped by the developer's
  link, so it is not forced active (`MRX0` of `MathUtil.c`, 64 bytes of
  `.bss`, is in `.debug` at address 0 and in no table). (2) Every `.rodata`
  object lies on 8 bytes where the compiler asks for 4: a worker counted
  606 base symbols from 0x252800 to 0x257400, all 8-aligned, including the
  36 of four bytes or less, and measured the compiler's alignment as 4
  under every build that accepts the flags; `.data`, `.sdata` and `.sbss`
  hold objects at 4 mod 8. The command file wraps each `.rodata` row in
  `ALIGNALL(8)`. That the developer's file said `ALIGNALL` is an
  inference; the bytes show only the alignment.

- Status of D1 and D8 (2026-12-31, the maintainer's caution): the image
  does not record the compiler's options. Searched: the only compiler
  string is `.comment` = `MW MIPS C Compiler (2.4.1.01)`, `PlayStation2`,
  which the LINKER writes (our link, whose game objects are stamped
  `(3.0.0)` by build 3.0b38, carries the same 43 bytes), and the producer
  attribute in `.debug` has no version. So the build and the flags row are
  INFERRED from the bytes they reproduce, never attested, and anything
  read through them inherits that: a keyword or spelling deduced from how
  the compiler behaves under the row (the `inline` of `RtaMemAlloc` from
  its `@STRING@...__FUi` symbol; which functions the "auto" inliner takes)
  is a hypothesis about the developer's text, not a fact, until a
  region-wide measurement excludes the other rows. Open and being
  measured: `-inline auto` against `-inline on` with the developer's own
  `inline` keywords. Evidence for the latter: that symbol shows the
  developers did write `inline`; three or four tiny functions (8 to 176
  bytes) are CALLED in the base where `auto` expands them, and the only
  way to stop `auto` is statements that emit nothing, which this tree
  refuses.
  > Superseded 2026-12-31 by "The `inline` keyword in game code is withdrawn" below: the symbol does not show that the developers wrote `inline`; it is a hypothesis, the keyword is refused, and the state is in "Open: the `inline` keyword" at the end.
- D6: `mfpc`/`mtpc` (performance counters; one instruction C cannot
  spell, with its operand) join the operand forms.

- D1 and D8, the measured table (2026-12-31, supervisor; the maintainer
  asked for the flags to be investigated, not assumed). Method: every game
  file on `main` (115) compiled under a variant and every allocated
  section of the object compared with the object that gates; the files
  not yet landed that separate rows (`Font.c`, `fslibsd.c`) compared with
  the base by `tools/quick_diff.py` in a scratch checkout. A first run of
  the harness compared only the last function of each object and its
  results are discarded.

  | variant (build 3.0b38 unless named) | files equal of 115 |
  |---|---|
  | the row | 115 |
  | without `-str readonly` | 102 |
  | without `-enum min` | 108 |
  | without `bottomup` (also with `level=8`) | 113 (`E003Thk.c`, `E011Thk.c`) |
  | without `deferred` | 16 |
  | without `auto` | 87 |
  | `-O3,p` | 89 |
  | `-O4` or `-O4,s` | 12 |
  | `-str readonly,pool` | 106 |
  | `-opt full`, `-inline all,...`, `-ansi off` for `-enum min` | 115 (other spellings of the same settings) |
  | build 3.0b50, 3.0b52 | 109 |
  | build 3.0.1b44, 3.0.1b119 | 12, 11 |
  | builds 2.4, 3.0, 3.0.1, 3.0.3 | refuse the options |

  So on the preview build each setting of the row is needed by some file,
  and build 3.0b38 is the only one of the fifteen that fits (D1, measured
  here on 115 files; on retail it rested on one function).
- `-opt nointrinsics` joins the row. `-O4` on the command line means
  "level 4 and inline intrinsics" (the compiler's `-opt display`), and the
  base does not inline intrinsics: a worker lists about thirty `strcpy`
  calls with a literal argument in game code, all calls, where the row
  expanded the copy. Measured: with it all 115 files stay equal and
  `Font.c` goes from 9 to 11 of 11. In the compiler's own words the row is
  now: global optimizer level 4, optimize for speed, no backend-specific
  options; strings read-only; minimal enums; inlining automatic, deferred,
  bottom-up. No option but these has evidence, and the image records none.
- Still open: the automatic inliner. Under `auto` four tiny functions are
  expanded that the base calls (`_TransBankData_EE2SPU`, `SND_SetMode`,
  `SND_SqStop`, `KnMenuMng_MenuIdCtrlIdCheck`); under `on` with the
  developer's `inline` keyword six or seven GLOBAL functions the base
  expands cannot be expanded and still keep their out-of-line copy (worker
  measurement). Neither row explains both sets; files that hinge on it are
  held, with no filler statements.
  > Superseded 2026-12-31 by "Open: functions the base calls and the row expands" at the end: the list is eleven functions, not four.

- D6, the `inline` keyword in game code (2026-12-31). It is written where
  the base expands a function the automatic inliner does not take (too
  large) and that function has no out-of-line copy in the base's table:
  under every row measured only the keyword gives that. First case:
  `Rta.c` (two helpers, and `RtaMemAlloc`, whose `@STRING@...__FUi` symbol
  is the image's one direct trace of the keyword). It is not written on a
  function the row already expands, and nothing is written to stop an
  expansion. Six small functions the base calls and the row expands stay
  an open residual (`Snd.c`, `SndSq.c`, `SndVoice.c`, `KuonMenu.c` held):
  the supervisor probed 29 ordinary constructs (only a variadic function
  stops the inliner) and measured the limit (15 statements; a compiled-out
  `assert` counts 1, an empty macro 0), and no natural form explains
  `SND_SetMode` or `_TransBankData_EE2SPU`. No stand-in statements.
  > Superseded 2026-12-31 by "The `inline` keyword in game code is withdrawn" below: the keyword is refused in game code, `Rta.c` included; the residual is eleven functions, not six ("Open: functions the base calls and the row expands"). No stand-in statements still holds.
- D6, SDK: a register named in a declaration is accepted in `src/sce/`
  where a marked (C) object keeps a C variable in a register the compiler
  never chooses for it (`InitTLB32MB` keeps its counter in `t9` across
  calls; a plain `int` is 86 words off): Sony's C named it. One row of
  `tools/dev_native_allow.txt` per site. Kernel patch code that the SDK
  carries as data (`tlbsrc`, `osdsrc`, `srcfile`) is machine code Sony
  wrote as assembly and is written as assembly source, never as data
  words.
  > Superseded 2026-12-31 by "D6 corrected" below: `tlbsrc`, `osdsrc` and `srcfile` are compiled C, except the routines in `usercall.s` and `eenull.s`; the ruling on a register named in a declaration stands.
- D3, open: `crt0` is byte-equal as a `.s` but for three `move`s that the
  base encodes as `or` and the 2.9 assembler as `daddu`; the 2.96
  assembler with `-mgp32` gives `or`. Which assembler and mode built the
  2.8.0 start-up module is not settled; it stays a stub.
  > Superseded 2026-12-31 by "D3, `crt0` settled" below: CodeWarrior's assembler gives it byte-equal and `src/sce/crt0/crt0.s` has landed.

- The `inline` keyword in game code is withdrawn (maintainer, 2026-12-31),
  and the paragraph above that accepted it for `Rta.c` no longer stands.
  The image records no compiler options, so a keyword deduced from how the
  compiler behaves under an inferred row is not the developer's text.
  Every `inline` was removed from the game sources (all on `main` are
  byte-equal without it); `tools/check_dev_native.py` refuses the keyword
  outside `src/sce/` and `src/include/`. A file that is equal only with
  it (`Rta.c`: two helpers larger than the automatic limit that the base
  expands) is held with the other inliner residuals until the cause is
  found. The aim is the developer's source AND the developer's bytes; a
  source that merely compiles to the bytes is not accepted.
- D7 amended (maintainer, 2026-12-31): the symbol table and the debug
  dumps stay untracked, and they inform the code: every function, variable
  and source file carries the name the image gives, in the sources and on
  the dashboard, unmatched functions included
  (`publish_unmatched_names` in `tools/kuon_version.py`).

- D3, `crt0` settled (2026-12-31; replaces the open note above). The
  start-up module was assembled by CodeWarrior's own assembler
  (`asm_r5900_elf.exe`), not by any ee-gcc one: the developer's project
  assembled SCE's `crt0.s` itself. Evidence (worker's table over the 15
  assembly files; the supervisor ran the gate): every ee-gcc assembler
  and option leaves `crt0` four words off or loses the libc files; the
  CodeWarrior assembler of builds 2.4, 3.0b38, 3.0.1b95 and 3.0.1b103
  gives it byte-equal; the base has four `or`-form moves in the SDK
  region, all in `crt0`, against 4818 `daddu` ones; and `crt0`'s section
  symbols alone carry sizes (552, 324), as a scratch link reproduces only
  from the CodeWarrior object. Flags word `mwas` (build 3.0b38's
  assembler; the bytes do not separate the four builds), row
  `src/sce/crt0/`.
- D6 corrected: the kernel code three libkernl members carry (`tlbsrc`,
  `osdsrc`, `srcfile`) is NOT assembly, and the ruling above that it be
  written as assembly is withdrawn. The symbols are sized local C arrays
  in the member's `.data`, and their contents are compiled C: C sources
  built with the 2.9 compiler at `-G 0 -O2` and linked at 0x80075000,
  0x80074000 and 0x80076000 equal all three arrays with no differing
  word. So Sony built that code separately and included the result as an
  array; the tree does the same: `src/sce/libkernl/kpatch/` holds the C
  (and the two routines that are assembly, `usercall.s` and `eenull.s`),
  `tools/link_kpatch.py` links it at build time into array headers under
  `build/`, never tracked. Kernel-side functions with no name in any
  image are `FUN_8000xxxx`.
- D2 link fact, `.sbss` (2026-12-31): the compiler gives each one- or
  two-byte small variable its own `.sbss` section aligned to its size,
  and the base has every such object on a 4-byte boundary (base symbol
  table, `.sbss` range 0x257a18 to 0x257cf0: 17 one-byte and 8 two-byte
  objects, all at addresses divisible by 4). So the developer's link
  aligned `.sbss` input to 4, and the generated command file wraps
  `.sbss` rows in `ALIGNALL(4)` as it wraps `.rodata` rows in
  `ALIGNALL(8)`. Measured by a worker on MGPad.c (gate OK with, fails
  without); the gate over everything landed is unchanged by it.

## Records added 2026-12-31

Rulings and measurements of the session that stood only in commits, tools or
the supervisor's instructions, and the state of what is open. "Supervisor's
ticket" is the written instruction for this documentation pass
(2026-12-31); it is not in the repository.

### D7 amended: the ruled exception for names

The maintainer's words, as the supervisor's ticket gives them: "use the real
names for everything", and "symbol table is untracked but we use it to inform
the code". So the symbol table and the debug listings are never tracked, with
one ruled exception: `docs/aug2/progress.json` publishes each function's
name, address, size and source file, unmatched functions included (3853
functions; `publish_unmatched_names` in `tools/kuon_version.py`, commit
978b5ab). `docs/LEGAL.md` words it the same way: "The one ruled exception is
the function names in the progress data".

### Flags row `src/sce/libdev/`: `eegcc_as210 -G 0 -O2`

Added by commit dc44f12, which gives no measurement. Measured 2026-12-31 for
this entry with `tools/quick_diff.py` in a scratch copy, functions equal to
the base:

| compiler word | `vu1.c` (15) | `vif0.c` (8) | `vif1.c` (9) |
|---|---:|---:|---:|
| `eegcc_as210` (2.9 compiler, 2.10 assembler) | 15 | 8 | 9 |
| `eegcc` (2.9 compiler and assembler) | 15 | 3 | 4 |
| `eegcc296` | 7 | 2 | 2 |

So the assembler is chosen by byte equality, as in D3b. `-G 0` and `-O2` were
not varied: unverified for this archive.
> Superseded 2026-12-31 by "Flags that change nothing are gone": both were taken out alone; `-G 0` changes nothing and is removed, `-O2` is needed.

### Flags row `src/fslib/fscconv/`: `eegcc296 -G 0 -O2`

Added by commit eea71a3 with `fscconv.c`, which calls it a prebuilt library.
Measured the same way on its two functions: both are equal under `eegcc296`
and neither under `eegcc` or `eegcc_as210`. `-O1` loses both. `-O3`, `-g`,
`-fno-builtin` and leaving out `-G 0` change neither function, so those
settings are not fixed by the bytes: `-G 0 -O2` is a choice, unverified. That
the file is a library of its own is an inference; the base has no debug record
for it.
> Superseded 2026-12-31 by "Flags that change nothing are gone", for `-G 0`: it is removed. `docs/AUDIT.md` has `-O2`.

### Flags row `src/sce/libkernl/kpatch/`: `eegcc_as210 -G 0 -O2`

Added by commit b06d62d. "D6 corrected" says the code was built with the 2.9
compiler; the row pairs that compiler with the 2.10 assembler
(`tools/gen_ninja.py`), while the rest of libkernl stays on the 2.9 assembler
(D3b). The assembler is chosen by byte equality. Measured the same way, on the
arrays `tools/link_kpatch.py` writes: with the 2.9 assembler `tlbsrc` and
`osdsrc` are the same and `srcfile` differs from the array that passes the
gate; under `eegcc296` all three differ. `-G 0` and `-O2` were not varied:
unverified.
> Superseded 2026-12-31 by "Flags that change nothing are gone": both are measured and both are needed.

### Flags that change nothing are gone (2026-12-31)

`tools/proof/audit.py flags` drops each element of each row of
`config/flags.aug2.txt` alone (`docs/AUDIT.md`). Eleven changed nothing in the
linked file, its symbols and debug information included, and are removed (F16,
`docs/FINISHING.md`); with all of them gone together the whole file is the same,
byte for byte (`cmp`). Withdrawn in the records above and in D3a and D3b:

- `-G 0` for `fscconv`, `libgraph`, `libmpeg`, `libdma`, `libdev` and `libgcc`.
  It stays where its absence shows: `src/sce/`, `libc`, `libm`, `libcdvd` and
  `kpatch`.
- `-fno-builtin` for `libc` and `libgcc`. `libm` needs it.
- `-gnu` for `crt0`, and `-no-abicalls -mabi=64` for the VU1 programs.

`usa`, `kor` and `pal` pass their gates, whole files, without them too, and
their flags files lost them the same day.

This says what the bytes ask for and not what SCE's makefiles held: an archive
built with `-G 0` that has no small variable looks the same. The audit also
gives `kpatch` its measurement: without `-G 0` the array cannot be built, and
without `-O2` it differs.

### The line table and the counter are witnesses, not gates

`tools/line_check.py` (commit 5a5bf3c) compares the line tables, and
`tools/counter_check.py` (commit 291645b) the numbers in local symbol names.
Both are reports: a difference shows that our text is not the developer's,
and does not fail a build. The gate is still D7's. `tools/build.sh fidelity`
(commit 79f7f78) prints both as one table per directory. What each cannot see
is in its docstring; the use is in `docs/MATCH.md`, "The standard". The detail
files hold the base's numbers and stay untracked (`docs/LEGAL.md`).

### Nothing is added to move the inliner

A local the optimiser removes, a filler statement or an empty
`do { } while (0)` check is not written to make a function too large to
expand, or for any other effect on the inliner. `docs/MATCH.md`, "Crutches",
and `docs/FINISHING.md`, "What a hold looks like", state the ban;
`tools/check_dev_native.py` refuses the empty `do { } while (0)`, and the rest
is review. Such a construct is written only where the image itself shows it
(supervisor's ticket): the debug information lists the local, or a line row or
the counter shows the statement. That it would make the bytes equal is not
such evidence. A file equal only with one is held.

### Open: the `inline` keyword

Awaiting the maintainer. The keyword stays refused in game code until he
rules. The evidence gathered since the withdrawal:

- The base's symbol table gives 28 symbols binding 13: 27 functions of
  `sfx/SfxFormat.c` and `@STRING@RtaMemAlloc__FUi` (read again from the base
  ELF's `.symtab` for this entry). In tests the compiler produces that binding
  only for `inline` without `static` (measured by a worker, not rerun by the
  supervisor; `docs/MATCH.md`, "Open questions", describes one such test).
- Functions are expanded in the base although they are over the automatic
  limit: `MakeLocalMatrix`, 22 units against a limit of about 14, and a helper
  of `Rta.c` in the hit check (measured by a worker, not rerun by the
  supervisor). The base has no symbol `MakeLocalMatrix`. The ticket names the
  second one `RhrCheckHit`, but the base calls `RhrCheckHit` (0x169950) twice
  from `RtaMngUpdate_CalcRta`; in the held source (commit 3916d82) the
  expanded function is a helper inside it, `RhrCheckHitParam`, a name of ours.
  The limit was given as 15 statements in D6; the two counts are not
  reconciled here.
- The base has 39 runs of VU0 instructions that stand on one source line. A
  macro would give that too, but the symbol counter rules it out where it
  gives a lower bound: around `SfxDomanString_Draw` the base's gap is 7, and
  a macro needs at least 18 (measured by a worker, not rerun by the
  supervisor).

All of this is read through the inferred build and row ("Status of D1 and
D8"), so it is a hypothesis about the developer's text.
> Superseded 2026-12-31 by "The bar for an `inline` exception" and "Rulings by the heuristic", 1: the maintainer has ruled, and the exception is granted to named definitions.

### Open: functions the base calls and the row expands

The supervisor's ticket speaks of ten and names eleven; all eleven are listed.
Each is called with `jal` from another function of its own file in the base
(read from the base ELF for this entry). That the row expands them is measured
by a worker, not rerun by the supervisor. None of the nine files has a row in
`config/matched.aug2.txt`.

| function | file |
|---|---|
| `_Proc2D`, `_Proc3D` | `src/Sound/SndVoice.c` |
| `SND_SqStop` | `src/Sound/SndSq.c` |
| `SND_SetMode`, `_TransBankData_EE2SPU` | `src/Sound/Snd.c` |
| `PauseVagStm` | `src/Sound/VagStm.c` |
| `FontFindGlyph` | `fslib/lib/FsFont.c` |
| `sub_SeStreamNoteOn` | `fslib/lib/fslibsdsynth.c` |
| `CheckP019AttackState` | `src/P019Thk.c` |
| `KnMenuMng_MenuIdCtrlIdCheck` | `src/menu/KuonMenu.c` |
| `sghMarker_SetTgtPos` | `src/MiniGame/sgh/sghMarker.c` |

No cause is known. The files are held.
> Superseded 2026-12-31 by "The prototype has every function from source": all nine files have landed.

### Planned: `src/Seimei/` moves to `Seimei/`

The maintainer agreed to move the game's tree to the root of the repository
(supervisor's ticket). It is not done: `src/Seimei/` is where the files are,
and the ticket is F18 of `docs/FINISHING.md` (commit be87f48).

> Superseded 2026-12-31 by "`Seimei/` stands at the root" below: the move is done.

### Stripped data is a finishing matter (maintainer, 2026-12-31)

"Stripped data gets named during finishing." A file is not held because
the developer's link removed one of its variables: the variable is
declared from its `.debug` entry without an initialiser, commented, and
the file lands; `docs/FINISHING.md` F19 is the pass that revisits them.
> Superseded 2026-12-31 by "Names and removed variables: the last pass", for "without an initialiser" only.

### `inline`: no more asking; look for the natural structure (maintainer, 2026-12-31)

The maintainer's reply to the open question above: asking for the keyword
avoids looking for the natural C code or structure that fits (headers
were his example). So the question is closed as asked: the keyword stays
refused, and the work is to find what structure of the developer's
project gives the image's traces (binding 13 on 27 functions of
`SfxFormat.c`; one-line VU0 runs; the string symbol
`@STRING@RtaMemAlloc__FUi`, whose suffix is a C++ signature for a
function taking `unsigned int`, base symbol table). Leads to test before
anything else: definitions that live in headers, a translation unit or
header compiled as C++ (where a function defined in a class body is
inline without the keyword), and a project prefix header.
> Superseded 2026-12-31 by "Rulings by the heuristic", 1: the leads were tested and refuted ("The search for a natural structure" below), and the keyword is written on named definitions.

### The inliner's two limits, and a twelfth called function (2026-12-31)

Measured by a worker with build 3.0b38's own pragmas, not rerun by the
supervisor: the automatic inliner has two limits. `inline_max_auto_size`
defaults to 15 statements; `inline_max_size` defaults to 256 expression
nodes, and nested expansions count toward it (case on main: Tex.c
`MakeTexListPacket`, 11 units, is called because `MakeTexPacket` is
expanded into it). A census over 174 files and 683 same-file caller and
callee pairs: the base expands no callee of 15 units or more, and below
15 calls only the residual functions and that case. `SND_SqPlay`
(0x1aa920, SndSq.c, one unit short in our text) joins the residual list.
A single smaller limit is refuted for VagStm.c, SndSq.c and Snd.c, which
expand callees of 14, 14 and 9 units while calling ones of 10, 11 and 6.
Disabled debug statements were tested as the cause: plausible, not
attested (no disabled form is visible in the image; retail shows no
function that flips between called and expanded; line gaps do not
correlate with the shortfall). Nothing is written on that basis.

### The search for a natural structure behind the `inline` traces (2026-12-31)

Done at the maintainer's direction; measured by a worker with build 3.0b38
under the game row, not rerun by the supervisor (tables and variants:
the session's scratch notes; the image facts below are from the base ELF).

Image: all 2862 compile units are DWARF language 2 (C), one producer, 209
source names, all `.c`; `.line` has no file field; the 27 binding-13
functions have plain names and lie inside SfxFormat.c's own range
(0x1c5bd0 to 0x1c68cc), each once; a function emitted from a header gets a
unit named after the header, and the base has none. 39 functions in 8
files hold 73 one-line VU0 products (63 matrix products, 5 apply-matrix,
5 outer products), each with fslibvu0.c's exact text.

Refuted as the cause of binding 13: C++ units and C++ islands (language
becomes 4, or names are mangled), class-body, friend and template
functions, plain functions in headers (LOCAL or GLOBAL, never 13), weak
declarations (WEAK), precompiled headers, about 230 pragmas, 100 other
keywords and attributes, and the eleven compiler builds that accept the
row. Only `inline`, `__inline` and `__inline__` (without `static`) give
it, and plain C `inline void *RtaMemAlloc(unsigned int)` gives exactly
`@STRING@RtaMemAlloc__FUi`, so that suffix is not evidence of C++.

Found without the keyword: a function holding inline assembly IS expanded
automatically when small enough (the earlier note that it never is, was
wrong; an instruction costs one unit, an operand one). The 5-instruction
outer product (8 units) and the 10-instruction apply-matrix (13) expand as
plain `static` functions in a header: `_DrawCross` is byte-equal with the
exact counter gap (54). The 28-instruction matrix product (31 units) does
not; for it the only fits are the keyword or a pragma raising the limit
around the helper, which is compiler steering and leaves no trace.
Refuted for it: GNU and CodeWarrior assembly macros, CodeWarrior asm
functions and blocks, a split into smaller helpers. A macro reading of
`MakeLocalMatrix` and `MakeRotMatrix` is refuted by `.debug`, which would
list the macro's block locals and lists none.

Standing: the keyword remains refused. The small products are written as
header statics. Files that need the matrix product, SfxFormat.c and
Rta.c stay held.
> Superseded 2026-12-31 by "Rulings by the heuristic", 1: the matrix product and `SfxFormat.c`'s 27 are `inline`, and the files have landed.

### `pal` is known, on its own branch, not started (2026-12-31)

The maintainer added the European disc: it need not be started, it has to be
ready, and every version that can be had is to be included and cataloged
(`docs/TARGETS.md`, "Known versions"). By D7, one branch per version, its
configuration is on branch `pal`; `main` only knows the slug, so `main`'s
build and gate do not change. The branch has no source: `src/` and the `aug2`
files are not on it, and its link is stubs only. Its gate is the whole file,
as for `usa`.

Its compiler is not D1's. Measured over the 164 game sources of `main`
(`docs/TARGETS.md`, "The PAL ELF"): of 63 functions that build 3.0b38 and
build 3.0b52 write differently, `pal` has 60 as 3.0b52 writes them and none
as 3.0b38 does. `pal`'s row of `DISCS` in `tools/kuon_version.py` therefore
names 3.0b52, for the compiler and the linker. One function separates 3.0b52
from 3.0b50, so the choice between those two is weak. No flag was varied for
`pal`: unverified.

The link of stubs alone, on branch `pal`, gives the disc's file. It does so
with 3.0b38's linker as well, so it says nothing about which linker build the
developer used.
> Superseded 2026-12-31 by "`pal` on `main`, from the shared sources": it is built whole on `main`, and its flags are measured there.

### `jpn` and `kor` are known, on their own branches, not started (2026-12-31)

The maintainer added the Japanese and the Korean disc. They are set up as `pal`
is: the configuration of each on the branch of its name, no source, stubs only,
the gate on the whole file, and only the slug on `main`.

Their compiler is D1's. The measurement made for `pal`, repeated with the 172
game sources `main` then had (`docs/TARGETS.md`, "The Japanese and Korean
ELFs"): of 66 functions that 3.0b38 and 3.0b52 write differently, `jpn` and
`kor` each have 65 as 3.0b38 writes them and none as 3.0b52 does; the last one,
`DrawGameOver`, equals neither. Of the 65 that separate 3.0b38 from 3.0b50, 64
are 3.0b38's and none 3.0b50's. So their rows of `DISCS` name no compiler and
take the default. No flag was varied for either: unverified.

`jpn` links the game's files in another order than the other four ELFs
(`docs/TARGETS.md`). Its rows of `config/matched.jpn.txt` cannot be written by
shifting another target's.
> Superseded 2026-12-31 by "`kor` on `main`, from the shared sources" and "`jpn` on `main`, held by one function": both texts are on `main`, and the flags are measured there.

### Constants in code are typed; only content tables are generated (maintainer, 2026-12-31)

Ruling, on the audit that had moved every initialised value into build-time
files: "do whatever we do for ICO". Initialised values in a source file
with code are part of the developer's code and are typed. The supervisor's
instruction of the same day, "in doubt, generate", is withdrawn.

What ICO does, read from its tree: it generates the 70 code-less members of
its archive (`config/data_members.*.txt`, its `docs/LEGAL.md`: stage layouts,
file tables, sound definitions, way points, the staff roll) and, for one
target, two runs inside objects with code (the 964-byte save icon record and
49 enemy-set tables). Everything else is C: 3,558 initialised aggregates with
literals in its sources with functions, 3,126 of them with a number other than
0, 1, 127, 128 or 255 or a string (counted with this tree's
`check_content.py` parser, version blocks counted separately). They run from
two-number records to a table of 676 positions.

Done here: 44 definitions the audit had converted are typed again, with the
text they had before it. Still generated: `KuonIconData`, `IconSys`,
`aItemList`, `szTexFileName`, `s_acosf_table`, the board pair of `sghMap.c`,
and definitions that never had a typed text in this repository
(`EneAuraSfx`, `BigMonkeyPath`, the `_InitSequenceData` lists, three tables of
`FrontEnd_Card.c`). The guard's limits went from 2 numbers and 2 strings to
48 and 16.

### Flags study: no region-wide setting; a third inliner limit; const types (2026-12-31)

Measured by a worker (862 option rows on build 3.0b38, 221 on/off pragma
names read from the compiler binary, the eleven builds that accept the
row, a harness comparing every allocated section and relocation of the
162 landed game files; not rerun by the supervisor). No option, pragma
value or compiler build keeps all 162 files and fixes any residual: the
nearest, `inline_max_auto_size(14)`, keeps 161; builds 3.0b50 and 3.0b52
keep 144 and 143. The row stands, still inferred.

A third limit of the automatic inliner: a function whose automatic locals
total more than 1024 bytes is never expanded (1024 is, 1025 is not, on
all eleven builds), whatever its statement count. An unused array counts,
emits no bytes and has no `.debug` entry; arrays in separate blocks add
up. As a diagnostic only, such an array in each function the base calls
and the row expands makes every caller byte-equal (one keeps a known
4-word residual). That is a mechanism, not evidence: nothing in the image
is yet known to show such a buffer, and nothing is added on that basis.

Source text, not flags: to this compiler a const-qualified type is a
different expression and blocks merging of loads and constants.
`SList_PushFront` is solved by `const struct SLIST_HEADER_ *pHeader` in
the getter `SList_GetExistElemNum`; `PlayS0006Event001` is byte-equal
when the limit compared with `<` has a const type (which spelling, the
bytes do not say).

### What a crutch is; claims may be dropped for the right code (maintainer, 2026-12-31)

The maintainer's definition: a crutch is a way around writing the source
the developers wrote because that is hard. It applies to flags and link
settings as much as to code. A matched claim may be dropped when that
leads to the right code (this permits removing a row of
`config/matched.aug2.txt` for that reason only, never to pass the gate).

Suspects under that definition, measured by the supervisor over the 182
game objects of 57e43e7 (every allocated section compared):
- `bottomup`: without it 170 of 182 are equal; 31 functions in 12 files
  change (Map.c 12, Camera.c 5, Tex.c 3, MyAct.c 2, Shadow.c 2, and one
  each in Main.c, Hmd.c, Msg.c, E003Thk.c, E011Thk.c, Sfx.c, Menu.c).
  No source cause has been looked for yet. Open.
- `-opt nointrinsics`: without it 180 of 182; `FontInit`,
  `MakeFontTexPacket` (Font.c) and `strFileOpen` change. The base calls
  `strcpy` with a string constant into a local the `.debug` types
  `char[128]`. Ten natural forms were tested without the flag (prototype,
  none, `int` return, non-const source, a macro, `&b[0]`, the result
  used, parenthesised name, through a pointer): all are expanded. Only a
  destination of another type is called, which `.debug` refutes. The flag
  stays, on that evidence.
- `ALIGNALL(8)` on `.rodata` and `ALIGNALL(4)` on `.sbss` in the
  generated link script: reproduce the layout; the developer's cause is
  unknown. Open.
> Superseded 2026-12-31 by "`bottomup` and the link alignments" for the first and the third, and by "Each element of the game row" for the second: `bottomup` and the alignments stay with a cause, and intrinsics are off by default, so `-opt nointrinsics` is gone.

### The hidden-buffer mechanism: plausible, unattested (2026-12-31)

A worker read the frames of all 2653 game functions against their
`.debug` locals (not rerun by the supervisor). No function keeps an
unused buffer in its frame; a used block buffer IS listed in `.debug`;
the two live debug forms (a 256-byte text buffer in the effects code, a
plain `printf` in fslibsd.c) are too small and are expanded in the base;
the thirteen called functions have frames of 0 to 80 bytes, fully
accounted for; no by-value aggregate over 64 bytes exists in the game;
between preview and retail no buffer appears or disappears. Nothing
attests a buffer over 1024 bytes and nothing refutes one. The thirteen
stay held; writing such a buffer would be invention.
> Superseded 2026-12-31 by "The prototype has every function from source": all thirteen have landed, without such a buffer.

### The toolchain of the other Kuon project, for comparison (2026-12-31)

At the maintainer's request the build scripts (not the sources) of
`weirdbeardgame/Mulberry` were read on 2026-12-31 (`configure.py`,
`config/checksum.sha1`, `config/report.json`); no code or names were
taken. It targets the same preview build (its checksum is our
loaded-segment SHA-1). It uses `mwccps2` 3.0b52 with
`-O4,p -sym on -str readonly -cwd source -inline deferred`, and a link
script with `ALIGNALL` per section (`.rodata` 8, `.sbss` 4, as ours). Its
report counts 67 matched functions in 5 complete units, so its row is
little tested. Measured here over our 182 game objects: its flags keep 95
(3.0b38) and 91 (3.0b52); our row on 3.0b52 keeps 161; without `auto`
301 functions change. What we have and it does not: `auto`, `bottomup`,
`-opt nointrinsics`, `-enum min`, and compiled SDK sources.

### `bottomup` and the link alignments, examined as suspects (2026-12-31)

A worker's study (compiler tests on 3.0b38, ablation over the 182 game
objects, relinks; not rerun by the supervisor).

`bottomup` stays, inferred from the bytes. Without it inlining is
top-down with a depth set by the callee's raw statement count; with it
leaves are expanded first and a callee is measured after its own
expansions. Of the 31 functions that need it, 16 call a callee that is
small as written and large once expanded (`GetMdlMngIndexByCtrlId`,
`MakeTexListPacket`, `SifLoadModule` with `LoadModule` fourteen times,
`UpdateCamera`), and 15 expand deeper than the top-down depth allows. No
fixed level fits (`RemapHmdPrim` needs 1, `UpdateShadowMatrix` 2,
`UpdateCamera` more than 3); the compiler's symbol counter agrees with
the flag and not with a level (a Map.c interval: 362 in the base and
with the flag, 718 with a level). Definition order is already the base's
in all 12 files and has no effect under `deferred`. Macros are refuted
by `.debug`. Supersedes "Open" for `bottomup` above.

The `ALIGNALL` rows are the developer's: Metrowerks' own PS2 linker
command file (`LinkSegment_PS2.lcf`, "1999-2000 Metrowerks Inc.", seen
in a public copy inside the GameSpy SDK at
https://github.com/openmoh/openmohaa/blob/main/code/gamespy/common/ps2/cw/LinkSegment_PS2.lcf;
cited, never tracked) puts `ALIGNALL(0x8)` before `.text`, `.data`,
`.rodata`, `.bss`, `COMMON` and `ALIGNALL(0x4)` before `.sdata`, `.sbss`.
The base's symbol table has that file's symbols with the values its
formulas give (`_align_segment` 0x80, `_gp` = `ALIGN(128) + 0x7FF0`,
`__data_size`, `__bss_size`, `__static_init`). Relinking with the file's
values on every row gives the base's loaded segment. `tools/gen_link.py`
is to apply them to every section kind and derive `_gp` and the size
symbols from the formulas. This corrects D2 where it calls the
developer's command file not recoverable.

A lead on the thirteen called functions, unattested: a prototype written
inside the caller's body makes this compiler call the function instead
of expanding it. With one in every same-file caller seven of the held
files have no differing function. No trace of such a prototype is known
in bytes, counters or symbols, and none of 477 same-file callees is
called by one caller and expanded by another, which speaks against a
per-caller cause. Not adopted.

### Each element of the game row: a setting or source text (2026-12-31)

A worker's study on build 3.0b38 over the 182 landed game objects and the
base's own tables (not rerun by the supervisor, but the row below was
gated by the supervisor). Verdicts:

- `-inline auto`: a setting. 99 functions with an ordinary GLOBAL symbol
  are expanded into same-file callers (43 files, 266 sites); every form
  that marks a function `inline` leaves no out-of-line body or one with
  binding 13, so a keyword cannot give them. The size cut is sharp: 443
  callees under 15 units are expanded, 0 of 368 at 15 or more. No callee
  is expanded at one site and called at another.
- `deferred`: a setting. 99 expanded pairs have the callee on a later
  line than its caller by the base's `.line`.
- Intrinsics: off is the compiler's DEFAULT; `-O4` on the command line
  switches them on as a side effect. The row is therefore written
  `-Op -opt level=4` and `-opt nointrinsics` is gone. Evidence for off:
  the base calls `abs` twice in `GetKeyState` (0x1da7b0) and no source
  form keeps that call with intrinsics on. Correction to the record
  above: `strcpy` does have ordinary forms that stay called (a pointer
  local holding the literal), so Font.c alone does not prove it.
- `-enum min`: a setting. All 43 tagged enumerations in `.debug` have the
  smallest size that fits (39 of one byte, 4 of two); no source form
  shrinks an enumeration.
- `-str readonly`: a setting. 231 literals in 51 files, all separate
  objects in `.rodata`.
- Level 4, speed: a setting (`-O3,p` keeps 107, `-O4,s` 13).
- Debug information was ON in the developer's build and was missing from
  our row: the base's source names are full paths, which `-g` writes. Not
  added to the row yet: with `-g` Draw.c keeps a 4-byte `.sbss` object
  that the link otherwise drops (one of the two stripped variables of
  F19), so the claim that it changes no allocated byte is wrong for that
  file and the link generator refuses it. Open, with F19.
  > Superseded 2026-12-31 by "The whole file against the base" and "Rulings on the whole file": `-g` is on the row, and the linker strips the 4 bytes.
- Char signedness and the small-data threshold are the defaults.

The row is now `-Op -opt level=4 -str readonly -inline auto,deferred,bottomup -enum min`.

What `auto` leaves unexplained: the thirteen called functions. Ten of
them measure 10 to 14 units in our text (chance 3e-5 against the
population), which says our text of those ten is 1 to 5 units short of
the developer's: missing statements are to be looked for, not a mark on
the function. `SND_SetMode` (6), `_TransBankData_EE2SPU` (1) and
`KnMenuMng_MenuIdCtrlIdCheck` (0) stay unexplained.

The `inline` keyword in SfxFormat.c, new evidence: with it on exactly the
27 binding-13 functions, the bindings, all 29 bodies AND the function
order (the 18 "rising" neighbours D8 lists as unexplained) come out as
in the base; plain text gives the wrong order. The 28-instruction matrix
product (31 units, 63 sites) cannot be expanded under `auto` and needs
the keyword or a raised limit. The keyword remains forbidden in game
code by the maintainer's ruling; this evidence is for the maintainer.
> Superseded 2026-12-31 by "Rulings by the heuristic", 1.

### The bar for an `inline` exception (maintainer, 2026-12-31)

The keyword stays out of game code. An exception can be asked for only
when both hold: it is minimal (the fewest functions, each one named, each
with its own evidence in the image), and it is proven that nothing else
can be done at all, by exhausting the compiler: every mechanism the
compiler binary offers (options, pragmas, declaration specifiers,
attributes, header and macro structures, every build that accepts the
row) enumerated, tested and recorded, so that the proof can be rerun.
Until such a proof exists and the maintainer grants the exception, the
files concerned stay held.

### The compiler process carries state from file to file (2026-12-31)

Measured by a worker, not rerun by the supervisor: within one `mwccps2`
invocation the register given to a temporary such as the divisor of
`rand() % 100` depends on which runtime helpers the process has already
emitted (none: a0; a one-integer-argument helper: a1; a two-argument
helper such as `dpmul`: a2), and that state survives from one source
file to the next (`mwccps2 -c a.c b.c` against `b.c` alone). The base
has a2 at three such sites. Inference: the developer's build compiled
many files in one process, as the CodeWarrior IDE does. Our build runs
one process per file. Three held functions are equal in that state
(`MenuItemMng_Update`, `KnMenuModelMng_Draw`, `__sghKoma_AnimeMove`);
none of 178 landed sources changes under it. A study of the state and of
the developer's file order is under way; the build is to follow what it
finds, as a property of the build and not a per-file switch.
> Superseded 2026-12-31 by "The developer's compiler process" below: the study is done, four functions depend on the state, and the build runs one process.

Initialisers found by search: `sghKoma_UpdatePos` goes from 141 differing
words to equal when four of its scalars are declared `= 0` (one subset
of 31, unique). A declaration with `= 0` is ordinary C and here the fit
is unique, so it is accepted for that function as derived text. Where
several subsets fit equally (`__sghEneThk_GetGoalByAddSai`,
`sghMarker_SetTgtPos`) nothing is adopted.

### The generated command file has the developer's structure (2026-12-31)

`tools/gen_link.py` now writes the order of Metrowerks' file (cited in the
record above): crt0 first, then one `ALIGNALL` per kind of section (8 for
`.text`, `.vutext`, `.data`, `.rodata`, `.bss`, `COMMON`; 4 for `.sdata`,
`.sbss`), the two zero words after `.text`, the word with the segment's
address after `.rodata`, and the symbols by formula. `gate-all` on `aug2`
gives the base's loaded segment. Linked once more with the symbol table kept,
all 19 symbols of the file (`_gp`, `__data_start`, `__data_size`,
`__bss_size`, `_heap_size`, ...) have the base's value and section index.
The stubs that held only alignment fill or those words are gone, the linker
writes them: 115 stubs instead of 434, with 743 ranges claimed.

- `_stack` is 0x1f00000 in the base, where the public file has -1, so the
  developer edited the file. `_heap_size` is 0x149cc80, which is
  `_stack - _end`, and it has the section index of `heap`, so it is written
  there with that formula. The formula's spelling is inferred.
- Retail agrees: with the same tool branch `usa` gives its whole-file SHA-1
  with `ALIGNALL` on all its rows and `_gp` by formula, and so does the stub
  link of `pal`. (Before this change `main`'s tool failed the `usa` gate: it
  took the retail ELF's empty symbol table for a table that lacks every name,
  and forced no source symbol.)
- One stub breaks the alignment of its kind: the word at 0x224a54, which is
  the rest of `glue.c`'s `.data` (`heap_ptr.39`, not claimed). What stays
  while stubs exist is listed in `docs/FINISHING.md`.

> Superseded 2026-12-31 by "The command file is tracked": no stub is left, and `tools/gen_link.py` is gone.

### The developer's compiler process (2026-12-31)

Measured by a worker with build 3.0b38 and the game row, in a scratch tree
that holds all 209 game sources (188 landed, the rest held); the retail ELFs
are the maintainer's. Not rerun by the supervisor.

**What passes from file to file.** One number: how many integer argument
registers the runtime helpers called so far take (0, 1 or 2), a maximum that
never falls. `fptodp` and the conversions from `float` count 0; `dptofp`,
`litodp`, `dptoli` and the conversions from 64 bits 1; double arithmetic and
comparison, 64-bit multiply and divide 2. Ordinary calls, structure copies and
single-precision code do nothing.

Nothing else was found to pass. 188 landed files in one process, forward or
reversed, give the objects of 188 processes, numbered local names included (so
the counter starts again in each file and says nothing about the order). Of 221
on/off pragmas, 216 could be set in one file and read in the next: none passes.
Neither do `inline_max_auto_size`, `inline_max_size`, `inline_max_total_size`,
`inline_depth`, `always_inline`, `dont_inline`, `auto_inline`, or a `push`
left open. No function of the 209 files is expanded or called differently in
any order. So the thirteen functions the base calls, the functions expanded
over the limit and the `inline` traces are NOT explained by the process.

**What the images show.** In the 209 files four functions depend on the state;
their other words are equal in all five images but for `jpn`'s two below, so the
registers tell the state each was compiled in (0, 1 and 2 as above; `AnimeMove` separates only 2 from less):

| function, in `aug2`'s link order | `aug2` | `pal` | `kor` | `usa` | `jpn` | one new process in link order |
|---|---|---|---|---|---|---|
| `SetScreenPointLight` (Title.c) | 2 | 2 | 2 | 0 | 0 | 0 |
| `KnMenuModelMng_Draw` | 2 | 2 | 2 | 1 | 1 | 1 |
| `MenuItemMng_Update` | 2 | 2 | 2 | 1 | 1 | 1 |
| `__sghKoma_AnimeMove` | 2 | 2 | 2 | 2 | below 2 | below 2 |

(In `jpn` 1 word of the first and 41 of the second differ outside the state.)

- `jpn` fits one new process in link order (`aug2`'s order used): 4 of 4. A process per file is
  refuted by it and by `usa`: `KnMenuModelMng_Draw` and the first site of
  `MenuItemMng_Update` would be at 0. The reversed order is refuted too.
- `usa` is the same with `sghKoma.c` compiled again later in the process,
  or (not excluded) with a two-argument helper in a stripped function between.
- `aug2`, `pal` and `kor` are at 2 from the first site on. In the whole image
  only `__sghKoma_AnimeMove` calls a two-argument helper (`dpmul`), and its own
  registers show 2 before it. So the process had compiled `sghKoma.c` (or a
  file or function that left no trace) before: 4 of 4 functions, where a new
  process gives 0 of 4 forward and 3 of 4 reversed.

Inference: the CodeWarrior IDE, whose compiler stays loaded from one build to
the next; a second build in one session gives state 2 everywhere, a first one
`jpn`'s. That the IDE behaves so is not verified here.

**The build.** `tools/compile_game.py` compiles the game's sources in one
process in link order, behind `sghKoma.c` (`compiled_before` in
`tools/kuon_version.py`). This is a property of the target, not of a file.
A whole second pass gives the same objects. Measured: every landed object is
byte-equal with the one-process-per-file build; a scratch gate with
`sghKoma.c` landed passes, and fails without `compiled_before`. For the other
branches, derived from the table and not yet built: `pal` and `kor` as `aug2`;
`jpn` nothing before; `usa` nothing before, and `sghKoma.c` once more at the
end.

All functions equal under it (`tools/quick_diff.py`): the held `sghKoma.c`,
`KnMenuModel.c` and `MenuItem.c` as they are, and `Title.c` with `FsFont.h`
included, the third parameter of `KnMenuMng_CallMenu` in `KuonMenu.h` and two
rows in `config/data.aug2.txt`. No other held function changes.

### Rulings by the heuristic "what the developers would have written" (2026-12-31)

The maintainer: these decisions are the supervisor's, made by that
heuristic, not handed back. Each is subject to the finishing audit (F21).

1. `inline`. The exhaustion proof (`docs/INLINE_PROOF.md`, 899 rows, none
   untested) leaves, as the only other ways, C++ `friend` bodies inside a
   C file and a `push`/`inline_max_auto_size`/`pop` pragma region. A 2004
   C programmer wrote neither; the image carries the inline bit on exactly
   28 symbols. So the developer wrote `inline` on the 27 functions of
   SfxFormat.c and on `RtaMemAlloc`, and it is written there. For the
   matrix product in SfxCommon.h the same author, in the same directory,
   used the keyword 27 times and no pragma is attested anywhere in the
   game: the product is an `inline` function too. The exception is those
   29 definitions (30 with `GetAlpha`, ruled below) and no other; each has a row in
   `tools/dev_native_allow.txt`. Not accepted: the four-function split of
   DrawOT.c's product (a steer), and PtclMng.c's cast through `int` on a
   matrix address (a steer; the file stays held).
   > Superseded 2026-12-31 by "PtclMng.c landed", for the cast: it is written at five uses as derived text.
2. Relayed names. `docs/LEGAL.md` stands: no symbol table is tracked. The
   relay is a build-time step from the user's own ELFs
   (`tools/relay_symbols.py`); a name is tracked when landed source uses
   it. The `usa` branch's renames of functions in its sources are such
   names and are pushed; the bulk name files of `kor`, `jpn` and `pal`
   are not.
3. Functions the link removed. The developers wrote a function there;
   leaving it out is certainly not their text. Where the image proves
   that a function stood at a place (the order of literals or variables
   that only it explains), it is written as a minimal reconstruction: a
   derived name, a body holding only what the traces attest (the literal
   it used, the variable only it touched, the helper it expanded), under
   a comment that says it was stripped and what the evidence is, as F19
   does for data.
   > Superseded 2026-12-31 by "Link-removed functions: only what a witness fixes".
4. Text that leaves no bytes, where the author's habit decides. The
   minigame (`sgh`) author initialises scalars at their declaration:
   `sghKoma_UpdatePos` proves it uniquely (`pPos`, `knum`, `knum_c`, `i`).
   The same author's `sghMarker_SetTgtPos` (the same variable names) and
   `__sghEneThk_GetGoalByAddSai` are written the same way, every scalar
   that fits initialised; the `posID` form is not taken, since `.debug`
   lists no such local. `CheckP019AttackState` gets
   `ENECTRL *lpTargetCtrl = NULL;` if the sibling `Thk` files of that
   author initialise their pointers so; otherwise it stays held.
5. Dead code with two forms that fit. A `switch` whose cases were emptied
   is what a developer leaves behind; an `if/else` with two equal arms is
   not. `SCR_SetPhantomBlast` gets the empty `switch (ss->arg[0].val)`,
   Vmd.c's two functions the `switch` on the node format, marked derived.

### The sound author's compiled-out debug message (2026-12-31)

VagStm.c landed with a debug message macro that expands to nothing
(`DEBUG_PRINT()`, derived name, `((void)0)`): with it in the `else`
blocks and free lines of five functions all seven symbol-counter
intervals of the file equal the base's, and `PauseVagStm` has the 15
units that make the base call it. The counter is the witness: it counts
statements that leave no bytes. By the heuristic, the same author's
other sound files (`Snd.c`, `SndSq.c`, `SndVoice.c`) carry the same
macro where their free lines and counter gaps call for it; this is the
attested form of the "debug statement" cause that was only plausible
before. For the finishing audit: the macro's name and body are derived,
and some placements tie.

### PtclMng.c: the integer conversion stays refused; the counter says why (2026-12-31)

Five Act functions of `PtclMng.c` equal the base only when the address
of `MRX1` passes through an integer conversion (the compiler's
loop-invariant pass takes a conversion and never a bare object address;
read in the compiler at 0x4d5320 by worker P35). The base has no
integer use of that address: its one use per function is the second
argument of a rotation call. About 80 constructs were compiled under
both builds; none that matches is attested. Ruling: the cast is not
adopted. The reason is in the symbol counter: over the three intervals
that hold these functions the base counts 1611 / 201 / 2546 and our
text 1500 / 194 / 2303 at best, so some 360 units of the developer's
text that leave no bytes are missing from this file. The construct that
carries the conversion is to be looked for in that missing text (the
same witness that found the sound author's debug message), not chosen
among spellings. The file stays held until its intervals are solved.
> Superseded 2026-12-31 by "PtclMng.c: the early address, widened", for "an integer conversion" as the only text, and by "PtclMng.c landed", for the refusal and the hold.

### Alignment written on a type's typedef (2026-12-31)

An alignment attribute after a typedef's name also aligns file-scope
pointers to that type and arrays of them (compiled, P35). `MDLMNG` in
`Model.h` carries `aligned(16)` on that evidence: both file-scope
pointers to the record stand on 16 in all five images. The same
pattern hides behind gap stubs elsewhere (`s_pSfxMng` on 64,
`g_pSndMng` on 16, `StmThreadBuf` on 64): a `gap_*.stubbss` entry with
no symbol before the next object marks a declaration whose alignment
the source does not yet state.

### The sound files landed on the debug message; what the audit must recheck (2026-12-31)

`Snd.c`, `SndSq.c` and `SndVoice.c` landed with the author's
compiled-out message (`DEBUG_PRINT()`, now in `Snd.h`) and a derived
check macro `SND_CHECK` (a `do { } while (0)` that tests, reports in a
debug build and returns). The wrapper is attested by a `.line` row at
the alignment nop that a plain `if` does not give; every counter
interval of the three files equals the base's (713, 3, 69). Fitted and
not attested, for F21: the body of `SND_CHECK` (four messages; other
bodies tie), the count of thirteen messages in
`_TransBankData_EE2SPU` (fitted to the inliner's units and the
counter), one `else` message in `SndVoice.c`, and `s_aFadeInfo`'s
alignment (64; 128 fits all five images too).

### PtclMng.c: the early address, widened (2026-12-31)

Correction to the record above: an integer conversion is not the only
text that forms `MRX1`'s address before the loop. An address plus an
offset the optimiser reduces to zero does too (`&MRX1[i][j]`,
`(char *)MRX1 + i * 16` with the index zero; equal in aug2 and PAL on
the functions tested, worker P36). None is attested yet. Of the 775
counter units the held text lacked, 356 were helper placement (derived
helpers stood above the first anchor) and the rest is still missing
text; the file stays held.
> Superseded 2026-12-31 by "PtclMng.c landed".

### VU1 microprograms are source (2026-12-31)

`docs/LEGAL.md` listed VU microcode among content tables while naming
ICO's line as its rule; ICO assembles its five VU1 microprograms from
tracked DVP assembler sources (`/primary/dev/ico/docs/MATCH_VU.md`).
The two disagreed, and the heuristic decides: the 20 `Vu1Prog*`
programs (32848 bytes of `.vutext`, the largest range not from source)
are programs the developers wrote, in assembler (D6: assembly is their
native form; the base's labels name the `.GSP` sources under
`C:\cs4\Seimei\vu1\`). They are reconstructed from the bytes as
assembler sources under a prefix of their own and assembled at build
time, as in ICO. LEGAL.md is corrected to say so.

### The movie message library was built with a later CodeWarrior (2026-12-31)

(The row is now the one of all of `src/`: "The audit's first pass", 5.)

`src/fslib/fsmmo/` (FromSoftware's prebuilt movie message and font
library; no `.debug`, unlike the game's files) has a flags row of its
own with the compiler word `mwcc52` (3.0b52-030722) and the game's
flags. Evidence (worker P30; the gate passes with it): 40 functions of
`fsmmo.c`, `MmoFsFont.c` and `MmoFsCConv.c` are equal under 3.0b50 and
3.0b52, and four of them (`MmoFontInitTable`, `fsmmo_DrawSprite`, both
`MmoFsCConv.c` functions) are not under the game's 3.0b38. The two later
builds give the same bytes for the whole library; b52 is named because
the PAL game shows the company had it. This is a per-prefix compiler,
which the rules allow, for a product built apart from the game. For
F21: recheck the four under 3.0b38 with other text before the row is
final, and b50 against b52 when `MmoFsFontDraw.c` lands.
The movie player `src/fslib/fsmpg/` is prebuilt too and the game's row
gives its bytes; `mpgCallback.c` is its own file (mpg.o calls its
functions where the automatic inliner would have expanded them).

### Three one-function holds: what the compiler says, and one refusal (2026-12-31)

Read in `mwccps2.exe` 3.0b38 by worker P39 (addresses are the
compiler's):
- `FontReplaceUnicode`: the allocator colours by cost over degree
  (0x4c4060, 0x516530); a block's weight is set by its first statement
  (0x4361f0) and a loop's exit label keeps the loop's weight. With the
  `vsprintf` block's weight forced to 1 in the compiler's memory the
  held text is equal in all 29 words. So the developer's text has, on
  free lines 177 to 179, a statement outside the loop followed by a
  block boundary that leaves no instructions. Its spelling is not found.
- `IopToEeRpcDispatch`: the differing word is `addu a1,v1,zero`, the
  peephole's fold of an add whose other operand became the zero
  register (0x4bdb80), not a register copy. The text has the buffer
  plus a zero that the optimiser did not fold.
- `__sghMode_OrderPlayerEnd`: equal in all 72 words with a helper
  `int n = spots; switch (n) { case 0: break; } return n;`. Refused as
  written: a function that only returns its argument is a steer. It
  shows the shape of the developer's text (an expanded helper with an
  `int` local and an emptied `switch`); it is adopted only as a real
  helper with a place in the file's free lines and the counter's
  support.
No compiler difference is indicated in any of the three.
> Superseded 2026-12-31 by "FontReplaceUnicode landed", "fslibsd.c landed" and "The prototype has every function from source": all three have landed, the first by another cause than the one above.

### The prebuilt libraries are whole; the allocator's tie-break (2026-12-31)

`fsmpg` and `fsmmo` are landed whole (`audioDec.c`, `disp.c`,
`MmoFsFontDraw.c` last). What settled their register differences was
read in the compiler: virtual registers are numbered parameters first,
then locals in declaration order, then temporaries, and that number
breaks ties between equal spill costs. So declaration order is text
the bytes attest. Accepted as developer text and listed for F21:
`unsigned int *buf = packet;` in `clearGsMem` (a typed copy of a
`void *` parameter, passed to `sceGifPkInit`, which takes that type;
the parameter's `void *` is our derivation, the library has no
`.debug`) and the cursor `uiAddr = uiTbp` in `_TransTexture` (the loop
advances it).

### PtclMng.c: a text without the cast, and what is ruled about it (2026-12-31)

Worker P46 found a text with no integer conversion that is equal in all
63 functions in aug2 and PAL, with equal `.debug` locals and clean line
verdicts: the five Act functions set a pointer in the `for`
initialiser from an expanded getter (`for (ii = 0, p_unit =
UnitMatrix(); ...)`), and four of them have an emptied `switch` in the
loop. Witnesses: the base's `.line` rows put the address instructions
on the `for` line (a declaration would not); the base lists no such
local, and a local is unlisted only when it takes the result of an
expanded helper that has a local of its own and the loop holds a
surviving `switch`; `ActDefault` has a live `switch` at exactly the
place where the other four have free lines (2316-2324, 4217-4226,
3778-3783).
Rulings: (1) the emptied `switch` in the four is ruling 5's case with
its place attested: they are copies of `ActDefault`'s loop with the
cases emptied; it is written with `ActDefault`'s selector and labels as
far as the free lines hold them. (2) The getter is adopted in the
simplest body that keeps the local unlisted; if that needs a local
inside the getter, the mechanism is the evidence that the developer's
helper had one, and the body is listed for F21 as derived. (3) The
integer cast stays refused. Counter intervals still short are audit
items, not a bar.
> Superseded 2026-12-31 by the next record for (1), and by "PtclMng.c landed" for (2) and (3).

### PtclMng.c: ruling (1) of the record above is withdrawn (2026-12-31)

The emptied `switch` cannot be `ActDefault`'s: its selector
(`p_fix_param->anim_type`) does not exist in three of the four
functions' parameter records and is already switched on in the fourth
(worker P47, from `.debug`). Any selector and any label count give the
same bytes, and `ActSprite2`, which needs no switch, has the same free
lines. So the free lines do not attest a switch, the selector would be
invented, and the getter's local rests on the mechanism alone: the
cast-free text is a diagnostic, not the developer's text. The file
stays held. What the diagnostic does establish: the base's temporary is
set on the `for` line, is numbered after the loop body's locals, and is
not a listed local.
> Superseded 2026-12-31 by "PtclMng.c landed", for the hold.

### FontReplaceUnicode landed; correction to "Three one-function holds" (2026-12-31)

The cause was not a statement on free lines 177 to 179. A conditional
inside the loop whose two arms compile to the same code makes 3.0b38
set every statement weight to 1 (which gives the tie and s6) and
3.0b52 not (which gives PAL's s2). The text adopted is the argument
skip by length modifier in the integer cases
(`if (formatType & 2) va_arg(vaList, unsigned long); else
va_arg(vaList, unsigned int);`): the same test the function uses in its
`c` and `s` cases, and it fills base lines 136 to 139 exactly. Equal in
aug2 and in PAL under its build. For F21: the bytes do not choose the
wording (80 variants tie).
> Superseded 2026-12-31 by "The audit's first pass", 3: the test stands in the `'u'` case alone.
Still held: `IopToEeRpcDispatch` (no text gives the `addu` with zero)
and `__sghMode_OrderPlayerEnd` (equal only with a codeless nest after
the last `return`, on free lines 390 to 405, whose content nothing
attests).
> Superseded 2026-12-31 by "fslibsd.c landed" and "The prototype has every function from source".

### PtclMng.c: the hoisted address, by the exception bar (2026-12-31)

Read in the compiler by worker P48 (3.0b38, same code in 3.0b52): the
temporary in the five Act functions is created by
`IRO_MoveInvariantExpressions` (0x52afd0) through the filter at
0x4d5320. A leaf object never passes (hook 0x43b990 returns 0); a load
of a `const` pointer stays a load; the front end rejects every implicit
pointer-to-integer conversion; literal, enumerator, `sizeof`,
`offsetof` and `const` zeros are folded before the pass. Two other
passes that move an address are excluded by these loops' shape (the
assignment pass needs the loop test copied; the machine-code pass gives
up on loops with calls). So the developer's text holds an explicit
integer conversion of the address, or a variable zero offset (two of
them), or the getter form with an invented switch. The conversion is
the smallest and the only one that needs no invented variable.
Ruling: the same bar as the `inline` keyword. The conversion is
accepted in `PtclMng.c` once the proof is complete (the four passes
not yet read: `OptimizeNonRegAccesses` 0x537810, `CommonSubs`
0x531d10, strength reduction 0x539a90, `SplitLifetimes` 0x533220) and
written down with a rerunnable driver; it is an exception with rows in
`tools/dev_native_allow.txt`, at the five uses only, and F21 audits it
as a crutch. Its spelling is not attested and is listed as derived.

### fslibsd.c landed: `volatile` leaves no record but leaves bytes (2026-12-31)

`IopToEeRpcDispatch`'s `addu a1,v1,zero` comes from `g_ucErrBuf` being
`volatile`: the compiler folds `x + 0` (0x51ac0a) only when neither
operand names a volatile object (0x4fc0a0); `.debug` does not record
the qualifier. A second witness was used for the first time: the
library's IOP half (`FSSD.IRX` on the disc) is not stripped, and its
`EeToIopRpcDispatch` is this function's twin (if/else on the module
number; the copy helper's name `MemCopy`). Names read there are facts
from the user's disc like the prototype's symbol table: they inform
the source and the module is never tracked. Rule of thumb recorded:
where an address plus zero survives in the bytes, look for a volatile
object. `__sghMode_OrderPlayerEnd` stays held: all five images have
the same 72 words, so history gives no tail.
> Superseded 2026-12-31 by "The prototype has every function from source", for the hold.

### PtclMng.c landed: derived text inside a proven class (2026-12-31)

The proof closed with one addition (worker P50; `docs/PTCLMNG_PROOF.md`,
`tools/proof/ptclmng_proof.py`): the four unread passes cannot make the
temporary from plain text, `volatile` is refuted (the plain uses stop
compiling; with a cast the address stays in place; `ActSprite2` passes
the same matrix to the same function in place), and a fifth pass,
scalarisation (0x526840), gives a fourth cast-free kind: a one-member
struct local set in the `for`. So the developer's text is of one of
four kinds, all of which compile to the image and none of which the
image attests: an integer conversion at the argument, two variable
zero indices, a scalarised struct, a getter with a local plus a
`switch`. The literal bar "nothing else at all" is therefore NOT met,
and this is not an exception of the `inline` kind. It is landed as
derived text, like the other bytes-less choices made today: the kind
is proven to be one of four, and the smallest member that adds no
name, type or variable is written, `(sceVu0FVECTOR *)(int)MRX1` at the
five uses. F21 audits it as a crutch and reruns the driver. Also for
F21: eight of the file's ten counter intervals are short (+82 +47 +3
+124 +3 +47 +1 +25), so text that leaves no bytes is still missing
there, and the truth about these five uses may lie in it.

### The prototype has every function from source; sghMode.c is derived text (2026-12-31)

`sghMode.c` landed, and with it 3853 of 3853 functions and a link with
no stubs. Its last function, `__sghMode_OrderPlayerEnd`, is equal with
a dead `switch` behind the last `return`
(`docs/SGHMODE_PROOF.md`, `tools/proof/sghmode_proof.py`): read in the
compiler (worker P53), the base needs the widened `spots1` as a
variable, which `CommonSubs` (0x531d10) creates when `spots1` is read
again behind the test, and a dead decision survives the clean-up only
through a hole in label chaining (0x525f40). Sixteen kinds of text
were compiled under both builds; two fit and the image attests
neither: the dead `switch` (chosen: it uses only the function's own
names, on lines 390 to 405 that the base leaves free) and an emptied
`switch` plus a helper that returns its argument (larger; refused).
Like `PtclMng.c`'s conversion this is derived text inside a proven
class, not the developer's attested text, and F21 audits it as a
crutch.

### The command file is tracked (2026-12-31)

With no stub left the link reads nothing from the base. `tools/gen_link.py` is
gone; `mwldps2` links the objects in the order of `config/link_order.aug2.txt`
with `config/link.aug2.lcf`, which has the structure of Metrowerks'
`LinkSegment_PS2.lcf` (cited under "`bottomup` and the link alignments") with a
wildcard for every kind of section. `gate-all` passes.

- What went, each without effect on the segment: `FORCE_ACTIVE`, the lists of
  objects, the claimed ranges and `config/symbol_addrs.aug2.txt`. A claim said
  where a source's section lands. Now the link says it: its map gives every
  object's sections, `tools/progress.py` and the gate's messages read it
  (`tools/kuon_elf.py`), the gate compares every byte, and `gen_ninja.py`
  refuses a source the link order does not list. ICO's finished tree has the
  same two files and no list of ranges.
- `KEEP_SECTION { .vutext, .vudata, .vubss }` stays. It is in Metrowerks' file,
  it changes no byte of the segment, and the base's symbol table attests
  it: the table's 301 section symbols come out only with `.vubss` kept;
  without it `.vubss` is missing.
- `-keeplocal off` left the command line. It empties the symbol table and drops
  `.relmain`; the base has both. The stripped targets need it (D2).
- Each line of the file taken out alone, segment and symbol table compared:
  the image needs the constants, the wildcards of the kinds that have
  input, every symbol, the `ALIGN` lines after crt0 and before `.vutext`,
  `.data`, `.rdata`, `.sbss`, `.bss` and `.vubss`, the `ALIGNALL(0x4)` before
  `.sdata` and the word with the segment's address. The rest shows no effect
  here: the kinds without input (`.vudata`, `.rdata`, `.init`, `.ctor`,
  `.vtables`, `.scommon`, `SCOMMON`, `.common`, `LITERAL`), an `ALIGNALL` that
  repeats the one in force or that the objects' own alignment covers, an `ALIGN`
  that falls on an aligned address, the two zero words after `.text`. They are
  written because they are in Metrowerks' file, and are inferred.
- `-nostdlib` changes no byte either; it only stops the linker from asking for
  its own library path. `-main _start` is needed (the default is `__start`).
- The order is one order for every kind of section. Six files without code
  stand where their data does.

### The whole file against the base (2026-12-31)

`tools/check_elf.py --report [ELF]` prints the comparison. "As built" is the
tree's build; "with debug" is a scratch build of the same sources with
`-g -pragma "cats off"` added to the two CodeWarrior C rows and `-g` to the
linker, which passes the gate's comparison too.

| part | as built | with debug |
|---|---|---|
| ELF header | section count and table offset differ | table offset differs |
| program headers | equal | equal |
| `main` (the loaded segment), `heap`, `.comment` | equal | equal |
| `.shstrtab` | `.debug` and `.line` missing, `.mwcats` too many | equal |
| `.symtab` | 7049 symbols, want 7052; 7014 equal but for the compiler's numbers in local names | the same |
| `.strtab` | 96463 bytes, want 97142 | the same |
| `.relmain` | 45770 relocations as in the base; equal in offset, type and address | the same |
| `.debug` | absent | 3452381 bytes, want 3077898 |
| `.line` | absent | 692910 bytes, want 616404 |
| `.mwcats` | in ours, not in the base | absent |
| `.reginfo` | FPU mask 07ffffff, want ffffffff | the same |

What a whole-file gate needs:

- **`-g` on the game's row.** It breaks nothing now. With it every allocated
  section of the 231 CodeWarrior objects is what it is without. The 4 bytes of
  `.sbss` recorded under "Each element of the game row" are `Draw.c`'s `RegsNum`
  (F19), a static nothing uses. They are in the object with and without `-g`,
  and the linker strips them in both. The refusal came from `gen_link.py`, which
  took a relocation from `.debug` for a use. F19's variables are no obstacle to
  the flag.
- **`cats off`.** The compiler writes a `.mwcats` section per function by
  default, with or without `-g`; the base has none. `#pragma cats off` gives
  that and changes no allocated byte. A setting for the whole row, inferred.
- **No debug information for the libraries.** Ours describes 232 files, the base
  209, in the same order. The 23 too many are the 22 of `src/fslib/` and
  `crt0.s`.
- **The developer's paths**: `C:\cs4\Seimei\...` in `.debug`, where the
  compiler writes the path the file has here.
- **Lines**: of the base's 2653 line tables 3 are equal and 743 more up to one
  offset for the function. The rest differ in line breaks or text (`tools/build.sh
  lines`).
- **The compiler's numbers**: 1075 local names differ only in them
  (`tools/build.sh counters`).
- **35 symbols**: 5 functions of libgraph and libmpeg and 18 variables of
  the game and its library that are static in the base and global here; three
  libcdvd buffers and three libdma tables declared larger than the base has
  them; `init_mp3`, a static inside a function there; `_sprtagdata`; three
  libkernl handlers without type and size; a 2-byte constant that is 4 bytes
  here. The base has three `$L` labels more. The report lists them.
- **`.reginfo`**: the linker joins the masks of every input object, a stripped one
  included, and an archive member that nothing calls too (tested with an object
  that uses f31: the segment stays equal, the mask gets the bit). CodeWarrior's
  objects carry no masks. Of ours only `libvu0.c` sets FPU bits, 07ffffff, under
  each of the three ee-gcc assemblers used here, so no flag of ours is the
  cause, and every linker build gives the same. All five images have ffffffff.
  Inference: the developer's link was given a library member that uses f27 to
  f31 and stripped it. Which one is unknown.

The rows of `config/flags.aug2.txt` are unchanged; `-g` and `cats off` are for
F17.
> Superseded 2026-12-31 by "Rulings on the whole file", "Layout follows the base's line rows" and "The FPU mask names libgcc's `_eh.o`": both flags are on the row, all 2653 line tables and `.reginfo` are equal, and `docs/aug2/WHOLE_FILE.md` is the state.

### Rulings on the whole file (2026-12-31)

The end state for `aug2` is a gate on the whole file, as on the retail
branch; until the parts below are equal the gate stays the loaded
segment and `tools/build.sh report` (`docs/aug2/WHOLE_FILE.md`) is the
measure. The developer's debug flag is on the game's row and the
objects are compiled under the developer's paths (worker P58: the
base's `.debug` names 209 sources under `C:\cs4\Seimei`, ours the same
209 in the same order; no allocated section of any object changed).
1. `_sprtagdata` in `src/sce/libmpeg/mpc.c`: the attribute
   `section(".bss"), aligned(64)` gives the symbol the base's type and
   size. It is SDK text under `src/sce/` (D6 allows what the SDK's own
   source had, with a row); accepted with an allow row naming the
   symbol's type and size in the base as evidence.
2. `setjmp` on the register mask alone: not added. Five bits of
   `.reginfo` say that some linked and stripped member uses f27 to
   f31; they do not say which. It stays a named open difference in the
   report.
   > Superseded 2026-12-31 by "libgcc's `_eh.o` lands from GCC's text": `.reginfo` is equal.
3. Type records are a witness for declarations: one array type per
   spelled-out `float x[4]` against one per typedef says which
   spelling the developer used, and a type the base has and ours lacks
   names a declaration the file is missing. Declarations follow the
   base's `.debug` in both.

### Link-removed functions: only what a witness fixes (2026-12-31)

Ruling 3 is restated after the finishing passes began writing removed
functions with bodies modelled on siblings (for example a 72-line
`DrawMapEvent` in `Map.c`). A function the link removed is written
with exactly what witnesses fix: its place (variable order, free
lines), the file variables only it used, the local arrays and types
the base's `.debug` shows without an owner, and a name (attested or
derived). Statements beyond those are not the developer's text and are
not written to bring a counter interval closer: a short interval is
recorded, not filled. Bodies already landed that go beyond their
witnesses are trimmed to this in the audit (F21); the comment on each
says what attests it.

Amendment, same day (worker P62's measurement): mwccps2 lists neither
an unused local nor its type in `.debug`. So an array or record type
the base lists without an owner proves that the removed function USED
a local of that type, and a file variable's place in the unit's list
proves a use at that place. The minimum is therefore one use per
attested item, in the simplest statement that makes our `.debug` list
it as the base does; the form of that statement is derived and the
comment says so. A bare declaration reproduces no witness and is an
orphan local: not kept.

### Layout follows the base's line rows; counters stay a measure (2026-12-31)

1. Layout. A `.line` table gives the line of the developer's file each
   statement stood on. The source's layout follows it: each function
   and statement on the base's line, blank lines where the developer's
   file had text we cannot know (no invented comments), line breaks
   where the rows prove them. Only whitespace moves. Where the
   formatter's rules and the rows disagree, the rows win (worker P68
   builds the tool and the format check).
2. Counters. The numbers in compiler-made symbol names (1076 symbols
   differ only in that number, `docs/aug2/WHOLE_FILE.md`) count
   statements and declarations that leave no bytes. After the
   link-removed functions were cut to what witnesses fix, the game's
   files keep intervals below the base (worker reports P62, P63, P64,
   P66: e.g. `Map.c` 205, `Anim.c` 316, `Dizzy.c` 217). Text is not
   written to fill them. So `.symtab` cannot become equal by attested
   text alone, and the whole-file gate on `aug2` is bounded by that:
   the gate covers every part that attested text makes equal, and the
   report names the rest with its cause. An interval closes only when
   a witness for the missing text is found (another image's bytes, a
   type, a variable, a row).

### Rta.c: two helpers stay typed and open (2026-12-31)

Worker P70 measured what a helper leaves in `.debug`: a `static`
helper lists the types of its parameters and locals even when every
call is expanded, an `inline` one lists none, a cast alone lists
none; line rows do not separate a macro from an expanded function.
`SetMdlObjWMat` and `GetWindVec` need a pointer local for the bytes.
Typed (`struct _mdlmng *`, `BLAST_MNG *`), ours lists 7 records and
8 arrays the base lacks; `inline` on the two, or an untyped local,
gives the base's `.debug` in full. Ruling: the typed local stays (the
sibling `GetMdlObjWMat` in `rta_util.c` has exactly that local), the
keyword is not added because a spelling without it reaches the base
(the bar of `docs/INLINE_PROOF.md` is not met), and the untyped local
is not written because nothing attests it and its only effect is on
`.debug`. The surplus types are a named open difference of `Rta.c`.
> Superseded 2027-01-02 by "`SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd `inline` definitions": both have the keyword, and the difference is closed.

### `GetAlpha` is the 30th `inline` definition (2026-12-31)

`GetAlpha` (`SfxDraw.c`, derived name) holds the author's message macro
with its 256-byte buffer: the bytes of its two users show the buffer.
The base's `.debug` lists one `char[256]` in the file where a plain
`static` function gives two, and lists no such local in the users, so
it was neither a plain function nor a macro. Worker P75 compiled 27
other spellings (plain, global, macro, written out, other buffers);
25 break bytes, types or locals. The two that equal the base are
`static inline` and a plain `static` between `#pragma sym off` and
`on`; no pragma is attested anywhere in the game and a pragma that
only steers debug output is refused by the rule. `inline` alone adds
two `@STRING@GetAlpha__FUi` symbols the base lacks, so it is `static
inline`. The bar of `docs/INLINE_PROOF.md` is met (case E; the
`minimal` table reports 30 of 30 needed) and the row is in
`tools/dev_native_allow.txt`. The evidence is one witness, which F21
rechecks. `SndVoice.c`'s derived `else` message, named in the records
above, was removed by worker P74 and is no longer in the tree.

### `usa` on `main`, from the shared sources (2026-12-31)

`VERSION=usa tools/build.sh gate` gives the retail file's SHA-1 from `main`'s
sources. What was settled on the way:

- **Blocks are taken out before the compiler.** `aug2`'s lines are a witness
  (`.line`), so a block for `usa` may not move them. Each target is compiled
  from its own text in `build/<slug>/tree/` (`tools/version_text.py`); `aug2`'s
  whole file is the same, byte for byte, with and without that step. The blocks
  are written as in ICO, whose compiler gets them as they are, with
  `-DVERSION_<SLUG>`. Measured here for `aug2` with plain blocks and
  `-d VERSION_AUG2`: every allocated section is equal, and 3944 of the 4318
  `.line` rows of the five sources with blocks move, in 354 of their 405
  functions (`Main.c` 17 of 17, `Blast.c` 3 of 5, `KuonMenu.c` 26 of 36,
  `MenuTD.c` 5 of 18, `menu_util.c` 303 of 329, there by up to 289 lines). A
  `#line` with a number behind each directive moves none, but writes the
  numbers of `aug2`'s lines into the sources, to be redone at every edit; not taken.
- **The game's row on `usa` is `aug2`'s** without `-g`, which the stripped ELF
  cannot show. This replaces `-O4,p -str readonly`, which D1 and D8 record for
  branch `usa`. Measured on the whole link, one setting taken out of the two
  3.0b38 and 3.0b52 rows at a time; "functions" are those of 3852 that no longer
  equal the base's with address and constant fields masked:

  | left out | gate | functions |
  |---|---|---:|
  | nothing | OK | 0 |
  | `-Op` | fails | 1781 |
  | `-opt level=4` | fails | 2892 |
  | `-str readonly` | fails | 59 |
  | `-inline auto,deferred,bottomup` | fails | 604 |
  | `auto` | fails | 586 |
  | `deferred` | fails | 248 |
  | `bottomup` | fails | 74 of 3843 |
  | `-enum min` | fails | 166 |
  | `-pragma "cats off"` | OK | 0 |
  | (`-g` added to the game) | OK | 0 |

  So `cats off` and `-g` have their evidence in `aug2` alone. Other builds of the
  compiler were not tried again on the whole link; the two tables of
  `docs/TARGETS.md` have them.
- **The compiler's process** is as "The developer's compiler process" says:
  nothing before the game, `sghKoma.c` once more at its end. Without the second
  one function differs, `__sghKoma_AnimeMove`: measured with the
  209 files given once each, in link order, to one new compiler. For `aug2` the
  same run leaves four unlike (`SetScreenPointLight`, `KnMenuModelMng_Draw`,
  `MenuItemMng_Update`, `__sghKoma_AnimeMove`). That a file is given to the
  compiler twice is our stand-in for a compiler that stayed loaded between two
  builds. No single build of a project does it, and that the developers' did is
  an inference.
- **The linker's flags** are `-keeplocal off` without `-g`. With `-g`, or with
  neither, the segment's functions are equal and the file has 1985284 or
  1985268 bytes for 1409200: the symbols are in it.
- **One stub**: the register masks of `.reginfo`, whose cause is unknown on
  both targets ("Rulings on the whole file", 2). `aug2`'s gate does not see them;
  a gate on the whole file does. The stub is a row of `config/stubs.usa.txt`, the
  gate's line names it, and `tools/gen_stubs.py` refuses any for `aug2`.
  > Superseded 2026-12-31 by "libgcc's `_eh.o` lands from GCC's text": the stub, its file and the tool are gone.
- **The disc check** (`src/sce/ck01/`) is compiled by ee-gcc 2.9 at the end of the link. It
  is kept under `src/sce/` for its compiler; whose code it is, Sony's or the
  publisher's, is unverified.

### `kor` on `main`, from the shared sources (2026-12-31)

`VERSION=kor tools/build.sh gate` gives the Korean file's SHA-1 from `main`'s
sources, by the way "`usa` on `main`" set. What is its own:

- **The game's row is `aug2`'s**, without `-g`, and the build is 3.0b38.
  Measured on the whole link, one setting changed at a time; "functions" are
  those of 3833 paired by name that no longer equal the base's with address and
  constant fields masked:

  | changed | gate | functions |
  |---|---|---:|
  | nothing | OK | 0 |
  | without `-Op` | fails | 1769 |
  | without `-opt level=4` | fails | 2873 |
  | without `-str readonly` | fails | 59 |
  | without `-inline auto,deferred,bottomup` | fails | 599 |
  | without `auto` | fails | 581 |
  | without `deferred` | fails | 244 |
  | without `bottomup` | fails | 74 of 3824 |
  | without `-enum min` | fails | 164 |
  | without `-pragma "cats off"` | OK | 0 |
  | `-g` added to the game | OK | 0 |
  | the game with 3.0b52 | fails | 126 |
  | `src/fslib/fsmmo/` with 3.0b38 | fails | 10 |

  So `cats off` and `-g` have their evidence in `aug2` alone, here too.
- **The compiler's process** is `aug2`'s, as "The developer's compiler process"
  derived: `compiled_before` `sghKoma.c`. One new process leaves four functions
  unlike, `usa`'s way (`sghKoma.c` again at the end) three.
- **The linker** has `usa`'s `-keeplocal off`; with `-g`, or with neither, the
  file has 1977308 or 1977292 bytes for 1404592.
- **One stub**, `usa`'s: the register masks of `.reginfo`
  (`config/stubs.kor.txt`).
  > Superseded 2026-12-31 by "libgcc's `_eh.o` lands from GCC's text": the stub is gone.
- **Four content tables have other values** than `aug2`'s, and one another
  length. `tools/gen_data_inc.py` finds a table by its contents in `aug2`; it
  now also takes one whose neighbours on both sides moved by the same distance,
  and two columns say the rest: `count=` and `place=`
  (`config/data.kor.txt`). The gate proves the places.
- **`CursorInfo` is a row of `config/data.kor.txt`.** `Title.c` types this small
  table for the other two. With `kor`'s rows typed beside them
  `tools/check_content.py` counts 56 numbers for one name (its limit is 48, and
  each target alone is under it) and refuses. Its two ways out are a row in
  `tools/content_allow.txt` and the values from the ELF; the second needs no
  exception and was taken for `kor`. Open for a ruling: to type it, by an
  exception or by counting each target's text.
  > Superseded 2026-12-31 by "`jpn` on `main`, held by one function", for the counting: `tools/check_content.py` counts each target's text by itself. The rows of `kor` and `jpn` are gone and `Title.c` types the table for each target.
- **A block is where the text differs.** The bit order of `PADBIT` is one block
  in `Pad.h` for the 60 functions it changes. No block names two targets: where
  `usa` has another text than `aug2`, `kor` has `aug2`'s.
- **Removed functions keep `aug2`'s text.** `FontPrint` and `FontGetSize`
  (`Font.c`) are in no image; their `char[768]` is `aug2`'s debug information's.
  Whether they had 512 in `kor`, as the two that are left, nothing shows.

### `pal` on `main`, from the shared sources (2026-12-31)

`VERSION=pal tools/build.sh gate` gives the European file's SHA-1 from `main`'s
sources, by the way "`usa` on `main`" set. What is its own:

- **The game's compiler is 3.0b52**, with `aug2`'s row without `-g`. Measured on
  the whole link, one setting changed at a time; "functions" are those of 3861
  paired by name that no longer equal the base's with address and constant fields
  masked:

  | changed | gate | functions |
  |---|---|---:|
  | nothing | OK | 0 |
  | without `-Op` | fails | 1790 |
  | without `-opt level=4` | fails | 2108 of 3067 |
  | without `-str readonly` | fails | 60 |
  | without `-inline auto,deferred,bottomup` | fails | 605 |
  | without `auto` | fails | 587 |
  | without `deferred` | fails | 251 |
  | without `bottomup` | fails | 74 of 3852 |
  | without `-enum min` | fails | 166 |
  | without `-pragma "cats off"` | OK | 0 |
  | `-g` added to the game | OK | 0 |
  | compiler and linker 3.0b38 | fails | 136 |
  | compiler and linker 3.0b50 | fails | 2 |
  | the linker alone 3.0b38 | OK | 0 |
  | `src/fslib/fsmmo/` with 3.0b38 | fails | 12 |

  So `cats off` and `-g` have their evidence in `aug2` alone, here too, and
  nothing tells the linker's build. The two functions that tell 3.0b52 from
  3.0b50 are `MyActCrouch` and `FontReplaceUnicode`. Two of the 12 of the last
  row are those of `tlbtrap.s`, by an address the linker places.
- **The compiler's process** is `aug2`'s, as "The developer's compiler process"
  derived: `compiled_before` `sghKoma.c`. One new process leaves four functions
  unlike, `usa`'s way (`sghKoma.c` again at the end) three.
- **The linker** has `usa`'s `-keeplocal off`; with `-g`, or with neither, the
  file has 2021060 or 2021044 bytes for 1434928.
- **The second build corrected shared text.** Several texts of one meaning give
  `aug2` its bytes under 3.0b38, and only one of them gives `pal` its own under
  3.0b52. That one stands now for every target: loops that run up, where the
  text ran down or was a chain of stores (3.0b38 turns the loop round, 3.0b52
  does not); `*p++ =` for a packet's words, where the text had indices; a
  pointer's step in the head of its loop. 13 files changed (commit "Shared text
  corrected by a second compiler build"). `aug2`'s line rows and debug
  information are as they were (`docs/aug2/WHOLE_FILE.md`).
- **`ChangeAnimParam` and `GetAnimParam` (`Anim.c`) have blocks and equal
  meaning.** `pal`'s text gives `aug2` its bytes as well, but with it `aug2`'s
  `.debug` lists names the base's has not. So the two texts were different.
- **Blocks that name two targets.** Where `usa` differs from `aug2`, `pal` has
  `usa`'s text, and the block names both.
- **The save's name is a macro**, `SAVE_NAME` (name derived), in place of the
  directory typed at 13 places. With three discs the literals would be three
  arms at each.
- **Three tables are found by address.** `MGInitTexInfo.a_table`, its German
  sister and `TexPosInfo` have values of their own and nothing in the ELF names
  them: `at=` in `config/data.pal.txt`, for a stripped target's C source only.
- **Two rows of `tools/content_allow.txt`** are the movie file names of
  `Movie.c`, 24 and 30 strings: the program's own table by display, voice and
  language, with no content in it.

### `jpn` on `main`, held by one function (2026-12-31)

> The hold ended the same day: "`RhrCheckHitParam` is the 31st `inline` definition"
> below. `jpn` is a configured target. What follows is the record of the search.

The Japanese ELF's text and configuration are in the shared tree, in the way
"`usa` on `main`" set. Of its 3842 functions one is not matched: `RhrCheckHit`
(`Rta.c`, 0x169940). So `jpn` is not a configured target: `held` in
`tools/kuon_version.py` keeps it out of `gate-all`, and the checks of the version
blocks and the link orders still cover it. `VERSION=jpn tools/build.sh gate`
builds it and fails. When the function is solved, that line goes, nothing else.

**Nothing else is open.** With prototypes of `GetMdlObjWMat` and `GetDist_`
inside the helper that calls them, the two calls stand, and the gate said
`OK [jpn] ... SHA-1 da035f4d0075fa441ebb2a202e1d7785f40b5769`. That is a
measurement, not the text: the ruling of the same day calls it a declaration
trick, and it is not in the tree.

**What is known of it.** The disc's `RhrCheckHit` has 668 bytes, `aug2`'s word for
word but for 15 address fields; `GetDist_` (72) and `GetMdlObjWMat` (68) are
`aug2`'s without a difference. In `aug2` the two are external functions of other
files (`util.c`, `rta_util.c`), so they are calls everywhere. In `jpn` they stand
behind `RhrCheckHit` in `Rta.o`, `RtaMngUpdate_CalcRta` and `RtaMngSetMat` have
them expanded, and `RhrCheckHit` alone calls them, once each (0x169a94,
0x169af0). Our text gives 348 bytes: the two are expanded into
`RhrCheckHitSphere`, and `RhrCheckHitParam` becomes a function.

**What was tried**, each compiled and compared; "no change" is the 348 bytes:

| the ruling's point | form | result |
|---|---|---|
| (a) depth | 1, 2, 3, 4, 6, 8 static functions between `RhrCheckHitParam` and `RhrCheckHitSphere` | no change |
| | 1 to 4 between `RhrCheckHit` and `RhrCheckHitParam` | no change |
| | 1, 2, 3, 5 between `RhrCheckHitSphere` and the two | no change |
| | the text of one, two or all three helpers in `RhrCheckHit` itself | 788 bytes, both expanded |
| (b) budget | the bytes of the two and of `RhrCheckHit` against `aug2`'s | no difference that could be other text |
| | 6 to 200 empty statements in the ground or the block helper or in `RhrCheckHit` | no change |
| | the same in `RhrCheckHitSphere` | 516 bytes, both still expanded |
| | the same, 12, in the two themselves | `RhrCheckHit` equal, `RtaMngSetMat` and `RtaMngUpdate_CalcRta` no longer |
| (c) order, place | 12 orders of the six functions; the two at the top of the file, as from a header, or at its end; the sphere helper, the two, or all behind `RhrCheckHit` | no change |
| | the helpers static or not, in all 8 combinations; the two static, not static, `inline` | no change |
| | the two declared again at file scope, with `extern`, without parameter types | no change |
| | the call's place in the statement (in the `if`, behind a comma, through a pointer) | no change |
| | `RhrCheckHit` in a source of its own | refuted: `Rta_BndReadEndCallBack` stands before it, and its strings behind `Rta.c`'s first one |
| (d) process | `Rta.c` in `jpn`'s link order and in `aug2`'s | no change |
| flags | `level=2` for `bottomup` | equal, but 10 functions of `Anim.c` and 7 of `Map.c` are not |
| | `level=3`, `4`, `8`; `auto,deferred`, `level=1`, `all` | 788; 436 |
| compiler | 3.0b52 for 3.0b38 | not equal either |

No plain text that was tried keeps the two calls. The compiler's code says why,
and names the text that does.

**How this compiler expands, bottom-up** (`mwccps2.exe` 3.0b38; addresses in its
disassembly). Bodies are kept as they were parsed and nothing is expanded in them.
A function is then written in up to eight passes over its statements (0x468f00 to
0x468fc3); an expansion made in one pass has its own calls looked at in the next.
At a call, 0x467700 answers yes or no:

1. The callee must have the keyword's bit 0x10 or the mark 0x800 (at most 15
   statements), and a kept body. All of this belongs to the declared object, not to the call.
2. Its size is counted (0x467450): its nodes, plus in full those of every callee
   below it that could be expanded. Over 256 (`inline_max_size`) the answer is no.
   A callee deeper than the passes that are left counts as over.
3. One exception (0x4677ad to 0x4677be): in the last pass a function with the
   **keyword**, not one with the mark, is taken whatever its size.

So a marked function goes in with everything below it or not at all: if the whole
is small enough each level goes in one pass after the other, and if not it is
refused in the first pass and in each later one, where the count is never smaller.
That is the 348 bytes: the helper is over 256 with the two leaves in it (the count
lies above 300 and at most at 400: `inline_max_size(400)` takes it), and in `aug2`
it is under, because the leaves are external there and count 1. Neither depth, order,
place nor the caller's size enters the answer. "Helper expanded, leaves called"
is what rule 3 gives: taken in the last pass, no pass is left for its calls.

**The text that gives the disc's bytes** is one helper with the whole `switch` in it,
written `static inline`; it was predicted from rule 3 and was equal in the first
compile. A measurement, not in the tree, because the keyword is refused in game
code beyond the ruled definitions (30 then):

| form, `jpn` | `RhrCheckHit` |
|---|---|
| one helper, `static inline` or `inline` | equal, 14 of 14 functions of `Rta.c`; the gate says `OK [jpn]` |
| the same, `static` only | 348 |
| the helper that calls the ground and sphere helpers, keyword on it or on all three | 436, the two helpers stay calls |
| keyword on the ground and sphere helpers only | 348 |
| one helper, `static inline`, rule 3 off: `#pragma inline_bottom_up_once off`, or the branch at 0x4677bc of a copy of the compiler made unconditional | 348 |
| one helper, `static inline`, `inline_max_size(1000)` | 788 |
| no keyword, `inline_depth` 0 to 8; `inline_max_size` 64 to 1000 (11 values), alone and with `inline_max_auto_size(200)` on one helper | 348 or 788, never 668 |
| no keyword, `inline_bottom_up off` with `inline_depth(2)` | equal: the `level=2` of the table above for one file |

A block-scope prototype works by rule 1: it makes another object, without mark
and body, so the call counts 1 and stays. No other declaration that was tried does that.

**The same text in `aug2`.** The loaded segment and all 15 line tables stay equal.
`.debug` is a second witness, by the measure of `docs/INLINE_PROOF.md`: with the
helper's parameter and locals written with their own types (`struct _RHR_PARAM_ST *`,
`RHR_MATRIX`) and the keyword, the unit is the size and has the types of
the tree's text; the same without the keyword adds `_RHR_PARAM_ST`,
`RHR_MATRIX` and their arrays, which the image lacks. The `unsigned char *` and the casts
of the three helpers in the tree are there only to keep those types out.

This was open for a ruling, and is ruled: "`RhrCheckHitParam` is the 31st `inline` definition".

**What is `jpn`'s own:**

- **The game's row is `aug2`'s**, without `-g`, and the build is 3.0b38. One
  setting changed at a time over the game and the libraries this compiler
  built. "Functions" are those of 2878 paired by name whose bytes differ from the
  disc's with relocated fields masked; four more, whose listed size has padding
  in it, are left out:

  | changed | functions |
  |---|---:|
  | nothing | 1 |
  | without `-Op` | 1726 |
  | without `-opt level=4` | 2804 |
  | without `-str readonly` | 60 |
  | without `-inline auto,deferred,bottomup` | 570 |
  | without `auto` | 552 |
  | without `deferred` | 247 |
  | without `bottomup` | 71 |
  | without `-enum min` | 176 |
  | without `-pragma "cats off"` | 1 |
  | `-g` added to the game | 1 |
  | the game with 3.0b52 | 121 |
  | `src/fslib/fsmmo/` with 3.0b38 | 11 |

- **The order of compilation is not the order of the link.** A new process, as
  `usa`'s. `jpn` links `SfxFileIO.c`, whose helper calls leave the compiler's
  counter at 1, before `Title.c`; `SetScreenPointLight` has the registers of a
  counter at 0. In `aug2`'s order `Title.c` comes first, and the function is equal
  (`compiled_in_order_of`).
- **The stack and the heap** are -1 in `crt0`'s words (0x1001b0, 0x1001dc): the
  command file has them as constants.
- **A block can stand in a VU1 program**, `.vsm`: `tools/version_text.py` writes the
  target's text to `build/<slug>/vu/`, where `dvp-as` looks first.
- **`tools/check_content.py` counts each target's text by itself** (ruling of the
  same day). The tables it finds in the other targets are the same five. A row
  of `tools/content_allow.txt` gives each count where targets differ.
- **The proof drivers** (`tools/proof/`) read a source with version blocks as `aug2`'s
  own text of it, since the image they prove against is `aug2`'s.
- **`gen_data_inc.py`** writes a `char *` in an object `at=` names as its string: the
  item list of `ItemMng.c` has such a member.

### `Seimei/` stands at the root (2026-12-31)

`src/Seimei/` is now `Seimei/` (F18). The base's `.debug` names 209 source
files and every one is under `C:\cs4\Seimei\`: `src` with its five
subdirectories, `fslib\lib` and `lib` (`tu_map.txt`, written by
`tools/build.sh debug`); the labels of the VU1 programs name
`C:\cs4\Seimei\vu1\`. So the root of the repository stands for `C:\cs4`, and
`tools/compile_game.py` shows it to the compiler there.

`src/fslib/`, `src/sce/` and `src/include/` stay. No path in the base's
strings lies outside `C:\cs4\Seimei\` (searched for drive letters, `/usr/`
and `../`), so nothing says where the developer kept Sony's files or the five
FromSoftware libraries without debug information (`fscconv`, `fsmfstrm`,
`fsmmo`, `fsmpg`, `fssdivag`). `Seimei/fslib/` is the developer's directory
and holds only `lib`, whose files `.debug` names; putting the five beside it
would claim a place nothing attests. `src/` therefore means: placed by us.

Three `#include` lines cross between the two trees and changed with the move:
`Movie.c`, `VagStm.c` and `fssdivag.c`. Their relative paths are ours, as they
were before; the image records no header path.

### What was left of `.debug`, and the search for the FPU mask (2026-12-31)

1. Function types are records of `.debug` too: the compiler writes one per
   spelling of a pointer to a function. `tools/file_report.py` counts them
   under "types" now. `fslibsd.c` shares one between `s_psrcFunc` and the
   parameter of `fssdRegister` (a typedef); `fslibhit.c` (three) and
   `fslibsdsynth.c` (two) have some that no function left uses, so a removed
   function did. One use for each is written, by the rule of "Link-removed
   functions".
2. `SfxDebug_TmrGraph.c`: a file static with an initialiser is listed as a
   local variable, one without as a global one, and those without come in the
   order code is generated in, last function first. So the two counts have no
   initialiser, and a function that used `s_aCPUCountSum` stood last.
3. `sfx/SfxMatrix.h` (name derived) holds `SFX_ApplyMatrix` and
   `MakeMatrixFromAngPos`. In `SfxCommon.h` each gave `SfxFileIO.c`,
   `SfxPLight.c` and `SfxScriptIF.c` a `float[4]` the base lacks. Of the
   headers the users have in common only `Anim.h` would not contradict the
   type lists, and it has nothing to do with the effects.
   `MakeMatrixFromAngPos` is a function and no macro: with its arguments
   spelled out `P008ActAppear` is two instructions longer and `E032ActAttack`,
   `E034ActAttack` and `E035ActAttack` differ.
4. `Rta.c` alone keeps `.debug` from the base's size. `SetMdlObjWMat`'s typed
   local brings 6 records and 8 arrays, `GetWindVec`'s 1 record. "Rta.c: two
   helpers stay typed and open" stands.
5. `.reginfo`: no source for f27 to f31 is found. Ruled out: a member that is
   linked (no function of the base outside CodeWarrior's objects, which carry
   no masks, names a register above f26; `libvu0.o`, the one object that
   reaches f26, is linked whole), the VU0 macro instructions (the assembler
   counts no `$vf` and no `$vi` as an FPU register), and a trace of the name
   (`.strtab` has no string without a symbol, and no symbol is undefined).
   What fits is an archive member nothing calls: an object that names f27 to
   f31, in an archive or on its own, makes `.reginfo` equal and changes no
   other section (linked both ways). `setjmp` of libc.a is the likely one,
   unverified, and by "Rulings on the whole file", 2, it is not added.
   > Superseded 2026-12-31 by the next record: it is libgcc's `_eh.o`.

### The FPU mask names libgcc's `_eh.o` (2026-12-31)

This replaces the guess at `setjmp` in item 5 above. The `.reginfo` of all five
images has the general mask f7fffffe, the FPU mask ffffffff and zero for the
other coprocessors. Ours lacks f27 to f31 and nothing else.

1. **The linker's rule.** `mwldps2` joins the mask of every member of every
   archive it is given, called or not. Two archives of one-register probe
   members that nothing refers to set exactly their bits, by path and by `-l`,
   with builds 2.4, 3.0b38, b50, b52 and 3.0.1b103.
   A caller adds nothing, no probe leaves a symbol, and only `.reginfo`
   changes. So the bits need no reference from a removed function: they
   follow from which archives were on the command line.
2. **The archive.** The image has 27 members of libgcc.a, in the order of
   GCC's own list (`LIB2FUNCS`, `FPBIT_FUNCS`, `DPBIT_FUNCS` in
   `gcc/Makefile.in`), with those nothing calls left out. The same Makefile
   puts `_eh` (`LIB2FUNCS_EH`) into every libgcc.a.
3. **The member.** `_eh.o` holds `__throw` and `__rethrow`. Both call
   `__builtin_unwind_init`, for which ee-gcc 2.96 saves every register a
   function must preserve, f20 to f31. That part of `libgcc2.c` is under
   `DWARF2_UNWIND_INFO`; this compiler writes `.eh_frame`, so it is on
   (inferred). GCC's public text (gcc-mirror/gcc at 6ead1e9971df, 2.96
   20000731), compiled by our ee-gcc 2.96 with four sets of flags, has the FPU
   mask fff00000 each time.
4. **The link.** With that object, loose or in an archive, and without the
   stub, `usa` has the disc's SHA-1 (`daaee747...`), and `aug2`'s `.reginfo`
   is equal with no other section changed.
5. **Other candidates.** Of newlib 1.10.0's libm and libc 387 C members compile
   with ee-gcc 2.96 and none names a register above f26; 17 did not compile
   here. Of the 33 other parts of `libgcc2.c`, 27 compile and none does; the
   six 64-bit conversions did not, and all but `_fixsfdi` are in the image.
   The rest of `fp-bit.c` and `frame-dwarf2.c` were not compiled.
   `setjmp.S` of the 2.9-ee-991111 toolchain's published newlib
   (`newlib/libc/machine/r5900`, github.com/ethteck/gcc-kh1) saves no FPU
   register. The text of 2.96's is not known. No image holds `setjmp`: the one
   run that saves f20 to f31 is in `DrawSetViewScreenClipMatrix`, a CodeWarrior
   function, and those objects carry no masks.

What is shown: `_eh.o` was in the developer's link and is enough for the whole
difference. What is not: that it is the only member with those bits. SDK
members the game does not call are unmeasured, since the SDK is no input here
(`docs/LEGAL.md`), and so is 2.96's `setjmp.o`.

Not landed at first; the next record is the ruling. No byte of the image attests the member's text, so a version
written here could only be fitted to the mask, and a short function that calls
`__builtin_unwind_init` would be a crutch. The only known text is GCC's, under
the GPL with the libgcc exception; this repository is MIT and pastes no
other project's code (`docs/LEGAL.md`). The stub of `usa` stays until the
maintainer rules on one of these: GCC's text tracked under its own licence, or
fetched at a pinned commit by `tools/setup.sh`, as the source of `dvp-as` is,
and compiled at build time.
> Superseded 2026-12-31 by the next record: the second.

### libgcc's `_eh.o` lands from GCC's text (ruling, 2026-12-31)

The member is built from GCC's own 2.96-era source, which `tools/setup.sh`
fetches at a pinned commit with a pinned SHA-256 per file, as it does with the
source of `dvp-as`. Nothing of GCC's text is tracked.

The reasoning: the developer gave the linker libgcc.a whole. The image's 27
members in the Makefile's order attest the archive, the Makefile puts `_eh` in
every libgcc.a, and the linker joins every member's mask. So the member belongs
in the link as the developer's toolchain made it, and a text of our own for it
would be fitting.

- `src/sce/libgcc/_eh.c` defines `L_eh` and includes `libgcc2.c`, as the
  archive's Makefile compiles it. `src/include/sce/tconfig.h` has the target's
  settings, which GCC's build generates. `sce/stddef.h` gained `size_t` and
  `ptrdiff_t`, which that text needs; both gates hold with it.
- It stands after the `LIB2FUNCS` members and before `fp-bit.c`'s, where GCC's
  `mklibgcc.in` lists it, in the link order of each target. Its compiler and
  flags are the row `src/sce/libgcc/`, `-G 0 -O2 -g -fno-builtin` when it landed
  and `-O2 -g` since "Flags that change nothing are gone"; the mask is the same.
- The flags are not fitted. The FPU mask is fff00000 under that row, and was
  under the four sets tried before it: `-O2`, `-O2 -fexceptions`,
  `-O2 -g -fexceptions -fno-builtin` and `-O0 -fexceptions`. GCC's Makefile
  compiles the member with `-fexceptions`; the row has no such flag, and the
  mask is the same.
- The stubs of `usa` and `kor`, their `config/stubs.<slug>.txt` and
  `tools/gen_stubs.py` are gone. Both whole files are built from source, and
  `aug2`'s `.reginfo` is equal (`docs/aug2/WHOLE_FILE.md`). `jpn` needs
  the one line in its link order; `pal` has it.
- A build without the fetched files stops and names them; there is no stand-in.
- What is not proven stays on the audit list (`docs/FINISHING.md`, F21).

This supersedes "Rulings on the whole file", 2, and "One stub" in "`usa` on
`main`, from the shared sources" and in the record of `kor`.

### The audit's first pass: what was removed (2026-12-31)

Rulings on the first run of `tools/proof/audit.py` (F21, `docs/AUDIT.md`), each
measured again on `aug2`, `usa`, `kor` and `pal`: every gate passes.
`docs/aug2/WHOLE_FILE.md` did not change: it counts the symbols whose number
differs, 1078, and not by how much. `tools/build.sh counters`
does show it: intervals that were equal in `VagStm.c`, `SndVoice.c` and
`Binder.c` are not any more. That is the price of "counters stay a measure".

1. Text that only a counter held is gone: `GetAllBindPath` (`Binder.c`),
   `SetState` (`SfxMng.c`), the local `pDie` of `MG2PMode2PDiceThrowPlayer2`,
   eight `DEBUG_PRINT()` of `VagStm.c` with the `else` they stood in, and
   `SND_CHECK` at 18 places of `SndVoice.c`, now a plain `if`. None is named by
   the base's `.debug` or `.symtab`. The conditions with two sides are written
   `!(a <= x && x <= b)`: with `x < a || x > b` the bytes differ.
   What stays has a witness: in `VagStm.c` the message in `StopVagStm` behind the
   last `if` (a line row) and the three of `PauseVagStm` (without any one of them
   the function is expanded in its callers and its symbol is gone); in
   `SndVoice.c` five `SND_CHECK` (`_Proc2D` and `_Proc3D` are called, not
   expanded; rows in `SND_Play3DPoint` and `_GetBankInfo`); all of `Snd.c`'s and
   `SndSq.c`'s, which rows or bytes hold when they change together. The helpers
   that could as well be macros stay functions, the plain form.
   > Superseded 2027-01-02 by "The audit's second pass: the ties", 3, for `SndSq.c` and `SND_Init`.
2. Text that no witness held is gone: `MmoFsFontGetLineHeight`,
   `MmoFsFontDrawTextInRect` and `MmoFsFontReplaceText` (`MmoFsFont.c`). Their
   compiled bytes, relocated words masked, stand once in each of the five images
   (`aug2`, `usa`, `kor`, `pal`, `jpn`), and that copy is the game's own
   `FsFontGetLineHeight`, `FsFontDrawTextInRect` and `FsFontReplaceText`
   (`aug2`'s symbols; in `pal` and `jpn` by its place among the neighbours, which
   have a second copy where the movie library kept theirs). And the single
   statements on `LoadMenuIndex`, `LoadDefaultCamera` (`LoadMenuLoop`),
   `SandClutBuf` (`UpdateSandEffect`), `s_pBuff_ItemList`
   (`ItemMng_LoadFile_ItemList`) and `MorphMng` (`PlayMorph`): the variables stay,
   `.debug` lists them with or without a use. `SetSurroundVolume` lost its `else`
   branch. Its `SinFunc = _Sinf511` stays though nothing holds it, since the call
   through `SinFunc` below would have no function; without the `if` two type
   records are lost.
3. The smallest form that passes: one `case` in `SCR_SetPhantomBlast` (three
   before), the test for a long argument in `FontReplaceUnicode` in the `'u'` case
   alone, whose lines it fills (3.0b52 gives the same code for the two texts
   too). `SND_CHECK` with four messages, `_TransBankData_EE2SPU` with thirteen and
   the `switch`es of `Vmd.c` were the smallest already.
4. Other ties are left as they are and listed: the initialisers, the places of
   helpers, `static`, assembly in one statement or several, the clobber lists and
   `.set noreorder` of the SDK's statements.
   > Superseded 2027-01-02 by "The audit's second pass: the ties", 2 and 3: the lists, the `.set` lines and three initialisers are gone.
5. Flags. The removals of "Flags that change nothing are gone" hold for `usa`,
   `kor` and `pal`. `bottomup` in the `src/` row had no effect on `aug2`, `usa`
   and `kor` (not tested alone on `pal`); the row
   now names `mwcc52` and is the one row of FromSoftware's libraries built apart
   from the game. The `fsmmo` row, equal to it word for word, is gone, and
   `fsmmo` needs `bottomup`, so the row holds nothing without effect. Every
   target's file is the same byte for byte.
6. The lines of the link command file stay, also those that change nothing: they
   are the Metrowerks project template the developer's file came from ("The
   command file is tracked").

### `RhrCheckHitParam` is the 31st `inline` definition, and `jpn` is a target (2026-12-31)

Ruling of the supervisor on "`jpn` on `main`, held by one function", by the
maintainer's direction to decide by what the developers wrote. The helper of the
hit check in `Rta.c` (derived name) is one function with the whole `switch`,
`static inline`, one text for all five targets. The reasons:

- `jpn`'s bytes show the helper expanded and the two functions it calls standing as
  calls, while the file's other functions have those two expanded. The compiler's
  code has one rule that gives this, and it is for a function with the keyword
  (taken in the last pass whatever its size, 0x4677ad to 0x4677be).
- `aug2`'s `.debug` lists neither `_RHR_PARAM_ST` nor `RHR_MATRIX`, which a plain
  function with that parameter and local adds. The casts that hid the two types
  in the tree are gone.
- What else is equal in both: the function as a friend in a C++ class, which sets
  the same bit. What is equal in the bytes and adds types that `aug2` lacks: the two
  called functions declared again in a block, and the pragma pair
  `inline_bottom_up off` with `inline_depth(2)`. Written with the casts neither
  would add a type, so there it is the rule that refuses them, a declaration trick and
  a pragma attested nowhere in the game.

`tools/proof/inline_proof.py`, part `hit`, compiles 46 forms against `jpn`'s bytes
and `aug2`'s bytes and types (`docs/INLINE_PROOF.md`, case F); `minimal` reports 31 of
31 needed. The `held` line is gone and `gate-all` builds five targets.
`config/flags.jpn.txt` has `kor`'s rows ("Flags that change nothing are gone", "The
audit's first pass", 5): the whole file is the same with them.

**Not extended to `SetMdlObjWMat` and `GetWindVec`** ("Rta.c: two helpers stay typed
and open"). The rule says nothing about them: both are under the limits (expanded
from `inline_max_size` 68 and 84 on, of 256), so plain text is expanded in the
first pass, and `Rta.c`'s functions are equal in all five targets with and without the
keyword on either. The keyword on both would take the 15 surplus types of `Rta.c`'s
`.debug`, 14 by `SetMdlObjWMat` and 1 by `GetWindVec`, and none would be missing. An
untyped local does that without a keyword, so the bar is not met. The surplus
stays 5543 bytes; `RhrCheckHitParam` did not move it.
> Superseded 2027-01-02 by "`SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd `inline` definitions": the untyped local is a crutch and does not count against the bar.

### Names and removed variables: the last pass (2026-12-31)

`docs/NAMES.md` has the tables, `tools/names_report.py` writes and checks them.

1. **More than one image attests names.** `aug2`'s `.debug` and `.symtab` come
   first. The strings `__FUNCTION__` left give four more names, and the game's
   own IOP drivers, which `aug2`, `jpn` and `kor` carry unstripped, give the name
   of a function whose twin on the EE has the same body: `_GetInfo`, `_LinkInfo`
   and `_UnlinkInfo` (`FSSDIVAG.IRX`, for `fsspummng.c`) and `_CallRpcSyncWait`
   (`FSMFSTRM.IRX`, for `fsmfstrm.c`), compared by their disassembly. As with
   `MemCopy`, the module informs the source and is never tracked.
2. **A record with a tag in `.debug` is written by its tag.** Where the tree had
   a typedef of our own beside an attested tag and used it as a type, the typedef
   is gone (`struct CARD_WINDOW_ST_`, `struct _FS_FONT_RECT_ST` and others). No
   record says that the developer had no typedef; the tag is the part that is
   attested. `MDLMNG` and `SFX_MNG` stay: they carry the alignment
   ("Alignment written on a type's typedef").
3. **A removed variable's initialiser is attested, its value is not.** `.debug`
   lists a file's initialised variables first, in the file's order, and the
   others behind them. So 53 of the 71 are written with an initialiser, by the
   order of the base's list, and the source says that the value is unknown.
   Fifteen in `menu_util.c` had none. With them, and with two variables of the map moved, the
   file's list of variables is in the base's order.

### The gate on the whole file (2027-01-01)

This carries out item 2 of "Layout follows the base's line rows; counters stay a
measure". `tools/check_elf.py --gate` on `aug2` still asks for the loaded segment
first, unchanged, and then compares every other byte of the file part by part
(`tools/whole_file.py`, `beyond_segment` in `tools/kuon_version.py`). What
differs has to be a row of `config/open.aug2.txt` with its reason. The gate prints
the rows on every run and fails on a row that has become equal.

What the comparison found, each measured by it or by a scratch link:

1. **The numbers.** 1078 of 7052 symbol names differ, each in the compiler's
   number alone. With the base's numbers written into scratch copies of our
   objects the link gives a `.strtab` of the base's 97142 bytes, and all 7052 symbols
   are equal in every field. So the size of `.strtab` is the numbers and nothing
   else. `mwldps2` writes the statics of an object in an order that depends on
   their names: a wrong number moves other symbols of the same object too. That, not
   the relocations, is why `.relmain` differs in its bytes: decoded, the 45770
   entries are equal and in the base's order.
2. **`fsmmo.c` was two sources.** With the numbers right, the 14 statics of
   `fsmmo.c` still stood in another order. The base has the seven of the
   functions 0x219f00 to 0x21a9b0 and then the seven of the rest, each group in
   the order ours has them: two objects. `fsmmoCalc.c` (name derived) holds the
   movements now, and the order is the base's. Every target keeps its bytes.
3. **Two places the report does not see.** The gate compares the records of a source
   file as a graph, each reference followed, and everything that is no type in
   order. `tools/file_report.py` counts, and had missed two differences.
   `menu_util.c`: 15 statics the link removed stand among the others in the
   base's `.debug` and stood behind them in ours, which says that they had an
   initialiser ("What was left of `.debug`", 2). They have one now; its value is
   not in the image. `MenuTD.c`: `tex_data` is a plain `float tex_data[4]`, as in
   the twin of the code in `menu_util.c`, and not an `sceVu0FVECTOR`. The function
   `Menu_TD_SetPos`, derived only to own an array of four floats that seemed to
   be left over, is gone: the array is `tex_data`'s.
4. **`.debug`.** 208 of 209 files have the base's records. The 5543 bytes the
   section is too long are all `Rta.c`'s ("Rta.c: two helpers stay typed and open").
   In most files the type records stand in another order. The compiler writes them
   by address in its heap, so the order counts the same lost text the numbers count.
   The number in a record's `@anon<n>` is its place in that order.
   > Superseded 2027-01-02, as to `Rta.c`, by "`SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd `inline` definitions": all 209 files have the base's records.
5. **The place of 52 global symbols.** They are 26 pairs of neighbours, one name of
   the game, its library or the movie library and one of the SDK. A scratch link with
   the SDK as archives behind the game and `fsmmo` behind those has every global
   symbol in the base's place, but the SDK's code then lies behind the game's.
   With the archives in front, by path or by `-l`, the order is ours. Inference:
   the developer linked in the IDE, which takes in the project's own objects before
   its libraries and still places them by the project's link order. The command line
   tool has no such option that we found (`mwldps2 -help`).
   > Superseded 2027-01-02 by "The SDK is defined twice in the link": the place is the base's, and the inference is refuted.
6. **`cdvd000.c`.** Two pairs of its statics stood the other way round: the
   base's object has `_scmd_bind` behind `sceCdCb_Gp` and `_it_bind` behind
   `PowerOffCB`, and the assembler enters a symbol where the text first names it.
   So both flags are declared further down than the other four: `_scmd_bind`
   behind `sceCdCallback`, `_it_bind` behind `sceCdPOffCallback`, and, by the
   order of `.data`, `_scmd_bind` before `_it_bind` and both before `c_cnt` of
   `sceCdInit`. Each now stands in front of the first function that uses it,
   which lies in that range, and the order is the base's. The range is
   attested; the exact line in it is an inference.
7. **`tools/quick_diff.py` on a stripped target.** The relay table gives the
   addresses. What it lacks comes from the target's last link, if that passed the
   gate. A name neither has is taken from the first field that refers to it and
   listed, so there a wrong callee shows only in the gate. Where the compiler's
   process was a new one (`usa`, `jpn`) the tool compiles first the earlier files that
   call runtime helpers; without them `KnMenuModelMng_Draw`, `MenuItemMng_Update`
   and `__sghKoma_AnimeMove` differ in one register on `usa`.

### A branch per target (2027-01-01)

`docs/FINISHING.md` F20 asks for ICO's end shape: `main` builds every target, and
each target has a branch with its single-target tree as history. In ICO such a
branch is a tree that was finished alone, then frozen but for hotfixes, and carries
main's shared build layer file for file (its `README.md`, "Targets and branches",
and `tools/check_shared_layer.sh`). What is true here, and what follows:

1. **`aug2` has such a tree**: `3abbbc8`, the first parent of `ed7575d`, by which
   `usa` joined. Its `docs/aug2/PROGRESS.md` has 3853 of 3853 functions. Under
   today's shared layer its loaded segment is equal, and the rest of the file
   fails the gate that came later: `.reginfo`, the place of `sMmoData`, and the
   `.debug` of `menu_util.c` and `MenuTD.c`. All of these `main` corrected after
   `3abbbc8`. So the branch is that commit, then main's text for the target, as
   ICO ports a fix to a frozen branch.
2. **`usa`, `pal`, `jpn` and `kor` never had one.** Branch `usa` stopped at 805 of
   3856 functions (`12c67cd`), the other three at a configuration without source.
   All were finished on `main`, from shared sources. None is made up: each branch
   keeps its own commits as they are, and one commit on top, whose message names
   the commit of `main`, holds main's text for the target.
3. **The text** is what `tools/version_text.py` gives the compiler on `main`. So a
   branch has no version blocks, as in ICO, and its game sources keep `aug2`'s line
   layout. `tools/layout_lines.py` owns them on a stripped target too, where it
   has no lines to check them against; clang-format would move them.
4. **The shared layer** is `tools/` without `dev_native_allow.txt` and
   `content_allow.txt` (each lists sites of its own branch's sources), `build.sh`,
   `.github/`, `docs/index.html`, `.clang-format` and `.gitignore`. ICO's check leaves
   the last two out; here nothing in them belongs to one target.
5. **`config/link_order.aug2.txt` is on branch `jpn` too**: that target was compiled
   in `aug2`'s order (`compiled_in_order_of`).
6. **The documents** are main's, with the target's own directory of `docs/` alone;
   `README.md` is written for the branch.

### The effect files' shared constants (2027-01-01)

`SfxCommon.h`, `SfxDraw.h` and the headers of the modules hold the constants and
macros that more than one file of `Seimei/src/sfx/` uses. Two forms stay, the
first by the bytes (`tools/quick_diff.py`, `aug2`), the second by our tools:

- `DEG_TO_RAD` is defined per file. `PtclMng.c` (`__SFX_ActDefault`) and
  `SfxFlicker.c` (`_DrawFanCircle_2D`) need the `(float)` cast in it, `SfxMng.c`
  (`__SFXMNG_Default_Act`, `__SFXMNG_Default2_Act`) needs none: the constants'
  loads stand in another order. The image shows two texts.
- `SFXDBG_SET_MSG` takes the line as an argument. `__LINE__` in the macro gives the
  same bytes (`PtclMng.c` and `SfxMng.c` on `aug2`; `jpn` not measured) and would
  take the line's `VERSION_JPN` blocks out of `PtclMng.c`, but `tools/layout_lines.py` and
  `tools/line_check.py` read a file's rows from a compile with one token a line,
  where `__LINE__` changes the code, and refuse such a file.

### The IOP modules wait for their compiler (2027-01-01)

The maintainer made `FSSD.IRX`, `FSSDIVAG.IRX`, `FSSDSYTH.IRX` and `FSMFSTRM.IRX`
targets. They were expected to be from SCE's iop-gcc; they are from CodeWarrior's
IOP compiler and linker (`docs/IRX.md`, "The toolchain", has the evidence). Until
that compiler is at hand:

1. Its source is `decompme/compilers` (maintainer, 2027-01-01); archive.org's
   installers and anything licence-locked stay out. All 90 files of that release were
   read, and none can make the modules (`docs/IRX.md`, "No package of decompme/compilers
   can make them"): `tools/setup.sh` takes the IOP compiler and linker when they are there.
2. No target, gate or stub is added until a function comes from source: a module
   put together from the user's own bytes passes its SHA-1 and proves nothing.
3. No stand-in compiler: the EE compiler's output is not turned into R3000 code.

### The IOP modules are not targets (2027-01-01)

Supersedes "The IOP modules wait for their compiler" of the same day. The
maintainer withdrew the four modules as targets: ICO's disc carries an IOP module
that is not one of SCE's stock names (`SNDN2DRV.IRX`, 20941 bytes, in the directory
of the Korean image; who built it is not examined) and ICO, whose shape this
repository takes (F20), does not build it. The scope stays the boot ELF of each
version. `docs/IRX.md` and `tools/irx_survey.py` stay as the record of what was
measured; no source, target, gate or compiler for the IOP is added, and the search
for CodeWarrior's IOP compiler stopped.

### The SDK is defined twice in the link (2027-01-02)

Closes the row `.symtab order:src/sce/` of `config/open.aug2.txt`. Read in
`mwldps2.exe` 3.0 build 25 (of 3.0b38, `objdump -d`; addresses are its own), then
tested with scratch links of the gated objects.

1. **What orders the globals.** `.symtab` lists them by walking a table of 4096
   chains (0x43b440, 0x43b480; the hash is at 0x43b0a0, and the base's 2943 names
   stand in its order). A new definition goes to the front of its chain (0x43b530).
   A name that is looked up and found moves to the front too (0x43b760, 0x43b7f0).
   So the name in front is the one entered or looked up last. The lookups are:
   every global definition read from an object, before it is entered (0x432146);
   the undefined names of the code the link keeps, traced from the entry point
   (0x432c6b); the entry point itself; and the names a command file uses or lists
   under `FORCE_ACTIVE` (0x42e20e, 0x433207).
2. **What orders the objects.** One loop (0x431e20) reads the inputs as they come,
   archive members in the archive's order, and enters the names in the same pass.
   The static symbols are written in that order (0x43cf40). In the base they come
   SDK first, so the SDK was read before the game.
3. **What the 26 pairs are.** They are all the pairs in which neither an SDK name nor the
   game's is undefined in any object, so no trace looks either up. The game's, read
   later, should stand in front. In all 26 the SDK's does. So the SDK's names were
   looked up again after the game was read. An unused name can be looked up
   in two ways: a second definition, which the linker finds, reports as
   multiply defined and ignores, or `FORCE_ACTIVE`.
4. **It is a second definition.** `FORCE_ACTIVE` is worked off when everything is
   read, so it would put the SDK in front of `fsmmo` as well, but
   `MmoFontCharCheck_SJIS` stands in front of `sceSifUnloadModule`. And the second
   reading had the order of the first: with the libraries in reverse order, 21
   symbols stand in another place.
5. **Where.** Behind `menu_util.c` and ahead of `fsmmo`'s second member; every place
   between, tried one by one, gives the base's order. Ruling: in front of `fsmmo`,
   library beside library.
6. **Which libraries.** `libkernl`, `libdma`, `libdev`, `libmpeg`, `libsdr`, `libcdvd`,
   `libmc` and `libc` each have a name that is misplaced if that library is read
   once. For the other seven (`libgraph`, `libpkt`, `libvu0`, `libipu`, `libpad`, `libm`,
   `libgcc`) nothing tells. Ruling: the whole list, since eight of fifteen, among
   them some the movie library does not use, say that it was the project's list
   twice and not a choice.
7. **The IDE inference is refuted.** If all libraries came after the project's objects,
   `g_ucRet_RpcBuff` of the prebuilt `fsmfstrm` would stand in front of
   `MI_Get_HelpStr` and `s_fixed_fail_msg_id` of `menu_util.c`. In the base it stands
   behind them: `fsmfstrm` was read once, in its place.

Result: all 2943 globals are in the base's place, the loaded segment and every
part that was equal stay equal. `tools/gen_ninja.py` makes the archives with
`mwldps2 -library` from the objects already built and lists them in front of
`fsmmo` (`sdk_again_before` in `tools/kuon_version.py`). Nothing is rewritten, and no
byte comes from the second reading.

What is inferred, not attested: that the second copies were the same archives. The
command line tool drops a file given twice under one path without a word, so
the developer's two copies had two paths, or the IDE passed one twice; the
IDE's linker is not at hand. The linker warns of each ignored definition (886)
and exits with 0. No flag silences it: `-w off` changes no byte and nothing
attests it. The messages go to `build/<slug>/kuon.elf.log`, and
`tools/link_log.py` shows their number and every other message whole. The other four targets have no symbol table to tell. With the
second reading their SHA-1s are the same, so they keep the plain link.

### Rta.c's two helpers: what the base's records prove (2027-01-02)

The measurement behind the ruling below. Each form is compiled in place of the one in
the tree and compared in bytes, bindings, order, types and locals
(`tools/proof/inline_proof.py typed`; `docs/INLINE_PROOF.md`, cases G and H).

**The difference.** The base lacks 15 types that ours lists, and lists none that
ours lacks. 14 come with `SetMdlObjWMat`: `struct _mdlmng`, five records without a
tag that it reaches, and the arrays `[2]` of pointers to a record of 448 bytes, `[32]`
of a record of 48, `float[3]`, `int[10]`, `short[5]`, `unsigned char[2]`,
`unsigned int[2]` and `[3]`. One comes with `GetWindVec`: `BLAST_MNG`. So no function
that the base's `Rta.c` compiled for itself has a parameter or a local of these types.

**`SetMdlObjWMat`: the bytes want a pointer made from the handle, once, in the helper.**

| form | `RtaMngSetMat`, `RtaMngUpdate_CalcRta` | types |
|---|---|---|
| typed local; `const`, `register`, set in a statement of its own; the helper not `static` | equal | the 14 |
| the helper behind its callers, or at the end of the file, with a prototype | equal | the 14 |
| `static inline`, typed local | equal | none |
| local `void *` or `sceVu0FMATRIX **`, cast at each use | equal | none |
| no local, the parameter cast at each use; its 24 orders of parameters; `int` parameter; `int` result; the `switch` inside the `if`; two nested helpers | differ (the registers of `mdl_handle` and `buf_id`, or the order of their loads) | none |
| local `unsigned int` in place of the pointer | differ | none |
| `s_RtaMng` read in the helper | differ | none |
| a macro with the typed local | differ, and the callers list `lpMdlMng`, which the base does not | the 14 |
| parameter `struct _mdlmng *`, or a function that returns one | differ | the 14 |
| parameter `void *`, cast at the call | differ | none |

`usa`, `pal`, `jpn` and `kor` say the same: without the local these two functions
differ in all four; typed, with the keyword, or `void *`, they are equal.

**`GetWindVec`: the bytes want the result of `GetFirstBlastDir` kept in a local.**
`BLAST_MNG *`, `void *` and `unsigned int` give the bytes, and only the first adds its
type. Calling the function twice, a `float *` to the member, and a macro differ.

**What follows.** Ruled out: a macro, another place in the file, a helper without the
local, a typed parameter. A prototype alone (the body in another source) is ruled
out by the bytes: both are expanded in their callers. Left are two texts for each, the typed
local under the keyword and a local of a type that is no record. Nothing in the
images tells them apart: the bytes of all five and aug2's `.debug`, but for the
order of its records, are the same. Nor do the two measures: with either text the
records of `Rta.c` stand in another order than the base's, and the two texts give its
symbols the same numbers but for one interval, short of the base's 731 in both (605
with the keyword, 624 with `void *`, `tools/build.sh counters`). The sibling `GetMdlObjWMat`, whose
typed local the base lists in `rta_util.c`, speaks for the typed one.

A comparison of `pal`'s functions outside the build has to take `pal`'s compiler, 3.0b52
(`compiler` in `tools/kuon_version.py`): with the others' 3.0b38, `RtaMngInitialize`, which
neither helper touches, is one of the functions that come out otherwise.

### `SetMdlObjWMat` and `GetWindVec` are the 32nd and 33rd `inline` definitions (2027-01-02)

Ruling of the supervisor, which supersedes "Rta.c: two helpers stay typed and open". Both
have the typed local and `static inline`:

1. A `void *` or integer local that is cast back to the record at each use is not text
   a programmer writes. It exists only to keep a type out of `.debug`, which is a crutch
   ("What a crutch is"), so it does not count as another form under the bar.
2. The typed local is the developers' habit: the sibling `GetMdlObjWMat` has it, and the
   base lists its types in `rta_util.c`. The handle is an integer, so one cast where the local
   is made is natural. `GetFirstBlastDir` returns a pointer to the record in the base's own
   entry for it in `Blast.c`, and its value is used as one, so nothing is untyped there.
3. The base's `.debug` lacks exactly the types the two locals bring. A typed local in a
   function with the keyword explains that, and no other form does but the two the rules
   refuse (a C++ friend, `#pragma sym off`).
4. The keyword is attested in the same file: `RhrCheckHitParam` (case F), and `RtaMemAlloc`
   (case B).

With the cast refused, every other form breaks bytes or types, so the bar ("The bar for an
`inline` exception") is met. Each keyword is needed alone: without it the 14 types, or the
one, come back (part `minimal`, 33 of 33 needed). The functions of `Rta.c` are equal in all
five targets. `inline` without `static` is equal too; `static inline` is written, as on
`RhrCheckHitParam`. The row `.debug Seimei/src/Rta.c` is gone from `config/open.aug2.txt`: all 209
files of `.debug` have the base's records, and the order of them is the other open row's.

### Type order as a witness (2027-01-02)

The open rows `.debug order` and `.symtab numbers` both measure text that left no
byte. No text is written to fit either. What they can attest was worked out on
`aug2`:

**The mechanism**, read in `mwccps2.exe` (3.0b38). Types go into a table of 1024
buckets, keyed by `(address >> 2) & 0x3ff` of their place in the compiler's heap
(0x50c820); the writer walks the buckets upward (0x50ed30), and a pointer type's
bucket writes its target first if that is not out yet (0x50cf90). Everything
parsed takes room in the heap, so the sequence is the count of bytes allocated
before each type, modulo 4096. A simulation from traced addresses gives our own
order in 208 of 209 files; `KnMenuModel.c` was not simulated. One file's order
therefore attests nothing: any lost text turns it, and a file with few records can
come out equal by chance. All files that are equal have at most 9 records
(`tools/lost_text.py`).

**What is a witness.** When records of one header keep the same cyclic order in
the base in every file that has them, whatever those files include before, the
order and the rough distances belong to the header. Three texts follow:

| Text | Files of the base that agree | Change |
|---|---|---|
| `Model.h` | 117 of 117 | `MDL_TARGET` stands before `MDL_DRAW_REGS`; the flag bits are a struct inside `struct _mdlmng`, not a typedef before it |
| `Sound/Snd.h` | 7 of 7 | the order is `SND_SQSONG`, `SND_BANK_PARAM`, `SND_BANK_INFO`, `SND_PARAM`, `SND_LISTENER` |
| `MultiStm.c` | the one file | `STM_MNG` is declared in the source, right before its array: its record stands directly before the array's, behind one of `libcdvd.h` |

`MultiStm.c` is one file with 6 records, so it was tried against chance: with the
type in the source its order is the base's at 11 of 12 lengths of the checkout's path
(next record), with the type in the header at none.

`sce/eestruct.h` stays as it was. Its records keep one order in 35 of 35 files and
it is not ours; an alphabetical header that declares every GS register fits it
better (0.874 of the triples of records, 0.476 now), but that is an inference, and
neither this repository nor the ICO tree, which has no `eestruct.h`, establishes
the header's text.
> Superseded 2027-01-02 by "What a header held": the alphabetical header, measured in bytes, is adopted.

**The result.** One file closed, `MultiStm.c`: 188 of 209 files are out of order,
189 before (`tools/check_elf.py --gate`). With `Rta.c`'s two helpers as `inline`
definitions its records are the base's too, in another order, so the gate counts that
file as well and the figure is 189.

**What stays open, and why.**

- The numbers: 1078 before and after. In all 109 files with a paired symbol the
  first number already differs (`tools/lost_text.py`), by 630 to 1940 in the files
  of `Seimei/src/`. The text is above the first symbol, where the headers are, and
  nothing names it.
- `Memory.c` and `MGFont.c` differ by a turn alone, and `Mi2.c`, `fsspummng.c` and
  `sghMap.c` are equal in the simulation when all addresses move by one amount:
  only text at the head differs, and no witness names it.
- `Vmd.h`: the base's order is steady in 10 files and is not ours. A search over
  the order of its declarations agreed with 389 of 723 records (318 now) and gave
  no single answer. It is left as it is.
- Include order: the source's own header moved to the last place in 133 files left
  the sum of agreeing records the same (43 files better, 43 worse), and four
  orders of the common headers put first closed no file. Neither was kept.

### The developers' header paths (2027-01-02)

The order of the types in `.debug` also depends on where the headers lie, so the
developers' paths were looked for as a fact.

**What the images attest.** All of `strings` over the five boot ELFs, and a search of
the five disc images for drive letters, `/usr/local`, `cs4`, `sce` and `include`
(compressed data is not seen):

| Path | Attested | By |
|---|---|---|
| the game's sources, and fslib's under `fslib\lib` | yes | 209 absolute names `C:\cs4\Seimei\...` in `aug2`'s `.debug`, backslashes, the case of the tree here; `vu1\` in VU1 labels |
| `__FILE__` in the effect files | the file's own name only | `PtclMng.c`, `SfxMng.c` and four more strings of `aug2` |
| the game's and fslib's headers | no, inferred | beside their sources; no string names a header |
| SCE's headers | no | the SDK's usual root is `/usr/local/sce/ee/include`; under a drive letter that is `C:\usr\local\sce\ee\include`, unverified |
| the C library's headers (SCE's gcc or CodeWarrior's MSL) | no | nothing |
| the FromSoftware libraries without `.debug` | no | nothing |

The four later ELFs hold those `__FILE__` names and no path. The discs' other paths are the artists'
(`G:\PS2\...`, `cs4\cs4-2\PS2\...`), on `aug2` only.

**The mechanism**, read in `mwccps2.exe` (3.0b38) and seen in traced runs. When a
header is opened, each time, 0x43c210 copies its resolved full name into the heap of
the types (0x4346f0: length + 1, rounded up to 8). The first time in a file
0x440910 also enters `$` and the name in the table of identifiers, without regard to
case (0x433e00: length + 13, rounded up to 8). The `-i` argument as typed is not
kept; the working directory counts because a relative argument is resolved against it.
So only the length counts, in steps of 8. From one trace this gives the exact
order of 193 and 194 of 209 files for two other directories; the rest was not followed up.

**The test.** For every length of the directory from 4 to 132 letters the order of all
files was computed and compared with the base:

- Records in the base's cyclic order: 2363 to 2426 of 5948, mean 2394, no peak. The
  usual root (28 letters with the last separator) gives 2416, 22 letters the most.
  With the C library's headers in four other places, assumed ones: 2414 to 2424.
- Files equal: 20 to 23, growing with the length, all with few records.

A control says what that means. With our own order at 28 letters taken as the truth
the same scan finds it: 209 files at 28, 91 at 27, 78 at 24, 60 at 32. With up to 64
random bytes more in each header, standing for lost text, the peak moves to another
length; with up to 512 it is gone (20 to 22 files at every length). So the
test can find a path only when the headers' text is complete, and ours is not.

**Ruling.** The root is attested, the place of the SDK's and the C library's headers is
not. The repository stands where `C:\cs4` stood, so that is the name the compiler
gets for it, drive letter and spelling included (`tools/compile_game.py`). There is one
binding: the repository is `C:\cs4`, and in it `Seimei` is the target's own text
(`build/aug2/tree/Seimei`). Before, `C:\cs4` held that text alone, and the headers of
`src/include/` went by the checkout's own path. The source names in `.debug` were the
base's already, because `-g` writes a source's name as the command line gives it
and that was `C:\cs4\Seimei\...`; the game's own headers resolved there too.

The headers of SCE, of the C library and of the libraries without `.debug` stay where
the repository has them, now `C:\cs4\src\include\...` and `C:\cs4\src\fslib\...`, and
the arrays written at build time are in `C:\cs4\build\aug2\inc\`. Those three are the
unattested part: our layout, no claim about the developer's. The root was not chosen by
its score; 188 of 209 files were out of order with it, as with the neutral name
tried before it (189 since `Rta.c` is counted).

The whole `aug2` ELF is the same file, byte for byte, from a checkout at another path.
The symbol numbers do not depend on the path (1078 in all runs), and the other four
targets have no `.debug`: their SHA-1s are the discs'. The scan is worth another
run only when the headers' lost text is found.

### The audit's second pass: the ties (2027-01-02)

Every item `docs/AUDIT.md` listed as a tie or as not measured was taken up again,
on the five targets. `tools/proof/audit.py` measures what is said here, but for 6:
the parts `flags`, `builds`, `link`, `masks`, `allow`, `texts` and `others`. A tie
that stays is decided by the smallest form; where several texts are equally small,
by what the same author writes where the image does tell.

1. **Settings.**
   - `-inline ...,level=<n>`: none. Read from the compiler with a chain of twelve
     functions, each calling the next: under `bottomup` the code without a level is that of
     `level=8` and `level=0`, in 3.0b38 and 3.0b52. So `level=8` is the same
     setting in more words. `level=4` differs only where more than four calls
     are expanded in each other.
   - The build of `src/`: 3.0b52 (`mwcc52`). 3.0b38 is out: the image holds one
     text, `FontInitTable`, compiled twice, in the game and as the library's
     `MmoFontInitTable`, and 19 of its 81 words are 3.0b38's in the one and
     3.0b50's or 3.0b52's in the other. 3.0b50 gives every byte of `src/` too, on all
     five targets, so this is a tie. 3.0b52 is the build already needed elsewhere:
     `pal`'s game has it. One thing leans the same way and proves nothing:
     the game's text of `FontReplaceUnicode`, as it stands, gives the library's copy
     under 3.0b52 and is 29 words off under 3.0b50; but without its test for a long
     argument it gives it under both.
   - `-O2` against `-O3` for `libm` and `libgcc`: `-O2`, the level every other row
     of SCE's archives is shown to have.
   - The linker, and the assembler of `crt0`: of the package the target's
     compiler comes from. The image does not tell them from the same tools of several other packages.
2. **The SDK's statements** (D6). "With the clobber list equality needs" holds for
   every statement now. Gone: the lists of `mpc.c`'s 18 statements, of 30 in
   `libvu0.c`, of `GetSystemTime` and of six `gp` statements of `pack.c` and `mpeg.c`;
   and `.set noreorder` of eleven statements of `libvu0.c`. Left, each needed: `"$2"` in `sceVu0InnerProduct`, `"$8"` in
   `sceVpu0Reset`, `"memory"` in `GetGp`, `SetGp`, `iSetTimerHandler`, `sceMpegAddStrCallback` and the switch in
   `_dispatchMpegCallback`. The list of `sceVpu0Reset` had passed as a tie because the test
   left the statement's empty operand parts behind; without those the compiler
   exchanges two registers. The two `mtc0`/`sync.p` pairs of `InitTLB32MB` are
   two statements each, one instruction a statement, and one row of the allow file less.
3. **Derived text.**
   - `SND_CHECK` in `SndSq.c`: one site in `SND_SqStop` and one in `SND_SqPlay` are
     needed, since without them the two are expanded where the base calls them. Of the four pairs that
     fit, the two checks of `SND_IS_SQ_PORT(Port)` stay, the same check in both. The
     other eight are a plain `if`, as in `SndVoice.c`, and so is `SND_Init`'s.
   - `SND_CHECK` in `Snd.c`: nine sites differ in the counter alone. They stay: the numbers of `Snd.c`
     are the base's now, and they are bytes of `.symtab`, an
     open row that a plain `if` would make worse.
   - Initialisers: `sghMarker_SetTgtPos` needs three of its four, the three numbers
     stay and `pPos` has none; `__sghEneThk_GetGoalByAddSai` needs that of `i` or
     of `pos`, and `i` stays (`sghKoma_UpdatePos` has the same, needed);
     `FontFindGlyph` needs that of `high` or of `cur`, and `cur` stays, since `high` is
     set by the next statement. An initialiser whose value is used (`pMap` in
     `__sghEneThk_GetGoalByAddSai`) stays at the declaration: a statement is more text.
   - The four messages of `SND_CHECK` are more than a tie: `aug2` refuses three and
     fewer, and `usa` refuses five to eight (`__sghKoma_AnimeMove`, by the state the
     compiler process carries from file to file).
   - The emptied `switch`es of `Vmd.c` and `Script.c`, the thirteen messages and the
     one test of `FontReplaceUnicode` are the smallest texts that give `aug2`; no
     other target tells them from a longer one.
4. **Kept though the plain form ties.** A helper stays a function and not a macro,
   and has no `static` where nothing shows one: no text is shorter for the change. A
   helper's place is decided by nothing, so it is not moved. The lines of the link
   command file are attested by the template ("The command file is tracked").
5. **The library's text.** `MmoFontReplaceUnicode` has the game's names now, which `.debug`
   gives for the same function; it had names of our own.
6. **libgcc's `_eh.o`** (F21). Compiled by our ee-gcc 2.96 at `-O2 -g` from GCC's text
   at the pinned commit: the 42 parts of `config/fp-bit.c`, `frame-dwarf2.c` and the
   six 64-bit conversions of `libgcc2.c` (`MIN_UNITS_PER_WORD` 4). None names a
   register above f26. With the 27 parts measured before, `_eh.o` is the only member
   of libgcc.a that does. This was done by hand, with the files fetched for it: the tree's
   build does not use them, so `tools/setup.sh` does not fetch them. What cannot be
   measured: `setjmp.o` of 2.96's libc, whose text is not published as far as was found, and the
   SDK's members that the game does not call, since the SDK is no input
   (`docs/LEGAL.md`). Neither can take `_eh.o` out of the link: its member is in every
   libgcc.a, and one more member with the same bits would change nothing.

### What a header held: the counter and the heap as costs (2027-01-02)

The two open rows of `aug2` (`.symtab numbers`, `.debug order`) measure header text
that left no byte. The costs of that text are known now, so a header can be tried
against the base in bytes. Rule for the use: a measure confirms text that has its
own source and never supplies any. A header whose measure is not met stays and is
listed.

**The costs.** `tools/text_cost.py` has them as code and as a table. They were read
in `mwccps2.exe` and in a trace of every allocation of a compile of the 209 game
files (3.0b38): 833691 events of the headers, none different, the counter equal at each.
The trace is not tracked; `text_cost.py --check` repeats the part that our own build
shows: 1825 records of the headers, 6 of them written earlier by a pointer that a
function's body makes, none elsewhere. 3.0b52 was not traced.

- The counter has one variable (0x5820a4) and 13 callers. In a header only three
  things move it: a function with a BODY (3, its parameters, its body's own), an
  enumeration without a tag, a string of a static initialiser. Prototypes, records,
  typedefs, macros and `extern` cost 0.
- The heap takes room for nearly everything: a name the first time it is read, a
  macro, a member, a prototype, the header's path.

> The next paragraph's figures and its "no trace" are superseded 2027-01-02 by "What the lost bodies are" below.

**The numbers cannot be closed by declarations.** The first paired number is short by
630 or more in every file of `Seimei/src/` that has one and by 12 in
`fslibmc.c` (`P004Thk.c`, whose first function is at line 30, is the cleanest at 630).
So a header that all of `Seimei/src/` reads, and `fslib` does not, holds functions
with bodies, 630 units of them, which is some fifty at 9 to 15 units each. They were
`inline`: a static one that is emitted is in `.symtab`, and none is. A second step of
about 163 is in the effect files. No name, type, line or byte of these functions is in
`aug2`, the later ELFs are stripped, and no public text is known. C library and compiler
headers are not the place: newlib's only bodies are behind `__GNUC__`, which
this compiler does not define. The row stays open with that cause.

**The preamble.** In the base the records of `sce/eestruct.h`, `Pad.h`, `Main.h` and
`Model.h` keep one order and one place (modulo 4096) in nearly every file that reads
them, whatever else it includes. `Snd.c`, `SfxCommon.c` and `PtclMng.c` are clearly
other; some effect and menu files have the same order, turned by a little.
With one address for each header 102 of 152 files have all those records in the
base's order; with the headers as they were it was 41. So the developers' files
begin with the same text, a common header that reads these four and `libgraph.h`. Ours do not,
and no order of these headers with nothing between them gives the base's distances (all
orders of `Pad.h`, `Main.h`, `Model.h` tried). What stands between them is the lost
text above. The common header is not written yet: its content would be a guess.

**Three texts follow.**

| Text | Source | Measure |
|---|---|---|
| The record of an enemy's stick and buttons stands in `Ene.h`, between its function table and its control record, not in `Pad.h` | only `Ene.h` uses it, and `My.h` has the same three records in that order | with one free address a header, 3 of 37 enemy and `P0xx` files had the base's order, now 34 |
| `Model.h` declares `MdlMng`, `MdlData`, `lpMdlPacketMem` in this order | `Model.c` defines them so | `MdlMng` stood behind `MDL_DRAW_REGS` and is in front of it in the base |
| `sce/eestruct.h` lists the GS registers by the alphabet, those this program does not use among them | the register set and its fields are public (ps2sdk `gs_gp.h`, `libgs.h`, commit 30ee563); the names are derived | 17 used records; a shuffle of the same records gives 28 pairs out of order at the least in 300 tries, the alphabet 0 behind the GS's other registers and 1 in our tree (24 bytes, one name read earlier) |

Of the GS registers `HWREG`, `LABEL`, `TEXFLUSH` and `NOP` are left out: the measure
does not ask for them. Each of the others is asked for: without any one the order
breaks. The place of `sceGifTag` is not solved: 1 KB more stands in front of it
than the header has. So is that of the records `libgraph.h` has for the privileged registers.

**The result.** Both rows count what they did, 1078 numbers and 189 files: a file closes
only when every distance in front of its records is right, and the preamble's are not.
What moved is the records outside the base's cycle, 3465 of 9544 from 3523 (`tools/build.sh losttext`).

**Not decidable from `aug2`.** The C library's and the compiler's headers: none of their
types is in `.debug`, so their place and size are inside the preamble's unknown
distance. Real newlib text would be used through `tools/setup.sh` once that distance is a
number that it can meet; until then our reduced copies stay.

### What the lost bodies are (2027-01-02)

The question was whose the header text with function bodies is that `Seimei/src/` reads and ours
lacks. Most likely it is the game's own, in several headers: that is by elimination and by what such
headers left in the image, no witness names one. No text of it can be fetched and none is written.

**The measure, per file.** `tools/build.sh textcost --heads`: the units that a file's headers cost in
the base, ours beside them. It is exact where our text in front of the first number is the
developer's; a removed function or a local there makes it too large, a derived helper in the wrong place too small.

| Group | Base | Ours | Files |
|---|---:|---:|---|
| fslib | 13 | 1 | `fslibmc.c` |
| the floor of `Seimei/src/` | 640 to 652 | 0 to 7 | `Param.c` (640, at most), `Fade.c` (641, at most), `DepthAlpha.c` 642, `E044Act.c` and `Event0041.c` 649, `Event0033.c` and `Font.c` 650, `Sprite.c` 651, `Mirror.c` 652 |
| the floor and about 26 | 674 to 676 | 6 to 7 | `Event0001.c`, `0051`, `0032`, `0002`, `0031` |
| the floor and about 163 | 812 to 827 | 6 to 13 | `Model.c`, `Anim.c`, `Draw.c`, `Shadow.c`, `Dizzy.c` |
| the floor and 192 | 841 | 48 | `E032Act.c`, `E034Act.c`, `E035Act.c`; `P008Act.c` 842 |
| the floor and about 380 and more | 1028 to 1101 | 0 to 54 | `Debug.c`, `Ene.c`, `Load.c`, `MyAct.c`, `Drama.c`, `My.c`, `Script.c`, `Game.c` |

- `P004Thk.c` (636) is not the cleanest file, as was said. Its helper `SetHairScale` is at the
  end by our choice. Above the first function, where the prototypes leave 21 lines without code, the
  bytes are the same and the figure is 675. The helper is not moved: that would fit text to the counter.
- **192 belongs to the effects' header.** `E044Act.c` and `E032Act.c` read the same headers here but
  for `Sfx.h`, `SfxCommon.h` and `SfxMatrix.h` (and `DrawMng.h`, 0, and `Map.h`, 1), and differ by 192; `Event0032.c` and `Camera.c` differ by 192 too, with more headers between them. No file that
  reads `SfxCommon.h` or `Sfx.h` is below 837. Ours hold 42 of the 192.
- **26 goes with `Camera.h`**: of the first five event files `Event0041.c` and `0033` do without it,
  four of the five in the group read it, and `Event0031.c` does not here.
- What separates the groups of 163 and 380 is no single header of ours: `Debug.c` reads six of the game's here, without a unit in them.

**What it is not.**

| Candidate | Against it |
|---|---|
| SCE's `eekernel.h`, `sifdev.h`, `libcdvd.h`, `sifrpc.h`, `libmc.h`; the C library's `string.h`, `stdio.h`, `stddef.h` | `libaio.c`, `fslibsd.c` and `fslibmc.c` need them and have 247, at most 207 and 13 units for all their headers |
| bodies under SCE's or the C library's own names: an inline `libvu0.h`, the float wrappers and `fabsf`, `abs` and `toupper` that Metrowerks' MSL is thought to define in its headers (unverified: no PS2 listing was found) | the game calls `sceVu0CopyVector` (47 files), `sinf` (21), `cosf`, `fabsf`, `atan2f`, `abs` and `toupper` in the libraries; files that read such a body would have it expanded |
| enumerations without a tag, strings of static data | 640 of them in one header is no text anyone writes, and unused static data would be in `.debug` |
| fslib's headers | `fslibmc.c` has 13; `fslibscr.c` (at most 708) and `fslibsdsynth.c` (904) stand behind removed functions and decide nothing |

Of SCE's headers only `libvu0.h` and `libpad.h` are not excluded by a number ("What the toolchain puts in front of a file"); nothing speaks for them.

**What speaks for the game's own.** Expansions of such functions are in the image:

- in the effects' header the matrix product, the outer product and the apply-matrix (36 units),
  which are twins of fslib's `fsvu0_` functions, and perhaps the random numbers of 0 to 1 that four effect files expand;
- in the headers that `Anim.c`, `Draw.c`, `Hmd.c`, `Mirror.c` and `My.c` share, the matrix from a position, an
  angle and a scale, at 13 sites. Here it is the macro `MAKE_MATRIX` (`MathUtil.h`), with two more round it
  (`MAKE_MATRIX_AT`, `MAKE_MATRIX_ONCE`) that take an argument once, and the function `NormAngles`. That a text needs those two is how a function reads. Written as ONE function
  `static inline void MakeMatrix(mat, pos, ang, scl)` with the plain text and none of the three,
  all five targets are equal, `.line` and `.debug` of `aug2` too (the five long calls each on one line). Since `Mirror.c` is among them, its header is inside the floor.

**Ruling.** `MakeMatrix` is not landed. Without the keyword it is called, not expanded (25 statements, the limit
is 15), and the bar for the keyword ("The bar for an `inline` exception") is that nothing else gives the bytes: the macro does, as for `MakeRotMatrix` in
`Rta.c`. It would close no number: it costs 10 of the 640 units, and our `NormAngles` has 5 of them already. The other
functions of these headers were not called or cannot be told from macros. Their names, number and text are in no witness, and the
row stays open with that cause.

**What would settle it**: the header itself, or an image of this code base with `.debug` or `.symtab` in which one of these
functions was emitted. The later ELFs are stripped and tell nothing.

### The headers' own macros and constants against the steps (2027-01-02)

Three things in a header move the counter: a function's body, an enumeration without a tag, a string
of a static initialiser. Could our headers' macros and `#define` groups be functions and
enumerations in the developers' text, and is that what is short? `tools/build.sh textcost --fit`
counts every function-like macro as a function (3, its parameters, its statements and locals) and
every run of integer constants as an enumeration, the most either can give. **No file and no
isolated step is met. Nothing of this is landed.**

**Enumerations.** One without a tag costs 1, whether it has 1 enumerator or 60, bare, in a `typedef` or
inside a record; one with a tag costs 0 (small files compiled with the game's row).
The base's `.debug` has 43 different ones, in 24 files:

| Form | Number | Files |
|---|---:|---|
| with a tag, `_MENU_CTRL_STATE_EN`, `_LIST_MNG__LIST_TYTPE_EN` | 28 | the menus, `KuonMsg.c`, `Msg.c`, `msg_util.c`, `List.c`, `TmpMenu.c`, `Rta.c`, `ClothSimulator.c` |
| without, `SND_MODE_MONO`, `AIOC_NONE`, `FSFONT_MODE_TRANS`, `X` | 15 | `Sound/`, `MemoryCard.c` (`Snd.h`'s), `sgh/`, `fslib/`, `libaio.c` |

- So both forms are the developers', each with its own authors, and the larger group's form is free.
  Eleven stand in headers (more than one file lists them), three of them without a tag.
- No enumeration is listed by `Camera.c`, `Model.c`, `Ene.c`, `My.c`, `Main.c`, `Fade.c`, `Map.c`, `Anim.c`,
  `ItemMng.c`, `Dss.c`, `Event.c`, `Script.c`, `Draw.c` or `Drama.c`, where most of our groups are. That does not
  exclude one: an enumeration of which only the enumerators are used is not written to `.debug` (compiled and read).
- No variable, member or parameter that is an integer here is an enumeration in the base: the
  types in `.debug` are equal but for their order (`config/open.aug2.txt`).
- The heap is a second witness where a group stands between two records: an enumerator takes 0x30 bytes, a
  `#define` about 0x10 and its value. In `Snd.h` 64 bytes more between its enumerations and its records
  keep the base's order and 128 break it in all 7 files. `SND_SQSONG_MAX` and its two neighbours are no enumeration, and no function stands there.

**Strings.** No candidate. A static table in a header is in the `.debug` of every file that reads it,
used or not (compiled and read). The base lists two statics of a header in more than one file, `CL_CHOICE` and
`CL_UNCHOICE` (`MGMsg.h`, colours); `s_FuncTable` and `s_pObjList` are different objects of one name.

**The steps.** Two files with nearly the same headers; `short` is the base's difference less ours:

| Header or family | Files | Base | Short | Ours in the other form, at most | Left |
|---|---|---:|---:|---|---:|
| `Camera.h` | `Event0041.c`, `Event0032.c` (`E044Act.c`, `Event0001.c` also 26) | 26 | 26 | 1: `CAM_CTRL_*` | 25 |
| the effects' (`SfxCommon.h`, `SfxMatrix.h`, `Sfx.h`, `DrawMng.h`) | `E044Act.c`, `E032Act.c` | 192 | 151 | 38 and 2: the five macros of `SfxCommon.h`, one of which has `__FILE__` and is a macro | 111 |
| the drawing and model files' | `Mirror.c`, `Anim.c` | 164 | 163 | 25 and 4 | 134 |
| the same | `DepthAlpha.c`, `Model.c` | 170 | 164 | 22 and 7 | 135 |
| `Snd.h`, `SndVoice.h` | `Event0032.c`, `Event0008.c` | 9 | 4 | 2: `SND_DEBUG`, `SND_NO_VOICE`; its macros are macros, below | 2 |
| `Blast.h`; `Riddle.h` | `Event0032.c`, `Event0002.c`; `Event0031.c` | 1; 1 | 1; 1 | nothing in them | 1; 1 |
| `Ene.h`, `MovePath.h`, `Object.h` | `Event0041.c`, `Event0033.c` | 1 | 1 | `ENEACT_*` 1, but `E044Act.c` reads `Ene.h` and is short of the same as `Event0041.c` | 1 |
| `MathUtil.h` | `DepthAlpha.c`, `Mirror.c` | 10 | 5 | `MakeMatrix`, 5 more than now: below | |
| none of ours | `Event0032.c`, `Event0006.c`; `Event0008.c`, `Event0010.c` | 200; 206 | 200; 206 | 0; 1 | 200; 205 |
| `Map.h`, `Param.h` and what comes with them | `P004Thk.c`, `E044Act.c` | 13 | 12 | 0 | 12 |
| fslib | `fslibmc.c` alone | 13 | 12 | 3: `MC_MSG_*`, one each in `sifdev.h` and `stddef.h` | 9 |
| the floor | `P004Thk.c`, the least | 636 | 630 | 34 and 6 | 590 |

- A whole file is short by 375 or more with every macro and group of all its headers in the other
  form (`Filter.c`, the best), `libaio.c` by 241.
- A step of 1 is not a header's for certain: one local that the optimiser removed in the text in front
  of the number is the same 1. fslib's 12 is in doubt for that reason: the next three unequal intervals
  of `fslibmc.c`, among functions of the same making, are short of 11, 5 and 2.
- **`Snd.h`.** `DEBUG_PRINT` as an empty function (3) and one group would be 4. But `Snd.c` has 13 uses
  of it behind its first number, where the interval is the base's, 713. With the function it is 778. So it
  is a macro. `SND_CHECK` returns from its caller, `SND_ARRAY_NUM` needs the array; `SND_CLAMP` would cost 10.
- **`MakeMatrix`** in `MathUtil.h` costs 10 and takes out `NormAngles`, 5, which is the 5 that `Mirror.c` has more than
  `DepthAlpha.c`. It is not an exact fit of the header: `E044Act.c`, `Event0041.c` and `DepthAlpha.c` are now short of
  the same 642, where the first two read `MathUtil.h` and the third does not, so the header's step is what it
  holds, 5. With `MakeMatrix` those two would be 5 over it. `Mirror.c` reads `DrawOT.h`, `Main.h`, `Mirror.h` and `Sprite.h` too. `NORM_ANGLE` as a
  function and one group would give the same 5. No header of ours is read by the function's users and not by these three.
- **Shapes written more than once.** `SfxBugs.c` and `PtclMng.c` each have the random number of 0 to 1 (3) and the matrix
  from three angles and a place (6), which `SfxMatrix.h` has as well. They look like a header's, but the
  interval of `SfxBugs.c` that holds both is the base's, 180, with them in the file and 171 with them in a header. With all of `fslibvu0.c`'s eight functions (92, of
  which we have three) the effects' header is still short.

**Ruling.** An exact fit would have let the keyword in, as attested by the counter. There is none, so
`docs/INLINE_PROOF.md` and the 33 definitions stay, and no group becomes an enumeration on the ground of the counter.
What is short is text that our headers do not have in another form either.

### A header of inline twins of library functions against the steps (2027-01-02)

The effects expand a matrix product, an outer product and an apply-matrix that are `fsvu0_`
functions of fslib under another storage. Could the floor be a FromSoftware header of such twins,
which the game's files read and fslib's own do not? **No: no family has the size, and where twins
were readable the game called the library. Nothing is landed.**

**The size.** `tools/build.sh textcost --costs <source.c>` gives each function in the counter's units (3, its
parameters, its body), from our text of it. The sums are of the functions that the base's `.symtab` names:

| Family | Functions | Units | Against the floor (630 short in `P004Thk.c`, 642 in `DepthAlpha.c`, `E044Act.c`, `Event0041.c`) |
|---|---:|---:|---|
| `libvu0.c`, `sceVu0*` | 42 | 572; 470 without the interrupt lock of 34 of them | 58 to 70 short; 160 to 172 |
| `fslibvu0.c`, `fsvu0_*` | 8 | 92 | 538 to 550 |
| `fsmmoCalc.c` | 7 | 77; 122 with its helpers | 508 or more |
| `MathUtil.c`, `Math_*` | 12 | 197 | 433 or more |
| `libdma.c` | 19 | 176 | 454 or more |
| `util.c`; `Memory.c`; `List.c`; `String.c`; `rta_util.c`; `StaticList.c` | 2 to 9 each | 50; 94; 117; 39; 20; 85 | 513 or more |
| `libkernl`, the small ones (24 units at most) | 213 | 2036 | 1394 too many |
| libc's strings; libm's small ones; `libgraph`'s small ones | 3; 11; 14 | 26; 140; 173 | 457 or more |

- None of 116 sums (the library sources and the game's helper files, whole and their small functions
  alone) is between 625 and 647; the nearest are 622 (libmpeg's `mpc.c`, the small ones), 605 (`Draw.c`) and 590 (`libcdvd`). Of two together 91 of 6670 are, of three 5451 of 253460.
  So a union that fits is no evidence. `libvu0.c` and `fslibvu0.c` together are 664, and six of the eight are the same functions twice.
- The other steps are hit by single sums only where the files cannot want the family: 163 to 170 by
  `fsmfstrm.c` and libmpeg's `init.c` (167 each) for `Model.c`, `Anim.c`, `Draw.c`; 200 to 206 by `MmoFsFontDraw.c`
  (205) and `mpg.c` (203) for `Event0006.c` and `0010`; what the effects are short of, 151, by none:
  149 are `videoDec.c` and the kernel's patches. `libaio.c`'s 246: none from 241 to 247. 26 (`Camera.h`): libc's `locale`.
- The effects' 192 is not the `fsvu0_` set, which is 92 as a whole and of which three are in our headers.

**The bytes.** Twins that a file reads are used in it. Of VU0 twins there is no trace outside the effects:

- 9 of the 193 game sources have a VU0 instruction: six effect files and `SfxCommon.c`, `DrawOT.c`
  (the effects' matrix product, which it already takes from `SfxCommon.h`), and `MathUtil.c` (its own statement in
  `Math_GetDist`). No file by which the floor is measured is among them.
- The files call the library, in the effects as elsewhere:

  | Function | `sceVu0*`, effects | elsewhere | `fsvu0_*`, effects | elsewhere | expanded in the effects and `DrawOT.c` |
  |---|---:|---:|---:|---:|---|
  | CopyVector | 149 | 246 | 0 | 51 | no |
  | AddVector | 65 | 15 | 0 | 24 | no |
  | SubVector | 33 | 18 | 0 | 10 | no |
  | ScaleVector | 92 | 19 | 0 | 35 | no |
  | Normalize | 38 | 12 | 0 | 13 | no |
  | ApplyMatrix | 74 | 36 | 0 | 2 | yes |
  | MulMatrix | 0 | 32 | 2 | 5 | yes |
  | OuterProduct | 0 | 0 | 0 | 2 | yes |

  The effects call neither `sceVu0MulMatrix` nor `sceVu0OuterProduct`, which they have as twins (`fsvu0_MulMatrix` twice), and call the library
  377 times for the five of the set that they do not expand. So their header had those three and not the set.
- A twin of a system call, an interrupt lock or a cache function would leave `syscall`, `di`, `ei`, `mfc0`, `sync` or `cache`
  in a game function: there is none. `sqrt.s` is in 11 of the files, and it is what the compiler makes of
  `sqrtf` from its prototype. `memcpy`, `memset`, `strcpy` and `fabsf` are called (128, 187, 39 and 10 times).

**Names.** The `SFX_` names in `SfxCommon.h` and `SfxMatrix.h` are ours, made from the effects' own prefix
(`SFX_Create_OnDir`), and marked derived; the image names the `fsvu0_` functions only. They stay.

**What is left.** The floor is not text of a library that we have. Functions nobody called leave nothing, so
neither this nor the two sections before can say what it was.

### What the toolchain puts in front of a file, and a bound from the libraries (2027-01-02)

Could the units that our headers are short of be no functions at all, but something the compiler, an option
or a kind of declaration adds? **No. Nothing is landed in the sources.** All tests are small files or our headers,
compiled with the real `mwccps2` and read at the number of a static behind the text.

- **Options.** An empty file, and 20 each of prototypes, `extern` variables, records, `typedef`s, macros, enumerations
  without a tag, inline functions and constants, under the game's row and 66 variants of it (`-g`, `-sym`, each
  `-inline` and `-opt` setting, `-str`, `-enum`, `-sdatathreshold`, `-msext`, `-gccinc`, `-RTTI`, `-Cpp_exceptions`, `-ansi` and
  others): the counts are the same wherever the text compiles, but for C++ below. The 11 builds here from 3.0b38 to 3.0.1b119 that
  run give the same counts too. 66 rarer forms of declaration cost 0 or what `tools/text_cost.py` says.
- **Each header alone.** 217 of our 220 headers compile by themselves, and the compiler's count is the model's in all.
- **Prefix file and precompiled header.** `-prefix` with a text or a `.mch`, and `#include` of a `.mch`, give the number that the
  text gives. A precompiled header restores the counter it ended with. So either is possible for the common header, and the number does not tell.
- **C++.** Here a record without a tag costs 1. But such a record is then named in `.debug` by its `typedef` or `@class`, where C has
  `@anon<n>`. The base has `@anon<n>` and no `@class`, all its units say C, and its function names are not mangled.
- **Counts of declarations.** Of 87 files with a number from the reading of the text, what is short was fitted to 15 counts of what
  their headers hold (prototypes, parameters, records, members, `typedef`s, variables, macros, names and so on). In `Seimei/src/` the best
  single one explains 41% (parameters, 95 units rms), and all together with a constant of 596 leave 95 rms and 2 of 84 files within 3.
  `fslibmc.c` has 71 prototypes and is short of 12, `libaio.c` 130 and 246, `P004Thk.c` 253 and 630.

**The bound.** FromSoftware's libraries under `src/fslib/` have no `.debug`, so `--heads` leaves them out, but `.symtab` has numbers of theirs:

| File | Number, base and ours | What it says |
|---|---|---|
| `fsmmo/fsmmo.c` | 337, 430 | given behind the last line; the functions that are linked take 291 of it, so all its headers hold 46 at most. It uses the kernel's calls, the DMA and GIF registers and `libgraph` |
| `fsmpg/disp.c` | 193, 16 | its first function: the headers hold 182 at most. It uses `libpkt`, `libdma`, `libgraph`, `GS_CSR` and the GS records |
| `fsmpg/videoDec.c` | 127, 89 | short of 38; `libmpeg` |
| `fsmfstrm/strm.c`, `fssdivag/fssdivag.c` | 83, 22; 197, 135 | short of 61 and 62, removed functions included |
| `fsmmo/MmoFsCConv.c` | 29, 29 | equal; it needs no header but its own |

So the floor is not in `eekernel.h`, `eeregs.h`, `eestruct.h`, `libgraph.h`, `libdma.h`, `libpkt.h` or `libmpeg.h`, as far as the libraries
read the same release of them as the game. Accessor functions for each hardware register, which would have had about the size, are out with that.
`libpkt.h` and `libdma.h` are not the drawing files' step either: `DepthAlpha.c` reads `libpkt.h` and is at the floor.

**Emitted copies.** A header's function whose address is taken, or that is too long to expand, is emitted in each file that uses it. In none of
the five images does a small local function stand in two of the game's objects under one name with one body. The equal bodies (512 bytes at most)
are `setup`, `Copy`, `kCopy` and `GetEntryAddress` in `libkernl`'s patches and `setD4_CHCR` in `libipu`, all SCE's, and states of
enemies that were copied with their file (`E003ActStay`, `E011ActStay`, `E016ActStay` and the like). The later images have 13 functions
that `aug2` lacks, each in one object.

### What the sources hold between two numbers: the counter inside the files (2027-01-02)

Behind the headers' amount ("What a header held") 71 of 109 files have intervals of their
own in which the base's counter advances by another amount than ours. Each is a place where
the developers' text had something that left no byte, no line row and no `.debug` entry.

**The model.** `tools/text_cost.py` reads a whole source and gives the counter at each
construct; its docstring has the costs of a body's constructs. They were measured with small
files under the game's flags (3.0b38). `--check` holds them against our own build: 1065
numbered symbols of 209 objects, all where the model has them or, for an `@<n>`, behind the
end of the source. A second test, not tracked, put a static into every function of every
game file and read its number: 3251 of 3251 as modelled. Two limits:

- Only the reading of the source is a function of its text. Behind its last line the
  counter goes on while code is made (each expansion counts its arguments, locals and
  labels again, a copied record 2 an element), and that part has no model. A text is tried
  there by compiling it.
- An `@<n>` behind the end of the source is a number of that second part, and the model
  says nothing of it.

**The places.** `tools/build.sh textcost --lost` lists them, and `docs/aug2/WHOLE_FILE.md`
keeps the list: 222 of 940 intervals, and in two ours is more.

**What was written.** One text, which we had in another place: `SetTm2Ext` (`Tex.c`) stands
behind `SetTm2Data` and not in front of it. `SetTm2Data` names two strings one after the
other, `"tm2"` through this helper, and their numbers are 26 apart in the base and were 1
apart in ours. So the first was numbered in the code of something defined further down that
has the string, and the helper has it. In the 25 free lines behind `SetTm2Data` the
interval is equal; what it lacked is in the interval before it now (30, it was 7). Bytes, line
table and `.debug` are the base's as before. Four other functions have such a pair (in `Load.c`, `Binder.c`,
`MemoryCard.c` and `PtclMng.c`); no helper of ours explains theirs.

**What is refused.**

- *A helper's place by its amount.* Each derived helper was tried in every gap that has
  its lines, in the files up to `PtclMng.c` in the link's order (2097 trials; the effect, menu
  and minigame files behind it were not run). Six helpers close an interval of 6 or more to
  exactly 0, and seven leave 3: that is chance. `DrawShadowSprite` closes one of 8 at a place
  that the order of `.debug` contradicts (its comment). So the amount moves no helper; `SetTm2Ext` moved for its string.
- *A construct by its amount.* 1 is an unused local, an `else`, a `default` or a label; 2 an
  unused local with an initialiser that is an array or a record, an empty `if`, or two
  locals. mwccps2 does not list an unused local, so none has a name, and it leaves nothing in
  the other four images either. "Text that only a counter held is gone"
  (the audit's first pass) stands.

**Ours is more at two places.**

- `Binder.c` behind `CalcHash`: 38, with 116 less in the interval behind it. The string
  `"All.bnd"` is numbered before the code of `CalcHash` and `GetAllBindInfo` is made in the base
  and behind it in ours. So a function that the link removed stood further down and named
  that file. That is what `GetAllBindPath` was written for, which the audit's first pass took
  out; it stays out, since its body has no witness.
- `FrontEnd_Card.c` from `_CardFuncs_Draw_CrossFade` to `_Action`: 9. The derived helpers of this
  file are expanded more often than what the developers had there. Each of their 32 calls was
  written out in turn: nine keep the bytes and move this interval, and they take 2, 4, 6 or 8 away, so none explains the 9
  and several pairs and triples go past it. `alpha` declared before `color` in the cross fade
  takes the odd 1, and the order of the locals in `.debug` refutes it. Left as it was.

**The narrow sites**, where one construct would do. Lines are those of `aug2`'s own text
(`build/aug2/tree/`); where free lines mark the spot they are named.

| File | Function, lines | Lacks | What fits |
|---|---|---|---|
| `Binder.c` | `SetAllBindInfo`, 164-170 | 1 | a local before `CdRMode` (one free line there) |
| `Event0006.c` | `PlayS0006Event000` to `PlayS0006Event001`, 147-295 | 3 | locals, or `default` labels |
| `Event0010.c` | `PlayS0010Event002` to `PlayS0010Event003`, 401-491 | 2 | the same |
| `Event0051.c` | `PlayS0051Event000`, 176-202 | 1 | a local of a block, an `else` or a `default` |
| `EtcEvent.c` | `EtcEventMng_EneExtGeneEvent_Start_Room`, 219-239, and `_Start_Corpse`, 242-258 | 1 each | a local at the two free lines before `size` in each loop |
| `ItemMng.c` | `_InitSequenceData`, 961-1008 and 1055-1111 | 4 each | two locals with initialisers in the 30 and 39 free lines behind each player's books |
| `Drama.c` | `SetDramaData`, 207-261 | 2 | not known |
| `Title.c` | `TitleDraw`, 3077-3279 | 1 | not known |
| `FrontEnd/FrontEnd_Card.c` | `_CardFuncs_Draw_Vanish` to `_CardFuncs_Draw_Reload`, 817-848 | 2 | two locals, `w` and `h` as in the cross fade, but using them changes the bytes |
| `Movie.c` | `SetKuonMovie`, 60-85 | 3 | not known |
| `menu/KnMenuModel.c` | `KnMenuModelMng_Draw`, 605-619 and 620-767 | 2, 3 | not known |
| `menu/KnMenuModel.c` | `KnMenuMedelDrawMap`, 1016-1019, 1020-1042, 1042-1126, 1126-1151, 1151-1226 | 2, 2, 1, 2, 3 | the first lies among the declarations: locals |
| `menu/menu_util.c` | `Menu_DialogDraw`, 7101-7123 | 1 | not known |
| `MiniGame/GameFunc.c` | `MGChoisePiecePlayer`, `MGChoiseDiePlayer` and the function behind each, and their two-player forms, 864-968, 1355-1384, 2164-2369 | 2 each, ten times | two locals; the functions of this kind that have the free line behind the `{` lack them, `MGDiceThrowPlayer1` without that line does not |
| `sfx/SfxMng.c` | `__SFXMNG_Karyu_Init`, 3658-3665, and the interval behind it | 2, 2 | one compound literal more without an image: 2 where it stands and 2 at the function's end |
| `sfx/SfxDraw.c` | `SfxDraw_DrawSprite_Wld` to `SfxDraw_DrawSprite_Wld2Pt`, 302-338 and 338-538 | 1, 1 | not known |
| `sfx/SfxTracer.c` | `_DrawCross` to `_DrawBelt`, 352-633 | 4 | a small removed function (150 free lines) |

The large ones (100 and more in `Anim.c`, `Camera.c`, `Draw.c`, `Map.c`, `Dizzy.c`, `menu_util.c`,
`SfxDraw.c`, `SfxMng.c` and others) lie where many lines are free: functions that the link
removed ("Link-removed functions").

**The result.** One interval more is equal. The rows `.symtab numbers` and `.debug order` count what
they did: every number also carries the amount of its headers.
