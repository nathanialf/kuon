# Finishing

What happens when every function of a region, then of the ELF, is rebuilt
from source: the pass that turns a matched tree into the developer's tree,
and the release that follows. Carried over from the ICO project's finishing
rules and The Last Guardian project's tickets, adapted to this target, and
written down before the first region is complete so the end state is the
standard from the start.

It is written for `aug2`, the preview build on `main` (`docs/DECISIONS.md`
D7). Branch `usa` rebuilds the stripped retail ELF: there the gate is already
the whole file, names come from strings and byte equality only, and the
placeholders `FUN_<addr>`, `D_<addr>`, `src/unknown/` and
`src/include/unknown.h` still exist and have to go.

## Phase 1 ends when

`config/matched.aug2.txt` covers the whole loaded segment, so
`tools/gen_link.py` writes no stub, and the link runs without the
scaffolding the stubs needed. Each of these is replaced by what the
developer's link did, or recorded in `docs/DECISIONS.md` as something the
bytes cannot fix:

- the `FORCE_ACTIVE` block: its `stub_<addr>` symbols go with the stubs,
  and the source symbols it lists go when the link keeps every function
  without it (what stays stripped or kept is then the developer's link's
  own behaviour, tested against the gate);
- the command file's lists of objects. `_gp`, `_heap_size` and the start, end
  and size symbols are computed by the linker (`docs/DECISIONS.md`, "The
  generated command file has the developer's structure"), but
  `tools/gen_link.py` still names every object and stub in address order,
  where the developer's file takes each kind from the whole object list;
- the places where one kind of section ends and the next begins, read from
  the base's symbol table (from its `.reginfo` when it is stripped) to cut the
  stubs there: a stub is one block of the base's bytes and does not know what
  kinds it holds. With the kinds claimed on both sides the place follows from
  the objects;
- the register masks the first stub carries;
- the reading of `_stack` (0x1f00000), `_stack_size` (0x100000) and
  `_align_segment` (0x80) from the base's symbol table: these are constants in
  the developer's file too, and are typed when the command file is tracked
  (F14);
- the segment's origin, 0x100000, read from the base for the same reason;
- the lookups of names in the base's symbol table, which go with the last
  undefined name.

The `ALIGNALL` of each kind of section (8, and 4 for the small-data kinds) is
not scaffolding: it is the developer's command file's (`docs/DECISIONS.md`,
"`bottomup` and the link alignments, examined as suspects").

The dashboard then reads 100 %. Until then the tickets below run per region
as it completes (the SDK libraries first, since the game depends on their
types), never on a held function: a region held at its last unmatched rows
gets no finishing pass; it gets the rows matched.

## Standing rules for a finishing worker

Read before the ticket. One worker, one ticket, its own worktree; the
supervisor harvests, gates and commits.

1. The gate is the truth. Nothing lands that moves a byte unless the ticket
   says re-match and the worker re-matches it. Gate output is reported
   verbatim. It proves the bytes of the loaded segment and nothing about the
   text: a change to a game source also keeps or improves its verdict in
   `tools/build.sh lines` and `tools/build.sh counters`.
2. Developer-native only (`CLAUDE.md`, `docs/MATCH.md` "Crutches",
   `tools/check_dev_native.py`). The test: would the game's programmer have
   written this line to express what the code does?
3. Names are the image's: its symbol table and debug information name every
   function, variable and source file (D7 as amended). A name derived from
   context carries `/* derived name */` on its definition line; a record whose
   fields are named from their use carries one `/* field names derived */` on
   its opening line. Sony's public API keeps its public names.
4. Field names. The debug information gives the members of the game's records;
   use them. Where it gives none (the SDK, `src/fslib/`), a field named after
   its offset (`unknown0x68`, `word830`) is a placeholder of the same class as
   `D_<addr>` and ends the pass renamed from what it is: its writers and
   readers, the strings and callers around it, the unit it carries. Pads are
   `pad<N>`. No new offset-named field from the finishing pass on; a field
   whose meaning the accessors do not fix is named by type and role as a last
   resort and listed in the report.
5. Decimal where the developer typed decimal; masks and hardware values
   stay hex.
6. Headers for shared declarations, no stray `extern` in a `.c`, no `.h` that
   exists to make a match compile. A declaration lives in the header of the
   file that defines the thing (`X.h` with `X.c`). Declaration, definition and
   every caller agree on the signature; every parameter is used or the
   signature is wrong.
7. Getters are checked for a return value against the bytes: does the
   function write `v0` (or `f0`) at every return and does a caller read
   it? Where yes, it gets the type and the callers read it; where no, it
   stays `void` or returns through its out-parameter.
8. The SCE SDK is called by its public names through headers of our own
   (`src/include/sce/...`), never Sony's headers. Hardware registers and
   system constants are named once in our headers and used by name.
9. `tools/format.sh` before the gate; the gate after it.
10. Warnings are corrected, not counted. A clean build's compiler warnings
    are each fixed at the source the way the developer would have written
    it (a prototype with the types its definition and callers use, the
    header included before the use, the cast the code already spells
    elsewhere). A fix lands only if the gate stays green; a warning no
    byte-neutral faithful fix removes stays, with its reason in the report.
    Never a warning-off flag, a pragma, or a cast that makes code the
    developer evidently did not write look intended.
11. Replicate the developer's source and build. A file split, a file name, a
    directory, a record, a build invocation is what this developer wrote and
    how it was compiled: the source files and directories the debug
    information names (`baserom/aug2/debug/tu_map.txt`), the naming in the
    image, the compiler and flags of the region. A measurable constraint (a
    byte, a hash, an address) selects among candidates that fit the
    convention; it never generates a candidate on its own.
12. Compiling is never wasted; guessing is. Write the expected change
    before each compile.
13. Never write into `tools/` or `config/` unless the ticket names the
    file; scratch goes to the scratchpad under the ticket's name. No
    sub-workers.
14. Land often: a batch is reported at about forty changed files or two
    hours, whichever comes first.
15. Report: what landed, the gate output, what did not land and its exact
    state, the files touched; under four hundred words; nothing unmeasured.
16. A source file that holds bytes above 0x7f (a Shift-JIS or EUC-JP
    string or comment) is never rewritten through a UTF-8 pipe or an
    editor that re-encodes: the change is an ASCII patch applied with
    `git apply`, and the count of high bytes is the same before and after.
    No `working-tree-encoding` line in `.gitattributes`; such files are
    stored as raw bytes.
17. The gate before a report is `tools/build.sh gate-all` (a clean build
    directory). ninja recompiles every source when a header under `src/`
    changes (`tools/gen_ninja.py`), but it does not rewrite `build.ninja`
    after a change of rows or files; `tools/build.sh regen` does.
18. A worker never commits to `main`, never pushes, never runs `git stash`
    and never touches another worker's worktree or a file its ticket does
    not name.

## The tickets

In this order, per region then for the whole:

- **F1 Idle stubs.** `config/matched.aug2.txt` covers the region (then the
  segment); no stub is written. What is still read from the base at build
  time is the values `config/data.aug2.txt` names, which are never committed
  (`docs/LEGAL.md`), and the bytes the gate compares with.
- **F2 to F5 Review sweeps**, one ticket per source root (`src/sce/<lib>`,
  each game directory): stale prototypes, matching-era comments,
  derived-name marks checked against the image's names, placeholders
  renamed (rule 4), hex to decimal (rule 5); every byte unchanged.
- **F6 Stale declarations.** Declarations nothing in the link defines or
  names are removed; headers that held only them go.
- **F7 File conventions.** Encodings (the game's strings may be Shift-JIS
  or EUC-JP; the bytes decide), line endings and the include order the
  developer's tree shows; `.clang-format` applied everywhere. Open: the
  formatter splits lines the developer kept on one (the `format` verdict of
  `tools/build.sh lines`), and whole-file equality (F17) needs that settled.
- **F8 Docs for the finished build.** README, BUILDING, LEGAL, TARGETS,
  MATCH, DECISIONS and the docs index describe a tree built wholly from
  source; what stays unverified is stated (an ordering the bytes cannot
  fix, a name the image does not attest). Plain, short, accurate.
- **F9 Warnings** (rule 10), under the gate.
- **F10 Fresh-clone build.** A clone with nothing but the disc image
  symlink runs `./build.sh` to a green gate, on a machine that has never
  built the tree.
- **F11 Release.** Tag `<slug>-v1.0.0` on the target's branch (`usa-v1.0.0`
  on `usa`), a GitHub release that names the base ELF's SHA-1 and the
  compiler and linker builds, the dashboard at 100 %.
