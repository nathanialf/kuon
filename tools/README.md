# tools

| tool | what it does |
|---|---|
| `setup.sh` | idempotent host setup: the venv from `requirements.txt`; wibo, the Metrowerks compiler, assembler and linker, ee-gcc 2.9-991111 and 2.96, and the VU assembler `dvp-as` (built from a pinned commit) into `tools/cc/`; the git hooks |
| `kuon_version.py` | the target slug (`VERSION`, or the first configured: `aug2` on `main`), its paths, the disc table with each target's gate, the compiler build (`pal` has its own; `jpn` and `kor` have `aug2`'s) |
| `extract_elf.py` | reads the boot ELF from the user's disc image into `baserom/<slug>/` and checks or records its SHA-1 |
| `survey_elf.py` | the function list `config/functions.<slug>.txt`, and `docs/SURVEY.md` with `--md`. A base with a symbol table (`aug2`) gives the list itself; a stripped one (`usa`) is scanned for boundaries |
| `gen_ninja.py` | writes `build.ninja` from `config/matched.<slug>.txt` and `config/flags.<slug>.txt`; fails on a source no row names and on a `.vsm` no `.dsm` includes |
| `compile_game.py` | compiles the game's sources in one `mwccps2` process, in link order and in the state the developer's process had; `quick_diff.py` and `line_check.py` compile single files through it |
| `link_kpatch.py` | links the kernel patch code of `src/sce/libkernl/kpatch/` at its address and writes it as an array header under `build/<slug>/kpatch/` |
| `gen_data_inc.py` | writes the initialisers `config/data.<slug>.txt` names from the user's ELF to `build/<slug>/inc/` ("Values" below) |
| `test_gen_data_inc.py` | the self-test of `gen_data_inc.py`'s `expr=` and `from=` options and of its string pointers, on made-up input |
| `gen_link.py` | writes the stub objects for unclaimed ranges from the user's ELF, and the linker command file and object list; reads the base's symbol table for the addresses of names, for what the developer's link stripped and for where each kind of section starts |
| `relay_symbols.py` | pairs `aug2`'s functions and data objects with those of a stripped target and writes the names it can place, with a class per row ("Names for the other targets" below) |
| `check_elf.py` | `--gate`: the rebuilt ELF against the base. `aug2`: the loaded segment (address, memory size, every byte); the others: the whole file's SHA-1. On failure the first differing addresses and their owners |
| `quick_diff.py` | compiles one source and compares each of its functions and initialised variables with the base at its address, relocated fields included (symbol plus addend); names what it could not compare and why; prints the rows to claim |
| `line_check.py` | a report, not a gate: compiles game sources with `-g` and compares each function's line table with the base's; says where equal bytes hide another text |
| `counter_check.py` | a report, not a gate: compares the numbers the compiler gave its local symbols (`@<n>`, `<name>$<n>`) with the base's; constructs without bytes or lines count in them |
| `fidelity.py` | a report, not a gate: runs the two above over every landed game source and prints one table per directory |
| `progress.py` | `docs/<slug>/progress.json` and `PROGRESS.md`, only on a tree that passes the gate |
| `build.sh` | `setup`, `regen`, `gate`, `gate-all`, `progress`, `progress-all`, `survey`, `debug`, `lines`, `counters`, `fidelity`, `clean` |
| `format.sh` | clang-format over `src/` (`--check` in the hook) |
| `check_no_rom.sh` | IP-safety scan of staged or tracked files |
| `check_dev_native.py` | refuses compiler-steering constructs in `src/`, and the `inline` keyword outside `src/sce/` and `src/include/`; ruled exceptions in `dev_native_allow.txt`, one row per site |
| `proof/inline_proof.py` | the proof behind the 29 `inline` definitions: every option, pragma, keyword, structure and build of the compiler tried in their place, then the landed game sources with other texts; `--check` against `docs/INLINE_PROOF.md` |
| `proof/ptclmng_proof.py` | the proof behind the integer conversion at five uses in `PtclMng.c`: the image, the compiler's makers of temporaries, the texts tried, the file with other texts; `--check` against `docs/PTCLMNG_PROOF.md` |
| `proof/sghmode_proof.py` | the proof behind the emptied `switch` in `sghMode.c`: the image, the compiler's passes, the kinds of text tried, the landed switch with each part taken out; `--check` against `docs/SGHMODE_PROOF.md` |
| `check_content.py` | refuses a bulk content table typed into the game's source; exceptions in `content_allow.txt`, one row per symbol with its reason (`--self-test`) |
| `install_hooks.sh` | installs the pre-commit and pre-push hooks |

`debug_dump.py` (`tools/build.sh debug`) decodes the Metrowerks debug
sections of a base ELF that has them into `baserom/<slug>/debug/`: one text
file per source file with its functions (parameters, locals, line numbers),
variables and types, and `tu_map.txt`, `types.txt` and `index.txt` over all
of them. It is a listing of the user's own ELF: it stays untracked
(`docs/LEGAL.md`) and the tool writes nowhere else. It ends by checking
itself against the ELF's symbol table.

`line_check.py` (`tools/build.sh lines [FILE...]`) reads the base's `.line`
with `debug_dump.py`'s reader. Its verdicts, the line-break classes it counts
apart and what it cannot see are in its docstring; the detail goes to
`build/<slug>/line_check.txt`, which holds the base's line numbers and stays
untracked.

