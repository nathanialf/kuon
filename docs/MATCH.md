# Matching a function

The unit of work is one function of the base ELF
(`config/functions.aug2.txt`: address and size, from the base's own symbol
table by `tools/survey_elf.py`). A file lands whole, all its functions and data
together; that is a review rule, no tool checks it. The claim is the file's
line in `config/link_order.aug2.txt`: the link holds every source listed there
and nothing else.

The proof of the bytes is `tools/check_elf.py --gate`: the tracked sources
are compiled and linked by Metrowerks' linker, and the rebuilt ELF's loaded segment equals the base's in address, size and every
byte. For `usa`, `pal`, `jpn` and `kor` the gate is the whole file's SHA-1. This document is
the method, carried over from the ICO and The Last Guardian projects'
matching campaigns and adapted to this target. `docs/DECISIONS.md` holds the
standard it serves; where the two differ, the later ruling there wins.

## The standard

The aim is the developer's source AND the developer's bytes
(`docs/DECISIONS.md`, D6, 2026-12-31). A source that merely compiles to the
bytes is not accepted. Equal bytes are necessary, not sufficient. The other
witnesses, all in the base:

- **Lines.** `.line` gives the source line of every instruction of the game.
  `tools/build.sh lines <source.c>` compares our table with it. A `text`
  verdict is another text and is worked like a byte difference; `unclear` is
  looked at.
- **The compiler's counter.** The numbers in local symbol names (`@<n>`,
  `<name>$<n>`) count constructs that leave no byte and no line.
  `tools/build.sh counters <source.c>` compares the gaps between them.
- **Locals and types.** `.debug` gives each function's parameters, locals
  and types, as `baserom/aug2/debug/` lists them.
- **Binding.** The symbol table says which functions are static, and gives
  28 symbols a third binding, 13 ("Settled questions" below).

