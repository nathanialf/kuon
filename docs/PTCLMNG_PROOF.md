# The integer conversion in PtclMng.c: what it is needed for

Written and checked by `tools/proof/ptclmng_proof.py`. The text is by hand, the
tables are the tool's output. Rerun it, and fail when a table differs, with

```sh
.venv/bin/python -I tools/proof/ptclmng_proof.py --check
```

It needs the built tree (`./build.sh`). The compiler is pinned by SHA-1;
nothing of it is copied here, the addresses are for whoever reads the binary
again. `docs/DECISIONS.md`, "PtclMng.c landed: derived text inside a proven
class", accepts the five uses as derived text, not as an exception of the
`inline` kind. Ticket F21 of `docs/FINISHING.md` audits it as a crutch.

## Answer

**The literal bar, "nothing else at all", is not met.** Four kinds of text give
the bytes, the unlisted temporary and the `.debug` locals of the image. No text
without one of them does, in any form tried.

| Text | What it needs that the image does not show |
| --- | --- |
| an explicit integer conversion of the address, `(sceVu0FVECTOR *)(int)MRX1` | the conversion |
| `&MRX1[row][col]` with two variables that are 0, or one on a cast pointer | one or two variables |
| a member of a local struct, `unit.p = MRX1`, set ahead of the loop | a variable and a type |
| a pointer set in the `for` from an expanded helper with a local of its own, and a `switch` with empty cases in the loop | a variable, a helper with a local, and a `switch` in four functions |

The third kind was found while this proof was being completed, after the ruling:
the ruling's list has the other three only. It has no integer conversion. It is
not adopted because it invents more: the landed text gives every byte and every
listed local without it, so any second member of the struct would have left no
trace, and what remains is a type and a variable made for a single argument. That is a judgement about developers,
not a measurement; the bytes do not choose between the four.

The `switch` of the fourth kind has an ordinary counterpart, found in `Anim.c`:
`if (...) continue; else if (...) continue;` in the loop also stops the pointer
being listed. It is not a fifth kind. It needs the same variable and helper, and
its two tests are code: two more branches to the loop's step in each function.
The image has no conditional branch to the step in the four functions that need
it (read from the image: the one jump there is the `continue` after `FreePtcl`).
An `else` after that `continue`, which costs nothing, does not have the effect
(table "The landed file").

The conversion is landed because it is the smallest: one operator at each of the
five uses, no name, no type and no statement.

## What the image shows

<!-- image -->
7 rows, 0 untested: 5 AHEAD, 2 IN PLACE

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| __SFX_ActDefault | address of MRX1 | at +4, line 1495; the first loop starts at +68, line 1497; 0 of 21 locals could hold it | AHEAD |
| __SFX_ActSprite | address of MRX1 | at +4, line 2197; the first loop starts at +68, line 2203; 0 of 18 locals could hold it | AHEAD |
| __SFX_ActConnectedSprite | address of MRX1 | at +10, line 3688; the first loop starts at +60, line 3695; 0 of 17 locals could hold it | AHEAD |
| __SFX_ActAnimSprite | address of MRX1 | at +4, line 4097; the first loop starts at +68, line 4099; 0 of 23 locals could hold it | AHEAD |
| __SFX_ActAnimSprite2 | address of MRX1 | at +4, line 4614; the first loop starts at +68, line 4616; 0 of 24 locals could hold it | AHEAD |
| __SFX_ActSprite2 | address of MRX1 | at +44c, line 2721; the first loop starts at +60, line 2634; 0 of 23 locals could hold it | IN PLACE |
| __SFX_ActTracer | address of MRX1 | at +158, line 3493; the first loop starts at +48, line 3455; 0 of 11 locals could hold it | IN PLACE |
<!-- /image -->

In the first five the address is formed once, ahead of the loop, and kept in a
stack slot (`s8` in `__SFX_ActConnectedSprite`). Its line is the `for`'s. No
local that `.debug` lists has a type that could hold it. Its one use is the
second argument of `sceVu0RotMatrixY`. `__SFX_ActSprite2` calls the same function
with the same matrix and forms the address at the call, so neither the
declaration of `MRX1` nor that of the function can be the cause: the five
arguments are written differently, or something round them is.

## The compiler

The optimiser runs its passes twice over a function (0x4d42d0). Each place that
makes a temporary calls 0x476ec0; the list is a scan of the binary for those
calls, so a maker without a reading fails the run.