- **F12 Join.** Branch `usa` joins `main` (D7), and any later target (another
  region's disc, or the disc's FromSoftware IRX modules `FSSD.IRX`,
  `FSSDIVAG.IRX`, `FSSDSYTH.IRX`, `FSMFSTRM.IRX`) the same way, as ICO's did:
  its differences inline in the shared files as `VERSION_<SLUG>` blocks, never
  a per-target copy; its slug in `tools/kuon_version.py`; its progress on the
  dashboard.
- **F20 The repository's end shape is ICO's** (maintainer, 2026-12-31).
  When the prototype is whole, the other versions follow, one after the
  other, each carrying over as much as possible from those before it
  (nearest first by the pairing table of `docs/TARGETS.md`: `usa`, `kor`,
  `jpn`, `pal`). At the end `main` is ONE codebase that builds every
  target, the differences as `VERSION_<SLUG>` blocks (F12), and each
  target, the prototype `aug2` included, has its own branch holding its
  single-target tree as history, as `/primary/dev/ico` has (`README.md`,
  "Targets and branches": branches are not merged into `main` nor `main`
  into them; they share the build layer). Names reach the stripped
  targets from the prototype's symbol table by pairing
  (`docs/TARGETS.md`), as far as the evidence carries.
- **F21 Audit every exception as a crutch** (maintainer, 2026-12-31). At
  finishing, each thing that is not plain C written from the image is
  treated as a crutch until proven otherwise, and the proof is rerun, not
  cited: every `inline` exception granted (`docs/DECISIONS.md`, "The bar
  for an `inline` exception"), every element of every flags row, every
  row of `tools/dev_native_allow.txt` and `tools/content_allow.txt`,
  every assembly statement (D6), every link setting and every derived
  helper, macro or local. For each: the complete inventory of what the
  compiler and linker offer is tested again on the finished tree, and
  the exception stays only if it is shown that it can be literally
  nothing else and that it is minimal (removing it from any one place
  breaks a named byte, row or symbol). One that fails the audit is
  removed and its files go back to open. The audit's tables are tracked.
- **F13 Names.** The last pass over every `FUN_`, `D_` and derived name:
  each either attested, or derived and marked, with the evidence in the
  report. On `main` the first two are left only where no image has a name
  (kernel-side functions, D6).
- **F14 Retire the matching scaffolding.** The stub writer and the
  generated command file's stub parts in `tools/gen_link.py` (the command
  file becomes a tracked file, the developer's link script as far as the
  bytes fix it), `build/<slug>/quick/` and `tools/quick_diff.py`, the
  candidate compiler builds under `tools/cc/` that D1 did not choose, the
  match-era notes. `docs/DECISIONS.md` stays as the record.
