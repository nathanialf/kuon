# tools

| tool | what it does |
|---|---|
| `setup.sh` | idempotent host setup: the venv from `requirements.txt`; wibo, the Metrowerks compiler, assembler and linker, ee-gcc 2.9-991111 and 2.96, the VU assembler `dvp-as` (built from a pinned commit) and the GCC source of libgcc's `_eh.o` into `tools/cc/`; the git hooks |
| `kuon_version.py` | the target slug (`VERSION`, or the first configured: `aug2` on `main`), its paths, the disc table with each target's gate, what holds a target back (`held`), the compiler build (`pal` has its own; `jpn` and `kor` have `aug2`'s) |
| `extract_elf.py` | reads the boot ELF from the user's disc image into `baserom/<slug>/` and checks or records its SHA-1 |
| `survey_elf.py` | the function list `config/functions.<slug>.txt`, and `docs/SURVEY.md` with `--md` (`docs/<slug>/SURVEY.md` for another target than `aug2`). A base with a symbol table (`aug2`) gives the list itself; a stripped one (`usa`, `pal`, `kor`) is scanned for boundaries |
| `irx_survey.py` | the tables of `docs/IRX.md`: FromSoftware's IOP modules, read from the user's disc images, the newer version paired with the older; writes no file |
| `version_text.py` | the text one target compiles: a shared source without the `VERSION_<SLUG>` lines of the others, in `build/<slug>/tree/` (a `.vsm` in `build/<slug>/vu/`); checks the blocks (`--self-test`) |
| `gen_ninja.py` | writes `build.ninja` from `config/link_order.<slug>.txt` and `config/flags.<slug>.txt`; fails on a source the link order does not list and on a `.vsm` no `.dsm` includes |
| `compile_game.py` | compiles the game's sources in one `mwccps2` process, in link order and in the state the developer's process had, by the developer's paths; `quick_diff.py` and `line_check.py` compile single files through it |
| `link_log.py` | shows what the linker said: the definitions ignored in the SDK's second reading by number, everything else whole; the log is `build/<slug>/kuon.elf.log` |
| `link_kpatch.py` | links the kernel patch code of `src/sce/libkernl/kpatch/` at its address and writes it as an array header under `build/<slug>/kpatch/` |
| `gen_data_inc.py` | writes the initialisers `config/data.<slug>.txt` names from the user's ELF to `build/<slug>/inc/` ("Values" below) |
| `test_gen_data_inc.py` | the self-test of `gen_data_inc.py`'s `expr=` and `from=` options and of its string pointers, on made-up input |
| `kuon_elf.py` | what the other tools read from the base ELF (segment, symbol table), from the link order, and from the link map: which source each address comes from |
| `relay_symbols.py` | pairs `aug2`'s functions and data objects with those of a stripped target and writes the names it can place, with a class per row ("Names for the other targets" below) |
| `check_elf.py` | `--gate`: the rebuilt ELF against the base. `aug2`: the loaded segment (address, memory size, every byte), then the rest of the file by `whole_file.py`; the others: the whole file's SHA-1. On failure the first differing addresses and their owners. `--report` runs `file_report.py` |
| `whole_file.py` | the part of `aug2`'s gate beyond the loaded segment: headers and padding, sections, symbols, relocations, and `.debug` file by file as a graph of records; allows what `config/open.<slug>.txt` names, prints it, and fails on any other difference and on a row that has become equal |
| `file_report.py` | a report, not a gate: the whole file against the base, one line per header and section, and what `.debug`, `.line` and the symbol numbers differ in per source file; `tools/build.sh report` writes it to `docs/<slug>/WHOLE_FILE.md`, the detail (names and types of the base) to `build/<slug>/file_report.txt`, untracked |
| `names_report.py` | a report, not a gate: which names of the tree the base has and which are derived, whether each derived one is marked; `--write` puts the table into `docs/NAMES.md`, `--check` compares it |
| `quick_diff.py` | compiles one source for the target `VERSION` names (a stripped one gets its names from the relay table, below) and compares each of its functions and initialised variables with the base at its address, relocated fields included (symbol plus addend); names what it could not compare and why |
| `line_check.py` | a report, not a gate: compiles game sources with `-g` and compares each function's line table with the base's; says where equal bytes hide another text |
| `layout_lines.py` | puts each function and statement of a game source on the line the base's `.line` gives it, by white space alone, and proves the tokens and the object unchanged; the formatter of record of those sources ("Layout" below) |
| `counter_check.py` | a report, not a gate: compares the numbers the compiler gave its local symbols (`@<n>`, `<name>$<n>`) with the base's; constructs without bytes or lines count in them |
| `text_cost.py` | a report, not a gate: what each header's text costs the compiler's counter and heap, and how the base's type records fit it; `--check` holds the cost model against our own build |
| `fidelity.py` | a report, not a gate: runs the two above over every landed game source and prints one table per directory |
| `progress.py` | `docs/<slug>/progress.json` and `PROGRESS.md` from the link map, only on a tree that passes the gate: the functions, and for each part of the segment the bytes of the objects, of the linker (alignment, command file) and of the content tables |
| `build.sh` | `setup`, `regen`, `gate`, `gate-all`, `progress`, `progress-all`, `survey`, `debug`, `lines`, `layout`, `counters`, `fidelity`, `report`, `tools`, `missing`, `clean` |
| `format.sh` | the formatter over `Seimei/` and `src/` (`--check` in the hook): `layout_lines.py` for the game's sources it owns, clang-format for the rest |
| `check_no_rom.sh` | IP-safety scan of staged or tracked files |
| `check_dev_native.py` | refuses compiler-steering constructs in `Seimei/` and `src/`, and the `inline` keyword outside `src/sce/` and `src/include/`; ruled exceptions in `dev_native_allow.txt`, one row per site |
| `proof/inline_proof.py` | the proof behind the 31 `inline` definitions: every option, pragma, keyword, structure and build of the compiler tried in their place, then the landed game sources with other texts; `--check` against `docs/INLINE_PROOF.md`; part `hit` reads `build/jpn/` too |
| `proof/ptclmng_proof.py` | the proof behind the integer conversion at five uses in `PtclMng.c`: the image, the compiler's makers of temporaries, the texts tried, the file with other texts; `--check` against `docs/PTCLMNG_PROOF.md` |
| `proof/sghmode_proof.py` | the proof behind the emptied `switch` in `sghMode.c`: the image, the compiler's passes, the kinds of text tried, the landed switch with each part taken out; `--check` against `docs/SGHMODE_PROOF.md` |
| `proof/audit.py` | the audit of the exceptions (F21): every flag, link setting, allowed exception, assembly statement and derived text taken out or written the plain way, and what then differs; `--check` against `docs/AUDIT.md` |
| `check_content.py` | refuses a bulk content table typed into the game's source; exceptions in `content_allow.txt`, one row per symbol with its reason; each target's own text is counted (`--self-test`) |
| `check_shared_layer.sh` | the shared layer (this directory without its two allow lists, `build.sh`, `.github/`, `docs/index.html`, `.clang-format`, `.gitignore`) is main's, file for file, on the branch of a target; the pre-push hook runs it there |
| `carry_to_branch.sh` | brings main's work to the branches of the targets: `layer`, the shared layer alone, or `tree`, with the target's sources, configuration and documents; scanners, gate and commit for each (`docs/BUILDING.md`, "The target branches") |
| `target_tree.py` | main's tree for one target, without version blocks and without what only other targets have; `carry_to_branch.sh tree` runs it |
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