<!-- makers -->
29 rows, 0 untested: 27 read, 1 never, 1 one

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| 0x4fe6e0 | makes a temporary at 0x4fe700 | linearising: a value inside one expression, beside it | read |
| 0x4fe7f0 | makes a temporary at 0x4fe7ff | the same | read |
| 0x4fe8c0 | makes a temporary at 0x4fe8d0 | the same | read |
| 0x4fe980 | makes a temporary at 0x4fe990 | the same | read |
| 0x4feb40 | makes a temporary at 0x4feb5d | the same | read |
| 0x4fec40 | makes a temporary at 0x4fec5f | the same | read |
| 0x4fed10 | makes a temporary at 0x4fed34 | the same | read |
| 0x4fede0 | makes a temporary at 0x4fedf4 | the same | read |
| 0x5002b0 | makes a temporary at 0x5002bf | the same | read |
| 0x524230 | makes a temporary at 0x52427b | assignments put in series: beside the assignment | read |
| 0x524350 | makes a temporary at 0x524373 | the same | read |
| 0x526840 | makes a temporary at 0x526991 | SCALARIZATION: one variable for each member of a local struct. The struct leaves the list: see `local struct` | read |
| 0x52afd0 | makes a temporary at 0x52b0e0 | INVARIANT EXPRESSIONS: ahead of the loop, for an expression the filter 0x4d5320 takes | read |
| 0x52d2b0 | makes a temporary at 0x52d350 | unrolling: counts of the loop's control | read |
| 0x52d3d0 | makes a temporary at 0x52d51e | the same | read |
| 0x52d5a0 | makes a temporary at 0x52d72d | the same | read |
| 0x52d7b0 | makes a temporary at 0x52d8a9 | the same | read |
| 0x52f000 | makes a temporary at 0x52f46a | the same | read |
| 0x52f4f0 | makes a temporary at 0x52f65b | the same | read |
| 0x531b60 | makes a temporary at 0x531be3 | CommonSubs: an expression of the same filtered list, beside its first computation | read |
| 0x533100 | makes a temporary at 0x533169 | SplitLifetimes: the second and later lives of a listed local. The local stays listed | read |
| 0x533ca0 | makes a temporary at 0x53483a | regeneration: inside one expression | read |
| 0x535e60 | makes a temporary at 0x53638e | the same | read |
| 0x536920 | makes a temporary at 0x536933 0x536956 | the same | read |
| 0x5369e0 | makes a temporary at 0x5369f3 0x536a16 | the same | read |
| 0x537e50 | makes a temporary at 0x537e62 | OptimizeNonRegAccesses: the value of an object in memory, loaded ahead of the loop. An address is a value only of a pointer variable: a load | read |
| 0x538fe0 | makes a temporary at 0x539007 0x5392b8 | strength reduction: address + counter, stepped in the loop. The image's temporary is never changed | read |
| the list of expressions (0x5b4144) | calls of its one append, 0x51f3f0 | 0x51f54f | one |
| the filter's answer for a bare object (0x43b990) | its code | return 0 | never |
<!-- /makers -->

**One list, one filter.** The invariant pass (0x52afd0), `CommonSubs` (0x531d10)
and strength reduction (0x539a90) work on one list of expressions. It has one
append, 0x51f3f0, which asks the filter 0x4d5320 first. By kind of node:

| Node | Taken | Text that gives it |
| --- | --- | --- |
| an object, a constant | an object never (0x43b990 returns 0) | `MRX1`, any pointer cast of it, `&MRX1[0]` |
| a load | yes, as a load | a pointer variable in memory |
| `-`, `~`, `!` | yes | integers |
| a conversion to an integer that is not smaller (0x4d5486) | yes | an explicit cast only: the front end refuses the implicit one |
| `+`, `-` | yes, but not a bare object or plain variable with a constant (0x4d5354, 0x4d5383) | an address and a zero that is folded after this pass |
| `*`, `/`, `%`, shifts, `&`, `^`, `\|` | yes | integers |

The four passes the ruling left open:

- **`OptimizeNonRegAccesses`, 0x537810: no.** It keeps the *value* of an object
  in memory in a temporary over the loop. An address is such a value only when
  the object is a pointer variable, and then the image would show a load.
- **`CommonSubs`, 0x531d10: no.** It takes its expressions from the filtered
  list, and puts its temporary beside the first computation (0x5315a0).
- **Strength reduction, 0x539a90: no.** It takes address plus counter
  (0x538280, 0x538d5e) and steps its temporary in the loop (0x5394f8). The
  image's is set once.
