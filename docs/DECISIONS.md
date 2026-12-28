# Decisions

Each decision states what was measured, how to measure it again, and what
stays open. A decision changes only on new measurements over the region it
covers, never on one function's diff.

## D1 The game's compiler: Metrowerks mwccps2 3.0 build 38 to 52, `-O4,p`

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

- Chosen: `mwcps2-3.0b52-030722`, `-O4,p` (`tools/kuon_version.py`,
  `config/flags.usa.txt`).
- Open: builds 38, 50 and 52 are not yet told apart. The first function
  that distinguishes them settles it; until then 52 is a choice, not a
  finding. Other flags (`-inline`, `-str`, `-sdatathreshold`, `-fp`) are at
  their defaults and unmeasured.
- The ELF's `.comment`, `MW MIPS C Compiler (2.4.1.01)`, does not name the
  compiler: every `mwldps2.exe` from 2.4 to 3.0.1b119 holds that string
  (`strings`), and objects from build 52 carry `(3.0.0)`. The linker writes
  it.
- Independent agreement: the Mulberry project builds the same ELF's game
  code with `mwcps2-3.0b52-030722 -O4,p`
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
- Open: the developer's own command file (segment names, how `_gp`, the
  stack and the heap were set) is not recoverable from the ELF beyond what
  the bytes fix.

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
  Held, each equal to the base but refused by
  `tools/check_dev_native.py`'s ban on inline assembly until the
  maintainer rules on SCE's own assembly (ICO's checker allowed a block
  whose template is a machine-only instruction): libgraph `graph006`,
  `graph007`, `graph016` (an `__asm__("sync")` statement) and
  `libkernl/cache.c` (functions typed as file-scope assembly: `cache`,
  `mfc0`). Also held: `graph029` (three candidate addresses); two libc
  members (need the libc prefix's `-fno-builtin` row and headers); five
  members that carry data sections (each needs its data placed).
- Open: these functions do not fix the compiler release or flags of an
  SDK 2.8.0 archive (ICO's 2.2.x archives were 2.9-991111; SCE moved to
  later ee-gcc releases), nor the assembler. Each archive is measured as
  its functions land. The libc at 0x124000 and up (ICO's `strlen`,
  `strcmp`, `atoi`, `_Bfree` are found there) is not yet attributed.
- A library function's name is a fact when its bytes equal a build of
  source that carries the name. The callees a matched function names
  (`sceGsGetGParam`, `VSync`, `VSync2` in `config/symbol_addrs.usa.txt`)
  are named by that call site and become facts when they are matched
  themselves.

## D4 Names

The ELF is stripped and the disc ships no map. Functions and data are named
by address until a string in the image or byte equality with a build of
known source names them (`CLAUDE.md`, "Names"). Names from other
decompilation projects are not imported.

What was read from Mulberry (https://github.com/weirdbeardgame/Mulberry),
2026-12-28, and nothing else: its README, `configure.py` (compiler build,
flags, that it links with `mwldps2` and a command file), the first forty
lines of `config/SLUS_210.07.inc.lcf` (the `MEMORY` and `SECTIONS` layout:
a `main` and a `heap` segment), the first seventy lines of
`config/kuon.yaml` (its SHA-1, `gp_value`, section order) and the totals of
`config/report.json`. No source file, symbol list or function name of its
was read or copied. D1 and D2 rest on this tree's own measurements; Mulberry
is cited there as agreement only.

## D5 Publishing

Local only until the maintainer says otherwise (2026-12-28). The Pages
workflow and dashboard are in the tree and are checked by assembling
`_site/` locally.