### Layout

`layout_lines.py` (`tools/build.sh layout FILE...`) is the formatter of the
game's sources, because no clang-format setting can say on which line a
statement stands. clang-format still gives the indents, the spaces within a
line and the natural line breaks, with `.clang-format`; from one statement to
the next the tool then puts in or takes out blank lines and line breaks until
each stands on the base's line. It reads the base's lines at run time; a source
carries nothing of them but its layout, and blank lines stand where the
developer's text is not known. `tools/format.sh FILE` runs it after an edit and
`tools/format.sh --check`, in the hook, asks that a file is as the tool lays it
out. Blank lines can be moved by hand between two statements the base places;
the tool keeps them. `NOT_YET` in the tool names the sources still formatted by
clang-format alone. Its docstring has the rules and what it refuses: a `room`
line names a helper, declaration or comment that stands where the developer's
file had no lines for it, so it stood elsewhere.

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
Seimei/src/rta_util.c s_acosf_table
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
function's code (`docs/BUILDING.md`). `count=` and `place=` are for a target whose
ELF is stripped and whose table differs from `aug2`'s in length or contents. All of them, and what the tool refuses,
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

- `symbol_addrs.<slug>.txt`, in the format of a branch's `config/symbol_addrs.<slug>.txt`:
  `<name> <address> # <class> <kind> <size> <source file>`. A row that begins
  `#=` is a comment to the tools that read the file: a static's name at several addresses;
- `report.<slug>.txt`: counts, checks, the files that differ, every changed
  function with its evidence, and what could not be paired with the reason.

`quick_diff.py` reads the first file for a stripped target.

`--compare <symbol_addrs file> [<source dir>]` adds how the names of an existing
tree agree. The classes are in `docs/TARGETS.md`, "Names for the other
targets", and in the tool's docstring. It runs on `main`, for any target whose
ELF has been extracted, and never writes under `config/`.

## The link

`config/link.aug2.lcf` has the structure of Metrowerks' own command file for the
PlayStation 2, with the developer's stack and heap. `docs/DECISIONS.md`, "The
command file is tracked", says which of its lines the image proves. What to
know when the gate fails after a change:

- every kind of section is a wildcard (`* (.data)`), so the order is that of
  `config/link_order.aug2.txt` in all of them;
- an object's sections start on 8 bytes, `.sdata` and `.sbss` on 4, or on their
  own alignment when it is larger;
- the linker strips what nothing refers to, as the developer's did: a variable
  or function missing from the map was not referenced;
- the map (`build/aug2/kuon.elf.xMAP`) names the object of every symbol.

## config

| file | what it holds |
|---|---|
| `sha1sums.aug2.txt` | the whole base ELF's SHA-1, which identifies the input; never edited |
| `link_order.aug2.txt` | the sources in link order, one per line; a source under `Seimei/` or `src/` that is not listed is an error |
| `link.aug2.lcf` | the linker command file |
| `open.aug2.txt` | `<part> <what>  # <reason>`: what of the rebuilt file is not the base's yet; the gate prints the rows and refuses one that has become equal, so rows are only ever taken out |
| `functions.aug2.txt` | `<address> <size>`: the function list from `survey_elf.py` |
| `data.aug2.txt` | `<source> <symbol> [options]`: the definitions whose values are written at build time |
| `flags.aug2.txt` | compiler word and flags by source path prefix (`-g` where the base has debug information), the longest prefix wins: `mwcc`, `mwcc52` (the later CodeWarrior build, for the libraries below `src/`), `mwas` (CodeWarrior's assembler), `eegcc`, `eegcc_as210`, `eegcc296`, `dvpas` (the VU assembler) (`gen_ninja.py`) |