- **`SplitLifetimes`, 0x533220: no.** It gives the second and later separate
  lives of a local a name of their own; the first keeps the local's, so the
  local stays listed. None is listed in the image.

**A fifth maker, not named in the ruling: scalarisation, 0x526840: yes.** It
replaces a local struct by one variable for each member, and neither the struct
nor the variables are listed. This is the third kind of text above.

**Why the emptied `switch` works.** The pass is copy propagation, 0x520410. It
does not carry a variable's value into a deeper loop (depths compared at
0x52092d), so the pointer stays and is listed. With the `switch` in the loop,
all blocks of the function have depth 0 when the pass first runs (read in the
running compiler; the depths are right again in the second round). The pointer
then gives way to the helper's own local, which is ahead of the loop and never
listed. Why the depths are 0 is not established; a `break` block that is
removed later is the likely cause (unverified).

Two more passes move a bare address and are excluded by the loops. The one for
whole assignments (0x52ab20) copies the loop's test for an assignment under a
condition; the image has one test. The one on machine code (0x4c18d0) leaves a
loop with a call alone (0x4c1880); all five have calls.

## The texts tried

Small loops in the shape of the five, under the game's compiler and under
3.0b52, PAL's. FITS: the address is ahead of the loop and nothing is added to
the listed locals.

<!-- classes -->
18 rows, 0 untested: 11 no, 2 fits, needs: variable, 1 fits, needs: a counter added to the address, 1 fits, needs: a loop without a call, 1 fits, needs: conversion, 1 fits, needs: variable, helper, switch, 1 fits, needs: variable, type

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| plain text | 11 forms, 2 builds | IN PLACE: MRX1, &MRX1[0], *&MRX1, (FV *)&MRX1[0][0], (void *), (char *), const FV *, *(FM *), a member of a struct at it, a function without a prototype, no test round the call | no |
| a zero the compiler sees at once | 8 forms, 2 builds | IN PLACE: + 0, enumerator, sizeof, i - i, 0 * i, i & 0, ?:, (int)0.0f | no |
| one variable zero | 3 forms, 2 builds | IN PLACE: MRX1 + k, &MRX1[k], &MRX1[k + j] | no |
| OptimizeNonRegAccesses | 6 forms, 2 builds | A LOAD: a global pointer read, a static pointer read, a static const pointer read, a static pointer in the function, an element read; IN PLACE: a global set and read in the loop | no |
| a loop that calls nothing | 1 forms, 2 builds | FITS: address stored in a global | fits, needs: a loop without a call |
| CommonSubs | 4 forms, 2 builds | IN PLACE: two uses, two uses in one test, three uses, compared and used | no |
| strength reduction | 3 forms, 2 builds | FITS: MRX1 + i, &MRX1[i], an index stepped by n | fits, needs: a counter added to the address |
| SplitLifetimes, a listed pointer | 5 forms, 2 builds | AHEAD, listed (p): p in the for, p before the for, p with two lives, p used again after, p set through its address | no |
| an expanded helper | 3 forms, 2 builds | IN PLACE: Unit(), a local, Unit0(), none, a parameter | no |
| a pointer from a helper | 4 forms, 2 builds | AHEAD, listed (p): p = Unit(), p = Unit0(), p = Unit0(), emptied switch, p = MRX1, emptied switch | no |
| a pointer from a helper with a local, and an emptied switch | 1 forms, 2 builds | FITS: p = Unit() | fits, needs: variable, helper, switch |
| a local struct in the loop | 1 forms, 2 builds | IN PLACE: set beside the call | no |
| a local struct set ahead of the loop | 4 forms, 2 builds | FITS: one member, in the for, one member, before the for, two members, an array of one | fits, needs: variable, type |
| two variable zeros | 1 forms, 2 builds | FITS: &MRX1[k][j] | fits, needs: variable |
| a variable zero on a cast pointer | 2 forms, 2 builds | FITS: (VS *)MRX1 + k, difference of equal pointers | fits, needs: variable |
| an integer conversion | 4 forms, 2 builds | FITS: (int), (unsigned int), (long), & 0xffffffff | fits, needs: conversion |
| an implicit conversion | 2 forms, 2 builds | REFUSED: int k = MRX1, a parameter of type int | no |
| MRX1 declared volatile | 10 forms, 2 builds | REFUSED: MRX1, &MRX1[0], MRX1 + 0; IN PLACE: (FV *)MRX1, (FV *)&MRX1[0], (FV *)(MRX1 + 0), (FV *)&MRX1[k], a volatile parameter, a volatile parameter, + 0, Unit() | no |
<!-- /classes -->

