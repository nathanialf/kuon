# The emptied switch in sghMode.c: what it is needed for

Written and checked by `tools/proof/sghmode_proof.py`. The text is by hand, the
tables are the tool's output. Rerun it, and fail when a table differs, with

```sh
.venv/bin/python -I tools/proof/sghmode_proof.py --check
```

It needs the built tree (`./build.sh`). The compiler is pinned by SHA-1; nothing
of it is copied here, the addresses are for whoever reads the binary again. The
rule applied is that of `docs/DECISIONS.md`, "PtclMng.c landed: derived text
inside a proven class". Ticket F21 of `docs/FINISHING.md` audits it as a crutch.

## Answer

In plain text `__sghMode_OrderPlayerEnd` has every instruction of the image, and
six words have other registers: in the last test 255 is in `a0` and `spots1` in
`v1`, the image has them the other way round.

Two kinds of text give the image's registers, its lines and its listed locals.

| Text | What it needs that the image does not show |
| --- | --- |
| behind the last `return`, a `switch` that does nothing: both dice are read on the way to it, and a case reads one value twice and leaves by `break` | the `switch` |
| ahead of the last test an emptied `switch` on `spots0`, and in the test an expanded helper that returns its argument through a local with an emptied `switch` of its own | two `switch`es, a function, a parameter, a local |

**What is proven** is the first kind's shape, not its words: any selector that
reads both dice and any value read twice in the case give the same 72 words. The
image attests neither the selector nor the case. It attests the place: lines 390
to 405 are free, and a `return` that nothing follows has no purpose.

**What is written** is the smallest member of the first kind:

```c
switch (spots0 - spots1) {
case 0:
    if (pGmInfo->nowPlayerID == SGH_PLAYER_1 || pGmInfo->nowPlayerID == SGH_PLAYER_2) {
        break;
    }
}
```

It has one `switch`, one case, one `if` and one `break`, and the part table below
shows that none can go. It adds no variable, function, type or name: the
function uses all five names already. Case 0 is two equal dice, the decision
that `__sghMsg_OrderPlayerEnd` and `__sghPad_OrderPlayerEnd` make right after
the same test (`dice.spots[0] == dice.spots[1]`). It is six lines, and
sixteen are free. By the compiler's symbol counter (`tools/counter_check.py`
gives the costs) it is 5 units; the same with an enclosing `if` is 7, the helper
kind 9.

**The helper stays refused.** A function that only returns its argument is a
steer, and its kind is the larger one: it needs two `switch`es where the other
needs one, and a function, a parameter and a local besides.

## What the image shows

<!-- image -->
5 rows, 0 untested: 5 fact

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| __sghMode_OrderPlayerEnd | length | 72 words | fact |
| locals | .debug, in order | pGmInfo, dice, aSots, spots1 | fact |
| the second call | .line | line 379, with the load of spots[0] at +e0 | fact |
| the last test, its return, the end | .line | line 387 at +e4, line 389 at +100, line 406 at +108 | fact |
| lines without code | .line | 380 to 386, 388 to 388, 390 to 405 | fact |
<!-- /image -->

The load of `spots[0]` stands on the line of the call, 379, and not on that of
the test. That is a second sign of the same thing, independent of the registers:
the optimiser moves the load into the test when nothing else reads `spots0`.
The free lines ahead of the test, 380 to 386, hold the two assignments, which
leave no line of their own.

## The compiler

Virtual registers are numbered parameters first, then variables, then
temporaries. The allocator takes them from the highest number down and gives
each the lowest free register. The image has 255 in `v1`, then `spots1` in `a0`,
then `spots0` in `a1`: the widened `spots1` is therefore a *variable*, numbered
below the constant, and it is set between the two branches of the test. In plain
text it is a temporary, numbered above it.

The record returned by value is not the cause. It is copied by its two members
in the plain text and in every fitted one alike, and neither the order in which
the members are read nor a second record changes the numbering (table `kinds`).

The passes, in order:

1. `CommonSubs` (0x531d10) makes such a variable for `(int)spots1` when it is
   read again behind the test, in anything, dead or not.
2. The clean-up loop (0x4d4a18 to 0x4d4b6d) then removes jumps that lead
   nowhere. It runs until no pass in it reports a change.
3. The optimiser's second round begins. Expression propagation (0x520d50) puts
   a variable with a single use back into the test, and the plain numbering is
   back.

So the second reading has to be dead, and to survive step 2. One pass in the
loop makes that possible. Label chaining (0x525f40) turns a jump to an emptied
block into a jump to the label behind it, and answers *nothing changed*. If that
was the last change, the loop stops with a jump left that leads nowhere. It is
removed later, when the variable can no longer be put back.

- **A `switch`.** An `if` whose block has been emptied is itself redundant at
  the next look, so the loop goes on. A `switch` is redundant only when all its
  labels are the same, which takes one chaining first.
- **A value read twice in the case.** The block has to be emptied by the loop's
  dead-store pass, behind the chaining. The value read twice gets a variable in
  that block; the store dies when its two readers are gone.
- **A `break` in the `if`.** Without it, or without an `else`, the test is
  redundant before `CommonSubs` runs.
- **Both dice.** The one that is read once is put back into the test: `spots1`
  then has the plain registers, `spots0` the plain order of the loads.

In the helper's kind the variable is the helper's own local, and the emptied
`switch` on it keeps copy propagation (0x520410) from removing it. Why it does so
was not read.

