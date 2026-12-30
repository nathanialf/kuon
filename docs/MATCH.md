# Matching a function

The unit of work is one function of the base ELF
(`config/functions.aug2.txt`: address and size, from `tools/survey_elf.py`).
The claim is a row in `config/matched.aug2.txt`:

    <lo> <hi> <section> <source>

The proof is `tools/check_elf.py --gate`: the tracked sources are compiled
by Metrowerks' compiler, every range no row claims is written as a stub
from the user's own ELF (`tools/gen_link.py`), the whole is linked by
Metrowerks' linker, and the rebuilt ELF has the SHA-1 of the one on the
disc (`config/sha1sums.aug2.txt`). This document is the method, carried over
from the ICO and The Last Guardian projects' matching campaigns and adapted
to this target. `docs/DECISIONS.md` holds the standard it serves.

## The target in one paragraph

C, written at FromSoftware in 2003-2004, compiled for the MIPS R5900 by
Metrowerks CodeWarrior for PlayStation 2 (`mwcps2-3.0b38-030307`, `-O4,p`;
`tools/kuon_version.py`, `config/flags.aug2.txt`, `docs/DECISIONS.md` D1)
and linked by its `mwldps2` (D2). The ELF is stripped and has one loaded
section, so nothing in it names a function or delimits an object
(`docs/SURVEY.md`). The SCE SDK archives at the start of the text were
compiled by Sony with ee-gcc, not by Metrowerks; they are a separate
region with their own flags row when their sources arrive.

## Where a function lives

The image names six source files in its strings: `PtclMng.c`,
`SfxDomanString.c`, `SfxDraw.c`, `SfxFileIO.c`, `SfxMng.c`, `SfxFog.c`
(`docs/SURVEY.md`). A function that loads a string naming its own file
goes in that file, with the others that do. Every other function goes in
`src/unknown/`, one function per file named `FUN_<addr>.c`, until a
string, a caller or the link order places it. Declarations for unplaced
functions and data are in `src/include/unknown.h`.

Names: a function is `FUN_<8 hex>`, a data object `D_<8 hex>`, lower-case
hex, the address in the base. `tools/gen_link.py` reads the address out of
such a name. Any other name needs a row `<name> <address>` in
`config/symbol_addrs.aug2.txt`. A name taken from a string in the image is
a fact; a name invented from context carries `/* derived name */` on its
definition line.

## The loop

1. **Pick a function.** `docs/aug2/progress.json` and the dashboard show
   what is unclaimed; take the smallest unmatched one in the region being
   worked and stay on it until it matches. Parked functions are in the
   queue like any other.

2. **Recover the data model and the purpose before the first diff.** Read
   the function's disassembly and its callers and callees. Name what each
   offset means (a pointer at +96, a count at +0, a 4-float row at +64),
   find the same offsets in sibling functions, learn the callees' real
   signatures from their bodies, and state in one line what the function
   does. The developer wrote toward that purpose in C, not toward a diff.

3. **Write the C as the developer would have.** Typed members, not offset
   casts; the game's own types in `src/include/`, grown one verified field
   at a time (offset and width from the load or store that touches it).
   Callees are `FUN_<addr>` until named, data `D_<addr>`: the link resolves
   both to those addresses and the gate checks the result.

4. **Diff, then reason.** `.venv/bin/python -I tools/quick_diff.py
   <source.c>` compiles the file with its prefix's flags and compares each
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

5. **Claim it.** When `quick_diff.py` reports every function of the file
   `ok`, it prints the rows; add them to `config/matched.aug2.txt`, run
   `tools/build.sh regen` and `.venv/bin/ninja` (or `./build.sh`). The gate
   is the only truth: `quick_diff.py` compares an isolated object with
   relocated fields masked, and can pass a function the link then refutes
   (a wrong relocation target, a size shortfall, a section that lands
   elsewhere). A data section the object also emits (a jump table,
   strings, an initialised global) needs its own row at the address the
   base holds it; `quick_diff.py` lists such sections and they are placed
   by hand. Commit; the pre-commit hook runs the gate and refreshes the
   progress files.

6. **Rename when known.** A real name replaces `FUN_<addr>` in the source
   and its callers, gets its row in `config/symbol_addrs.aug2.txt`, and the
   file moves out of `unknown/` with its row's path updated.

## What the compiler does (measured)

Each of these was measured in this tree against the base; the function
named is the evidence. Add to the list only with a measurement.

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
which call), factoring (inline helper or out-of-line call, same file or
not), the algorithm, the control-flow shape, the signature (parameter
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
compiler rather than to express what the code does. The ban is a test, not
a list: `register` pins, `asm` blocks in a function that was compiled C,
`#pragma` codegen controls (`optimization_level`, `opt_*`, `dont_inline`,
`inline_depth`, `peephole`, `scheduling`, `push`/`pop` and the rest),
`__declspec`, dead stores after the last read, orphan carrier locals, an
empty `do { } while (0)`, `volatile` applied to a value the program never
treats as volatile, a declaration trick that changes the calling
convention, a block scope or storage class that exists only to move a live
range. A barrier may be used once as a throwaway diagnostic, then
reproduced in real code before anything is saved. Legitimate: `volatile`
on data the hardware or another thread writes, with its reason in a
comment; `#pragma once`, `pack` and `options align` (layout facts); the
game's own idioms. The question for every line: would the game's
programmer have written this to express what the function does?
`tools/check_dev_native.py` refuses the spellings a tool can see in the
pre-commit hook; the rest is the reviewer's test, and a new spelling that
gets through joins the tool's list.

## The compiler is fixed inside the loop

Within the matching loop the compiler build and the flags of the prefix
are fixed, and a residual is a source shape not yet found. "This build
would never emit that", "needs another build", "a flag the developer
used" are not conclusions a function can reach on its own: the build and
the flags were chosen from measurements over a set of functions
(`docs/DECISIONS.md` D1), and one function's diff is a hint about that
evidence, never a verdict. No flag is tried per file or per function;
`config/flags.aug2.txt` is per prefix and changes only by a recorded
decision. When a residual is believed to be the compiler's, the finding
goes to `docs/NOTES.md` as a classified mechanism (the input, the base's
bytes, what was compiled) with the function left unclaimed, and the
question is decided across the region. A matched sibling of the same shape
under the same flags is the usual proof that the shape exists.

D1's open question (builds 3.0b38, 3.0b50 and 3.0b52 tied) was settled
that way: `FUN_00134d00` separated them and was reported as evidence, the
supervisor measured it over every build and every claimed row, and the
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
  relocations `quick_diff.py` masks.
- **Matched siblings.** A function already in the tree with the same shape
  is a worked example of the source form that produces it; grep
  `docs/COOKBOOK.md` and `src/` before writing C for a shape.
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
refuses a `.c` under `src/` that no row names), a round entry in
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
