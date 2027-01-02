# Building

Branch `main` has five targets: `aug2`, the preview build of 2004-08-02,
`usa`, the USA retail ELF, `pal`, the European one, `jpn`, the Japanese one, and
`kor`, the Korean one. The steps below are written for `aug2`; what the other four
have of their own is under "The targets `usa`, `pal`, `jpn` and `kor`".

## Requirements

- x86-64 Linux that can run 32-bit binaries, with the 32-bit C library
  (Debian/Ubuntu: `libc6-i386`): wibo is a static 32-bit program, the ee-gcc
  programs are dynamic ones.
- `python3` with `venv` (Debian/Ubuntu: `python3-venv`). The tools' syntax and
  library calls need 3.9; the build has been run with 3.13 only.
- `git` (the build lists the sources with it), `curl`, `tar`, `xz`.
- A host C compiler, its C library headers and `make`, once, for the VU
  assembler `dvp-as`, which `tools/setup.sh` builds from source. No C++
  compiler, `bison`, `flex` or `makeinfo`.
- Network access, once: github.com, and PyPI for the packages of
  `tools/requirements.txt`.
- Disk: 150 MB for the clone with its tools and build, and 650 MB in `TMPDIR`
  (`/tmp` by default) while `dvp-as` is built.
- Time: the first `./build.sh` took a minute and a half on the maintainer's
  machine (4 threads); a clean build after that about 20 seconds.
- Unprivileged user namespaces, for the developer's paths in the debug
  information only ("Debug information and the developer's paths" below).
- `mips-linux-gnu-objdump` (Debian/Ubuntu: `binutils-mips-linux-gnu`) for
  `tools/quick_diff.py`'s listings; the build itself does not use it.
- Your own image of the preview build, as an ISO 9660 image with 2048-byte
  sectors (what `tools/extract_elf.py` reads). For `usa` that image and one of the
  USA retail disc; for `pal` and `kor` that image and one of the European or the
  Korean disc.

## Steps

```sh
mkdir -p baserom
ln -s "/path/to/your/preview-build image" baserom/Kuon_Aug2.bin
./build.sh
```

`./build.sh` runs `tools/setup.sh` when anything of the toolchain is missing
("The toolchain" below), `tools/extract_elf.py` when the boot ELF has not been
extracted (it checks the ELF's SHA-1 against `config/sha1sums.aug2.txt`), then
`tools/build.sh gate`. The last line is the gate's:

```
gate: OK [aug2] build/aug2/kuon.elf loaded segment SHA-1 294a1d49a96589c9caf68837b8d914b7a1ba2ce1 (1407104 bytes at 0x100000)
```

Before it the gate prints what of the file outside the loaded segment is still
open, a line per row of `config/open.aug2.txt`, and what is equal there.

That SHA-1 is the loaded segment's. The one in `config/sha1sums.aug2.txt` is
the whole base ELF's, and identifies your input.

### The targets `usa`, `pal`, `jpn` and `kor`

```sh
ln -s "/path/to/your/USA retail image" baserom/Kuon_USA.iso
VERSION=usa ./build.sh
ln -s "/path/to/your/European image" baserom/Kuon_PAL.iso
VERSION=pal ./build.sh
ln -s "/path/to/your/Japanese image" baserom/Kuon_JPN.iso
VERSION=jpn ./build.sh
ln -s "/path/to/your/Korean image" baserom/Kuon_KOR.iso
VERSION=kor ./build.sh
```

`VERSION=<slug>` before any command picks the target; `tools/build.sh gate-all`
builds all five. **Each of the four needs `aug2`'s disc as well** (accepted for
`usa` by the ruling of 2026-12-31): their ELFs are
stripped, and the types and names of the content tables are read from `aug2`'s
ELF (`described_by` in `tools/kuon_version.py`). The values are the target's own.
The gate is the whole file's SHA-1:

```
gate: OK [usa] build/usa/kuon.elf SHA-1 daaee74780e8294dd27f06c8649a1d08a141734b (1409200 bytes)
gate: OK [pal] build/pal/kuon.elf SHA-1 bd495fc0bb5b905b2459ac2441622d19c33bad42 (1434928 bytes)
gate: OK [jpn] build/jpn/kuon.elf SHA-1 da035f4d0075fa441ebb2a202e1d7785f40b5769 (1394992 bytes)
gate: OK [kor] build/kor/kuon.elf SHA-1 681ff3bb7e34d5c147d1d99aea4a01cf01a223e8 (1404592 bytes)
```