- **F16 Build rules.** Every flag in `config/flags.aug2.txt` and every
  option on the linker's command line is a claim about the developer's
  build that the bytes support and nothing else attests. Before the
  release each one is tested leave-one-out: the gate is run without it. A
  flag or option whose absence changes nothing is removed, with its
  decision marked withdrawn. For the game's row this was done on 2026-12-31
  over the files then landed (D8, the measured table) and is repeated over
  the finished tree. One whose absence fails the gate keeps the
  first differing address in its decision. D1's choice of build 3.0b38 is
  confirmed the same way: the gate is run under each candidate build, and
  the decision records which pass.
- **F17 Whole-file equality** (`aug2`). The rebuilt file equals the base in
  its symbol table, `.debug`, `.line` and `.relmain` as well as in its loaded
  segment, and the gate becomes the whole file's SHA-1 (D7). Today the link
  writes none of the four: it runs with `-keeplocal off` and nothing is
  compiled with `-g` but the C runtime (`tools/gen_ninja.py`,
  `config/flags.aug2.txt`). It needs, among others, the developer's absolute
  line numbers, which the bytes of the segment do not fix and `lines` reports
  as an offset. Open: whether they can be reached for every file.
- **F18 Root-level `Seimei/`** (planned, not done). `src/Seimei/` moves to
  `Seimei/` at the root of the repository, so that the tree below it is the
  developer's own. Until then every path is under `src/Seimei/`.
- **F19 Stripped data** (maintainer, 2026-12-31: "stripped data gets named
  during finishing"). A variable the developer's link removed has a
  `.debug` entry (name, type, size, address 0) and no contents in the
  image. Until this ticket the source declares it with the name and type
  `.debug` gives and no initialiser, under a comment saying its contents
  are not in the image, and the file lands. The ticket is the last pass
  over every such declaration: names, types and what can be said of the
  contents. Known today: `Map.c` `PartsTypeStr`, `Mirror.c` six
  `WaterInfo_*` arrays, `VagStm.c` `s_strVagFiles` and `s_CurFile`,
  `Camera.c` `s_aVibrationActDat`, `SfxFlicker.c` `s_zoffset`,
  `Draw.c` `RegsData` and `RegsNum`.
- **F15 Review.** A code review of `src/` on the newest opus-tier model at
  high effort, fixes applied under the gate, once, after every other
  ticket.

## What a hold looks like

A region that stops short (one function the compiler cannot be made to
reproduce, classified under `docs/DECISIONS.md` and left as a stub) is
documented as such in F8's terms and released as `<slug>-v1.0.0-rc` at most.
It is not finished; the dashboard says so; ICO's rule for its held branches
was no F1, no F11, no F12 until the last row matched, and it holds here.

A file that is equal only with an `inline` keyword, a filler statement or
another steer is a hold too, not a match (D6, 2026-12-31): the inliner
residuals named in D8 and D6 (`Rta.c`, `Snd.c`, `SndSq.c`, `SndVoice.c`,
`KuonMenu.c`) wait for their cause or a ruling.