**`volatile`.** The compiler does not fold `x + 0` when an operand names a
volatile object, which explains a word of `fslibsd.c`; `.debug` does not record
the qualifier. It does not explain these. A volatile `MRX1` cannot be passed to
the SDK's functions as it is: the compiler refuses the conversion, so the landed
files that pass it plainly would not compile (tried: with `MathUtil.h` and
`MathUtil.c` changed the build stops there). With a cast at the call, or
with a volatile parameter, the address is still formed in place, with `+ 0` too.

The sessions before this driver compiled more forms, on the functions themselves
(their notes are not tracked, the counts are from them): about 80 constructs
round the argument, and 30 helper parameters of 10 pointer types. All that
fitted are of the four kinds above.

## The landed file

`src/Seimei/src/sfx/PtclMng.c` with its five uses written in other ways. All 63
functions are compared with the image; for 3.0b52 with the landed text, whose 63
functions were compared with PAL's by hand (equal; that comparison needs the PAL
image and is not in the driver).

<!-- file -->
19 rows, 0 untested: 13 breaks, 6 equal

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| as landed | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
| plain MRX1 in __SFX_ActDefault alone | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActDefault; 3.0b52: 62 as the landed text | breaks |
| plain MRX1 in __SFX_ActSprite alone | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActSprite; 3.0b52: 62 as the landed text | breaks |
| plain MRX1 in __SFX_ActConnectedSprite alone | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActConnectedSprite; 3.0b52: 62 as the landed text | breaks |
| plain MRX1 in __SFX_ActAnimSprite alone | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActAnimSprite; 3.0b52: 62 as the landed text | breaks |
| plain MRX1 in __SFX_ActAnimSprite2 alone | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActAnimSprite2; 3.0b52: 62 as the landed text | breaks |
| plain MRX1 in the five | 63 functions, 2 builds | 58 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite, __SFX_ActSprite, __SFX_ActDefault; 3.0b52: 58 as the landed text | breaks |
| the conversion in __SFX_ActSprite2 too | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActSprite2; 3.0b52: 62 as the landed text | breaks |
| the conversion in __SFX_ActTracer too | 63 functions, 2 builds | 62 of 63 functions equal the image, not __SFX_ActTracer; 3.0b52: 62 as the landed text | breaks |
| (unsigned int) | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
| a macro for the converted name | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
| p_unit = MRX1 in the for | 63 functions, 2 builds | 60 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActDefault; 3.0b52: 60 as the landed text; adds to .debug: p_unit | breaks |
| p_unit = Unit() in the for | 63 functions, 2 builds | 61 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite; 3.0b52: 61 as the landed text; adds to .debug: p_unit | breaks |
| p_unit = Unit() in the for, an emptied switch in four | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
| plain MRX1 in the five, an else after the loop's continue | 63 functions, 2 builds | 58 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite, __SFX_ActSprite, __SFX_ActDefault; 3.0b52: 58 as the landed text | breaks |
| p_unit = Unit() in the for, an else after the loop's continue | 63 functions, 2 builds | 61 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite; 3.0b52: 61 as the landed text; adds to .debug: p_unit | breaks |
| p_unit = Unit() in the for, if () continue; else if () continue; in four | 63 functions, 2 builds | 59 of 63 functions equal the image, not __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite, __SFX_ActSprite; 3.0b52: 59 as the landed text | breaks |
| a local struct set in the for | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
| &MRX1[row][col], both 0 | 63 functions, 2 builds | 63 of 63 functions equal the image; 3.0b52: 63 as the landed text | equal |
<!-- /file -->

So each of the five conversions is needed, and none is missing from the other
two functions.

## What is not attested

- **The spelling.** `(int)`, `(unsigned int)`, a macro for the converted name:
  equal. The bare cast at the use is taken as the shortest, and because it hides
  nothing: a macro would need a name, and would raise the question why
  `__SFX_ActSprite2` does not use it.
- **The kind of text**, as said under "Answer".
- **The reason a developer had.** None is known. The file's symbol counter is
  still short of the image's in 8 of 10 intervals
  (`tools/counter_check.py`), so text that leaves no bytes is missing from this
  file, and what is missing may be what holds the address.

`tools/check_dev_native.py` has no rule against an integer cast, and a row of
`tools/dev_native_allow.txt` for a line that no rule refuses is an error
(a stale entry). The five uses are therefore named in a comment there.