A difference between the targets is a block in the shared source: `#ifdef
VERSION_USA`, `#ifndef`, or `#if defined(VERSION_A) || defined(VERSION_B)`, with
`#else`. The compiler does not see these lines. `tools/version_text.py` writes
each target's own text to `build/<slug>/tree/`, so a block for one target moves
no line number of another. A block with an unknown slug or without its end
stops `tools/gen_ninja.py`. `tools/version_text.py --self-test` tests the rules.

### The toolchain

`tools/build.sh tools` lists the programs the target's build runs: those that
the compiler words of `config/flags.aug2.txt` name ("The compiler words" below),
wibo and the linker. `tools/build.sh missing` lists those that are not there.
`tools/setup.sh` puts what is missing into `tools/cc/` (untracked):

| `tools/cc/` | from |
|---|---|
| `wibo` | https://github.com/decompals/wibo, release 1.3.0 |
| `mwcps2-3.0b38-030307`, `mwcps2-3.0b52-030722` | https://github.com/decompme/compilers, release `compilers` |
| `ee-gcc2.9-991111`, `ee-gcc2.96` | the same |
| `dvp-as` | built from https://github.com/ps2dev/binutils-gdb at a pinned commit |
| `gcc-2.96-20000731` | 11 files of https://github.com/gcc-mirror/gcc, `gcc/`, at commit 6ead1e9971df (its `version.c`: 2.96 20000731) |

Each archive has its SHA-256 in the script and is refused with any other. A
tool the flags file names and the script has no pin for is an error: a new
compiler needs its line in `PINS`.

The last row is source text, not a tool: `src/sce/libgcc/_eh.c` includes its
`libgcc2.c`, which is where libgcc's member `_eh.o` comes from. It is under the
GPL with libgcc's exception, each file has its SHA-256 in the script
(`GCC_PINS`), and none of it is ever committed (`docs/LEGAL.md`;
`tools/check_no_rom.sh` refuses it). Without it the build stops and names the
file; nothing stands in for it, so the first build needs the network.

`./build.sh` and `tools/build.sh gate` stop
before the build when a tool is missing, and name it.

## What the build does

1. `tools/gen_ninja.py` writes `build.ninja`: one compile per CodeWarrior row
   of `config/flags.aug2.txt` for all its sources together, and one per other
   source of `config/link_order.aug2.txt`, with the compiler and flags
   `config/flags.aug2.txt` gives its path prefix. It refuses a `.c`, `.s` or
   `.dsm` under `Seimei/` or `src/` that the link order does not list (the kernel patch
   sources of step 3 are listed in the tool), and a `.vsm` that no `.dsm`
   includes.
2. `tools/gen_data_inc.py` writes, from your own base ELF, the initialisers
   of the content tables, which no tracked source holds (`config/data.aug2.txt` names them) to
   `build/aug2/inc/`; the sources include them.
3. The kernel code that three libkernl members carry as arrays, and
   `eenull.s`, are built from `src/sce/libkernl/kpatch/` and linked by
   `tools/link_kpatch.py` into headers under `build/aug2/kpatch/`
   (`docs/DECISIONS.md` D6).
4. Each source is compiled to `build/aug2/obj/<path with / as __>.o`: the
   game by one `mwccps2.exe` process under wibo ("One process for the game"
   below), the movie message library by a later CodeWarrior ("The compiler
   words" below), the SDK and the C runtime by ee-gcc, `crt0.s` by CodeWarrior's
   assembler, the VU1 programs by `dvp-as`.
5. `mwldps2.exe` links `build/aug2/kuon.elf` from the objects, in the order of
   `config/link_order.aug2.txt`, with the command file `config/link.aug2.lcf`.
   Both are tracked. It also writes the map `build/aug2/kuon.elf.xMAP`. For
   `aug2` it reads Sony's libraries (`build/aug2/lib/`, made of the same objects by
   `mwldps2 -library`) a second time in front of the movie message library and
   ignores what they define; only the order of `.symtab` tells (`docs/DECISIONS.md`,
   "The SDK is defined twice in the link").
6. `tools/check_elf.py --gate` compares the loaded segment with the base's:
   address, size in memory and every byte. On a mismatch it names the first
   differing addresses and, from the map, the source that owns them. Then it
   compares the rest of the file part by part (`tools/whole_file.py`) and fails on
   any difference that is not a row of `config/open.aug2.txt`, and on a row that
   has become equal. For the other targets it compares the SHA-1 of the whole
   file.