The last three rows are a trial of this reading. In a copy of the compiler the
chaining pass answers for that change; both fitted texts then have the plain
text's fault: the right length, other words.

<!-- compiler -->
8 rows, 0 untested: 5 read, 3 as predicted

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| 0x525f28 | its code | label chaining: a jump to an emptied block now goes to the label behind it | read |
| 0x525f2a | its code | and the pass answers: nothing changed | read |
| 0x4d4a5e | its code | the clean-up loop collects the passes' answers | read |
| 0x4d4b45 | its code | and stops when all said: nothing changed | read |
| 0x531b60 | makes a temporary at 0x531be3 | CommonSubs: a value read twice gets a variable, set at its first computation | read |
| the plain text | the compiler; the same with a chaining that answers | other words; other words | as predicted |
| the landed text | the compiler; the same with a chaining that answers | equal; other words | as predicted |
| an if, a switch, a sum | the compiler; the same with a chaining that answers | equal; other words | as predicted |
<!-- /compiler -->

## The texts tried

Each form is the file with this function written another way, under the game's
compiler and under 3.0b52, PAL's. EQUAL: the 72 words, the landed text's words
under 3.0b52, no local that the image does not list.

<!-- kinds -->
16 rows, 0 untested: 14 no, 1 fits, needs: helper, local, 2 switches, 1 fits, needs: switch

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| plain text | 8 forms, 2 builds | other words: as it reads, spots1 read first, constant on the left, spots1 tested first, spots1 declared first, members in the test, both different or else return; 70 words: two tests with a return each | no |
| qualifiers | 5 forms, 2 builds | 76 words: volatile aSots; 79 words: volatile spots0 and spots1; 75 words: volatile spots0; 74 words: volatile spots1; other words: const pGmInfo | no |
| assignments in the test | 2 forms, 2 builds | other words: both, spots1 | no |
| the record returned by value | 5 forms, 2 builds | 70 words: a second record, into dice; 76 words: copied to a second record; other words: assigned to itself; 74 words: called twice | no |
| a variable for the value | 7 forms, 2 builds | other words: set in the test, with an emptied switch ahead, with an emptied switch on it, member of a struct, an array of one, tests in two ifs; 70 words: set ahead of it | no |
| a variable, a label, and two emptied switches | 1 forms, 2 builds | equal, but lists n: tests in two ifs | no |
| a loop over the members | 1 forms, 2 builds | 74 words: for | no |
| an expanded helper | 7 forms, 2 builds | other words: returns its argument, a local, a local and an emptied switch, makes the test, a local and two returns, makes both tests, takes the record | no |
| an emptied switch ahead of the test | 3 forms, 2 builds | other words: on spots0; 70 words: on spots1, the landed switch | no |
| that switch and a helper | 4 forms, 2 builds | other words: returns its argument, a local, makes the test, a local and two returns | no |
| that switch and a helper with a local and a switch | 1 forms, 2 builds | EQUAL: returns its argument | fits, needs: helper, local, 2 switches |
| behind the return: no switch | 9 forms, 2 builds | other words: if, if and else, a ladder of three, three ifs nested, a value read twice in the inner, ?:, goto, do with a break, a dead variable | no |
| behind the return: a switch, nothing read twice in it | 4 forms, 2 builds | other words: one case, two cases, a switch in a switch, in both arms of an if | no |
| behind the return: a switch, something read twice in it, not both dice outside it | 4 forms, 2 builds | other words: no die, spots0, spots1, both only inside | no |
| behind the return: a switch, something read twice in it, both dice on the way | 8 forms, 2 builds | EQUAL: the landed one, with two ifs, on the sum, in an if, a die in an if and one in the switch, a switch in a switch, one after the other, else of the test | fits, needs: switch |
| the same switch elsewhere | 2 forms, 2 builds | other words: ahead of the return, behind the whole if | no |
<!-- /kinds -->

A variable of the function's own can do the same in one form, and `.debug` would
list it. The sessions before this driver compiled some tens of thousands of
other texts, enumerated and random (their notes are not tracked, the count is
from them). The fitted ones that the notes keep are of the two kinds.

## The landed file

<!-- file -->
8 rows, 0 untested: 7 breaks, 1 equal

| Item | Test | Result | Verdict |
| --- | --- | --- | --- |
| as landed | the file's functions | 18 of 18 equal the image | equal |
| no switch | __sghMode_OrderPlayerEnd | other words | breaks |
| an if for the switch | __sghMode_OrderPlayerEnd | other words | breaks |
| a case without the if | __sghMode_OrderPlayerEnd | other words | breaks |
| an if without the break | __sghMode_OrderPlayerEnd | other words | breaks |
| the player read once | __sghMode_OrderPlayerEnd | other words | breaks |
| without spots0 | __sghMode_OrderPlayerEnd | other words | breaks |
| without spots1 | __sghMode_OrderPlayerEnd | other words | breaks |
<!-- /file -->

PAL's bytes were compared by hand with the landed text under 3.0b52: 18 of 18
functions equal. That needs the PAL image and is not in the driver.

## What is not attested

- **The words of the switch**, as said under "Answer".
- **What the developer's switch did.** It leaves nothing, so its cases had been
  emptied, commented out or never written. The file's symbol counter has one
  paired symbol, so it only bounds the missing text together with the headers
  and does not choose.
- **Line 369.** The image starts a line at the second test (+0x80) and one at
  the jump before it (368), so the developer wrote `else if` on a line of its
  own behind the brace. `tools/format.sh` joins them; the row is left as that
  difference.
