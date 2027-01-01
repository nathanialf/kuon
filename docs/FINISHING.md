# Finishing

What happens when every function of a region, then of the ELF, is rebuilt
from source: the pass that turns a matched tree into the developer's tree,
and the release that follows. Carried over from the ICO project's finishing
rules and The Last Guardian project's tickets, adapted to this target, and
written down before the first region is complete so the end state is the
standard from the start.

It is written for `aug2`, the preview build on `main` (`docs/DECISIONS.md`
D7). `usa`, `pal`, `jpn` and `kor`, stripped retail ELFs, are built from the same sources; their
gate is the whole file. Each target has a branch that builds it alone (F20).

## Phase 1 ended on 2026-12-31 (`aug2`)

Every function and variable of the loaded segment comes from a tracked source
file, no stub is written, and the scaffolding of the stubs is gone
(`docs/DECISIONS.md`, "The command file is tracked"): the stub writer
(`tools/gen_link.py`), the `FORCE_ACTIVE` list, the address-ordered lists of
objects, the places, constants and names read from the base's symbol table, the
claimed ranges (`config/matched.aug2.txt`) and the address file
(`config/symbol_addrs.aug2.txt`). The link is `config/link.aug2.lcf` over
`config/link_order.aug2.txt`. The branches of the other targets have the old
tools in their history (`usa` at `12c67cd`); a target that joins while it has
stubs needs them back from there.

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
   its opening line. Sony's public API keeps its public names. Locals and
   parameters the compiler kept nowhere are derived too and are counted, not
   marked one by one (`docs/NAMES.md`).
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
    directory). ninja recompiles every source when a header under `Seimei/` or `src/`
    changes (`tools/gen_ninja.py`), but it does not rewrite `build.ninja`
    after a change of rows or files; `tools/build.sh regen` does.
18. A worker never commits to `main`, never pushes, never runs `git stash`
    and never touches another worker's worktree or a file its ticket does
    not name.

## The tickets

In this order, per region then for the whole. Each says its state on `aug2`,
read from the tree on 2026-12-31: done, partly or open.

- **F1 Idle stubs.** Done on `aug2` (2026-12-31): no stub is written, and the
  link reads nothing from the base. What is still read from the base at build
  time is the values `config/data.aug2.txt` names, which are never committed
  (`docs/LEGAL.md`), and the bytes the gate compares with.
- **F2 to F5 Review sweeps**, one ticket per source root (`src/sce/<lib>`,
  each game directory): stale prototypes, matching-era comments,
  derived-name marks checked against the image's names, placeholders
  renamed (rule 4), hex to decimal (rule 5); every byte unchanged. Partly: the
  game's declarations, records and bindings follow the base's `.debug` and
  symbol table (commits 3ab7315, 129bfc2, ae934be). No sweep of `src/sce/` or
  `src/fslib/` is recorded. Two placeholders are left there: `unk1FC` and `unk220`
  in `fsmpg/mpg.c`.
- **F6 Stale declarations.** Declarations nothing in the link defines or names
  are removed; headers that held only them go. Done, with one exception: a scan
  of 2026-12-31 found 20 prototypes in `src/include/sce/` of functions that nothing under `src/`
  defines or calls (`sceGsGetIMR`, `matherr`, `_kill_r`, `raise`, `qsort`,
  `strstr` and others). They stay: an SDK header declares its library's public
  functions, used or not.
- **F7 File conventions.** Encodings (the game's strings may be Shift-JIS
  or EUC-JP; the bytes decide), line endings and the include order the
  developer's tree shows; `.clang-format` applied everywhere but where the
  base's line rows disagree. Partly. The strings are Shift-JIS: bytes above 0x7f
  stand in `Dss.c`, `MiniGame/GameFunc.c`, `MiniGame/MGMsg.h`,
  `MiniGame/sgh/sghMsg.c` and `src/fslib/fsmfstrm/strm.c` (rule 16). The layout is
  done: `tools/layout_lines.py` puts all 209 game sources on the base's lines,
  2653 of 2653 line tables are equal, and `tools/format.sh --check` passes. No
  image shows the include order or the line endings.
- **F8 Docs for the finished build.** README, BUILDING, LEGAL, TARGETS,
  MATCH, DECISIONS and the docs index describe a tree built wholly from
  source; what stays unverified is stated (an ordering the bytes cannot
  fix, a name the image does not attest). Plain, short, accurate. Done over the
  tree of 2026-12-31, with the five targets, F13, F19 and F21's first pass in it;
  repeated when F17 changes what the documents describe.
- **F9 Warnings** (rule 10), under the gate. Done: a clean build prints the
  three of `docs/BUILDING.md`, "The warnings a clean build prints", each with
  its reason there.