What these steps read from your ELF (`baserom/aug2/baseelf.elf`), and nothing
else:

- step 2: the values of the definitions `config/data.aug2.txt` names, with
  what it takes to write them as C (their addresses and types from `.symtab`
  and `.debug`, the names of pointers from `.relmain`);
- step 6: the whole file, for its SHA-1 (`config/sha1sums.aug2.txt`) and for the
  comparison.

`tools/build.sh progress` and the reports below read its symbol table and debug
sections too; they are not steps of the build.

ninja does not rewrite `build.ninja`: after adding a file, or editing a row
of `config/link_order.aug2.txt`, `config/data.aug2.txt` or
`config/flags.aug2.txt`, run `tools/build.sh regen`. After pulling run
`tools/build.sh gate-all`, which starts from a clean build directory. Every
source is recompiled when any header under `Seimei/` or `src/` changes.

### The compiler words

The second column of `config/flags.aug2.txt` names the program
(`MWCC` in `tools/kuon_version.py`, `EEGCC` in `tools/gen_ninja.py`):

| word | program | for |
|---|---|---|
| `mwcc` | `mwccps2.exe` 3.0b38 | the game and the libraries in its tree, `Seimei/` |
| `mwcc52` | `mwccps2.exe` 3.0b52 | FromSoftware's libraries built apart from the game, below `src/`: `src/fslib/fsmmo/` shows the build, the others give the same bytes with either (`docs/DECISIONS.md`, "The movie message library was built with a later CodeWarrior") |
| `mwas` | CodeWarrior's assembler | `crt0.s` |
| `eegcc`, `eegcc_as210`, `eegcc296` | ee-gcc 2.9-991111, the same with the 2.10 assembler, ee-gcc 2.96 | the SDK, the C runtime, `src/fslib/fscconv/` |
| `dvpas` | `dvp-as` | the VU1 programs |

`Seimei/vu1/Vu1Prog.dsm` is the one VU1 unit. It includes the `.vsm` texts,
one per program, and a changed `.vsm` rebuilds it.

### The warnings a clean build prints

Three, and each is expected:

- `MC_Scissor.vsm:27` and `:33`, "operand out of range", from `dvp-as`
  (`docs/MATCH_VU.md`).
- `src/sce/libc/stdio/vfprintf.c:381`, "cast from pointer to integer of
  different size", from ee-gcc 2.96: `%p` converts a 32-bit pointer to the
  64-bit `_uquad`. The bytes are those of the direct conversion, which extends
  the sign. A cast through `unsigned int` silences the warning and gives other
  bytes; one through `int` gives equal bytes, but would be there only for the
  warning (`docs/FINISHING.md`, rule 10).

### One process for the game

`mwccps2` keeps one thing from a source file to the next, and the bytes show
that the developer compiled the target in one process in link order
(`docs/DECISIONS.md`, "The developer's compiler process"). So
`tools/compile_game.py` gives all the game's sources to one process in that
order, behind `MiniGame/sgh/sghKoma.c`, which that process had compiled before
(`compiled_before` in `tools/kuon_version.py`). Each source still gives one
object, and an object that comes out unchanged is not touched, so the link is
skipped when nothing changed.

The cost: an edit of one game source recompiles all of them, about 11 seconds
for 209 files on the maintainer's machine, and a compile error stops the whole
group. The inner loop does not pay it: `quick_diff.py`, `line_check.py` and
`counter_check.py` compile the one file behind the same `compiled_before`,
which gives the same object. Without it four functions of the image come out
with other registers.

### Debug information and the developer's paths

The base carries the developer's symbol table and debug information, and the
build makes ours: `-g` on the row of the game's 209 sources, which are the
files the base describes; `-pragma "cats off"` on every CodeWarrior row, since
the base has no `.mwcats`; `-nodebug` for `crt0.s`; `-g` for the linker. None
of it changes a byte of the loaded segment.