`lines` and `counters` are reports, not gates. What each cannot see is in its
docstring. A short counter interval is recorded, not filled: text is written
only where a witness fixes it (`docs/DECISIONS.md`, "Layout follows the base's
line rows; counters stay a measure").

A function the developer's link removed is written with exactly what its
witnesses fix, one use per attested item, under a comment that says what
attests it (`docs/DECISIONS.md`, "Link-removed functions: only what a witness
fixes").

A file that is equal only with something added to steer the compiler (an
`inline` keyword without a ruled exception, a filler statement) does not land.
It is held and reported.

## The target in one paragraph

C, written at FromSoftware in 2003-2004, compiled for the MIPS R5900 by
Metrowerks CodeWarrior for PlayStation 2 (`mwcps2-3.0b38-030307`;
`tools/kuon_version.py`; flags in `config/flags.aug2.txt`; `docs/DECISIONS.md`
D1, D8) and linked by its `mwldps2` (D2). The build and flags are inferred
from the bytes, not recorded in the image (D8). The base is the preview build
of 2004-08-02 and is not stripped: `.symtab`, `.debug` and `.line` give every
game function's name, file and lines (D7). The retail ELF, `usa`, is
stripped and has none of this. The SCE SDK and the C runtime at the start of
the text were compiled with ee-gcc, not by Metrowerks; they are separate
prefixes with their own flags (D3, D3a, D3b).

## Where a function lives

In the file the debug information names. `C:\cs4\Seimei\src\Pad.c` is
`Seimei/src/Pad.c`; the other directories follow the same way (`src/sfx`,
`src/menu`, `src/Sound`, `src/MiniGame`, `src/FrontEnd`, `fslib/lib`, `lib`).
`tools/build.sh debug` writes `baserom/aug2/debug/tu_map.txt`: every source
file with its address range, functions and lines. `src/unknown/`,
`src/include/unknown.h` and one-function files exist only in the history of
branch `usa` (`12c67cd`).

In the file, functions stand in the order of their source lines, which is
the reverse of their address order (D8: deferred inlining; the exception is
`sfx/SfxFormat.c` from line 387 on).

A declaration belongs to the header of the file that defines the thing:
`X.h` goes with `X.c`, and other files include it. The image names no header,
so a header's name is derived from its source and the header says so
(`Seimei/src/Pad.h`). No stand-in prototype where the owner's header
exists.

Names: every function, variable and source file carries the name the image
gives (D7 as amended). `tools/quick_diff.py` reads the addresses from the
base's symbol table; no address is tracked beside a name. What the image does not name (type tags it
leaves out, macros, headers) gets a name derived from context, with
`/* derived name */` on its definition line; `docs/NAMES.md` has the inventory
and `tools/names_report.py` checks the marks. The debug information does not
record typedef names, `const` or `volatile` (`tools/debug_dump.py`). `FUN_<8
hex>` remains for the few kernel-side functions no image names (D6). The
dumps themselves are never tracked (`docs/LEGAL.md`).

## The loop

On `aug2` every function comes from source (`docs/aug2/PROGRESS.md`): there the
loop is for a function whose text another witness refutes, from step 2 on. On a
matching branch it starts at step 1.

1. **Pick a file.** The branch's `docs/<slug>/progress.json` and the dashboard
   show what is unclaimed. Within the file take the smallest unmatched function
   and stay on it until it matches. Parked functions are in the queue like any
   other.

2. **Recover the data model and the purpose before the first diff.** Read
   the function's disassembly, its entry in `baserom/aug2/debug/`
   (parameters, locals, lines, the records it uses) and its callers and
   callees. Say what each offset means, find the same offsets in sibling
   functions, take the callees' signatures from their own debug entries, and
   state in one line what the function does. The developer wrote toward that
   purpose in C, not toward a diff.

3. **Write the C as the developer would have.** Typed members, not offset
   casts; the records with the members and offsets the debug information
   gives, in the header of the file that owns them; the locals it lists. The
   line rows show where statements start and in what order. The values
   a file with code initialises (a position, an area, a colour, a small
   table) are typed as the developer wrote them. Only a bulk content table
   is not: the definition includes a file the build writes, and
   `config/data.aug2.txt` gets its row (`tools/README.md`, "Values").

4. **Diff, then reason.** `.venv/bin/python -I tools/quick_diff.py
   <source.c>` (`VERSION=<slug>` for another target) compiles the file with its prefix's flags and compares each
   function with the base at its address. It prints `ok`, or the first
   differing instruction with five of context on each side. Work the
   divergences in the function's own order: the first one first, because
   everything before it is proven context, and the second does not exist
   until the first is resolved. For each: state the claim (which compiler
   decision produced the base's form and what source property drives it),
   name the evidence for it (an experiment of your own, a matched sibling,
   the base's bytes), then change the one semantic property and predict
   the output before compiling. Compile once. If the prediction was wrong,
   fix the model, not the spelling. More than about six compiles on one
   divergence means spraying; stop and derive.

5. **Check the other witnesses.** `tools/build.sh lines <source.c>` and
   `tools/build.sh counters <source.c>` ("The standard" above). They
   do not need the file in the link order, so they run before the claim.

6. **Claim it.** When `quick_diff.py` reports every function of the file `ok`,
   run `.venv/bin/ninja` (or `./build.sh`). A new file first gets its line in
   `config/link_order.aug2.txt`, where its code stands between its neighbours',
   and `tools/build.sh regen`. The gate is
   the only proof of the bytes: `quick_diff.py` compares an isolated object
   and can pass a function the link then refutes (a size shortfall, a section
   that lands elsewhere). It compares every relocated field with the address of
   its symbol plus addend, and prints a function it could not compare as `not
   compared` with the reason. A variable the base's table lacks was stripped by
   the developer's link (D2). The hash in
   `config/sha1sums.aug2.txt` is never edited. Commit; the pre-commit hook
   runs the gate and refreshes the progress files.

## What the compiler does (measured)

Each of these was measured against a base; the function or file named is the
evidence. A `FUN_<addr>` and a file under `src/unknown/` are on branch `usa`
at `12c67cd` and its addresses are the retail ELF's. Add to the list only with a
measurement.

- Functions come out in the reverse of their source order (`-inline
  deferred`; D8).
- The automatic inliner expands a function that is small enough, wherever it
  is defined in the file. It has three measured limits: 15 statements, 256
  expression nodes with nested expansions counted, and 1024 bytes of automatic
  locals (`docs/DECISIONS.md`, "The inliner's two limits" and "Flags study").
- Inlining is bottom-up: `CheckE003StayState` calls `CheckE003RollState`
  instead of expanding it (`E003Thk.c`; D8).
- `strcpy` with a literal argument stays a call (intrinsics are off by default at `-opt level=4`; D8).
- An enumeration is as small as its values allow (`-enum min`; D8).
- Each function is its own `.text` section aligned to 16, so the linker
  pads between functions with zero words (`readelf -S` of any object under
  `build/aug2/obj/`; the gaps in `config/functions.aug2.txt`).
- Under `-O4,p`, the targets of a jump table and the head of a loop are
  aligned with `nop`s. Builds before 3.0b38 do not do this
  (`FUN_00132610` in the base; `docs/DECISIONS.md` D1).
- A jump table's index is biased with `addi`, not `addiu`; builds 3.0b50
  and later emit `addiu` (`FUN_00134d00` at 0x134d30; D1).
- A global of 8 bytes or less is reached gp-relative; a larger one, or a
  member of a struct global, through `lui`/`addiu` or `lui` and an offset
  (`src/unknown/FUN_001325f0.c` against `src/unknown/FUN_00132270.c`).
- A call in tail position becomes `j` (`src/unknown/FUN_00138b50.c`,
  `src/unknown/FUN_00148810.c`).
- A struct of four floats assigned whole is copied member by member
  through registers (`src/unknown/FUN_00132290.c`).

## What counts as a hypothesis

A change the compiler can see: a type (int or struct or union or pointer,
signed or unsigned, the width), aliasing, liveness (what is live across
which call), factoring (a helper of its own or the statements in place, same
file or not), the algorithm, the control-flow shape, the signature (parameter
count and types, a struct returned by value). Respellings the front end
folds to the same thing are one hypothesis in several costumes; when every
variant gives the same result, the axis is wrong, not the number of tries.

Derive before compiling on a large function: from the base's bytes compute
what the compiler must have been given (which values were in registers at
which call, which loads were hoisted, which stores merged), solve backward
to the source conditions on paper, then compile to verify, three compiles a
round at most, each with its prediction written first.

## Structure over count

The count of equal instructions is a byproduct. What converges is
structure: a register-allocation, scheduling or delay-slot class snapping
into the base's form, often raising the raw count while a neighbouring
class is disturbed, then collapsing in a group when the upstream cause
lands. Keep an edit that makes a class match or fixes a whole-function
property even when the count rises; never select a branch on count. The
size of the function against the base's is a hard signal: an edit that
moves it away is a regression whatever else improves.

## Crutches

A crutch is anything that emits no bytes of its own and exists to steer the
compiler rather than to express what the code does. The ban is a test, not a
list: `register` pins, `asm` blocks in a function that was compiled C,
`#pragma` codegen controls (`optimization_level`, `opt_*`, `dont_inline`,
`inline_depth`, `peephole`, `scheduling`, `push`/`pop` and the rest),
`__declspec`, the `inline` keyword in game code but for the 33 ruled
definitions, filler statements that keep the inliner off a function, dead
stores after the last read, orphan carrier locals, an empty `do { } while (0)`,
`volatile` applied to a value the program never treats as volatile, a
declaration trick that changes the calling convention, a block scope or storage
class that exists only to move a live range. A barrier may be used once as a
throwaway diagnostic, then reproduced in real code before anything is saved.
Legitimate: `volatile` on data the hardware or another thread writes, with its
reason in a comment; `#pragma once`, `pack` and `options align` (layout facts);
the game's own idioms. The question for every line: would the game's programmer
have written this to express what the function does?
`tools/check_dev_native.py` refuses the spellings a tool can see in the
pre-commit hook; the rest is the reviewer's test, and a new spelling that gets
through joins the tool's list.

`inline` is refused because the image records no compiler options, so a keyword
deduced from how the compiler behaves under an inferred row is not the
developer's text (D6, the maintainer's withdrawal of 2026-12-31). An exception
needs a minimal set and a proof that exhausts the compiler
(`docs/DECISIONS.md`, "The bar for an `inline` exception"). One is granted, for
33 definitions of the effect files and `Rta.c` (`docs/INLINE_PROOF.md`, a row
each in `tools/dev_native_allow.txt`; a macro of `SfxFormat.c` has one row for
its seven).

## Assembly

Accepted only where it is the developer-native form (D6). Which form depends
on what the base shows:

- **An SDK or runtime object without the `gcc2_compiled.` symbol** was
  assembled from an assembly source. It is written as a `.s` and assembled by
  its archive's assembler. `crt0.s` is assembled by CodeWarrior's own
  assembler (`mwas` in `config/flags.aug2.txt`; D3).
- **An SDK object with that symbol** was compiled from C. It is C. A single
  instruction C cannot spell is a statement of its own, with operands and no
  clobber list where it carries a C value (`sync`, `mfc0`, `cfc2`, `mfpc`;
  the full lists are `MACHINE_ONLY` and `MACHINE_OPERAND` in
  `tools/check_dev_native.py`). A longer run that ee-gcc makes from no C is
  one statement with a row in `tools/dev_native_allow.txt`. A register named
  in a declaration also needs a row, and only `src/sce/` may have one.
- **Game code** with VU0 instructions in a function the compiler made: one
  statement holding exactly the instructions the line table shows, C
  operands, no clobber list, and a row in the allow file naming the function
  and the lines that attest it.
- **Kernel code carried as data** (`tlbsrc`, `osdsrc`, `srcfile`) is C, built
  and linked at its own address at build time
  (`src/sce/libkernl/kpatch/`, `tools/link_kpatch.py`).

## Settled questions

Each was open while files were held on it; the records are in
`docs/DECISIONS.md`.

- **The inliner.** Small functions the base calls and the row expanded
  (`SND_SetMode`, `_TransBankData_EE2SPU`) were short of statements that leave
  no bytes: the sound author's check and debug message ("The sound files landed
  on the debug message"). What was fitted there and not attested is listed in
  `docs/FINISHING.md` F21.
- **Layout.** Each statement stands on the developer's line, with blank lines
  where his text is unknown (`docs/DECISIONS.md`, "Layout follows the base's
  line rows"). `tools/format.sh` does it for the game's sources through
  `tools/layout_lines.py` (`tools/README.md`, "Layout"); all 2653 line tables
  equal the base's (`docs/aug2/WHOLE_FILE.md`).
- **The `inline` keyword.** The base gives 28 symbols binding 13: 27
  functions of `sfx/SfxFormat.c` and the string of `RtaMemAlloc`
  (`readelf -s` on the base). Beside the keyword only a C++ `friend` gives it
  (`docs/INLINE_PROOF.md`), so the keyword is written on those 28 and on the
  effect files' matrix product ("Rulings by the heuristic", 1), on four helpers
  whose types `aug2`'s `.debug` lacks (the same document, cases E to H), and nowhere
  else.

## The compiler is fixed inside the loop

Within the matching loop the compiler build and the flags of the prefix
are fixed, and a residual is a source shape not yet found. "This build
would never emit that", "needs another build", "a flag the developer
used" are not conclusions a function can reach on its own: the build and
the flags were chosen from measurements over a set of functions
(`docs/DECISIONS.md` D1, D8), and one function's diff is a hint about that
evidence, never a verdict. No flag is tried per file or per function;
`config/flags.aug2.txt` is per prefix and changes only by a recorded
decision. When a residual is believed to be the compiler's, the finding
goes to `docs/NOTES.md` as a classified mechanism (the input, the base's
bytes, what was compiled) with the function held, and the
question is decided across the region. A matched sibling of the same shape
under the same flags is the usual proof that the shape exists.

D1's question on the retail ELF (builds 3.0b38, 3.0b50 and 3.0b52 tied) was
settled that way: `FUN_00134d00` separated them and was reported as evidence,
the supervisor measured it over every build and every claimed row, and the
build changed by decision, not by a function's workaround.

## Asking the compiler

The compiler is closed source: there is no pass to read. What is
available:

- **Controlled experiments.** A small input that isolates one shape, one
  property changed at a time, the output read each time. An experiment
  states its prediction first; its inputs and outputs go to the scratch
  directory, never into the tree.
- **The compiler's own listing.** `tools/cc/wibo
  tools/cc/<build>/mwccps2.exe -S` or `-dis` on the file, and
  `mips-linux-gnu-objdump -dr -m mips:5900` on the object, which shows the
  relocations `quick_diff.py` resolves.
- **Matched siblings.** A function already in the tree with the same shape
  is a worked example of the source form that produces it; grep
  `docs/COOKBOOK.md`, `Seimei/` and `src/` before writing C for a shape.
- **The retail source.** Branch `usa` at `12c67cd` holds functions written
  from the stripped ELF. They are drafts here: their names and types give way to the
  debug information.
- **The base's bytes.** What the developer's build emitted for other
  functions of the same file or the same idiom.

## Evidence discipline

- A claim becomes a fact with independent sources: an experiment of your
  own, a matched sibling, the base's bytes. One source is a hypothesis and
  is labelled as one.
- Pre-register the falsifier before adopting a reading.
- A corrected premise retracts every conclusion built on it; re-open them
  explicitly and record the re-opening.
- A fitted regularity is one-directional until the converse is tested on a
  case where the left side holds and the right does not.
- Record mechanisms and measurements, never prohibitions. Say what was
  compiled; a model-derived closure with nothing compiled is labelled so.
- Re-derive any number you rely on this session.

## When a round ends without a match

There is no stall gate, no skip and no floor. A function that did not match
in one worker's context is resumed by a fresh one from the saved state: the
source at its best structure-forward form kept in the scratch directory
(the tree holds only sources the gate proves, since `tools/gen_ninja.py`
refuses a `.c` under `Seimei/` or `src/` that the link order, or on a matching branch a
row, does not name), a round entry in
`docs/NOTES.md` naming what landed, the exact residual as a map (classes,
sizes, the mechanism measured for each) and the next reasoned lead, never a
list of failed spellings and never an instruction not to try. The function
is never claimed until the gate passes.

## Codify what is learned

When a landing used a mechanism the local cookbook (`docs/COOKBOOK.md`,
gitignored) does not hold, add one entry: the base's shape, the source form
that produced it, the experiment that showed it. A mechanism measured
against the base also joins "What the compiler does" above. A tooling or
layout fact goes to `docs/NOTES.md`.