- **F10 Fresh-clone build.** A clone with nothing but the disc image
  symlink runs `./build.sh` to a green gate, on a machine that has never
  built the tree. Partly: a fresh clone was built on the maintainer's machine
  with a `PATH` that held nothing but the listed requirements (commit bc68cb9);
  another machine has not been tried.
- **F11 Release.** Tag `<slug>-v1.0.0` on the target's branch (`usa-v1.0.0`
  on `usa`), a GitHub release that names the base ELF's SHA-1 and the
  compiler and linker builds, the dashboard at 100 %. Open: the dashboard's
  figures are at 100 % (`docs/aug2/PROGRESS.md`), and no tag exists
  (`git tag`). No target takes a stub any more (F12), and the five branches the
  tags go on are there (F20). Before tagging: the review sweeps end on `main`, then
  `tools/carry_to_branch.sh tree all`; the tag goes on each branch's tip.
- **F12 Join.** Branch `usa` joins `main` (D7), and any later target (another
  region's disc, or the disc's FromSoftware IRX modules `FSSD.IRX`,
  `FSSDIVAG.IRX`, `FSSDSYTH.IRX`, `FSMFSTRM.IRX`) the same way, as ICO's did:
  its differences inline in the shared files as `VERSION_<SLUG>` blocks, never
  a per-target copy; its slug in `tools/kuon_version.py`; its progress on the
  dashboard. Done for `usa`: 3856 of 3856 functions from the shared sources
  (`docs/usa/PROGRESS.md`), the whole file's SHA-1 as the gate, 16 functions
  with `VERSION_USA` blocks (`docs/usa/DIFFERENCES.md`). Done for `kor`: 3842 of
  3842 (`docs/kor/PROGRESS.md`), the same gate, its differences in
  `docs/kor/DIFFERENCES.md`. Done for `pal`: 3863 of 3863
  (`docs/pal/PROGRESS.md`), the same gate, its differences in
  `docs/pal/DIFFERENCES.md`. Each target is compiled
  from its own text (`tools/version_text.py`), so a block for one moves no
  line of another. The stub `usa` and `kor` had, the register masks of `.reginfo`, is gone
  (`docs/DECISIONS.md`, "libgcc's `_eh.o` lands from GCC's text"); a target that
  joins lists `src/sce/libgcc/_eh.c` in its link order. Done for `jpn`: 3842 of
  3842 (`docs/jpn/PROGRESS.md`), the same gate, its differences in
  `docs/jpn/DIFFERENCES.md`; its last function, `RhrCheckHit`, needed the 31st
  `inline` definition (`docs/INLINE_PROOF.md`, case F).
  `tools/quick_diff.py` works on a stripped ELF, with the names of the relay table.
  Open for the four IRX modules, targets by the maintainer's ruling of 2027-01-01:
  surveyed, 298 of 301 functions equal between their two versions, nothing built.
  They wait for CodeWarrior's IOP compiler (`docs/IRX.md`, "The toolchain").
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
  (`docs/TARGETS.md`), as far as the evidence carries. Done: all four joined
  (F12), and each of the five has its branch, which passes its gate and the
  scanners with main's shared layer (`README.md`, "Targets and branches";
  `docs/DECISIONS.md`, "A branch per target"). Only `aug2` ever had a complete
  single-target tree; the others' branches say so. What `main` changes until
  the release is carried over by `tools/carry_to_branch.sh` (`docs/BUILDING.md`,
  "The target branches").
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
  Audited, and the first pass applied (`docs/DECISIONS.md`, "The audit's first
  pass: what was removed"): `tools/proof/audit.py` runs all of it again,
  `docs/AUDIT.md` holds the tables and the result. What is left there as a tie is
  a named difference from certainty, not a claim. Open: what is not measured of
  libgcc's `_eh.o` (below); what only `pal` or `jpn` has. The derived text,
  item by item ("fits" are the workers' counts from before the audit):
  - `sfx/PtclMng.c`: `(sceVu0FVECTOR *)(int)MRX1`, five uses
    (`docs/PTCLMNG_PROOF.md`).
  - `sghMode.c`, `__sghMode_OrderPlayerEnd`: the dead `switch` behind the last
    `return` (`docs/SGHMODE_PROOF.md`).
  - Emptied `switch`es: `KuonMenu.c`, `KnMenuMng_MenuIdCtrlIdCheck`; `Vmd.c`,
    `MakePresetPrimListPacket` and `MakePresetMorphPrimListPacket`; `Script.c`,
    `SCR_SetPhantomBlast`.
  - `FsFontReplace.c`: the test for a long argument in the `'u'` case, which
    leaves no code (80 variants tie).
  - The sound files: `SND_CHECK` and `DEBUG_PRINT()` in `Snd.h`, their names,
    bodies and places; the thirteen messages of `_TransBankData_EE2SPU`; the
    alignment of `s_aFadeInfo`.
  - Initialisers at the declaration that no byte of their own shows:
    `sghKoma_UpdatePos` (one subset fits), `sghMarker_SetTgtPos`,
    `__sghEneThk_GetGoalByAddSai`, `FontFindGlyph`.
  - `fsmpg/disp.c`, `clearGsMem`: the local `buf`; `fsmmo/MmoFsFontDraw.c`,
    `_TransTexture`: the cursor `uiAddr`.
  - The `src/` row of the flags files, `mwcc52`: four functions of
    `src/fslib/fsmmo/` that 3.0b38 does not give, and 3.0b50 against 3.0b52.
  - The places of derived helpers: `sfx/SfxBugs.c` (weak: 3 of 162 layouts
    tie), `DrawOT.c`, `Dss.c` and `Ene.c` (several gaps fit).
  - Seven functions with ordinary linkage that the link strips here, that have no
    symbol in the base and carry no removal comment: `Menu_SettingRestore`,
    `Menu_SetDialogMsgStr`, `Menu_GetDialogResult`, `Menu_ResetDialog` and
    `Menu_IsDialogUse` (`menu_util.c`); `MmoFsFontSetColor` and
    `MmoFsFontSetScale` (`MmoFsFont.c`). Each is called in its own file.
  - `src/sce/libgcc/_eh.c`: the member is in every libgcc.a and gives the FPU
    mask of `.reginfo`, but it is not proven to be the only one with f27 to f31.
    Not measured: 2.96's `setjmp.o`, the SDK members the game does not call,
    `frame-dwarf2.c`, the rest of `fp-bit.c`. Its text is GCC's of 2000-07-31,
    which no byte ties to Sony's; `DWARF2_UNWIND_INFO` in `sce/tconfig.h` is
    inferred from the compiler's `.eh_frame`.
  - The functions the link removed, held to `docs/DECISIONS.md`,
    "Link-removed functions". The list is regenerated by

    ```sh
    grep -rnE 'link (removed|stripped) this function|linker dropped it' Seimei
    ```

    52 comments in 43 files on 2026-12-31. Of an earlier count, the first is in `Seimei/`, the
    others below `Seimei/src/`: `lib/libaio.c` `AioExit`; `Camera.c` `CheckBoxOutOfSight`; `Cdvd.c`
    `SetCdvdSearchPath`; `ClothSimulator.c` `CsMngGetBufType`; `Dizzy.c`
    `UpdateDizzyWorm`; `Draw.c` `DrawBoundBox` and `GetDrawMdlMng`; `File.c`
    `GetScePath`; `Filter.c` `SetModelBlur` and `MakeModelBlurTexture`;
    `Font.c` `FontPrint` and `FontGetSize`; `FrontEnd/FrontEnd_Card.c`
    `FECard_GetPad`; `ItemMng.c` `ItemMng_LoadFile_ItemList`; `KuonMsg.c`
    `KnMsgMng_ReadMsgFile`; `Load.c` `LoadMenuLoop`; `Main.c` `GetKeyConfig`;
    `Map.c` `DrawMapEvent` and `GetMapSeHdl`; `Memory.c` `ResetMemorySize`;
    `MiniGame/GameFunc.c` `MGDiceThrowCPU1` and `MG2PMode2PDiceThrowPlayer2`;
    `MiniGame/MGFont.c` `MGFontPrintXY`; `MiniGame/TMKSpriteInit.c`
    `MGSGHMenuChoise`; `Miz.c` `PlayMorph`; `Model.c` `AddMdlPolyNum`; `Msg.c`
    `MsgNode_Init`; `SandEffect.c` `UpdateSandEffect`; `Scene.c`
    `ReadSceneMdl`; `Shadow.c` `DrawShadowSprite`; `ShadowVolume.c`
    `DrawShadowVolume`; `Sound/SndReverb.c` `SND_QuitReverb`; `Sound/VagStm.c`
    `TestVagStm`; `Sprite.c` `MakeSpritePacket`; `TexEffect.c`
    `SetCircleTexture`; `Title.c` `EasyTitle`; `menu/menu_util.c`
    `ClearTmpMsgDlgStr`; `sfx/SfxCommon.c` `SfxCalc_MakeMatrixFromDir_LEGACY`;
    `sfx/SfxModel.c` `SfxMdl_GetTexScroll`.
- **F13 Names.** The last pass over every `FUN_`, `D_` and derived name: each
  either attested, or derived and marked, with the evidence in the report.
  Done (2026-12-31): `docs/NAMES.md` has the inventory, per kind and directory,
  with the reason a name stays derived; `tools/names_report.py --check` finds
  a derived name without a mark, and a mark on a name the base has. The 16
  `FUN_` and two `D_` left are in `src/sce/libkernl/kpatch/osdsrc.c`: addresses
  in the console's kernel (D6). Run the tool again when a target joins.
- **F14 Retire the matching scaffolding.** Partly: the stub writer is gone and
  the command file is tracked. Left:
  `build/<slug>/quick/` and `tools/quick_diff.py`, the
  candidate compiler builds under `tools/cc/` that D1 did not choose, the
  match-era notes. `docs/DECISIONS.md` stays as the record.
- **F16 Build rules.** Every flag in `config/flags.aug2.txt` and every
  option on the linker's command line is a claim about the developer's
  build that the bytes support and nothing else attests. Before the
  release each one is tested leave-one-out: the gate is run without it. A
  flag or option whose absence changes nothing is removed, with its
  decision marked withdrawn. One whose absence fails the gate keeps the
  first differing address in its record. D1's choice of build 3.0b38 is
  confirmed the same way. Done over the finished tree by `tools/proof/audit.py`
  (`docs/AUDIT.md` has every row, element and build; `docs/DECISIONS.md`, "Flags
  that change nothing are gone"). The lines of the command file that change
  nothing stay by ruling ("The audit's first pass", 6).
- **F17 Whole-file equality** (`aug2`). The gate covers the whole file
  since 2027-01-01: the loaded segment, the headers, every other section, the
  symbols, the relocations, the line tables and the debug records of 208 of 209
  source files (`tools/whole_file.py`; `docs/DECISIONS.md`, "The gate on the
  whole file"). What attested text does not make equal is a row of
  `config/open.aug2.txt` with its reason, four in all; the gate prints them, and
  fails when one has become equal, so the list only gets shorter. Left are those
  rows: the numbers in the compiler's symbol names, the place of 52 global
  symbols, the order of the type records, and
  `Rta.c`'s type records. `docs/aug2/WHOLE_FILE.md` (`tools/build.sh report`) has
  the numbers. A row closes when a witness for its text is found, never by text
  fitted to a counter.
- **F18 Root-level `Seimei/`** (done 2026-12-31). The game's tree stands at
  the root of the repository, so that the tree below it is the developer's
  own: the 209 source files `.debug` names are all under `C:\cs4\Seimei\`
  (`baserom/aug2/debug/tu_map.txt`, from `tools/build.sh debug`), and
  `tools/compile_game.py` gives the compiler the repository as `C:\cs4`. The
  loaded segment is the base's (`tools/build.sh gate-all`) and
  `docs/aug2/WHOLE_FILE.md` did not change by a byte. What stays under `src/`,
  and why: `docs/DECISIONS.md`, "`Seimei/` stands at the root".
- **F19 Stripped data** (maintainer, 2026-12-31: "stripped data gets named
  during finishing"). A variable the developer's link removed has a
  `.debug` entry (name, type, size, address 0) and no contents in the
  image. The source declares it with the name and type `.debug` gives, under a
  comment that says so. Done (2026-12-31): 71 variables in 30 files, listed in
  `docs/NAMES.md`, "Variables the link removed". Their names and types equal the
  base's in the rebuilt `.debug`. 53 had an initialiser by their place in it and
  are written with one; its value is in no image and stands as zero, except for
  the three whose value the code or the types give.
- **F15 Review.** A code review of `Seimei/` and `src/` on the newest opus-tier model at
  high effort, fixes applied under the gate, once, after every other
  ticket. Open.

## What a hold looks like

A region that stops short (one function the compiler cannot be made to
reproduce, classified under `docs/DECISIONS.md` and, on a matching branch, left
as a stub) is documented as such in F8's terms and released as
`<slug>-v1.0.0-rc` at most. It is not finished; the dashboard says so; ICO's
rule for its held branches was no F1, no F11, no F12 until the last row
matched, and it holds here.

A file that is equal only with an `inline` keyword outside the ruled 30
definitions, a filler statement or another steer is a hold too, not a match (D6,
2026-12-31). On `aug2` no file is held: the inliner residuals named in D8 and D6
(`Rta.c`, `Snd.c`, `SndSq.c`, `SndVoice.c`, `KuonMenu.c`) have landed, on the
ruling for `inline` and on derived text that F21 audits. A file that fails that
audit is held again.