`counter_check.py` (`tools/build.sh counters [FILE...]`) works the same way on
the numbers in local symbol names, a third witness beside bytes and lines. It
is its own tool because it needs neither `-g` nor a line table, reads the
symbol table and relocations instead, and judges intervals, not functions.
The cost of each construct and the limits are in its docstring; the detail
goes to `build/<slug>/counter_check.txt`, untracked.

`../build.sh` runs setup and extraction when needed, then the gate.
`tools/cc/` is fetched by `setup.sh` and is not tracked.

## Values

The values a source file with code initialises are typed. A content table or a
very long run of values is not committed (`docs/LEGAL.md`, "Content tables and
constants in code"): the source keeps the definition and includes the values:

```c
static float s_acosf_table[2001] = {
#include "rta_util/s_acosf_table.inc"
};
```

and `config/data.aug2.txt` has one row for it, which holds names only:

```
src/Seimei/src/rta_util.c s_acosf_table
```

The path is `<source's base name>/<symbol>.inc`. The type, the record layout,
the enumerators and the count come from the base's debug information, the
values from its bytes, pointers and strings from its relocations. An array or
record a function initialises is `<function>.<local>`, in the row and in the
path (`"ItemMng/_InitSequenceData.aP0_Tool.inc"`), inside the function's own
braces. `hex=<member>` writes a member in hex (`hex=*`: every integer),
`text=<member>` an `unsigned char` array as a string. `type=` and `image=`
are for what the debug information does not describe. `expr=` and `from=` write
a member as a run-time expression whose number per row is decoded from the
function's code (`docs/BUILDING.md`). All of them, and what the tool refuses,
are in its docstring. A variable the developer's link stripped
(address 0 in the debug dump) has no values in the image: no row can name it.

`quick_diff.py` writes the source's files before it compiles; `ninja` writes
them all before the compiles that include them. After adding a row run
`tools/build.sh regen`. `gen_ninja.py` refuses a row whose source does not
include its file, and `check_no_rom.sh` any tracked `.inc`.

## Names for the other targets

`relay_symbols.py <usa|pal|jpn|kor>` reads `aug2`'s ELF (symbol table,
relocations), its listing (`tools/build.sh debug`, for the source files) and
the other target's ELF, all under `baserom/`. It writes names, addresses, sizes
and classes, never a byte, to `build/relay/`:

- `symbol_addrs.<slug>.txt`, in the format of `config/symbol_addrs.<slug>.txt`:
  `<name> <address> # <class> <kind> <size> <source file>`. A row that begins
  `#=` is a comment to `gen_link.py`: a static's name at several addresses;
- `report.<slug>.txt`: counts, checks, the files that differ, every changed
  function with its evidence, and what could not be paired with the reason.

`--compare <symbol_addrs file> [<source dir>]` adds how the names of an existing
tree agree. The classes are in `docs/TARGETS.md`, "Names for the other
targets", and in the tool's docstring. It runs on `main`, for any target whose
ELF has been extracted, and never writes under `config/`.

## What the generated link follows

Facts of the developer's `aug2` link, measured on the base's symbol table
(`docs/DECISIONS.md`, "D2, link", "D2 link fact, `.sbss`" and "The generated
command file has the developer's structure"), that
`gen_link.py` writes into `build/aug2/kuon.lcf`:

- the order and the alignments of Metrowerks' command file: crt0, then
  `.text`, `.vutext`, `.data`, `.rodata` under `ALIGNALL(8)`, `.sdata` and
  `.sbss` under `ALIGNALL(4)`, `.bss` and `COMMON` under `ALIGNALL(8)`, with
  the words that file writes itself. A stub that has to start off its kind's
  alignment gets `ALIGNALL(4)`, which means a claim beside it is incomplete;
- `_gp`, `_heap_size`, `_fbss`, `__data_*`, `__bss_*` and the rest are
  formulas the linker computes; the tool stops when a formula does not give
  the value in the base's symbol table;
- alignment fill is the linker's and goes into no stub;
- a variable the sources define and the base's table lacks was stripped, so
  it is not named in `FORCE_ACTIVE`;
- `_stack`, `_stack_size` and `_align_segment` are constants in the
  developer's file too; their values are read from the base's symbol table.

A stripped base (`usa`, `pal`) has no symbol table to give the places: there
only `_gp`'s formula and the alignment of the claimed kinds are written.

## config

| file | what it holds |
|---|---|
| `sha1sums.aug2.txt` | the whole base ELF's SHA-1, which identifies the input; never edited |
| `matched.aug2.txt` | `<lo> <hi> <section> <source>`: the ranges tracked source produces |
| `functions.aug2.txt` | `<address> <size>`: the function list from `survey_elf.py` |
| `symbol_addrs.aug2.txt` | `<name> <address>` for the few names the base's symbol table does not give or gives more than once, and that are not `FUN_<addr>` or `D_<addr>` |
| `data.aug2.txt` | `<source> <symbol> [options]`: the definitions whose values are written at build time |
| `flags.aug2.txt` | compiler word and flags by source path prefix, the longest prefix wins: `mwcc`, `mwcc52` (the later CodeWarrior build of `src/fslib/fsmmo/`), `mwas` (CodeWarrior's assembler), `eegcc`, `eegcc_as210`, `eegcc296`, `dvpas` (the VU assembler) (`gen_ninja.py`) |