`-g` writes each source's full path as the compiler was given it, and the
base's are `C:\cs4\Seimei\src\...`. `tools/compile_game.py` gives the sources by
those paths. wibo takes `C:\` for the root of the file system, so the compiler
runs in a user and mount namespace of its own (`unshare`, from util-linux)
whose root is the host's with the repository added as `/cs4`, its `Seimei/` being the
target's own text, so that `.debug` does not depend on where the checkout lies
(`docs/DECISIONS.md`, "The developers' header paths"). Nothing is written
outside the build directory and no privilege is needed. `Seimei/` is
the developer's `C:\cs4\Seimei` with the layout below it. `src/` holds what the
base's debug information does not place (`docs/DECISIONS.md`, "`Seimei/` stands
at the root"). On a system that forbids unprivileged user namespaces (some
distributions restrict them, and most containers do) the tool prints a note
and compiles by the paths of this machine. The loaded segment is the same and the
gate compares all the rest; that the paths in `.debug` are not the developer's it
says in a note. Where the namespaces are allowed, another path fails the gate.

### Constants are typed, a bulk content table is refused

The values a source file with code initialises are typed, as the developer
wrote them: positions, areas, colours, ids, small tables. A content table
(bulk records, a file-name list, the save icon) goes through
`config/data.aug2.txt` (`docs/LEGAL.md`, "Content tables and constants in
code"). `tools/check_content.py` refuses a definition in the game's source
whose braces hold more than 48 numbers other than 0, 1, 127, 128 and 255, or
more than 16 strings; a large table that is the program's own gets a row, with
its reason, in `tools/content_allow.txt`. The tool's docstring says what it cannot see.

### A table whose rows hold a run-time expression

An automatic array can have a member that is an expression in every row
(`lpInfo->a_part[7].id`), with the number in it differing per row. The row of
`config/data.aug2.txt` then names the member, the expression with `{k}` for
the number, and the function, instruction pair and stride the numbers are
decoded from at build time; the numbers themselves are never tracked:

```
<source> <function>.<local> expr=id:lpInfo->a_part[{k}].id from=<function>:lhu/sh:112
```

`tools/gen_data_inc.py`'s docstring says what it refuses;
`tools/test_gen_data_inc.py` is its self-test, on made-up input.

## Working on a function

`docs/MATCH.md` is the method. The mechanics:

```sh
tools/build.sh debug                        # once: the base's debug information, as text, untracked
$EDITOR Seimei/src/Pad.c
.venv/bin/python -I tools/quick_diff.py Seimei/src/Pad.c
.venv/bin/ninja                             # link and gate
VERSION=pal .venv/bin/python -I tools/quick_diff.py Seimei/src/Pad.c   # the same source on another target
# after adding a file: its line in config/link_order.aug2.txt, then tools/build.sh regen
```

The other targets' ELFs are stripped. There `quick_diff.py` takes the addresses
from the relay table (`build/relay/symbol_addrs.<slug>.txt`), which it writes by
`tools/relay_symbols.py` when it is missing: that needs a built `aug2` and its
`tools/build.sh debug`. A function the table does not place is compared where the
target's last link put it, if that link passed the gate, and marked so.

`tools/build.sh debug` writes `baserom/aug2/debug/`: for each source file its
functions with parameters, locals and lines, its variables and its types
(`tools/debug_dump.py`).

Equal bytes do not show that the text is the developer's. Two reports show
some of what is still different. Neither is part of the gate:

```sh
tools/build.sh lines Seimei/src/Pad.c     # one file, the detail on the terminal
tools/build.sh lines                          # every landed game file: a summary, and build/aug2/line_check.txt
tools/build.sh counters Seimei/src/Pad.c  # the same for the numbers in local symbol names
tools/build.sh counters                       # and build/aug2/counter_check.txt
tools/build.sh losttext                       # per file, ranked: where lost text shows in the type order and the numbers
tools/build.sh textcost                       # per header: its cost in the counter and the heap, and how the base's records fit it
tools/build.sh textcost --heads               # per source: what its headers cost the counter in the base, and here
tools/build.sh textcost --fit                 # what is short of that, and what the headers' macros and constants would give in another form
tools/build.sh textcost --costs <source.c>... # each function of a source in the counter's units: what a header holding it inline would cost
tools/build.sh fidelity                       # both over every landed game file: one table per directory
```

`lines` compares our line table with the base's `.line`. A `text` verdict
means the function is written differently here, whatever the line breaks:
another statement, a split or a merged one. `unclear` has to be looked at.
`format` is only line breaks, and `rows` only the number of lines between
rows. Equal rows do not prove equal text (the docstring of
`tools/line_check.py`).

`counters` compares the numbers the compiler gave its unnamed symbols
(`@<n>`, `<name>$<n>`). Constructs that leave no byte and no line count in
them (the docstring of `tools/counter_check.py`). `losttext` puts the gaps
beside the first type record that stands out of the base's order
(`tools/lost_text.py`). `textcost` is the same witness for headers: with a
header's name it lists its records in text order with the base's order beside
them, `--lost` lists the places inside the sources where the base counts more or
less than our text, and `--check` holds the cost model against our own build
(`tools/text_cost.py`).

`tools/build.sh report` compares the whole file with the base and writes
`docs/aug2/WHOLE_FILE.md`: a line for each header and section, then a table per
source file of what its debug information, line tables and symbol numbers
differ in. Run it after a change of the game's sources and compare: no
column may get worse. The numbers in the compiler's symbol names do not all
reach 0 by attested text (`docs/DECISIONS.md`, "Layout follows the base's line
rows"). `build/aug2/file_report.txt` has the detail: which
types, variables and locals, which members share an array typedef in the base,
which symbols. `tools/check_elf.py --report [ELF]` prints the first part for
any ELF. The gate does not read the report: it makes its own, stricter comparison
(`tools/whole_file.py`), and what is still open, with the reason, is
`config/open.aug2.txt`. When the gate says that a row "is equal now", take the
row out; when it names another difference, the change of the source did it.

## The proof drivers

Three things in the game's source stand only because a study of the compiler
says what else could give the same bytes. Each study is a program that can be
run again and a document that holds its tables:

```sh
.venv/bin/python -I tools/proof/inline_proof.py --check    # docs/INLINE_PROOF.md: the `inline` keyword, 33 definitions
.venv/bin/python -I tools/proof/ptclmng_proof.py --check   # docs/PTCLMNG_PROOF.md: the conversion in PtclMng.c, 5 uses
.venv/bin/python -I tools/proof/sghmode_proof.py --check   # docs/SGHMODE_PROOF.md: the emptied `switch` in sghMode.c
.venv/bin/python -I tools/proof/audit.py --check           # docs/AUDIT.md: every flag, link setting, allowed exception and derived text taken out (runs the three above; needs all five targets built; about 35 minutes)
```

`--check` fails when a table of the document differs from what the run gives;
`--write` fills the tables. The first takes about five minutes on the
maintainer's machine, the others seconds. All read the landed sources, the base
ELF, `build/aug2/inc/` (so build first) and the compiler, which they pin by
SHA-1. The first also reads the other four ELFs and `build/<slug>/` of all five targets
(`tools/build.sh gate-all` leaves them), and runs every CodeWarrior build it finds in `tools/cc/`, a
table row each (15 on the maintainer's machine), so with fewer there its check
fails; the other two need 3.0b52 beside the game's. None is part of the gate.

## Hooks

`tools/install_hooks.sh` (run by `setup.sh`) installs a pre-commit hook and a
pre-push hook. Pre-commit runs `check_no_rom.sh`, `check_dev_native.py`,
`check_content.py` and `format.sh --check` on staged C, then, when a staged path is under `Seimei/`, `src/`,
`config/` or `tools/` or is `build.sh`, `tools/build.sh gate-all` and
`progress-all`. Pre-push runs the gate on the pushed tip, and for the branch of
a target `check_shared_layer.sh` against `origin/main`.

## The target branches

Each target has a branch of its name that builds it alone (`README.md`, "Targets
and branches"). Work lands on `main`. Two commands bring it to the branches, each
in a clean working tree that has `.venv`, `tools/cc/` and `baserom/`:

```sh
tools/carry_to_branch.sh tree all     # before a target's release: sources, configuration, documents, shared layer
tools/carry_to_branch.sh layer all    # after it: the shared layer alone
```

`all` can be a list of slugs. For each one the command switches to the branch,
copies, runs the scanners over every tracked file and the gate of the one target
from a clean build directory, and commits; a branch that has it all gets no
commit. `tree` writes a file with version blocks as the target's own text, which
is what the compiler is given on `main` (`tools/target_tree.py`). It refuses a
target whose `<slug>-v1.0.0` is tagged: from then on a fix is ported by hand, as
a hotfix release. `README.md` is each branch's own. Nothing is pushed: push
`main` first, since the pre-push hook compares with `origin/main`.
`tools/check_shared_layer.sh` says at any time whether the checked-out branch
has main's shared layer.
