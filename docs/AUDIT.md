# The audit of the exceptions

Every thing in the tree that is not plain C written from the image is taken out,
or written the plain way, and the program is built again (F21,
`docs/FINISHING.md`). The tables are the output of `tools/proof/audit.py`; the
prose is written by hand and gives a number only with the part it comes from.

```sh
.venv/bin/python -I tools/proof/audit.py --check    # the tables below, run again
.venv/bin/python -I tools/proof/audit.py link       # one part, its rows printed
```

The whole run takes 20 minutes on the maintainer's machine (four cores, in
parallel, about 1500 variants), 33 with other work on it. The target is `aug2`, and
a line number is that of the target's own text (`tools/version_text.py`). It needs a built tree and is not part of the gate.
The CodeWarrior builds it finds in `tools/cc/` are rows, so with others there the
check fails.

## How a test is read

A test changes a copy of the tree under `build/audit/`, compiles what the change
touches with the tree's own compiler and flags, links, and compares with the built
tree, which equals the base as `docs/aug2/WHOLE_FILE.md` says. What it compares:

| Witness | What it is |
| --- | --- |
| bytes | the loaded segment, by function or variable |
| rows | the line table (`.line`), by function |
| locals | names, types, places and order of a function's variables in `.debug` |
| types | the type records of a source file |
| variables | the variables of a source file and their order |
| symbols | names, values, sizes and binding in `.symtab` |
| counter | the numbers in the compiler's symbol names (`@<n>`) |

The verdicts:

- **breaks**: a witness other than the counter differs. The text stays.
- **COUNTER ONLY**: nothing but numbers in symbol names differs. Counters are a
  measure and not a witness (`docs/DECISIONS.md`, "Layout follows the base's line
  rows; counters stay a measure"), so such a text is fitted, not attested.
- **TIES**: nothing differs. The image does not tell the two texts apart.
- **WITHOUT EFFECT**: the setting can go and nothing differs.
- **no macro**: the tool could not write the helper as a macro that compiles; the
  reason stands in the row, and the row proves nothing.

Limits:

- The order of the type records in `.debug` changes with the addresses the
  compiler's heap returns, also for an unchanged source compiled alone, so it is
  no witness here.
- A macro is its expansion. No run can tell `SND_CHECK` or `DEBUG_PRINT()` from
  the same tokens written out; their names are inferred.
- "Breaks" says that the plain texts tried do not give the image. It is not a
  search of all texts. The searches are the three drivers of the part `drivers`.
- A local or a macro that leaves no trace and that no list names is not found by
  this tool. The parts `helpers`, `removed` and `linkage` find their items
  themselves: each function defined in the source that the image has no copy of.
- A test on more than one place at once is made only where a row says so.

## Result

Of what the tree holds after this audit:

- **Flags.** Eleven elements changed nothing and are removed from
  `config/flags.aug2.txt` (`docs/DECISIONS.md`, "Flags that change nothing are
  gone"); every element left breaks something when dropped. Two things stay
  open: `bottomup` in the `src/` row changes nothing (the game's row and
  `fsmmo`'s need it), and the `src/` row gives the same file with 3.0b52, the
  compiler of the `fsmmo` row.
- **Allow lists.** Every assembly statement of the SDK sources breaks the image
  when it is taken out. Parts of some do not: 56 clobber lists, 11
  `.set noreorder`, and the two `mtc0`/`sync.p` pairs of `InitTLB32MB`, which
  could be two statements each. All 30 `inline` rows and all content rows are
  needed.
- **Link.** 45 of the lines and options can each go alone. The lines are those
  of Metrowerks' template (`docs/DECISIONS.md`, "The command file is tracked");
  the options are `-nostdlib`, `-map` (writes the map, no byte) and
  `MWLibraries=.`.
- **Game assembly.** Every statement breaks the image when it is taken out, and
  no C form tried gives it. The eight of `fslibvu0.c` could be one statement an
  instruction.
- **Derived text.** The emptied `switch`es are all needed; their shape is fixed
  only in `KuonMenu.c`: in `Vmd.c` a second case ties, in `Script.c` one, two or
  four cases tie with three. `SND_CHECK` needs four or five messages (four
  written); `_TransBankData_EE2SPU` needs thirteen or more (up to 20 tried). Of
  the two tests in `FontReplaceUnicode` one is needed, and either will do. The
  alignment of `s_aFadeInfo`, the casts of `PtclMng.c`, `buf` in `clearGsMem` and
  `uiAddr` in `_TransTexture` are needed.
- **Alone and together.** Ten `SND_CHECK` sites of `SndSq.c` tie one by one, and
  bytes break when all ten change; so do rows for the ten of `Snd.c`, and bytes
  for the initialisers of the sgh functions and `FontFindGlyph`. The 18 of
  `SndVoice.c` and the 8 `DEBUG_PRINT()` of `VagStm.c` break the counter alone
  even together.
- **Functions the link removed.** Of 59 below `Seimei/`, `GetAllBindPath` and
  `SetState` (`SfxMng.c`) break nothing but the counter. In `fsmmo`, which has no
  debug information, `MmoFsFontGetLineHeight`, `MmoFsFontDrawTextInRect` and
  `MmoFsFontReplaceText` break nothing: nothing calls them and no witness holds
  them.
- **Helpers.** 375 functions the image has no copy of are called. As a macro 20
  break nothing and 36 the counter alone, so the image does not say that these
  were functions; for 24 no macro compiled.
- **Places.** 16 of the 25 helpers tested fit at another place too, and for the
  other 9 only the counter speaks.
- **Linkage.** No witness tells `static` from none for a function the image
  lacks (64 rows).

### Not told apart from the plain text

The items for which every test that compiled breaks nothing:

<!-- ties -->
- `allow`, 0: none.
- `texts`, 42: DEBUG_PRINT() in PlayGeneralVagStm (src/Sound/VagStm.c:924); DEBUG_PRINT() in StopVagStm (src/Sound/VagStm.c:414); SND_CHECK(!g_pSndMng->calloff) in SND_Play2D (src/Sound/SndVoice.c:757); SND_CHECK(!g_pSndMng->calloff) in SND_Play3D (src/Sound/SndVoice.c:817); SND_CHECK(!g_pSndMng->calloff) in SND_Play3DPoint (src/Sound/SndVoice.c:791); SND_CHECK(0 <= SeKind && SeKind < SE_KIND_MAX) in _GetBankInfo (src/Sound/SndVoice.c:1055); SND_CHECK(0 <= _GetSeGroupNo(iSndId) && _GetSeGroupNo(iSndId) < s_iSeGroupNum) in _GetBankInfo (src/Sound/SndVoice.c:1017); SND_CHECK(0 <= pVoice->BankId && pVoice->BankId <= SND_BANK_MAX - 1) in _SeKick_Assemble (src/Sound/SndVoice.c:658); SND_CHECK(0 <= smartSS && smartSS <= pBankInfo->uiProgNum) in _SeKick_Assemble (src/Sound/SndVoice.c:638); SND_CHECK(FSSD_SYNTH_IS_SQ(g_pSndMng->aSqSong[Port].sid)) in SND_SqStop (src/Sound/SndSq.c:377); SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqFadeStart (src/Sound/SndSq.c:495); SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqPlay (src/Sound/SndSq.c:446); SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqStop (src/Sound/SndSq.c:374); SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqVolSetValue (src/Sound/SndSq.c:570); SND_CHECK(SND_IS_SQ_PORT(Port)) in _VolSet (src/Sound/SndSq.c:527); SND_CHECK(SND_IS_VOICE(iVoiceHandle)) in SND_FadeStop (src/Sound/SndVoice.c:862); SND_CHECK(SND_IS_VOICE(iVoiceHandle)) in SND_Stop (src/Sound/SndVoice.c:840); SND_CHECK(fmListenerMatPtr != NULL) in _Pan (src/Sound/SndVoice.c:465); SND_CHECK(g_pSndMng != NULL) in SND_SqFadeStart (src/Sound/SndSq.c:494); SND_CHECK(g_pSndMng != NULL) in SND_SqPlay (src/Sound/SndSq.c:445); SND_CHECK(g_pSndMng != NULL) in SND_SqVolSetValue (src/Sound/SndSq.c:569); SND_CHECK(g_pSndMng != NULL) in _VolSet (src/Sound/SndSq.c:526); SND_CHECK(g_pSndMng == NULL) in SND_Init (src/Sound/Snd.c:85); SND_CHECK(pBankNo != NULL) in _GetBankInfo (src/Sound/SndVoice.c:1005); SND_CHECK(pInVoice != NULL) in _SeKick_Assemble (src/Sound/SndVoice.c:623); SND_CHECK(pInVoice->usSndId != SND_NO_SE) in _SeKick_Assemble (src/Sound/SndVoice.c:626); SND_CHECK(pPos != NULL) in SND_Play3D (src/Sound/SndVoice.c:819); SND_CHECK(pVoice != NULL) in _Pan (src/Sound/SndVoice.c:462); SND_CHECK(pVoice != NULL) in _SeKick_Assemble (src/Sound/SndVoice.c:648); SND_CHECK(pVoice->pPos != NULL) in _Pan (src/Sound/SndVoice.c:468); the initialiser of cur in FontFindGlyph (fslib/lib/FsFont.c:388); the initialiser of d in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:51); the initialiser of h in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:50); the initialiser of high in FontFindGlyph (fslib/lib/FsFont.c:387); the initialiser of i in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:691); the initialiser of knum in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:49); the initialiser of pMap in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:695); the initialiser of pPos in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:48); the initialiser of paMap_w in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:166); the initialiser of pos in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:693); the local buffer of ClearHmdName (src/Hmd.c:192); the test for a long argument in FontReplaceUnicode (fslib/lib/FsFontReplace.c:146).
- `removed`, 3: MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500); MmoFsFontGetLineHeight (src/fslib/fsmmo/MmoFsFont.c:266); MmoFsFontReplaceText (src/fslib/fsmmo/MmoFsFont.c:589).
- `helpers`, 20: BeginText (fslib/lib/FsFont.c:84); BindEeToIopRpc (fslib/lib/fslibsd.c:212); CheckClothStop (src/ClothSimulator.c:9); ClearDss (src/Dss.c:35); DeleteList (src/menu/MenuTD.c:130); EnePullInProc (src/Ene.c:1136); EneTimerProc (src/Ene.c:576); GetMdlMngIdx (src/sfx/SfxModel.c:19); IsHex (fslib/lib/FsFont.c:118); IsScript (fslib/lib/fslibscr.c:118); KnMenuMng_Delete (src/menu/KuonMenu.c:163); KnMsgMng_Delete (src/KuonMsg.c:171); KnMsgMng_Free (src/KuonMsg.c:164); SetHairScale (src/P004Thk.c:98); SetMyStairsAnim (src/MyAct.c:1481); SetWaterSurface (src/Mirror.c:535); _ConvY (fslib/lib/FsFontDraw.c:639); _ExecReverb (src/Sound/SndReverb.c:269); _GetBankParam (src/Sound/SndVoice.c:884); _RemoveReverb (src/Sound/SndReverb.c:275).
<!-- /ties -->

### Fitted to a counter only

The items for which every test that compiled breaks the counter and nothing else:

<!-- counter -->
- `allow`, 0: none.
- `texts`, 18: DEBUG_PRINT() in PlayBgmVagStm (src/Sound/VagStm.c:845); DEBUG_PRINT() in PlayVagStm (src/Sound/VagStm.c:376); DEBUG_PRINT() in PlayVoiceVagStm (src/Sound/VagStm.c:893); DEBUG_PRINT() in SetUpVagStm (src/Sound/VagStm.c:305); DEBUG_PRINT() in SetVagMasterVolume (src/Sound/VagStm.c:759); DEBUG_PRINT() in StopVagStm (src/Sound/VagStm.c:418); DEBUG_PRINT() in VagStm.c (src/Sound/VagStm.c); SND_CHECK in SndVoice.c (src/Sound/SndVoice.c); SND_CHECK(SeData.uiBdSize != 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:574); SND_CHECK(SeData.uiHdSize != 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:572); SND_CHECK(SeKind < SE_KIND_MAX) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:561); SND_CHECK(g_pSndMng != NULL) in SND_GetVol (src/Sound/Snd.c:472); SND_CHECK(g_pSndMng->Handle[SeKind] == -1) in SND_LoadSecFromFile (src/Sound/Snd.c:515); SND_CHECK(g_pSndMng->Handle[SeKind] >= 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:581); SND_CHECK(pFileName != NULL) in SND_LoadSecFromFile (src/Sound/Snd.c:511); SND_CHECK(pHd != NULL) in MakeBankInfo (src/Sound/Snd.c:628); SND_CHECK(pRandSe != NULL) in SND_LoadRandSeFromFileInMemory (src/Sound/SndVoice.c:1130); SND_CHECK(pSec != NULL) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:560).
- `removed`, 2: GetAllBindPath (src/Binder.c:263); SetState (src/sfx/SfxMng.c:511).
- `helpers`, 36: CheckCancel (src/Title.c:3957); CheckDecide (src/Title.c:3952); CheckMyControl (src/My.c:1155); CheckStart (src/Title.c:3962); Clamp (src/sfx/SfxDraw.c:711); ClearMovieMessage (src/Movie.c:103); CountUpIconFlick (src/msg_util.c:165); EnePadProc (src/Ene.c:892); FreePtcl (src/sfx/PtclMng.c:589); FreeSfx (src/sfx/SfxMng.c:541); GetState (src/sfx/SfxMng.c:228); IntoAngle_PI (src/sfx/SfxDraw.c:699); IsActive (src/sfx/SfxMng.c:289); IsMBTrail (src/Msg.c:174); IsPlay (src/sfx/SfxMng.c:3313); IsProg96To100 (src/sfx/PtclMng.c:1778); IsProgInFog (src/sfx/PtclMng.c:1788); KnMenuMng_EndSound (src/menu/KuonMenu.c:944); KnMenuMng_Restore (src/menu/KuonMenu.c:748); ListMng_ExchangeNode (src/List.c:428); ListMng_Free (src/List.c:119); LoadMovieMessage (src/Movie.c:75); Menu_MemocaCheckStart (src/menu/menu_util.c:2663); Menu_SetMemocaPortState (src/menu/menu_util.c:2674); PtnToAngle (src/sfx/SfxBugs.c:428); RandSpread (src/sfx/PtclMng.c:302); RtaMngReadBnd (src/Rta.c:63); SetDarkFilterOff (src/Filter.c:757); SetDarkFilterOn (src/Filter.c:750); SetMyMoveParam (src/MyThk.c:388); SetTVFlash (src/Filter.c:2717); SetTVNoise (src/Filter.c:2709); SetTVSwitch (src/Filter.c:2699); StartMovie (src/Movie.c:217); _GetEquipCardTex (src/FrontEnd/FrontEnd_Card.c:411); _IsHeartItem (src/ItemMng.c:93).
<!-- /counter -->

## Flags

Each element of each row of `config/flags.aug2.txt` dropped, then its other
values, then the row's compiler. A row that another row also covers is dropped as
a whole.

<!-- flags -->
210 rows, 0 untested: 129 breaks, 67 needed, 13 ties, 1 NOT NEEDED IN PART

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| the game: -g | dropped | .line: absent; .debug: absent; ELF header: e_shnum | needed |
| the game: -pragma "cats off" | dropped | .shstrtab: differs; ELF header: e_shnum | needed |
| the game: -Op | dropped | bytes: first at _start+0x114; symbols: 5448 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| the game: -Op | -Os | bytes: first at _start+0x114; symbols: 5448 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -opt level=4 | dropped | bytes: first at _start+0x114; symbols: 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| the game: -opt level=4 | -opt level=0 | bytes: first at _start+0x114; symbols: 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -opt level=4 | -opt level=1 | bytes: first at _start+0x114; symbols: 5449 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -opt level=4 | -opt level=2 | bytes: first at _start+0x114; symbols: 5449 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -opt level=4 | -opt level=3 | bytes: first at _start+0x114; symbols: 5419 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -str readonly | dropped | bytes: first at _start+0x11d; symbols: 5292 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| the game: -str readonly | -str reuse | bytes: first at _start+0x11d; symbols: 5292 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -str readonly | -str readonly,pool | bytes: first at _start+0x11c; symbols: adds @stringBase0; 1473 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| the game: -str readonly | -str readonly,noreuse | bytes: first at _start+0x114; symbols: 3270 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | dropped | bytes: first at _start+0x114; symbols: adds AddChild, AddMmCamTargetPos, AddRelation and 367 more; 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| the game: -inline auto,deferred,bottomup | without auto | bytes: first at _start+0x114; symbols: adds AddChild, AddMmCamTargetPos, AddRelation and 367 more; 5443 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | without deferred | bytes: first at _start+0x11d; symbols: adds AddRelation, AllocEmitter, CalcFog and 152 more; 5437 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | without bottomup | bytes: first at _start+0x11c; symbols: lacks CalcMi3ObjectMatrix, CheckE003RollState, CheckE011RollState and 4 more; adds CallRpcSyncWait, CheckMyEquipSet, CheckMyNearEnemy and 19 more; 5350 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | -inline on | bytes: first at _start+0x114; symbols: adds AddChild, AddMmCamTargetPos, AddRelation and 367 more; 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | -inline smart | bytes: first at _start+0x114; symbols: adds AddChild, AddMmCamTargetPos, AddRelation and 367 more; 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | -inline off | bytes: first at _start+0x114; symbols: adds AddChild, AddMmCamTargetPos, AddRelation and 370 more; 5450 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=1 | bytes: first at _start+0x11c; symbols: adds AllocEmitter, AllocSfx, CalcFog and 69 more; 5416 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=4 | nothing | ties |
| the game: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=8 | nothing | ties |
| the game: -enum min | dropped | bytes: first at _start+0x11d; symbols: 4601 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| the game: -enum min | -enum int | bytes: first at _start+0x11d; symbols: 4601 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 2.4-001213 | compile: src/AniFile: ### mwccps2.exe Usage Error: | needed |
| the game: mwcc | 3.0-011126 | compile: src/AniFile: ### mwccps2.exe Usage Error: | breaks |
| the game: mwcc | 3.0.1-020123 | compile: src/AniFile: ### mwccps2.exe Usage Error: | breaks |
| the game: mwcc | 3.0.1b103-040528 | bytes: first at _start+0x11c; symbols: 5329 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b119-040914 | bytes: first at _start+0x114; symbols: 5427 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b44-030325 | bytes: first at _start+0x11d; symbols: 5438 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b51-030512 | bytes: first at _start+0x11c; symbols: 5441 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b74-030811 | bytes: first at _start+0x11c; symbols: 5433 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b75-030916 | bytes: first at _start+0x11c; symbols: 5433 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b87-031208 | bytes: first at _start+0x11d; symbols: 5416 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.1b95-040309 | bytes: first at _start+0x11c; symbols: 5436 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0.3-020716 | compile: src/AniFile: ### mwccps2.exe Usage Error: | breaks |
| the game: mwcc | 3.0b50-030527 | bytes: first at _start+0x114; symbols: 5352 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| the game: mwcc | 3.0b52-030722 | bytes: first at _start+0x114; symbols: 5352 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| vu1/: the row | dropped: Seimei/ holds | compile: vu1/Vu1Prog: declaration syntax error | needed |
| src/: -pragma "cats off" | dropped | .shstrtab: differs; ELF header: e_shnum | needed |
| src/: -Op | dropped | bytes: first at _start+0x11c; symbols: 4228 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/: -Op | -Os | bytes: first at _start+0x11c; symbols: 4228 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -opt level=4 | dropped | bytes: first at _start+0x114; symbols: 4229 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/: -opt level=4 | -opt level=0 | bytes: first at _start+0x114; symbols: 4229 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -opt level=4 | -opt level=1 | bytes: first at _start+0x114; symbols: 4237 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -opt level=4 | -opt level=2 | bytes: first at _start+0x114; symbols: 4217 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -opt level=4 | -opt level=3 | bytes: first at PlayMi3+0xf8; symbols: 1674 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | breaks |
| src/: -str readonly | dropped | bytes: first at _start+0x11c; symbols: 3030 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | needed |
| src/: -str readonly | -str reuse | bytes: first at _start+0x11c; symbols: 3030 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | breaks |
| src/: -str readonly | -str readonly,pool | bytes: first at strFileOpen+0xec; symbols: adds @stringBase0; 211 with another value, size or binding; .debug: differs | breaks |
| src/: -str readonly | -str readonly,noreuse | bytes: first at strFileOpen+0x154; symbols: 205 with another value, size or binding; .debug: differs | breaks |
| src/: -inline auto,deferred,bottomup | dropped | bytes: first at _start+0x11c; symbols: adds UNCACHED, _WaitRpc, _isAudioPreset and 17 more; 4231 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | NOT NEEDED IN PART |
| src/: -inline auto,deferred,bottomup | without auto | bytes: first at _start+0x11c; symbols: adds UNCACHED, _WaitRpc, _isAudioPreset and 17 more; 4228 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | without deferred | bytes: first at _start+0x11d; symbols: 4063 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | without bottomup | nothing | ties |
| src/: -inline auto,deferred,bottomup | -inline on | bytes: first at _start+0x11c; symbols: adds UNCACHED, _WaitRpc, _isAudioPreset and 17 more; 4231 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | -inline smart | bytes: first at _start+0x11c; symbols: adds UNCACHED, _WaitRpc, _isAudioPreset and 17 more; 4231 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | -inline off | bytes: first at _start+0x11c; symbols: adds UNCACHED, _WaitRpc, _isAudioPreset and 17 more; 4231 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=1 | bytes: first at _start+0x11c; symbols: 3998 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=4 | nothing | ties |
| src/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=8 | nothing | ties |
| src/: -enum min | dropped | bytes: first at mpg_audioDecCreate+0x30 | needed |
| src/: -enum min | -enum int | bytes: first at mpg_audioDecCreate+0x30 | breaks |
| src/: mwcc | 2.4-001213 | compile: src/fslib/fsmpg/audioDec: ### mwccps2.exe Usage Error: | needed |
| src/: mwcc | 3.0-011126 | compile: src/fslib/fsmpg/audioDec: ### mwccps2.exe Usage Error: | breaks |
| src/: mwcc | 3.0.1-020123 | compile: src/fslib/fsmpg/audioDec: ### mwccps2.exe Usage Error: | breaks |
| src/: mwcc | 3.0.1b103-040528 | bytes: first at _start+0x11c; symbols: 4169 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b119-040914 | bytes: first at _start+0x11c; symbols: 3981 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b44-030325 | bytes: first at _start+0x11d; symbols: 4173 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b51-030512 | bytes: first at _start+0x11c; symbols: 4172 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b74-030811 | bytes: first at _start+0x11d; symbols: 4173 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b75-030916 | bytes: first at _start+0x11d; symbols: 4173 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b87-031208 | bytes: first at _start+0x11c; symbols: 4169 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.1b95-040309 | bytes: first at _start+0x11d; symbols: 4171 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/: mwcc | 3.0.3-020716 | compile: src/fslib/fsmpg/audioDec: ### mwccps2.exe Usage Error: | breaks |
| src/: mwcc | 3.0b50-030527 | nothing | ties |
| src/: mwcc | 3.0b52-030722 | nothing | ties |
| src/fslib/fscconv/: the row | dropped: src/ holds | bytes: first at _start+0x11c; symbols: lacks .text, __gnu_compiled_c, gcc2_compiled.; 3707 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/fslib/fscconv/: -O2 | dropped | bytes: first at _start+0x11d; symbols: 4519 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/fslib/fscconv/: -O2 | -O1 | bytes: first at gcc2_compiled.+0x2; symbols: 2 with another value, size or binding | breaks |
| src/fslib/fscconv/: -O2 | -O3 | bytes: first at gcc2_compiled.+0x3; symbols: 2 with another value, size or binding | breaks |
| src/fslib/fscconv/: -O2 | -Os | bytes: first at PlayMi3+0xac; symbols: 2073 with another value, size or binding; .line: differs; .debug: differs | breaks |
| src/fslib/fscconv/: eegcc296 | eegcc | bytes: first at gcc2_compiled.+0x4; symbols: 1 with another value, size or binding | needed |
| src/fslib/fscconv/: eegcc296 | eegcc_as210 | bytes: first at gcc2_compiled.+0x4; symbols: 1 with another value, size or binding | breaks |
| src/fslib/fsmmo/: the row | dropped: src/ holds | bytes: first at _start+0x11c; symbols: 2346 with another value, size or binding; .debug: differs; .reginfo: differs | needed |
| src/fslib/fsmmo/: -pragma "cats off" | dropped | .shstrtab: differs; ELF header: e_shnum | needed |
| src/fslib/fsmmo/: -Op | dropped | bytes: first at _start+0x11d; symbols: 2537 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/fslib/fsmmo/: -Op | -Os | bytes: first at _start+0x11d; symbols: 2537 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -opt level=4 | dropped | bytes: first at _start+0x114; symbols: 2604 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/fslib/fsmmo/: -opt level=4 | -opt level=0 | bytes: first at _start+0x114; symbols: 2604 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -opt level=4 | -opt level=1 | bytes: first at _start+0x114; symbols: 2597 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -opt level=4 | -opt level=2 | bytes: first at _start+0x114; symbols: 2597 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -opt level=4 | -opt level=3 | bytes: first at _MovieMessage+0x28; symbols: 42 with another value, size or binding | breaks |
| src/fslib/fsmmo/: -str readonly | dropped | bytes: first at DrawResText+0x1c; symbols: 1 with another value, size or binding; .relmain: differs | needed |
| src/fslib/fsmmo/: -str readonly | -str reuse | bytes: first at DrawResText+0x1c; symbols: 1 with another value, size or binding; .relmain: differs | breaks |
| src/fslib/fsmmo/: -str readonly | -str readonly,pool | symbols: lacks #; adds @wstringBase0 | breaks |
| src/fslib/fsmmo/: -str readonly | -str readonly,noreuse | nothing | ties |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | dropped | bytes: first at _start+0x11d; symbols: adds AddResource, AlignRect, BeginText and 29 more; 2588 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | without auto | bytes: first at _start+0x11c; symbols: adds AddResource, AlignRect, BeginText and 29 more; 2596 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | without deferred | bytes: first at _MovieMessage+0x28; symbols: adds MmoFsFontSetColor, MmoFsFontSetScale, SetRubyScale; 65 with another value, size or binding; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | without bottomup | bytes: first at _start+0x11c; symbols: lacks Calc_Screen; adds AlignRect, _CloseDmaPacket; 2324 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline on | bytes: first at _start+0x11d; symbols: adds AddResource, AlignRect, BeginText and 29 more; 2588 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline smart | bytes: first at _start+0x11d; symbols: adds AddResource, AlignRect, BeginText and 29 more; 2588 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline off | bytes: first at _start+0x11d; symbols: adds AddResource, AlignRect, BeginText and 29 more; 2588 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=1 | bytes: first at _start+0x11d; symbols: adds GetHex, _CheckDmaBuffer, _SetXYZ2; 2565 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=4 | nothing | ties |
| src/fslib/fsmmo/: -inline auto,deferred,bottomup | -inline auto,deferred,bottomup,level=8 | nothing | ties |
| src/fslib/fsmmo/: -enum min | dropped | bytes: first at MmoFsFont_SetMode+0x4 | needed |
| src/fslib/fsmmo/: -enum min | -enum int | bytes: first at MmoFsFont_SetMode+0x4 | breaks |
| src/fslib/fsmmo/: mwcc52 | 2.4-001213 | compile: src/fslib/fsmmo/MmoFsCConv: ### mwccps2.exe Usage Error: | needed |
| src/fslib/fsmmo/: mwcc52 | 3.0-011126 | compile: src/fslib/fsmmo/MmoFsCConv: ### mwccps2.exe Usage Error: | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1-020123 | compile: src/fslib/fsmmo/MmoFsCConv: ### mwccps2.exe Usage Error: | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b103-040528 | bytes: first at _start+0x11d; symbols: 2510 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b119-040914 | bytes: first at _start+0x11d; symbols: 2539 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b44-030325 | bytes: first at _start+0x11c; symbols: 2347 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b51-030512 | bytes: first at _start+0x11c; symbols: 2347 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b74-030811 | bytes: first at _MovieMessage+0x28; symbols: 64 with another value, size or binding; .debug: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b75-030916 | bytes: first at _MovieMessage+0x28; symbols: 64 with another value, size or binding; .debug: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b87-031208 | bytes: first at _start+0x11d; symbols: 2510 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.1b95-040309 | bytes: first at _start+0x11c; symbols: 2495 with another value, size or binding; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0.3-020716 | compile: src/fslib/fsmmo/MmoFsCConv: ### mwccps2.exe Usage Error: | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0b38-030307 | bytes: first at _start+0x11c; symbols: 2346 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| src/fslib/fsmmo/: mwcc52 | 3.0b50-030527 | nothing | ties |
| src/sce/: the row | dropped: src/ holds | compile: src/sce/libpkt/gifpkinit: the file 'libpkt.h' cannot be opened | needed |
| src/sce/: -G 0 | dropped | bytes: first at _start+0x11c; symbols: adds .lit4, .sbss, .sdata; 6669 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/: -G 0 | -G 8 | bytes: first at _start+0x11c; symbols: adds .lit4, .sbss, .sdata; 6669 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/: -O2 | dropped | bytes: first at _start+0x114; symbols: adds GetGp, GetSystemTime, SetGp and 4 more; 6905 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/: -O2 | -O1 | bytes: first at _start+0x11c; symbols: 6466 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/: -O2 | -O3 | link: ### mwldps2.exe Linker Error: | breaks |
| src/sce/: -O2 | -Os | bytes: first at _start+0x11d; symbols: 6632 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/: eegcc | eegcc296 | bytes: first at _start+0x1e0; symbols: 4345 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | needed |
| src/sce/: eegcc | eegcc_as210 | bytes: first at _start+0x11c; symbols: 6142 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/crt0/: the row | dropped: src/sce/ holds | bytes: first at _start+0x1b8; symbols: 5 with another value, size or binding; .reginfo: differs | needed |
| src/sce/crt0/: -nodebug | dropped | .line: differs; .debug: the list of sources: differs | needed |
| src/sce/libc/: the row | dropped: src/sce/ holds | bytes: first at _start+0x11d; symbols: lacks $L10, $L11, $L12 and 26 more; 5813 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libc/: -G 0 | dropped | link: ### mwldps2.exe Linker Error: | needed |
| src/sce/libc/: -G 0 | -G 8 | link: ### mwldps2.exe Linker Error: | breaks |
| src/sce/libc/: -O2 | dropped | bytes: first at _start+0x114; symbols: 5945 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libc/: -O2 | -O1 | bytes: first at _start+0x11c; symbols: 5916 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libc/: -O2 | -O3 | bytes: first at _start+0x114; symbols: lacks __sbprintf, __sprint, std; 5730 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libc/: -O2 | -Os | bytes: first at _start+0x11d; symbols: 5748 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libc/: -g | dropped | bytes: first at _start+0x11c; symbols: lacks $L10, $L11, $L12 and 26 more; 5567 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libc/: eegcc296 | eegcc | bytes: first at _start+0x11d; symbols: 5891 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libc/: eegcc296 | eegcc_as210 | bytes: first at _start+0x11d; symbols: 5894 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libcdvd/: the row | dropped: src/sce/ holds | bytes: first at _start+0x11c; symbols: 5805 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libcdvd/: -G 0 | dropped | bytes: first at _start+0x11d; symbols: adds .sbss, .sdata; 6003 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libcdvd/: -G 0 | -G 8 | bytes: first at _start+0x11d; symbols: adds .sbss, .sdata; 6003 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libcdvd/: -O2 | dropped | bytes: first at _start+0x114; symbols: 6077 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libcdvd/: -O2 | -O1 | bytes: first at _start+0x200; symbols: 3527 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | breaks |
| src/sce/libcdvd/: -O2 | -O3 | bytes: first at _start+0x11c; symbols: lacks cmd_sem_init; 6015 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libcdvd/: -O2 | -Os | bytes: first at _start+0x11d; symbols: 5906 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libcdvd/: eegcc_as210 | eegcc | bytes: first at _start+0x11c; symbols: 5805 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libcdvd/: eegcc_as210 | eegcc296 | bytes: first at _start+0x11d; symbols: 5991 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libdev/: the row | dropped: src/sce/ holds | bytes: first at _start+0x1e0; symbols: 4369 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libdev/: -O2 | dropped | bytes: first at _start+0x11c; symbols: 6917 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libdev/: -O2 | -O1 | bytes: first at _start+0x11c; symbols: 6677 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libdev/: -O2 | -O3 | bytes: first at _start+0x11d; symbols: lacks sceVu0MemReadQ, sceVu0MemWriteQ, sceVuCheckBusy; 6833 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libdev/: -O2 | -Os | bytes: first at _start+0x11c; symbols: 6664 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libdev/: eegcc_as210 | eegcc | bytes: first at _start+0x1e0; symbols: 4369 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libdev/: eegcc_as210 | eegcc296 | bytes: first at _start+0x11c; symbols: 6677 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libdma/: the row | dropped: src/sce/ holds | bytes: first at sceDmaReset+0x94; symbols: 2 with another value, size or binding | needed |
| src/sce/libdma/: -O2 | dropped | bytes: first at _start+0x11d; symbols: 6919 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libdma/: -O2 | -O1 | bytes: first at gcc2_compiled.+0x4; symbols: 333 with another value, size or binding | breaks |
| src/sce/libdma/: -O2 | -O3 | bytes: first at _start+0x11c; symbols: lacks CheckAddress, WaitDma, WatchDma and 1 more; 6847 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libdma/: -O2 | -Os | bytes: first at gcc2_compiled.+0x0; symbols: 341 with another value, size or binding; .relmain: differs | breaks |
| src/sce/libdma/: eegcc_as210 | eegcc | bytes: first at sceDmaReset+0x94; symbols: 2 with another value, size or binding | needed |
| src/sce/libdma/: eegcc_as210 | eegcc296 | bytes: first at _start+0x11c; symbols: 6688 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libgcc/: the row | dropped: src/sce/ holds | bytes: first at _start+0x11d; symbols: 5775 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libgcc/: -O2 | dropped | bytes: first at _start+0x114; symbols: adds __negdi2, __udivmoddi4, _fpdiv_parts and 6 more; 5873 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libgcc/: -O2 | -O1 | bytes: first at _start+0x11d; symbols: 5693 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libgcc/: -O2 | -O3 | nothing | ties |
| src/sce/libgcc/: -O2 | -Os | bytes: first at _start+0x11c; symbols: 5766 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libgcc/: -g | dropped | bytes: first at _start+0x11c; symbols: 5607 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libgcc/: eegcc296 | eegcc | bytes: first at _start+0x11d; symbols: 5775 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libgcc/: eegcc296 | eegcc_as210 | bytes: first at _start+0x11d; symbols: 5775 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libgraph/: the row | dropped: src/sce/ holds | bytes: first at _start+0x1e0; symbols: 4473 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libgraph/: -O2 | dropped | bytes: first at _start+0x114; symbols: 6992 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libgraph/: -O2 | -O1 | bytes: first at _start+0x11c; symbols: 6762 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libgraph/: -O2 | -O3 | bytes: first at _start+0x11c; symbols: lacks _GetGsDxDyOffset, checkModelVersion; 6746 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libgraph/: -O2 | -Os | bytes: first at _start+0x11d; symbols: 6835 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libgraph/: eegcc_as210 | eegcc | bytes: first at _start+0x1e0; symbols: 4473 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libgraph/: eegcc_as210 | eegcc296 | bytes: first at _start+0x11d; symbols: 6840 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| src/sce/libkernl/kpatch/: the row | dropped: src/sce/ holds | bytes: first at srcfile+0x264; .debug: differs | needed |
| src/sce/libkernl/kpatch/: -G 0 | dropped | compile: KeyError: (0, 11) | needed |
| src/sce/libkernl/kpatch/: -G 0 | -G 8 | compile: KeyError: (0, 11) | breaks |
| src/sce/libkernl/kpatch/: -O2 | dropped | bytes: first at _start+0x114; symbols: 2117 with another value, size or binding; .debug: differs; .reginfo: differs | needed |
| src/sce/libkernl/kpatch/: -O2 | -O1 | bytes: first at tlbsrc+0x0; .debug: differs | breaks |
| src/sce/libkernl/kpatch/: -O2 | -O3 | bytes: first at _start+0x11d; symbols: 1938 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| src/sce/libkernl/kpatch/: -O2 | -Os | bytes: first at tlbsrc+0x0; .debug: differs | breaks |
| src/sce/libkernl/kpatch/: eegcc_as210 | eegcc | bytes: first at srcfile+0x264; .debug: differs | needed |
| src/sce/libkernl/kpatch/: eegcc_as210 | eegcc296 | bytes: first at tlbsrc+0x14; .debug: differs | breaks |
| src/sce/libm/: the row | dropped: src/sce/ holds | bytes: first at _start+0x11d; symbols: lacks fabs; 5898 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libm/: -G 0 | dropped | bytes: first at _start+0x11c; symbols: lacks half, invpio2, pio2_1 and 9 more; adds .lit4, .sdata; 5952 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libm/: -G 0 | -G 8 | bytes: first at _start+0x11c; symbols: lacks half, invpio2, pio2_1 and 9 more; adds .lit4, .sdata; 5952 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libm/: -O2 | dropped | bytes: first at _start+0x114; symbols: adds C1, C2, C3 and 28 more; 5996 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libm/: -O2 | -O1 | bytes: first at _start+0x11c; symbols: 5739 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libm/: -O2 | -O3 | nothing | ties |
| src/sce/libm/: -O2 | -Os | bytes: first at _start+0x11c; symbols: 5883 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libm/: -g | dropped | bytes: first at _start+0x11c; symbols: 5926 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | needed |
| src/sce/libm/: -fno-builtin | dropped | bytes: first at _start+0x11d; symbols: lacks fabs; 5816 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libm/: eegcc296 | eegcc | bytes: first at _start+0x11c; symbols: 5890 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libm/: eegcc296 | eegcc_as210 | bytes: first at _start+0x11c; symbols: 5892 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libmpeg/: the row | dropped: src/sce/ holds | bytes: first at _start+0x1e0; symbols: 4226 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libmpeg/: -O2 | dropped | bytes: first at _start+0x114; symbols: adds _stopIpu, _uncachedAddr; 6794 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | needed |
| src/sce/libmpeg/: -O2 | -O1 | bytes: first at _start+0x11d; symbols: 6701 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libmpeg/: -O2 | -O3 | bytes: first at _start+0x114; symbols: lacks _RefImageInit, _decode_motion_vector, _doCSC and 3 more; 6774 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libmpeg/: -O2 | -Os | bytes: first at _start+0x11d; symbols: 6767 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| src/sce/libmpeg/: eegcc_as210 | eegcc | bytes: first at _start+0x1e0; symbols: 4226 with another value, size or binding; .line: differs; .debug: differs | needed |
| src/sce/libmpeg/: eegcc_as210 | eegcc296 | bytes: first at _start+0x11d; symbols: 6614 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
<!-- /flags -->

## The exceptions of the checkers

Each site of each row of `tools/dev_native_allow.txt` outside the game (the 30
`inline` rows are the part `drivers`, the game's assembly is the part `assembly`).
The item names the instructions C cannot spell and the registers the statement
names itself.

<!-- allow -->
244 rows, 0 untested: 175 breaks, 69 TIES

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| sce/libkernl/filestub.c:485 : names $28 | taken out | bytes: first at _start+0x11c; symbols: 6067 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libkernl/filestub.c:500 _sceFs_Poff_Intr: names $28 | taken out | bytes: first at _start+0x11c; symbols: 6066 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libkernl/filestub.c:502 _sceFs_Poff_Intr: names $28 | taken out | bytes: first at _start+0x11c; symbols: 6066 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/sifcmd.c:309 sceSifWriteBackDCache: beqz, sync, cache, jr; names $4, $5, $8, $9 | taken out | bytes: first at _start+0x11d; symbols: lacks eight, last, loop1 and 1 more; 6183 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/sifcmd.c:309 sceSifWriteBackDCache: beqz, sync, cache, jr; names $4, $5, $8, $9 | without .set noreorder | bytes: first at gcc2_compiled.+0x1c; symbols: 139 with another value, size or binding | breaks |
| sce/libdev/vu1.c:30 sceVu0MemWriteQ: cfc2, qmfc2, qmtc2, ctc2 and 1 more | taken out | bytes: first at sceVu0MemWriteQ+0xc; symbols: 318 with another value, size or binding | breaks |
| sce/libdev/vu1.c:48 sceVu0MemReadQ: cfc2, qmfc2, ctc2, vlqi.xyzw and 1 more | taken out | bytes: first at sceVu0MemReadQ+0x4; symbols: 317 with another value, size or binding | breaks |
| sce/libgraph/graph002.c:21 sceGsResetPath: cfc2, ctc2, sync.p | taken out | bytes: first at sceGsResetPath+0x1c; symbols: 400 with another value, size or binding | breaks |
| sce/libgraph/graph002.c:21 sceGsResetPath: cfc2, ctc2, sync.p | C and single instructions | bytes: first at sceGsResetPath+0x2e | breaks |
| sce/libgraph/graph003.c:41 _GetGsDxDyOffset: syscall; names $3 | taken out | bytes: first at _GetGsDxDyOffset+0x0; symbols: 219 with another value, size or binding | breaks |
| sce/libkernl/thread.c:107 iWakeupThread: syscall; names $2, $3 | taken out | bytes: first at _start+0x11c; symbols: 6168 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/thread.c:142 iSuspendThread: syscall; names $2, $3 | taken out | bytes: first at _start+0x11c; symbols: 6166 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/initsys.c:44 Copy: syscall; names $3 | taken out | bytes: first at _start+0x1e0; symbols: 781 with another value, size or binding | breaks |
| sce/libkernl/initsys.c:70 FindAddress: syscall; names $3 | taken out | bytes: first at _start+0x1e0; symbols: 778 with another value, size or binding | breaks |
| sce/libkernl/initsys.c:112 setup: syscall; names $3 | taken out | bytes: first at _start+0x1e0; symbols: 775 with another value, size or binding | breaks |
| sce/libkernl/exec.c:16 Copy: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 761 with another value, size or binding | breaks |
| sce/libkernl/exec.c:33 setup: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 759 with another value, size or binding | breaks |
| sce/libkernl/diei.c:17 DIntr: di, sync.p, mfc0 | taken out | bytes: first at _start+0x1e0; symbols: 788 with another value, size or binding | breaks |
| sce/libkernl/diei.c:17 DIntr: di, sync.p, mfc0 | C and single instructions | bytes: first at _start+0x1e0; symbols: 788 with another value, size or binding | breaks |
| sce/libkernl/pc.c:23 scePcStart: di, sync.p, mfc0 | taken out | bytes: first at scePcStart+0x2; symbols: 2 with another value, size or binding | breaks |
| sce/libkernl/pc.c:23 scePcStart: di, sync.p, mfc0 | C and single instructions | bytes: first at scePcStart+0xc; symbols: 2 with another value, size or binding | breaks |
| sce/libkernl/pc.c:34 scePcStart: mtps, mtpc, mtc0, sync.p and 1 more | taken out | bytes: first at scePcStart+0x12; symbols: 2 with another value, size or binding | breaks |
| sce/libkernl/pc.c:34 scePcStart: mtps, mtpc, mtc0, sync.p and 1 more | without .set noreorder | bytes: first at scePcStart+0x6c; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/pc.c:50 scePcStop: mfps | taken out | bytes: first at scePcStop+0x1; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/pc.c:51 scePcStop: mtps | taken out | bytes: first at scePcStop+0x2; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/pc.c:51 scePcStop: mtps | C and single instructions | bytes: first at scePcStop+0x2 | breaks |
| sce/libkernl/timer.c:67 SetT2: di, sync.p, mfc0 | taken out | bytes: first at _start+0x208; symbols: 741 with another value, size or binding | breaks |
| sce/libkernl/timer.c:67 SetT2: di, sync.p, mfc0 | C and single instructions | bytes: first at _start+0x208; symbols: 741 with another value, size or binding | breaks |
| sce/libkernl/timer.c:78 SetT2: mtc0, sync.p, eret | taken out | bytes: first at _start+0x200; symbols: 3642 with another value, size or binding; .line: differs; .debug: differs | breaks |
| sce/libkernl/timer.c:78 SetT2: mtc0, sync.p, eret | without .set noreorder | bytes: first at gcc2_compiled.+0x64; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/timer.c:372 GetSystemTime: beqz, daddiu, dsllv; names $0, $8, $9, $10 | taken out | bytes: first at _start+0x11c; symbols: 5905 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libkernl/timer.c:372 GetSystemTime: beqz, daddiu, dsllv; names $0, $8, $9, $10 | no clobber list | nothing | TIES |
| sce/libkernl/timer.c:372 GetSystemTime: beqz, daddiu, dsllv; names $0, $8, $9, $10 | without .set noreorder | bytes: first at iGetTimerSystemTime+0x1c; symbols: 2 with another value, size or binding | breaks |
| sce/libkernl/timer.c:341 cbTimerHandler: names $28 | taken out | bytes: first at cbTimerHandler+0x3c; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/timer.c:697 iSetTimerHandler: names $28 | taken out | bytes: first at _start+0x208; symbols: 711 with another value, size or binding | breaks |
| sce/libkernl/timer.c:697 iSetTimerHandler: names $28 | no clobber list | bytes: first at _start+0x208; symbols: 711 with another value, size or binding | breaks |
| include/sce/gpreg.h:14 GetGp: names $28 | taken out | bytes: first at _start+0x11c; symbols: 6109 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| include/sce/gpreg.h:14 GetGp: names $28 | no clobber list | bytes: first at _start+0x11c; symbols: 6115 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| include/sce/gpreg.h:23 SetGp: names $28 | taken out | bytes: first at _start+0x11d; symbols: 6196 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| include/sce/gpreg.h:23 SetGp: names $28 | no clobber list | bytes: first at _start+0x11c; symbols: 6110 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libcdvd/cdvd000.c:109 : names $28 | taken out | bytes: first at _start+0x208; symbols: 645 with another value, size or binding; .relmain: differs | breaks |
| sce/libcdvd/cdvd000.c:154 _Cdvd_cbLoop: names $28 | taken out | bytes: first at _start+0x208; symbols: 643 with another value, size or binding; .relmain: differs | breaks |
| sce/libcdvd/cdvd000.c:156 _Cdvd_cbLoop: names $28 | taken out | bytes: first at _Cdvd_cbLoop+0xc | breaks |
| sce/libcdvd/cdvd000.c:282 _sceCd_Poff_Intr: names $28 | taken out | bytes: first at _start+0x200; symbols: 3538 with another value, size or binding; .line: differs; .debug: differs | breaks |
| sce/libcdvd/cdvd000.c:267 : names $28 | taken out | bytes: first at _start+0x208; symbols: 638 with another value, size or binding; .relmain: differs | breaks |
| sce/libcdvd/cdvd000.c:280 _sceCd_Poff_Intr: names $28 | taken out | bytes: first at _start+0x200; symbols: 3538 with another value, size or binding; .line: differs; .debug: differs; .relmain: differs | breaks |
| sce/libmpeg/pack.c:233 sceMpegDemuxPssRing: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 90 with another value, size or binding | breaks |
| sce/libmpeg/pack.c:233 sceMpegDemuxPssRing: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/pack.c:249 sceMpegDemuxPssRing: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 90 with another value, size or binding | breaks |
| sce/libmpeg/pack.c:249 sceMpegDemuxPssRing: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/pack.c:238 sceMpegDemuxPssRing: names $28 | taken out | bytes: first at sceMpegDemuxPssRing+0x13e | breaks |
| sce/libmpeg/pack.c:238 sceMpegDemuxPssRing: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/pack.c:254 sceMpegDemuxPssRing: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 90 with another value, size or binding | breaks |
| sce/libmpeg/pack.c:254 sceMpegDemuxPssRing: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/pack.c:293 sceMpegAddStrCallback: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 88 with another value, size or binding | breaks |
| sce/libmpeg/pack.c:293 sceMpegAddStrCallback: names $28 | no clobber list | bytes: first at sceMpegAddStrCallback+0x46; symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpeg.c:235 sceMpegAddCallback: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 67 with another value, size or binding | breaks |
| sce/libmpeg/mpeg.c:235 sceMpegAddCallback: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/mpeg.c:250 _dispatchMpegCallback: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 66 with another value, size or binding | breaks |
| sce/libmpeg/mpeg.c:250 _dispatchMpegCallback: names $28 | no clobber list | bytes: first at gcc2_compiled.+0xcc; symbols: 66 with another value, size or binding | breaks |
| sce/libmpeg/mpeg.c:255 _dispatchMpegCallback: names $28 | taken out | bytes: first at gcc2_compiled.+0xcc; symbols: 66 with another value, size or binding | breaks |
| sce/libmpeg/mpeg.c:255 _dispatchMpegCallback: names $28 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:325 _rix_000: mtsab, addi, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11c; symbols: 6530 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:325 _rix_000: mtsab, addi, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:325 _rix_000: mtsab, addi, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _rix_000+0x48 | breaks |
| sce/libmpeg/mpc.c:364 _ri0_000: mtsab, pcpyld, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11c; symbols: 6529 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:364 _ri0_000: mtsab, pcpyld, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:364 _ri0_000: mtsab, pcpyld, qfsrv, pextlb and 2 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _ri0_000+0x48 | breaks |
| sce/libmpeg/mpc.c:411 _rix_001: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6603 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:411 _rix_001: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:411 _rix_001: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_001+0x38 | breaks |
| sce/libmpeg/mpc.c:466 _ri0_001: pnor, psrlh, mtsab, pcpyld and 7 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11d; symbols: 6602 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:466 _ri0_001: pnor, psrlh, mtsab, pcpyld and 7 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:466 _ri0_001: pnor, psrlh, mtsab, pcpyld and 7 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _ri0_001+0x3c; symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:528 _rix_010: pnor, psrlh, mtsab, qfsrv and 5 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6601 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:528 _rix_010: pnor, psrlh, mtsab, qfsrv and 5 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:528 _rix_010: pnor, psrlh, mtsab, qfsrv and 5 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_010+0x80 | breaks |
| sce/libmpeg/mpc.c:580 _ri0_010: pnor, psrlh, pcpyld, mtsab and 5 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6600 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:580 _ri0_010: pnor, psrlh, pcpyld, mtsab and 5 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:580 _ri0_010: pnor, psrlh, pcpyld, mtsab and 5 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _ri0_010+0x6c | breaks |
| sce/libmpeg/mpc.c:636 _rix_011: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6604 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:636 _rix_011: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:636 _rix_011: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_011+0x58 | breaks |
| sce/libmpeg/mpc.c:708 _ri0_011: pnor, psrlh, psllh, pcpyld and 8 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11d; symbols: 6603 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:708 _ri0_011: pnor, psrlh, psllh, pcpyld and 8 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:708 _ri0_011: pnor, psrlh, psllh, pcpyld and 8 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _ri0_011+0x54; symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:782 _rix_100: mtsab, qfsrv, pextlb, pextub and 5 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11c; symbols: 6522 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:782 _rix_100: mtsab, qfsrv, pextlb, pextub and 5 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:782 _rix_100: mtsab, qfsrv, pextlb, pextub and 5 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_100+0x70 | breaks |
| sce/libmpeg/mpc.c:830 _ri0_100: mtsab, pcpyld, qfsrv, pextlb and 5 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6596 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:830 _ri0_100: mtsab, pcpyld, qfsrv, pextlb and 5 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:830 _ri0_100: mtsab, pcpyld, qfsrv, pextlb and 5 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _ri0_100+0x60 | breaks |
| sce/libmpeg/mpc.c:883 _rix_101: pnor, psrlh, mtsab, qfsrv and 7 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6595 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:883 _rix_101: pnor, psrlh, mtsab, qfsrv and 7 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:883 _rix_101: pnor, psrlh, mtsab, qfsrv and 7 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_101+0x38 | breaks |
| sce/libmpeg/mpc.c:948 _ri0_101: pnor, psrlh, mtsab, pcpyld and 8 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11d; symbols: 6594 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:948 _ri0_101: pnor, psrlh, mtsab, pcpyld and 8 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:948 _ri0_101: pnor, psrlh, mtsab, pcpyld and 8 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _ri0_101+0x3c; symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:1016 _rix_110: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6593 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:1016 _rix_110: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1016 _rix_110: pnor, psrlh, mtsab, qfsrv and 6 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_110+0xa8 | breaks |
| sce/libmpeg/mpc.c:1078 _ri0_110: pnor, psrlh, pcpyld, mtsab and 6 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6592 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:1078 _ri0_110: pnor, psrlh, pcpyld, mtsab and 6 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1078 _ri0_110: pnor, psrlh, pcpyld, mtsab and 6 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _ri0_110+0x84 | breaks |
| sce/libmpeg/mpc.c:1140 _rix_111: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | taken out | bytes: first at _start+0x11d; symbols: 6596 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:1140 _rix_111: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1140 _rix_111: pnor, psrlh, psllh, mtsab and 7 more; names $0, $2, $3, $5 | without .set noreorder | bytes: first at _rix_111+0x58 | breaks |
| sce/libmpeg/mpc.c:1222 _ri0_111: pnor, psrlh, psllh, pcpyld and 9 more; names $0, $5, $6, $7 | taken out | bytes: first at _start+0x11d; symbols: 6595 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libmpeg/mpc.c:1222 _ri0_111: pnor, psrlh, psllh, pcpyld and 9 more; names $0, $5, $6, $7 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1222 _ri0_111: pnor, psrlh, psllh, pcpyld and 9 more; names $0, $5, $6, $7 | without .set noreorder | bytes: first at _ri0_111+0x54; symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:1303 _copyAddRefImage: addi, paddh, pminh, pmaxh and 2 more; names $0, $2, $8, $9 | taken out | bytes: first at _start+0x11c; symbols: 6511 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libmpeg/mpc.c:1303 _copyAddRefImage: addi, paddh, pminh, pmaxh and 2 more; names $0, $2, $8, $9 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1303 _copyAddRefImage: addi, paddh, pminh, pmaxh and 2 more; names $0, $2, $8, $9 | without .set noreorder | bytes: first at gcc2_compiled.+0xcc; symbols: 159 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:1335 _copyRefImage: addi, pminh, pmaxh, ppacb and 1 more; names $0, $8, $9, $10 | taken out | link: ### mwldps2.exe Linker Error: | breaks |
| sce/libmpeg/mpc.c:1335 _copyRefImage: addi, pminh, pmaxh, ppacb and 1 more; names $0, $8, $9, $10 | no clobber list | nothing | TIES |
| sce/libmpeg/mpc.c:1335 _copyRefImage: addi, pminh, pmaxh, ppacb and 1 more; names $0, $8, $9, $10 | without .set noreorder | bytes: first at _copyRefImage+0x34 | breaks |
| sce/libmpeg/mpc.c:2611 dmaRefImage: the symbol's type and size | without the section | symbols: 1 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:2611 dmaRefImage: the symbol's type and size | without the alignment | bytes: first at dmaRefImage+0x24; symbols: 8 with another value, size or binding | breaks |
| sce/libmpeg/mpc.c:2611 dmaRefImage: the symbol's type and size | no attribute | bytes: first at dmaRefImage+0x24; symbols: 8 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:16 sceVu0ApplyMatrix: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 2 more | taken out | bytes: first at _start+0x11c; symbols: 6590 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:16 sceVu0ApplyMatrix: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 2 more | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:70 sceVu0OuterProduct: lqc2, vopmula.xyz, vopmsub.xyz, vsub.w and 1 more | taken out | bytes: first at _start+0x11c; symbols: 6590 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:70 sceVu0OuterProduct: lqc2, vopmula.xyz, vopmsub.xyz, vsub.w and 1 more | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:113 sceVu0Normalize: lqc2, vmul.xyz, vaddy.x, vaddz.x and 8 more | taken out | bytes: first at _start+0x11c; symbols: 6585 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:113 sceVu0Normalize: lqc2, vmul.xyz, vaddy.x, vaddz.x and 8 more | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:279 sceVu0AddVector: lqc2, vadd.xyzw, sqc2 | taken out | bytes: first at _start+0x11c; symbols: 6582 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:279 sceVu0AddVector: lqc2, vadd.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:296 sceVu0SubVector: lqc2, vsub.xyzw, sqc2 | taken out | bytes: first at _start+0x11c; symbols: 6581 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:296 sceVu0SubVector: lqc2, vsub.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:313 sceVu0MulVector: lqc2, vmul.xyzw, sqc2 | taken out | bytes: first at _start+0x11c; symbols: 6580 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:313 sceVu0MulVector: lqc2, vmul.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:409 sceVu0FTOI4Vector: lqc2, vftoi4.xyzw, sqc2 | taken out | bytes: first at sceVu0FTOI4Vector+0x0; symbols: 223 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:409 sceVu0FTOI4Vector: lqc2, vftoi4.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:425 sceVu0FTOI0Vector: lqc2, vftoi0.xyzw, sqc2 | taken out | bytes: first at sceVu0FTOI0Vector+0x0; symbols: 222 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:425 sceVu0FTOI0Vector: lqc2, vftoi0.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:441 sceVu0ITOF4Vector: lqc2, vitof4.xyzw, sqc2 | taken out | bytes: first at sceVu0ITOF4Vector+0x0; symbols: 221 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:441 sceVu0ITOF4Vector: lqc2, vitof4.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:457 sceVu0ITOF0Vector: lqc2, vitof0.xyzw, sqc2 | taken out | bytes: first at sceVu0ITOF0Vector+0x0; symbols: 220 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:457 sceVu0ITOF0Vector: lqc2, vitof0.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:39 sceVu0MulMatrix: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 3 more; names $0, $7 | taken out | bytes: first at _start+0x11c; symbols: lacks _loopMulMatrix; 6591 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:39 sceVu0MulMatrix: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 3 more; names $0, $7 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:39 sceVu0MulMatrix: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 3 more; names $0, $7 | without .set noreorder | bytes: first at _loopMulMatrix+0x24; symbols: 239 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:90 sceVu0InnerProduct: lqc2, vmul.xyz, vaddy.x, vaddz.x and 1 more; names $2 | taken out | bytes: first at _start+0x11c; symbols: 6589 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:90 sceVu0InnerProduct: lqc2, vmul.xyz, vaddy.x, vaddz.x and 1 more; names $2 | no clobber list | bytes: first at sceVu0InnerProduct+0x20; symbols: 55 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:90 sceVu0InnerProduct: lqc2, vmul.xyz, vaddy.x, vaddz.x and 1 more; names $2 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:170 sceVu0InversMatrix: lqc2, vmove.xyzw, vsub.xyz, qmfc2 and 9 more; names $8, $9, $10, $11 | taken out | bytes: first at _start+0x11c; symbols: 6589 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:170 sceVu0InversMatrix: lqc2, vmove.xyzw, vsub.xyz, qmfc2 and 9 more; names $8, $9, $10, $11 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:170 sceVu0InversMatrix: lqc2, vmove.xyzw, vsub.xyz, qmfc2 and 9 more; names $8, $9, $10, $11 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:211 sceVu0DivVector: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6585 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:211 sceVu0DivVector: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:211 sceVu0DivVector: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:233 sceVu0DivVectorXYZ: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6584 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:233 sceVu0DivVectorXYZ: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:233 sceVu0DivVectorXYZ: lqc2, qmtc2, vdiv, vwaitq and 2 more; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:255 sceVu0InterVector: lqc2, qmtc2, vaddw.x, vsub.x and 3 more; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6583 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:255 sceVu0InterVector: lqc2, qmtc2, vaddw.x, vsub.x and 3 more; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:255 sceVu0InterVector: lqc2, qmtc2, vaddw.x, vsub.x and 3 more; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:330 sceVu0ScaleVector: lqc2, qmtc2, vmulx.xyzw, sqc2; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6579 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:330 sceVu0ScaleVector: lqc2, qmtc2, vmulx.xyzw, sqc2; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:330 sceVu0ScaleVector: lqc2, qmtc2, vmulx.xyzw, sqc2; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:497 _sceVu0ecossin: lqc2, vmr32.w, vaddx.x, vmul.x and 17 more; names $7, $8 | taken out | bytes: first at _start+0x11c; symbols: lacks S5432, _ecossin_01, _ecossin_02; 6569 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libvu0/libvu0.c:497 _sceVu0ecossin: lqc2, vmr32.w, vaddx.x, vmul.x and 17 more; names $7, $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:497 _sceVu0ecossin: lqc2, vmr32.w, vaddx.x, vmul.x and 17 more; names $7, $8 | without .set noreorder | bytes: first at _sceVu0ecossin+0x54 | breaks |
| sce/libvu0/libvu0.c:542 sceVu0RotMatrixZ: qmtc2, vmove.xyzw, vsub.xyz, vmr32.xyzw and 12 more; names $0, $6, $7, $8 | taken out | bytes: first at _start+0x11d; symbols: lacks _RotMatrixZ_01, _RotMatrixZ_02, _loopRotMatrixZ; 6642 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libvu0/libvu0.c:542 sceVu0RotMatrixZ: qmtc2, vmove.xyzw, vsub.xyz, vmr32.xyzw and 12 more; names $0, $6, $7, $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:542 sceVu0RotMatrixZ: qmtc2, vmove.xyzw, vsub.xyz, vmr32.xyzw and 12 more; names $0, $6, $7, $8 | without .set noreorder | bytes: first at sceVu0RotMatrixZ+0x38; symbols: 215 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:597 sceVu0RotMatrixX: qmtc2, vmove.xyzw, vaddw.x, vaddw.w and 12 more; names $0, $6, $7, $8 | taken out | bytes: first at _start+0x11d; symbols: lacks _RotMatrixX_01, _RotMatrixX_02, _loopRotMatrixX; 6638 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libvu0/libvu0.c:597 sceVu0RotMatrixX: qmtc2, vmove.xyzw, vaddw.x, vaddw.w and 12 more; names $0, $6, $7, $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:597 sceVu0RotMatrixX: qmtc2, vmove.xyzw, vaddw.x, vaddw.w and 12 more; names $0, $6, $7, $8 | without .set noreorder | bytes: first at sceVu0RotMatrixX+0x38; symbols: 211 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:653 sceVu0RotMatrixY: qmtc2, vmove.xyzw, vaddw.y, vaddw.w and 12 more; names $0, $6, $7, $8 | taken out | bytes: first at _start+0x11d; symbols: lacks _RotMatrixY_01, _RotMatrixY_02, _loopRotMatrixY; 6634 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; .relmain: differs | breaks |
| sce/libvu0/libvu0.c:653 sceVu0RotMatrixY: qmtc2, vmove.xyzw, vaddw.y, vaddw.w and 12 more; names $0, $6, $7, $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:653 sceVu0RotMatrixY: qmtc2, vmove.xyzw, vaddw.y, vaddw.w and 12 more; names $0, $6, $7, $8 | without .set noreorder | bytes: first at sceVu0RotMatrixY+0x38; symbols: 207 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:716 sceVu0ClampVector: lqc2, qmtc2, vmaxx.xyzw, vminix.xyzw and 1 more; names $8, $9 | taken out | bytes: first at _start+0x11c; symbols: 6554 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:716 sceVu0ClampVector: lqc2, qmtc2, vmaxx.xyzw, vminix.xyzw and 1 more; names $8, $9 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:716 sceVu0ClampVector: lqc2, qmtc2, vmaxx.xyzw, vminix.xyzw and 1 more; names $8, $9 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:857 sceVu0RotTransPersN: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 9 more; names $0 | taken out | bytes: first at _start+0x11c; symbols: lacks _rotTPN, _rotTPN_loop; 6549 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:857 sceVu0RotTransPersN: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 9 more; names $0 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:857 sceVu0RotTransPersN: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 9 more; names $0 | without .set noreorder | bytes: first at _rotTPN_loop+0x1c; symbols: 1 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:895 sceVu0RotTransPers: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 8 more | taken out | bytes: first at _start+0x11c; symbols: lacks _rotTP; 6547 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:895 sceVu0RotTransPers: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 8 more | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:895 sceVu0RotTransPers: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 8 more | without .set noreorder | bytes: first at sceVu0RotTransPers+0x58 | breaks |
| sce/libvu0/libvu0.c:934 sceVu0InterVectorXYZ: lqc2, qmtc2, vmove.w, vaddw.x and 4 more; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6542 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:934 sceVu0InterVectorXYZ: lqc2, qmtc2, vmove.w, vaddw.x and 4 more; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:934 sceVu0InterVectorXYZ: lqc2, qmtc2, vmove.w, vaddw.x and 4 more; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:959 sceVu0ScaleVectorXYZ: lqc2, qmtc2, vmulx.xyz, sqc2; names $8 | taken out | bytes: first at _start+0x11c; symbols: 6541 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:959 sceVu0ScaleVectorXYZ: lqc2, qmtc2, vmulx.xyz, sqc2; names $8 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:959 sceVu0ScaleVectorXYZ: lqc2, qmtc2, vmulx.xyz, sqc2; names $8 | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:982 sceVu0ClipScreen: vsub.xyzw, lqc2, qmtc2, ctc2 and 4 more | taken out | bytes: first at _start+0x11c; symbols: 6540 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:982 sceVu0ClipScreen: vsub.xyzw, lqc2, qmtc2, ctc2 and 4 more | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:1016 sceVu0ClipScreen3: vsub.xyzw, lqc2, qmtc2, ctc2 and 4 more | taken out | bytes: first at _start+0x11c; symbols: 6542 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:1016 sceVu0ClipScreen3: vsub.xyzw, lqc2, qmtc2, ctc2 and 4 more | without .set noreorder | nothing | TIES |
| sce/libvu0/libvu0.c:1056 sceVu0ClipAll: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 9 more; names $0 | taken out | bytes: first at _start+0x11d; symbols: lacks end_clip_all, loop_clip_all; 6614 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:1056 sceVu0ClipAll: lqc2, vmulax.xyzw, vmadday.xyzw, vmaddaz.xyzw and 9 more; names $0 | without .set noreorder | bytes: first at loop_clip_all+0x4c; symbols: 2 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:140 sceVu0TransposeMatrix: pextlw, pextuw, pcpyld, pcpyud; names $8, $9, $10, $11 | taken out | bytes: first at _start+0x11c; symbols: 6587 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:140 sceVu0TransposeMatrix: pextlw, pextuw, pcpyld, pcpyud; names $8, $9, $10, $11 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:350 sceVu0TransMatrix: lqc2, vadd.xyz, sqc2; names $7, $8, $9 | taken out | bytes: first at _start+0x11c; symbols: 6575 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:350 sceVu0TransMatrix: lqc2, vadd.xyz, sqc2; names $7, $8, $9 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:373 sceVu0CopyVector: names $6 | taken out | bytes: first at sceVu0CopyVector+0x0; symbols: 225 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:373 sceVu0CopyVector: names $6 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:388 sceVu0CopyMatrix: names $6, $7, $8, $9 | taken out | bytes: first at _start+0x11c; symbols: 6576 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:388 sceVu0CopyMatrix: names $6, $7, $8, $9 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:473 sceVu0UnitMatrix: vsub.xyzw, vadd.w, vmr32.xyzw, sqc2 | taken out | bytes: first at _start+0x11c; symbols: 6571 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libvu0/libvu0.c:473 sceVu0UnitMatrix: vsub.xyzw, vadd.w, vmr32.xyzw, sqc2 | no clobber list | nothing | TIES |
| sce/libvu0/libvu0.c:1115 sceVpu0Reset: cfc2, ctc2, sync.p; names $8 | taken out | bytes: first at sceVpu0Reset+0x24; symbols: 183 with another value, size or binding | breaks |
| sce/libvu0/libvu0.c:1115 sceVpu0Reset: cfc2, ctc2, sync.p; names $8 | no clobber list | nothing | TIES |
| sce/libkernl/alarm.c:28 setup: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 749 with another value, size or binding | breaks |
| sce/libkernl/alarm.c:34 Copy: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 748 with another value, size or binding | breaks |
| sce/libkernl/alarm.c:51 GetEntryAddress: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 746 with another value, size or binding | breaks |
| sce/libkernl/kpatch/srcfile.c:106 iSetAlarm: names $28 | taken out | bytes: first at srcfile+0x168; .debug: differs | breaks |
| sce/libkernl/kpatch/srcfile.c:188 AlarmHandler: names $28 | taken out | bytes: first at srcfile+0x4b6; .debug: differs | breaks |
| sce/libkernl/kpatch/srcfile.c:189 AlarmHandler: names $28 | taken out | bytes: first at srcfile+0x514; .debug: differs | breaks |
| sce/libkernl/kpatch/srcfile.c:192 AlarmHandler: names $28 | taken out | bytes: first at srcfile+0x488; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:57 kPutTLBEntry: tlbwr | taken out | bytes: first at tlbsrc+0x6c; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:59 kPutTLBEntry: tlbp | taken out | bytes: first at tlbsrc+0x6c; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:104 kProbeTLBEntry: tlbp | taken out | bytes: first at tlbsrc+0x160; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:76 kSetTLBEntry: tlbwi | taken out | bytes: first at tlbsrc+0xcc; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:153 kExpandScratchPad: tlbwi | taken out | bytes: first at tlbsrc+0x1d8; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:167 kExpandScratchPad: tlbwi | taken out | bytes: first at tlbsrc+0x1d8; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:89 kGetTLBEntry: tlbr | taken out | bytes: first at tlbsrc+0x124; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:110 kProbeTLBEntry: tlbr | taken out | bytes: first at tlbsrc+0x174; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:148 kExpandScratchPad: mtc0 | taken out | bytes: first at tlbsrc+0x1d8; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:150 kExpandScratchPad: mtc0 | taken out | bytes: first at tlbsrc+0x1d8; .debug: differs | breaks |
| sce/libkernl/kpatch/tlbsrc.c:151 kExpandScratchPad: mtc0 | taken out | bytes: first at tlbsrc+0x1d8; .debug: differs | breaks |
| sce/libkernl/osd.c:32 setup: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 770 with another value, size or binding | breaks |
| sce/libkernl/osd.c:38 Copy: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 769 with another value, size or binding | breaks |
| sce/libkernl/osd.c:55 GetEntryAddress: syscall; names $3 | taken out | bytes: first at _start+0x208; symbols: 767 with another value, size or binding | breaks |
| sce/libkernl/tlbfunc.c:126 Copy: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5987 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:143 GetEntryAddress: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5985 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:149 setup: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5984 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:172 PutTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5982 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:177 iPutTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5981 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:183 _SetTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5980 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:197 iSetTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5978 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:203 GetTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5977 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:209 iGetTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5976 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:214 ProbeTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5975 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:219 iProbeTLBEntry: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5974 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:224 ExpandScratchPad: syscall; names $3 | taken out | bytes: first at _start+0x11c; symbols: 5973 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:243 InitTLB32MB: one register over calls | `register` without the name of one | bytes: first at InitTLB32MB+0x0; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/tlbfunc.c:243 InitTLB32MB: one register over calls | a plain local | bytes: first at InitTLB32MB+0x0; symbols: 1 with another value, size or binding | breaks |
| sce/libkernl/tlbfunc.c:250 InitTLB32MB: mtc0, sync.p | taken out | bytes: first at _start+0x11c; symbols: 5971 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:250 InitTLB32MB: mtc0, sync.p | C and single instructions | nothing | TIES |
| sce/libkernl/tlbfunc.c:271 InitTLB32MB: mtc0, sync.p | taken out | bytes: first at _start+0x11c; symbols: 5971 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| sce/libkernl/tlbfunc.c:271 InitTLB32MB: mtc0, sync.p | C and single instructions | nothing | TIES |
<!-- /allow -->

Each row of `tools/content_allow.txt`:

<!-- content -->
5 rows, 0 untested: 5 breaks

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| fssdivag.c s_SinTable | without the row | refused; 128 values, 0 of them another than its formula gives | breaks |
| TMKSpriteInit.c MGInitTopMenuFromGameMenuFade.draw_sw | without the row | refused; 108 values of 4 kinds (0, 2, 3, 7), codes the function switches on | breaks |
| TMKSpriteInit.c MGInitTopMenuMainFade.draw_sw | without the row | refused; 108 values of 4 kinds (0, 2, 3, 7), codes the function switches on | breaks |
| TMKSpriteInit.c MGInitTopMenuTutorialFade.draw_sw | without the row | refused; 108 values of 4 kinds (0, 2, 3, 7), codes the function switches on | breaks |
| menu_util.c g_MapFuncTable | without the row | refused; 28 names and 280 callbacks and constants: functions of the program | breaks |
<!-- /content -->

## The proofs with a driver of their own

`inline_proof.py minimal` takes the keyword from each of the 30 definitions
alone; the other two are run whole against their documents.

<!-- drivers -->
9 rows, 0 untested: 9 OK

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| inline_proof.py minimal | minimal | 30 rows, 0 untested: 30 needed | OK |
| ptclmng_proof.py --check | image | 7 rows, 0 untested: 5 AHEAD, 2 IN PLACE | OK |
| ptclmng_proof.py --check | makers | 29 rows, 0 untested: 27 read, 1 never, 1 one | OK |
| ptclmng_proof.py --check | classes | 18 rows, 0 untested: 11 no, 2 fits, needs: variable, 1 fits, needs: a counter added to the address, 1 fits, needs: a loop without a call, 1 fits, needs: conversion, 1 fits, needs: variable, helper, switch, 1 fits, needs: variable, type | OK |
| ptclmng_proof.py --check | file | 19 rows, 0 untested: 13 breaks, 6 equal | OK |
| sghmode_proof.py --check | image | 5 rows, 0 untested: 5 fact | OK |
| sghmode_proof.py --check | compiler | 8 rows, 0 untested: 5 read, 3 as predicted | OK |
| sghmode_proof.py --check | kinds | 16 rows, 0 untested: 14 no, 1 fits, needs: helper, local, 2 switches, 1 fits, needs: switch | OK |
| sghmode_proof.py --check | file | 8 rows, 0 untested: 7 breaks, 1 equal | OK |
<!-- /drivers -->

## The link

Each line of `config/link.aug2.lcf` and each option of the command line in
`tools/gen_ninja.py` taken out, and each constant changed to its neighbours.

<!-- link -->
177 rows, 0 untested: 84 breaks, 47 ties, 45 WITHOUT EFFECT, 1 the image's

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| main (RWX) : ORIGIN = 0x100000, LENGTH = 0x0 | taken out | link: Linker command file error at line 12 # Segment not found: main | breaks |
| main (RWX) : ORIGIN = 0x100000, LENGTH = 0x0 | 0x100000 to 0xffff0 | bytes: first at _start+0x0 | breaks |
| main (RWX) : ORIGIN = 0x100000, LENGTH = 0x0 | 0x100000 to 0x100010 | bytes: first at _start+0x0; symbols: 6774 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs; ELF header: e_entry | breaks |
| main (RWX) : ORIGIN = 0x100000, LENGTH = 0x0 | 0x0 to 0x1 | link: Segment overflow: main # Reserved size is 0x00000001 -- Overflow 0x0096337f | breaks |
| heap (RW) : ORIGIN = AFTER(main), LENGTH = 0x0 | taken out | link: Linker command file error at line 123 # Segment not found: heap | breaks |
| heap (RW) : ORIGIN = AFTER(main), LENGTH = 0x0 | 0x0 to 0x1 | nothing | ties |
| .vutext, | taken out | nothing | WITHOUT EFFECT |
| .vudata, | taken out | nothing | WITHOUT EFFECT |
| .vubss | taken out | symbols: lacks .vubss | breaks |
| _stack = 0x01F00000; | taken out | link: Symbol not found: # _stack | breaks |
| _stack = 0x01F00000; | 0x01F00000 to 0x1effff0 | bytes: first at _start+0x1a8; symbols: 2 with another value, size or binding | breaks |
| _stack = 0x01F00000; | 0x01F00000 to 0x1f00010 | bytes: first at _start+0x1a8; symbols: 2 with another value, size or binding | breaks |
| _stack_size = 0x00100000; | taken out | link: Undefined : "_stack_size" # Referenced from "MemInit" in Seimei__src__Memory.o # Referenced from "_start" in s | breaks |
| _stack_size = 0x00100000; | 0x00100000 to 0xffff0 | bytes: first at _start+0x1ac; symbols: 1 with another value, size or binding; .debug: differs | breaks |
| _stack_size = 0x00100000; | 0x00100000 to 0x100010 | bytes: first at _start+0x1ac; symbols: 1 with another value, size or binding; .debug: differs | breaks |
| _align_segment = 0x80; | taken out | link: Symbol not found: # _align_segment | breaks |
| _align_segment = 0x80; | 0x80 to 0x40 | symbols: 1 with another value, size or binding | breaks |
| _align_segment = 0x80; | 0x80 to 0x100 | bytes: first at _start+0x120; symbols: 4 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of src__sce__crt0__crt0.o (.text)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of src__sce__crt0__crt0.o (.text)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of src__sce__crt0__crt0.o (.text)) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| src__sce__crt0__crt0.o (.text) | taken out | bytes: first at _root+0x8; symbols: 232 with another value, size or binding | breaks |
| . = ALIGN(0x10); (ahead of * (.text)) | taken out | bytes: first at _root+0x8; symbols: 232 with another value, size or binding | breaks |
| . = ALIGN(0x10); (ahead of * (.text)) | 0x10 to 0x8 | bytes: first at _root+0x8; symbols: 232 with another value, size or binding | breaks |
| . = ALIGN(0x10); (ahead of * (.text)) | 0x10 to 0x20 | bytes: first at sceGsResetGraph+0x0; symbols: 408 with another value, size or binding | breaks |
| ALIGNALL(0x8); (ahead of * (.text)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.text)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.text)) | 0x8 to 0x10 | bytes: first at _start+0x11c; symbols: 6944 with another value, size or binding; .line: differs; .debug: differs; .reginfo: differs | breaks |
| * (.text) | taken out | link: .text(.text) in file src__sce__libgraph__graph001.o is referenced but has # not been written. # Check your lin | breaks |
| WRITEW 0x0; (ahead of WRITEW 0x0;) | taken out | nothing | WITHOUT EFFECT |
| WRITEW 0x0; (ahead of WRITEW 0x0;) | 0x0 to 0x1 | bytes: first at Font_Initialize+0x114 | breaks |
| WRITEW 0x0; (ahead of * (.vutext)) | taken out | nothing | WITHOUT EFFECT |
| WRITEW 0x0; (ahead of * (.vutext)) | 0x0 to 0x1 | bytes: first at Font_Initialize+0x118 | breaks |
| . = ALIGN(0x80); (ahead of * (.vutext)) | taken out | bytes: first at DrawVmdMorphObject+0x30; symbols: 367 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.vutext)) | 0x80 to 0x40 | bytes: first at DrawVmdMorphObject+0x30; symbols: 367 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.vutext)) | 0x80 to 0x100 | bytes: first at _start+0x11c; symbols: 2282 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.vutext)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.vutext)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.vutext)) | 0x8 to 0x10 | nothing | ties |
| * (.vutext) | taken out | link: .vutext(.vutext) in file Seimei__vu1__Vu1Prog.o is referenced but has not # been written. # Check your linker | breaks |
| __data_start = .; | taken out | link: Symbol not found: # __data_start | breaks |
| . = ALIGN(0x80); (ahead of * (.data)) | taken out | bytes: first at sceGsGetGParam+0x8; symbols: 412 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.data)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of * (.data)) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| ALIGNALL(0x8); (ahead of * (.data)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.data)) | 0x8 to 0x4 | bytes: first at deci2Putchar+0x10; symbols: 286 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.data)) | 0x8 to 0x10 | bytes: first at _start+0x11d; symbols: 1966 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| * (.data) | taken out | link: .data(.data) in file src__sce__libgraph__graph001.o is referenced but has # not been written. # Check your lin | breaks |
| . = ALIGN(0x80); (ahead of * (.vudata)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of * (.vudata)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of * (.vudata)) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| ALIGNALL(0x8); (ahead of * (.vudata)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.vudata)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.vudata)) | 0x8 to 0x10 | nothing | ties |
| * (.vudata) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of * (.rodata)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of * (.rodata)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of * (.rodata)) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| ALIGNALL(0x8); (ahead of * (.rodata)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.rodata)) | 0x8 to 0x4 | bytes: first at _start+0x11c; symbols: 1288 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.rodata)) | 0x8 to 0x10 | bytes: first at _start+0x11d; symbols: 1613 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| * (.rodata) | taken out | link: .rodata(.rodata) in file src__sce__libgraph__graph003.o is referenced but # has not been written. # Check your | breaks |
| . = ALIGN(0x80); (ahead of * (.rdata)) | taken out | bytes: first at _start+0x11c; symbols: 797 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.rdata)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of * (.rdata)) | 0x80 to 0x100 | bytes: first at _start+0x11c; symbols: 797 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.rdata)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.rdata)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.rdata)) | 0x8 to 0x10 | nothing | ties |
| * (.rdata) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of * (.init)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of * (.init)) | 0x10 to 0x8 | nothing | ties |
| . = ALIGN(0x10); (ahead of * (.init)) | 0x10 to 0x20 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (.init)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (.init)) | 0x4 to 0x2 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (.init)) | 0x4 to 0x8 | nothing | ties |
| * (.init) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of __static_init = .;) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of __static_init = .;) | 0x10 to 0x8 | nothing | ties |
| . = ALIGN(0x10); (ahead of __static_init = .;) | 0x10 to 0x20 | nothing | ties |
| ALIGNALL(0x4); (ahead of __static_init = .;) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of __static_init = .;) | 0x4 to 0x2 | nothing | ties |
| ALIGNALL(0x4); (ahead of __static_init = .;) | 0x4 to 0x8 | nothing | ties |
| __static_init = .; | taken out | symbols: lacks __static_init | breaks |
| * (.ctor) | taken out | nothing | WITHOUT EFFECT |
| __static_init_end = .; | taken out | symbols: lacks __static_init_end | breaks |
| . = ALIGN(0x10); (ahead of * (.vtables)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of * (.vtables)) | 0x10 to 0x8 | nothing | ties |
| . = ALIGN(0x10); (ahead of * (.vtables)) | 0x10 to 0x20 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (.vtables)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (.vtables)) | 0x4 to 0x2 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (.vtables)) | 0x4 to 0x8 | nothing | ties |
| * (.vtables) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of __exception_table_start__ = .;) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of __exception_table_start__ = .;) | 0x10 to 0x8 | nothing | ties |
| . = ALIGN(0x10); (ahead of __exception_table_start__ = .;) | 0x10 to 0x20 | nothing | ties |
| __exception_table_start__ = .; | taken out | symbols: lacks __exception_table_start__ | breaks |
| __exception_table_end__ = .; | taken out | symbols: lacks __exception_table_end__ | breaks |
| . = ALIGN(0x10); (ahead of _overlay_group_addresses = .;) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x10); (ahead of _overlay_group_addresses = .;) | 0x10 to 0x8 | nothing | ties |
| . = ALIGN(0x10); (ahead of _overlay_group_addresses = .;) | 0x10 to 0x20 | nothing | ties |
| _overlay_group_addresses = .; | taken out | symbols: lacks _overlay_group_addresses | breaks |
| WRITEW ADDR(.main); | taken out | bytes: first at _start+0x11c; symbols: 792 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| __data_end = .; | taken out | link: Symbol not found: # __data_end | breaks |
| __data_size = __data_end - __data_start; | taken out | symbols: lacks __data_size | breaks |
| _gp = ALIGN(128) + 0x7FF0; | taken out | link: Undefined : "_gp" # Referenced from "AioInit" in Seimei__lib__libaio.o # Referenced from "InitThread" in src__ | breaks |
| _gp = ALIGN(128) + 0x7FF0; | 128 to 0x40 | bytes: first at _start+0x1a4; symbols: 1 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| _gp = ALIGN(128) + 0x7FF0; | 128 to 0x100 | bytes: the segment's size | breaks |
| _gp = ALIGN(128) + 0x7FF0; | 0x7FF0 to 0x3ff8 | bytes: first at _start+0x1a4; symbols: 1 with another value, size or binding; .debug: differs; .reginfo: differs | breaks |
| _gp = ALIGN(128) + 0x7FF0; | 0x7FF0 to 0xffe0 | link: Error relocating reference to MorphTargetMng(0x00257880) in file # Seimei__src__Anim.o (GP offset overflow) # | breaks |
| . = ALIGN(0x80); (ahead of LITERAL) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of LITERAL) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of LITERAL) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| ALIGNALL(0x8); (ahead of LITERAL) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of LITERAL) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of LITERAL) | 0x8 to 0x10 | nothing | ties |
| LITERAL | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of * (.sdata)) | taken out | nothing | WITHOUT EFFECT |
| . = ALIGN(0x80); (ahead of * (.sdata)) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of * (.sdata)) | 0x80 to 0x100 | bytes: the segment's size | breaks |
| ALIGNALL(0x4); (ahead of * (.sdata)) | taken out | bytes: first at _start+0x11d; symbols: 851 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x4); (ahead of * (.sdata)) | 0x4 to 0x2 | bytes: first at SND_SetLoopSeVolumeScale+0x4; symbols: 31 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x4); (ahead of * (.sdata)) | 0x4 to 0x8 | bytes: first at _start+0x11d; symbols: 851 with another value, size or binding; .debug: differs | breaks |
| * (.sdata) | taken out | link: Error relocating reference to lpDrawMng(0x00000000) in file # Seimei__src__Camera.o (GP offset overflow) # Rec | breaks |
| . = ALIGN(0x80); (ahead of _fbss = .;) | taken out | bytes: first at _start+0x11c; symbols: 659 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of _fbss = .;) | 0x80 to 0x40 | nothing | ties |
| . = ALIGN(0x80); (ahead of _fbss = .;) | 0x80 to 0x100 | bytes: first at _start+0x11c; symbols: 661 with another value, size or binding; .debug: differs | breaks |
| _fbss = .; | taken out | link: Undefined : "_fbss" # Referenced from "_start" in src__sce__crt0__crt0.o | breaks |
| ALIGNALL(0x4); (ahead of * (.sbss)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (.sbss)) | 0x4 to 0x2 | bytes: first at SetScreenPointLight+0x2e0; symbols: 64 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x4); (ahead of * (.sbss)) | 0x4 to 0x8 | bytes: first at _start+0x120; symbols: 659 with another value, size or binding; .debug: differs | breaks |
| * (.sbss) | taken out | link: Error relocating reference to MorphTargetMng(0x00000000) in file # Seimei__src__Anim.o (GP offset overflow) # | breaks |
| ALIGNALL(0x4); (ahead of * (.scommon)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (.scommon)) | 0x4 to 0x2 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (.scommon)) | 0x4 to 0x8 | nothing | ties |
| * (.scommon) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (SCOMMON)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x4); (ahead of * (SCOMMON)) | 0x4 to 0x2 | nothing | ties |
| ALIGNALL(0x4); (ahead of * (SCOMMON)) | 0x4 to 0x8 | nothing | ties |
| * (SCOMMON) | taken out | nothing | WITHOUT EFFECT |
| __bss_start = .; | taken out | link: Symbol not found: # __bss_start | breaks |
| . = ALIGN(0x80); (ahead of * (.bss)) | taken out | bytes: first at _start+0x120; symbols: 401 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.bss)) | 0x80 to 0x40 | bytes: first at _start+0x120; symbols: 401 with another value, size or binding; .debug: differs | breaks |
| . = ALIGN(0x80); (ahead of * (.bss)) | 0x80 to 0x100 | bytes: first at _start+0x120; symbols: 399 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.bss)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.bss)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.bss)) | 0x8 to 0x10 | bytes: first at sceDmaPutEnv+0x1a4; symbols: 7 with another value, size or binding; .debug: differs | breaks |
| * (.bss) | taken out | link: .bss(.bss) in file src__sce__crt0__crt0.o is referenced but has not been # written. # Check your linker comman | breaks |
| ALIGNALL(0x8); (ahead of * (.common)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.common)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.common)) | 0x8 to 0x10 | nothing | ties |
| * (.common) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (COMMON)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (COMMON)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (COMMON)) | 0x8 to 0x10 | nothing | ties |
| * (COMMON) | taken out | link: COMMON section not allocated | breaks |
| . = ALIGN(0x80); (ahead of * (.vubss)) | taken out | symbols: 3 with another value, size or binding | breaks |
| . = ALIGN(0x80); (ahead of * (.vubss)) | 0x80 to 0x40 | symbols: 3 with another value, size or binding | breaks |
| . = ALIGN(0x80); (ahead of * (.vubss)) | 0x80 to 0x100 | bytes: first at _start+0x120; symbols: 6 with another value, size or binding; .debug: differs | breaks |
| ALIGNALL(0x8); (ahead of * (.vubss)) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of * (.vubss)) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of * (.vubss)) | 0x8 to 0x10 | nothing | ties |
| * (.vubss) | taken out | link: .vubss(.vubss) in file Seimei__vu1__Vu1Prog.o is referenced but has not # been written. # Check your linker co | breaks |
| ALIGNALL(0x8); (ahead of __bss_end = .;) | taken out | nothing | WITHOUT EFFECT |
| ALIGNALL(0x8); (ahead of __bss_end = .;) | 0x8 to 0x4 | nothing | ties |
| ALIGNALL(0x8); (ahead of __bss_end = .;) | 0x8 to 0x10 | nothing | ties |
| __bss_end = .; | taken out | link: Symbol not found: # __bss_end | breaks |
| __bss_size = __bss_end - __bss_start; | taken out | symbols: lacks __bss_size | breaks |
| . = ALIGN(_align_segment); (ahead of } > main) | taken out | nothing | WITHOUT EFFECT |
| end = .; | taken out | symbols: lacks end | breaks |
| _end = .; | taken out | link: Symbol not found: # _end | breaks |
| _heap_size = _stack - _end; | taken out | link: Undefined : "_heap_size" # Referenced from "_start" in src__sce__crt0__crt0.o | breaks |
| MWLibraries=. | taken out | nothing | WITHOUT EFFECT |
| -g | taken out | .line: absent; .shstrtab: differs; .debug: absent; ELF header: e_shnum | breaks |
| -nostdlib | taken out | nothing | WITHOUT EFFECT |
| -main _start | taken out | link: Undefined : "__start" | breaks |
| -map | taken out | nothing | WITHOUT EFFECT |
| the order of 429 objects | config/link_order | an address of every object | the image's |
<!-- /link -->

## Assembly outside the SDK

Each statement taken out, written in C or as the call of the SDK's function that
does the same, and split into one statement an instruction.

<!-- assembly -->
45 rows, 0 untested: 37 breaks, 8 TIES

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| fslib/lib/fslibvu0.c fsvu0_CopyVectorF: lq $6, 0(%1) and 1 more | taken out | bytes: fsvu0_CopyVectorF; rows: fsvu0_CopyVectorF; locals: fsvu0_CopyVectorF | breaks |
| fslib/lib/fslibvu0.c fsvu0_CopyVectorF: lq $6, 0(%1) and 1 more | in C, or the library's call | bytes: fsvu0_CopyVectorF; rows: fsvu0_CopyVectorF; places of locals: fsvu0_CopyVectorF | breaks |
| fslib/lib/fslibvu0.c fsvu0_CopyVectorF: lq $6, 0(%1) and 1 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_MulMatrix: lqc2 $vf1, 0x00(%1) and 27 more | taken out | bytes: fsvu0_MulMatrix; rows: fsvu0_MulMatrix; locals: fsvu0_MulMatrix | breaks |
| fslib/lib/fslibvu0.c fsvu0_MulMatrix: lqc2 $vf1, 0x00(%1) and 27 more | in C, or the library's call | bytes: fsvu0_MulMatrix; rows: fsvu0_MulMatrix; types: 1 too many; locals: fsvu0_MulMatrix | breaks |
| fslib/lib/fslibvu0.c fsvu0_MulMatrix: lqc2 $vf1, 0x00(%1) and 27 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | taken out | bytes: fsvu0_ApplyMatrix; rows: fsvu0_ApplyMatrix; locals: fsvu0_ApplyMatrix | breaks |
| fslib/lib/fslibvu0.c fsvu0_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | in C, or the library's call | bytes: fsvu0_ApplyMatrix; rows: fsvu0_ApplyMatrix; types: 1 too many; locals: fsvu0_ApplyMatrix | breaks |
| fslib/lib/fslibvu0.c fsvu0_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_AddVector: lqc2 $vf16, 0x00(%1) and 3 more | taken out | bytes: fsvu0_AddVector; rows: fsvu0_AddVector; locals: fsvu0_AddVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_AddVector: lqc2 $vf16, 0x00(%1) and 3 more | in C, or the library's call | bytes: fsvu0_AddVector; rows: fsvu0_AddVector; places of locals: fsvu0_AddVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_AddVector: lqc2 $vf16, 0x00(%1) and 3 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_SubVector: lqc2 $vf16, 0x00(%1) and 3 more | taken out | bytes: fsvu0_SubVector; rows: fsvu0_SubVector; locals: fsvu0_SubVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_SubVector: lqc2 $vf16, 0x00(%1) and 3 more | in C, or the library's call | bytes: fsvu0_SubVector; rows: fsvu0_SubVector; places of locals: fsvu0_SubVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_SubVector: lqc2 $vf16, 0x00(%1) and 3 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_ScaleVector: lqc2 $vf16, 0x00(%1) and 3 more | taken out | bytes: fsvu0_ScaleVector; rows: fsvu0_ScaleVector; locals: fsvu0_ScaleVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_ScaleVector: lqc2 $vf16, 0x00(%1) and 3 more | in C, or the library's call | bytes: fsvu0_ScaleVector; rows: fsvu0_ScaleVector; places of locals: fsvu0_ScaleVector | breaks |
| fslib/lib/fslibvu0.c fsvu0_ScaleVector: lqc2 $vf16, 0x00(%1) and 3 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | taken out | bytes: fsvu0_OuterProduct; rows: fsvu0_OuterProduct; locals: fsvu0_OuterProduct | breaks |
| fslib/lib/fslibvu0.c fsvu0_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | in C, or the library's call | bytes: fsvu0_OuterProduct; rows: fsvu0_OuterProduct; places of locals: fsvu0_OuterProduct | breaks |
| fslib/lib/fslibvu0.c fsvu0_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | one statement an instruction, on its line | nothing | TIES |
| fslib/lib/fslibvu0.c fsvu0_Normalize: lqc2 $vf16, 0x00(%1) and 10 more | taken out | bytes: fsvu0_Normalize; rows: fsvu0_Normalize; locals: fsvu0_Normalize | breaks |
| fslib/lib/fslibvu0.c fsvu0_Normalize: lqc2 $vf16, 0x00(%1) and 10 more | in C, or the library's call | bytes: fsvu0_Normalize; rows: fsvu0_Normalize; places of locals: fsvu0_Normalize | breaks |
| fslib/lib/fslibvu0.c fsvu0_Normalize: lqc2 $vf16, 0x00(%1) and 10 more | one statement an instruction, on its line | nothing | TIES |
| src/MathUtil.c Math_GetDist: lqc2 vf16, 0x0(%1) and 9 more | taken out | bytes: Math_GetDist; rows: Math_GetDist; locals: Math_GetDist | breaks |
| src/MathUtil.c Math_GetDist: lqc2 vf16, 0x0(%1) and 9 more | in C, or the library's call | bytes: Math_GetDist; rows: Math_GetDist; locals: Math_GetDist | breaks |
| src/MathUtil.c Math_GetDist: lqc2 vf16, 0x0(%1) and 9 more | one statement an instruction, on its line | bytes: Math_GetDist; rows: Math_GetDist | breaks |
| src/Sound/Snd.c SND_Update: mfpc %0, 0 | taken out | bytes: SND_Update; rows: SND_Update; places of locals: SND_Update | breaks |
| src/Sound/Snd.c SND_Update: mfpc %0, 1 | taken out | bytes: SND_Update; rows: SND_Update; places of locals: SND_Update | breaks |
| src/sfx/SfxCommon.h SFX_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | taken out | bytes: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross; rows: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross; locals: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; variables: SfxMng.c: lacks VX; places of locals: SfxTracer.c: _DrawCross | breaks |
| src/sfx/SfxCommon.h SFX_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | in C, or the library's call | bytes: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross; rows: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross; places of locals: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross | breaks |
| src/sfx/SfxCommon.h SFX_OuterProduct: lqc2 $vf16, 0x00(%1) and 4 more | one statement an instruction, on its line | bytes: SfxCommon.c: SfxCalc_MakeMatrixFromDir; SfxMng.c: __SFXMNG_Ground_Init; SfxTracer.c: _DrawCross; rows: SfxMng.c: __SFXMNG_Ground_Init | breaks |
| src/sfx/SfxCommon.h SFX_MUL_MATRIX: lqc2 $vf1, 0x00(%1) and 27 more | taken out | bytes: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: __SFX_ActModel2, __SFX_InitModel2, __SFX_ActPlume and 16 more; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: __SFXMNG_Ground_Act, __SFXMNG_Ground_Init, __SFXMNG_Default2_Act and 4 more; rows: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2 and 16 more; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init and 4 more; places of locals: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2 and 16 more; SfxMng.c: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init and 4 more; locals: SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2; SfxFlicker.c: _DrawFanCircle_3D_YAxis; types: SfxDomanString.c: 26 lost; variables: SfxDomanString.c: lacks lpDrawMng; SfxFlicker.c: order | breaks |
| src/sfx/SfxCommon.h SFX_MUL_MATRIX: lqc2 $vf1, 0x00(%1) and 27 more | in C, or the library's call | bytes: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: __SFX_ActModel2, __SFX_InitModel2, __SFX_ActPlume and 16 more; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: __SFXMNG_Ground_Act, __SFXMNG_Ground_Init, __SFXMNG_Default2_Act and 4 more; rows: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2 and 16 more; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT, SfxCalc_MakeRotTransMatrix_I; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init and 4 more; places of locals: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: _Model2_SetMdlParamToMdlMng, __SFX_ActModel2, __SFX_InitModel2 and 16 more; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: _SubFunc_Plume_Move, __SFXMNG_Ground_Act, __SFXMNG_Ground_Init and 4 more; locals: SfxCommon.c: SfxCalc_MakeRotTransMatrix_I | breaks |
| src/sfx/SfxCommon.h SFX_MUL_MATRIX: lqc2 $vf1, 0x00(%1) and 27 more | one statement an instruction, on its line | bytes: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: __SFX_ActModel2, __SFX_ActPlume, __SFX_InitPlume and 8 more; SfxCommon.c: SfxCalc_MakeMatrix_SPYRT; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; SfxMng.c: __SFXMNG_Ground_Init, __SFXMNG_CallEmitter_Act, _SubFunc_Plume_Move; rows: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: __SFX_ActModel2; SfxDomanString.c: SfxDomanString_Draw; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; SfxFlicker.c: _DrawFanCircle_3D_YAxis, _DrawFanCircle_3D; places of locals: DrawOT.c: DrawReverseByOT, DrawByOT; PtclMng.c: __SFX_ActModel2; SfxDraw.c: SfxDraw_DrawSprite_Wld2Pt, SfxDraw_DrawSprite_Wld2, SfxDraw_DrawSprite_Wld; symbols: adds MakeOffsetZMatrix, MakeWSMatrix, WldToScr | breaks |
| src/sfx/SfxMatrix.h SFX_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | taken out | bytes: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; rows: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; locals: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more | breaks |
| src/sfx/SfxMatrix.h SFX_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | in C, or the library's call | bytes: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; rows: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; places of locals: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more | breaks |
| src/sfx/SfxMatrix.h SFX_ApplyMatrix: lqc2 $vf1, 0x00(%1) and 9 more | one statement an instruction, on its line | bytes: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; rows: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; places of locals: PtclMng.c: __SFX_ActAnimSprite2, __SFX_ActAnimSprite, __SFX_ActConnectedSprite and 2 more; symbols: adds SFX_ApplyMatrix | breaks |
| src/fslib/fsmpg/disp.c clearGsMem: sync | taken out | bytes: first at clearGsMem+0x26 | breaks |
| src/fslib/fsmpg/disp.c vblankHandler: sync | taken out | bytes: first at vblankHandler+0x88 | breaks |
| src/fslib/fsmpg/disp.c vblankHandler: ei | taken out | bytes: first at vblankHandler+0x8c | breaks |
| src/fslib/fsmpg/disp.c vblankHandler: sync | taken out | bytes: first at vblankHandler+0x90 | breaks |
| src/fslib/fsmpg/disp.c vblankHandler: ei | taken out | bytes: first at vblankHandler+0x90 | breaks |
| src/fslib/fsmpg/disp.c handler_endimage: sync | taken out | bytes: first at handler_endimage+0x28 | breaks |
| src/fslib/fsmpg/disp.c handler_endimage: ei | taken out | bytes: first at handler_endimage+0x2c | breaks |
<!-- /assembly -->

## Derived text

The items of F21, each at its line.

<!-- texts -->
179 rows, 0 untested: 91 breaks, 70 TIES, 18 COUNTER ONLY

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | taken out | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without the `switch` on ctrl | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__TEST_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__TITLE_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__START_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case 0 | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__SAVE_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__LOAD_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__MAP_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__ITEM_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__MSG_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__SET_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__END_SAVE_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of KnMenuMng_MenuIdCtrlIdCheck (src/menu/KuonMenu.c:1061) | without case KUON_MENU__DEAD_MENU | bytes: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; rows: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; places of locals: KnMenuMng_GetDrawPos, KnMenuMng_SetForceChangeCursorId, KnMenuMng_GetCtrlCalA and 3 more; symbols: lacks KnMenuMng_MenuIdCtrlIdCheck | breaks |
| the emptied `switch` of MakePresetPrimListPacket (src/Vmd.c:655) | taken out | rows: MakePresetPrimListPacket; locals: MakePresetPrimListPacket | breaks |
| the emptied `switch` of MakePresetPrimListPacket (src/Vmd.c:655) | two cases | nothing | TIES |
| the emptied `switch` of MakePresetPrimListPacket (src/Vmd.c:655) | `if` for it | rows: MakePresetPrimListPacket; locals: MakePresetPrimListPacket | breaks |
| the emptied `switch` of MakePresetMorphPrimListPacket (src/Vmd.c:1049) | taken out | rows: MakePresetMorphPrimListPacket; locals: MakePresetMorphPrimListPacket | breaks |
| the emptied `switch` of MakePresetMorphPrimListPacket (src/Vmd.c:1049) | two cases | nothing | TIES |
| the emptied `switch` of MakePresetMorphPrimListPacket (src/Vmd.c:1049) | `if` for it | rows: MakePresetMorphPrimListPacket; locals: MakePresetMorphPrimListPacket | breaks |
| the emptied `switch` of SCR_SetPhantomBlast (src/Script.c:1567) | taken out | bytes: SCR_SetPhantomBlast; rows: SCR_SetPhantomBlast; locals: SCR_SetPhantomBlast | breaks |
| the emptied `switch` of SCR_SetPhantomBlast (src/Script.c:1567) | 1 case | nothing | TIES |
| the emptied `switch` of SCR_SetPhantomBlast (src/Script.c:1567) | 2 cases | nothing | TIES |
| the emptied `switch` of SCR_SetPhantomBlast (src/Script.c:1567) | 4 cases | nothing | TIES |
| the test for a long argument in FontReplaceUnicode (fslib/lib/FsFontReplace.c:136) | taken out in case 'u' | nothing | TIES |
| the test for a long argument in FontReplaceUnicode (fslib/lib/FsFontReplace.c:146) | taken out in case 'd' | nothing | TIES |
| the test for a long argument in FontReplaceUnicode (fslib/lib/FsFontReplace.c:136) | taken out in both | bytes: FontReplaceUnicode; rows: FontReplaceUnicode; places of locals: FontReplaceUnicode | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 0 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 1 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 2 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 3 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 4 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 5 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 6 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 7 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 8 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 9 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 10 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 11 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 12 | bytes: SND_LoadSecFromFileInMemory; rows: SND_LoadSecFromFileInMemory; places of locals: SND_LoadSecFromFileInMemory; symbols: lacks _TransBankData_EE2SPU | breaks |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 14 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 15 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 16 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 17 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 18 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 19 | nothing | TIES |
| the 13 messages of _TransBankData_EE2SPU (src/Sound/Snd.c:691) | 20 | nothing | TIES |
| SND_CHECK(g_pSndMng == NULL) in SND_Init (src/Sound/Snd.c:85) | a plain `if` | nothing | TIES |
| SND_CHECK(g_pSndMng != NULL) in SND_SetMode (src/Sound/Snd.c:285) | a plain `if` | bytes: SND_Init; rows: SND_Init; places of locals: SND_Init | breaks |
| SND_CHECK(SND_MODE_MONO <= mode && mode <= SND_MODE_SURROUND) in SND_SetMode (src/Sound/Snd.c:286) | a plain `if` | bytes: SND_Init; rows: SND_Init; places of locals: SND_Init | breaks |
| SND_CHECK(g_pSndMng != NULL) in SND_GetVol (src/Sound/Snd.c:472) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 7, as landed 0 | COUNTER ONLY |
| SND_CHECK(pFileName != NULL) in SND_LoadSecFromFile (src/Sound/Snd.c:511) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(SeKind < SE_KIND_MAX) in SND_LoadSecFromFile (src/Sound/Snd.c:512) | a plain `if` | rows: SND_LoadSecFromFile | breaks |
| SND_CHECK(g_pSndMng->Handle[SeKind] == -1) in SND_LoadSecFromFile (src/Sound/Snd.c:515) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(pSec != NULL) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:560) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(SeKind < SE_KIND_MAX) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:561) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(pSecHead != NULL) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:562) | a plain `if` | rows: SND_LoadSecFromFileInMemory | breaks |
| SND_CHECK(SeData.uiHdSize != 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:572) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(SeData.uiBdSize != 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:574) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(g_pSndMng->Handle[SeKind] >= 0) in SND_LoadSecFromFileInMemory (src/Sound/Snd.c:581) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(pHd != NULL) in MakeBankInfo (src/Sound/Snd.c:628) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqStop (src/Sound/SndSq.c:374) | a plain `if` | nothing | TIES |
| SND_CHECK(FSSD_SYNTH_IS_SQ(g_pSndMng->aSqSong[Port].sid)) in SND_SqStop (src/Sound/SndSq.c:377) | a plain `if` | nothing | TIES |
| SND_CHECK(g_pSndMng != NULL) in SND_SqPlay (src/Sound/SndSq.c:445) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqPlay (src/Sound/SndSq.c:446) | a plain `if` | nothing | TIES |
| SND_CHECK(g_pSndMng != NULL) in SND_SqFadeStart (src/Sound/SndSq.c:494) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqFadeStart (src/Sound/SndSq.c:495) | a plain `if` | nothing | TIES |
| SND_CHECK(g_pSndMng != NULL) in _VolSet (src/Sound/SndSq.c:526) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_SQ_PORT(Port)) in _VolSet (src/Sound/SndSq.c:527) | a plain `if` | nothing | TIES |
| SND_CHECK(g_pSndMng != NULL) in SND_SqVolSetValue (src/Sound/SndSq.c:569) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_SQ_PORT(Port)) in SND_SqVolSetValue (src/Sound/SndSq.c:570) | a plain `if` | nothing | TIES |
| SND_CHECK(pVoice != NULL) in _Proc2D (src/Sound/SndVoice.c:269) | a plain `if` | bytes: SND_VoiceProc; rows: SND_VoiceProc; places of locals: SND_VoiceProc; symbols: lacks _Proc2D | breaks |
| SND_CHECK(pVoice != NULL) in _Proc3D (src/Sound/SndVoice.c:298) | a plain `if` | bytes: SND_VoiceProc; rows: SND_VoiceProc; places of locals: SND_VoiceProc; symbols: lacks _Proc3D | breaks |
| SND_CHECK(pVoice != NULL) in _Pan (src/Sound/SndVoice.c:462) | a plain `if` | nothing | TIES |
| SND_CHECK(fmListenerMatPtr != NULL) in _Pan (src/Sound/SndVoice.c:465) | a plain `if` | nothing | TIES |
| SND_CHECK(pVoice->pPos != NULL) in _Pan (src/Sound/SndVoice.c:468) | a plain `if` | nothing | TIES |
| SND_CHECK(pInVoice != NULL) in _SeKick_Assemble (src/Sound/SndVoice.c:623) | a plain `if` | nothing | TIES |
| SND_CHECK(pInVoice->usSndId != SND_NO_SE) in _SeKick_Assemble (src/Sound/SndVoice.c:626) | a plain `if` | nothing | TIES |
| SND_CHECK(0 <= smartSS && smartSS <= pBankInfo->uiProgNum) in _SeKick_Assemble (src/Sound/SndVoice.c:638) | a plain `if` | nothing | TIES |
| SND_CHECK(pVoice != NULL) in _SeKick_Assemble (src/Sound/SndVoice.c:648) | a plain `if` | nothing | TIES |
| SND_CHECK(0 <= pVoice->BankId && pVoice->BankId <= SND_BANK_MAX - 1) in _SeKick_Assemble (src/Sound/SndVoice.c:658) | a plain `if` | nothing | TIES |
| SND_CHECK(!g_pSndMng->calloff) in SND_Play2D (src/Sound/SndVoice.c:757) | a plain `if` | nothing | TIES |
| SND_CHECK(!g_pSndMng->calloff) in SND_Play3DPoint (src/Sound/SndVoice.c:791) | a plain `if` | nothing | TIES |
| SND_CHECK(Pos != NULL) in SND_Play3DPoint (src/Sound/SndVoice.c:793) | a plain `if` | rows: SND_Play3DPoint | breaks |
| SND_CHECK(!g_pSndMng->calloff) in SND_Play3D (src/Sound/SndVoice.c:817) | a plain `if` | nothing | TIES |
| SND_CHECK(pPos != NULL) in SND_Play3D (src/Sound/SndVoice.c:819) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_VOICE(iVoiceHandle)) in SND_Stop (src/Sound/SndVoice.c:840) | a plain `if` | nothing | TIES |
| SND_CHECK(SND_IS_VOICE(iVoiceHandle)) in SND_FadeStop (src/Sound/SndVoice.c:862) | a plain `if` | nothing | TIES |
| SND_CHECK(pBankNo != NULL) in _GetBankInfo (src/Sound/SndVoice.c:1005) | a plain `if` | nothing | TIES |
| SND_CHECK(pBankInId != NULL) in _GetBankInfo (src/Sound/SndVoice.c:1006) | a plain `if` | rows: _GetBankInfo | breaks |
| SND_CHECK(0 <= _GetSeGroupNo(iSndId) && _GetSeGroupNo(iSndId) < s_iSeGroupNum) in _GetBankInfo (src/Sound/SndVoice.c:1017) | a plain `if` | nothing | TIES |
| SND_CHECK(iSeNum > 0) in _GetBankInfo (src/Sound/SndVoice.c:1024) | a plain `if` | rows: _GetBankInfo | breaks |
| SND_CHECK(0 <= SeKind && SeKind < SE_KIND_MAX) in _GetBankInfo (src/Sound/SndVoice.c:1055) | a plain `if` | nothing | TIES |
| SND_CHECK(pRandSe != NULL) in SND_LoadRandSeFromFileInMemory (src/Sound/SndVoice.c:1130) | a plain `if` | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in SetUpVagStm (src/Sound/VagStm.c:305) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in PlayVagStm (src/Sound/VagStm.c:376) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in StopVagStm (src/Sound/VagStm.c:414) | taken out | nothing | TIES |
| DEBUG_PRINT() in StopVagStm (src/Sound/VagStm.c:418) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in StopVagStm (src/Sound/VagStm.c:429) | taken out with its `else` | rows: StopVagStm | breaks |
| DEBUG_PRINT() in PauseVagStm (src/Sound/VagStm.c:466) | taken out | bytes: #, UpdateVagStmFade, SetVagStmFade; rows: UpdateVagStmFade, SetVagStmFade, PauseVagStm; locals: UpdateVagStmFade; symbols: lacks PauseVagStm | breaks |
| DEBUG_PRINT() in PauseVagStm (src/Sound/VagStm.c:470) | taken out with its `else` | bytes: #, UpdateVagStmFade, SetVagStmFade; rows: UpdateVagStmFade, SetVagStmFade, PauseVagStm; locals: UpdateVagStmFade; symbols: lacks PauseVagStm | breaks |
| DEBUG_PRINT() in PauseVagStm (src/Sound/VagStm.c:479) | taken out with its `else` | bytes: #, UpdateVagStmFade, SetVagStmFade; rows: UpdateVagStmFade, SetVagStmFade, PauseVagStm; locals: UpdateVagStmFade; symbols: lacks PauseVagStm | breaks |
| DEBUG_PRINT() in SetVagMasterVolume (src/Sound/VagStm.c:759) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in PlayBgmVagStm (src/Sound/VagStm.c:845) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in PlayVoiceVagStm (src/Sound/VagStm.c:893) | taken out with its `else` | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in PlayGeneralVagStm (src/Sound/VagStm.c:924) | taken out with its `else` | nothing | TIES |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 0 messages | bytes: Snd.c: SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_LoadSecFromFile, SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_Play3DPoint, SND_VoiceProc; places of locals: Snd.c: SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D, _Proc3D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 1 message | bytes: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_LoadSecFromFile, SND_Init; SndVoice.c: SND_VoiceProc; places of locals: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D, _Proc3D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 2 messages | bytes: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; places of locals: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D, _Proc3D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 3 messages | bytes: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; places of locals: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 5 messages | nothing | TIES |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 6 messages | bytes: SndVoice.c: SND_VoiceOffSeKind; rows: SndVoice.c: SND_VoiceOffSeKind; places of locals: SndVoice.c: SND_VoiceOffSeKind | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 7 messages | bytes: SndVoice.c: SND_VoiceOffSeKind; rows: SndVoice.c: SND_VoiceOffSeKind; places of locals: SndVoice.c: SND_VoiceOffSeKind | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | 8 messages | bytes: SndVoice.c: SND_VoiceOffSeKind; rows: SndVoice.c: SND_VoiceOffSeKind; places of locals: SndVoice.c: SND_VoiceOffSeKind | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | no `if (SND_DEBUG)`, four messages | bytes: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; places of locals: Snd.c: SND_Init; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | no `if (SND_DEBUG)`, no message | bytes: Snd.c: SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_VoiceProc; rows: Snd.c: SND_LoadSecFromFile, SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_Play3DPoint, SND_VoiceProc; places of locals: Snd.c: SND_Init; SndSq.c: SND_SqManageProc, SND_SqRemove; SndVoice.c: SND_VoiceProc; symbols: lacks _Proc2D, _Proc3D | breaks |
| the body of SND_CHECK (src/Sound/Snd.h:73) | a block for the loop | rows: Snd.c: SND_LoadSecFromFileInMemory, SND_LoadSecFromFile; SndVoice.c: _GetBankInfo, SND_Play3DPoint | breaks |
| the initialiser of pMap in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:165) | a statement behind the declarations | bytes: sghKoma_UpdatePos; rows: sghKoma_UpdatePos; places of locals: sghKoma_UpdatePos | breaks |
| the initialiser of paMap_w in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:166) | a statement behind the declarations | nothing | TIES |
| the initialiser of paMap_b in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:167) | a statement behind the declarations | rows: sghKoma_UpdatePos | breaks |
| the initialiser of paPosList in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:168) | a statement behind the declarations | rows: sghKoma_UpdatePos | breaks |
| the initialiser of pPos in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:169) | taken out | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of pPos in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:169) | a statement behind the declarations | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of knum in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:170) | taken out | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of knum in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:170) | a statement behind the declarations | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of knum_c in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:171) | taken out | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of knum_c in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:171) | a statement behind the declarations | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of i in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:172) | taken out | bytes: sghKoma_UpdatePos | breaks |
| the initialiser of i in sghKoma_UpdatePos (src/MiniGame/sgh/sghKoma.c:172) | a statement behind the declarations | nothing | TIES |
| the initialiser of pMap in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:46) | a statement behind the declarations | bytes: sghMarker_SetTgtPos; rows: sghMarker_SetTgtPos; places of locals: sghMarker_SetTgtPos | breaks |
| the initialiser of paPosList in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:47) | a statement behind the declarations | rows: sghMarker_SetTgtPos | breaks |
| the initialiser of pPos in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:48) | taken out | nothing | TIES |
| the initialiser of pPos in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:48) | a statement behind the declarations | nothing | TIES |
| the initialiser of knum in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:49) | taken out | nothing | TIES |
| the initialiser of knum in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:49) | a statement behind the declarations | nothing | TIES |
| the initialiser of h in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:50) | taken out | nothing | TIES |
| the initialiser of h in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:50) | a statement behind the declarations | nothing | TIES |
| the initialiser of d in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:51) | taken out | nothing | TIES |
| the initialiser of d in sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c:51) | a statement behind the declarations | nothing | TIES |
| the initialiser of poslist in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:690) | a statement behind the declarations | bytes: __sghEneThk_GetGoalByAddSai; rows: __sghEneThk_GetGoalByAddSai; order of locals: __sghEneThk_GetGoalByAddSai | breaks |
| the initialiser of i in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:691) | taken out | nothing | TIES |
| the initialiser of i in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:691) | a statement behind the declarations | nothing | TIES |
| the initialiser of cnt in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:692) | taken out | bytes: __sghEneThk_GetGoalByAddSai; rows: __sghEneThk_GetGoalByAddSai; locals: __sghEneThk_GetGoalByAddSai | breaks |
| the initialiser of cnt in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:692) | a statement behind the declarations | nothing | TIES |
| the initialiser of pos in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:693) | taken out | nothing | TIES |
| the initialiser of pos in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:693) | a statement behind the declarations | nothing | TIES |
| the initialiser of player in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:694) | a statement behind the declarations | bytes: __sghEneThk_GetGoalByAddSai; rows: __sghEneThk_GetGoalByAddSai; locals: __sghEneThk_GetGoalByAddSai | breaks |
| the initialiser of pMap in __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c:695) | a statement behind the declarations | nothing | TIES |
| the initialiser of pGlyph in FontFindGlyph (fslib/lib/FsFont.c:384) | a statement behind the declarations | bytes: FontFindGlyph; rows: FontFindGlyph | breaks |
| the initialiser of pBlock in FontFindGlyph (fslib/lib/FsFont.c:385) | a statement behind the declarations | rows: FontFindGlyph | breaks |
| the initialiser of low in FontFindGlyph (fslib/lib/FsFont.c:386) | taken out | bytes: FontFindGlyph | breaks |
| the initialiser of low in FontFindGlyph (fslib/lib/FsFont.c:386) | a statement behind the declarations | nothing | TIES |
| the initialiser of high in FontFindGlyph (fslib/lib/FsFont.c:387) | taken out | nothing | TIES |
| the initialiser of high in FontFindGlyph (fslib/lib/FsFont.c:387) | a statement behind the declarations | nothing | TIES |
| the initialiser of cur in FontFindGlyph (fslib/lib/FsFont.c:388) | taken out | nothing | TIES |
| the initialiser of cur in FontFindGlyph (fslib/lib/FsFont.c:388) | a statement behind the declarations | nothing | TIES |
| the local buf of clearGsMem (src/fslib/fsmpg/disp.c:72) | the parameter in its place | bytes: first at clearGsMem+0x26 | breaks |
| the cursor uiAddr of _TransTexture (src/fslib/fsmmo/MmoFsFontDraw.c:651) | the parameter in its place | bytes: first at _TransTexture+0x2e | breaks |
| the alignment of s_aFadeInfo (src/Sound/SndVoice.c:62) | none | bytes: first at _GetFreeVoice+0x8 | breaks |
| the alignment of s_aFadeInfo (src/Sound/SndVoice.c:62) | 16 | bytes: first at _GetFreeVoice+0x8 | breaks |
| the alignment of s_aFadeInfo (src/Sound/SndVoice.c:62) | 32 | nothing | TIES |
| the alignment of s_aFadeInfo (src/Sound/SndVoice.c:62) | 128 | nothing | TIES |
| the alignment of s_aFadeInfo (src/Sound/SndVoice.c:62) | 256 | bytes: first at _start+0x120 | breaks |
| the conversion of MRX1 in __SFX_ActDefault (src/sfx/PtclMng.c:1586) | taken out | bytes: __SFX_ActDefault; rows: __SFX_ActDefault; order of locals: __SFX_ActDefault | breaks |
| the conversion of MRX1 in __SFX_ActSprite (src/sfx/PtclMng.c:2291) | taken out | bytes: __SFX_ActSprite; rows: __SFX_ActSprite; order of locals: __SFX_ActSprite | breaks |
| the conversion of MRX1 in __SFX_ActConnectedSprite (src/sfx/PtclMng.c:3753) | taken out | bytes: __SFX_ActConnectedSprite; rows: __SFX_ActConnectedSprite; order of locals: __SFX_ActConnectedSprite | breaks |
| the conversion of MRX1 in __SFX_ActAnimSprite (src/sfx/PtclMng.c:4192) | taken out | bytes: __SFX_ActAnimSprite; rows: __SFX_ActAnimSprite; order of locals: __SFX_ActAnimSprite | breaks |
| the conversion of MRX1 in __SFX_ActAnimSprite2 (src/sfx/PtclMng.c:4708) | taken out | bytes: __SFX_ActAnimSprite2; rows: __SFX_ActAnimSprite2; order of locals: __SFX_ActAnimSprite2 | breaks |
| the emptied `switch` of __sghMode_OrderPlayerEnd (src/MiniGame/sgh/sghMode.c:397) | taken out | bytes: __sghMode_OrderPlayerEnd; rows: __sghMode_OrderPlayerEnd | breaks |
| the local buffer of ClearHmdName (src/Hmd.c:194) | a buffer of 19 | types: 1 lost; 1 too many | breaks |
| the local buffer of ClearHmdName (src/Hmd.c:194) | `static` | nothing | TIES |
| the local buffer of ClearHmdName (src/Hmd.c:192) | `__FUNCTION__` in a function whose name has 19 letters | nothing | TIES |
| SND_CHECK in Snd.c (src/Sound/Snd.c) | the 10 sites that nothing but the counter holds alone, together | rows: SND_LoadSecFromFile | breaks |
| SND_CHECK in SndSq.c (src/Sound/SndSq.c) | the 10 sites that nothing but the counter holds alone, together | bytes: SND_SqManageProc, SND_SqRemove; rows: SND_SqManageProc, SND_SqRemove; places of locals: SND_SqManageProc, SND_SqRemove | breaks |
| SND_CHECK in SndVoice.c (src/Sound/SndVoice.c) | the 18 sites that nothing but the counter holds alone, together | counter: 1 equal intervals lost, 0 won; off by 12, as landed 0 | COUNTER ONLY |
| DEBUG_PRINT() in VagStm.c (src/Sound/VagStm.c) | the 8 sites that nothing but the counter holds alone, together | counter: 4 equal intervals lost, 0 won; off by 6, as landed 0 | COUNTER ONLY |
| the initialisers of sghMarker_SetTgtPos (src/MiniGame/sgh/sghMarker.c) | the 4 sites that nothing but the counter holds alone, together | bytes: sghMarker_SetActPossible; rows: sghMarker_SetActPossible; locals: sghMarker_SetActPossible | breaks |
| the initialisers of __sghEneThk_GetGoalByAddSai (src/MiniGame/sgh/sghEneThk.c) | the 2 sites that nothing but the counter holds alone, together | bytes: __sghEneThk_MarkingAfter; rows: __sghEneThk_MarkingAfter; order of locals: __sghEneThk_MarkingAfter; symbols: lacks __sghEneThk_GetGoalByAddSai | breaks |
| the initialisers of FontFindGlyph (fslib/lib/FsFont.c) | the 2 sites that nothing but the counter holds alone, together | bytes: FontDrawChar, FontGetLineSize; rows: FontDrawChar, FontGetLineSize; locals: FontGetLineSize; symbols: lacks FontFindGlyph | breaks |
<!-- /texts -->

Global functions that the image has no symbol of, with `static`:

<!-- linkage -->
64 rows, 0 untested: 64 TIES

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| CheckBoxOutOfSight (src/Camera.c:375) | `static`; nothing in its file calls it | nothing | TIES |
| DrawBoundBox (src/Draw.c:2029) | `static`; nothing in its file calls it | nothing | TIES |
| GetDrawMdlMng (src/Draw.c:2253) | `static`; nothing in its file calls it | nothing | TIES |
| GetScePath (src/File.c:152) | `static`; nothing in its file calls it | nothing | TIES |
| LoadMenuLoop (src/Load.c:484) | `static`; nothing in its file calls it | nothing | TIES |
| GetKeyConfig (src/Main.c:747) | `static`; nothing in its file calls it | nothing | TIES |
| AddMdlPolyNum (src/Model.c:660) | `static`; nothing in its file calls it | nothing | TIES |
| MakeSpritePacket (src/Sprite.c:357) | `static`; nothing in its file calls it | nothing | TIES |
| fssdsynthGetAttackRate (fslib/lib/fslibsdsynth.c:2770) | `static`; nothing in its file calls it | nothing | TIES |
| ResetMemorySize (src/Memory.c:242) | `static`; nothing in its file calls it | nothing | TIES |
| DrawMapEvent (src/Map.c:1161) | `static`; nothing in its file calls it | nothing | TIES |
| GetMapSeHdl (src/Map.c:1570) | `static`; nothing in its file calls it | nothing | TIES |
| fsHit_GetHitPolygonSphere (fslib/lib/fslibhit.c:10) | `static`; nothing in its file calls it | nothing | TIES |
| fsHit_GetHitPolygonCylinder (fslib/lib/fslibhit.c:16) | `static`; nothing in its file calls it | nothing | TIES |
| fsHit_GetHitPolygonYCylinder (fslib/lib/fslibhit.c:22) | `static`; nothing in its file calls it | nothing | TIES |
| fsHit_GetHitPolygonCapsule (fslib/lib/fslibhit.c:28) | `static`; nothing in its file calls it | nothing | TIES |
| fsHit_CallHitFunc (fslib/lib/fslibhit.c:39) | `static`; nothing in its file calls it | nothing | TIES |
| GetHitPoint (fslib/lib/hit_info.c:10) | `static`; nothing in its file calls it | nothing | TIES |
| ClearHmdName (src/Hmd.c:192) | `static`; nothing in its file calls it | nothing | TIES |
| GetAllBindPath (src/Binder.c:263) | `static`; nothing in its file calls it | nothing | TIES |
| AioDread (lib/libaio.c:370) | `static`; nothing in its file calls it | nothing | TIES |
| AioExit (lib/libaio.c:499) | `static`; nothing in its file calls it | nothing | TIES |
| DrawShadowSprite (src/Shadow.c:1672) | `static`; nothing in its file calls it | nothing | TIES |
| ReadSceneMdl (src/Scene.c:241) | `static`; nothing in its file calls it | nothing | TIES |
| DrawShadowVolume (src/ShadowVolume.c:330) | `static`; nothing in its file calls it | nothing | TIES |
| CsMngGetBufType (src/ClothSimulator.c:309) | `static`; nothing in its file calls it | nothing | TIES |
| RhrGetIntPos (src/Rta.c:1282) | `static`; nothing in its file calls it | nothing | TIES |
| FontPrint (src/Font.c:431) | `static`; nothing in its file calls it | nothing | TIES |
| FontGetSize (src/Font.c:518) | `static`; nothing in its file calls it | nothing | TIES |
| UpdateDizzyWorm (src/Dizzy.c:1013) | `static`; nothing in its file calls it | nothing | TIES |
| UpdateSandEffect (src/SandEffect.c:148) | `static`; nothing in its file calls it | nothing | TIES |
| MsgNode_Init (src/Msg.c:48) | `static`; nothing in its file calls it | nothing | TIES |
| KnMsgMng_ReadMsgFile (src/KuonMsg.c:267) | `static`; nothing in its file calls it | nothing | TIES |
| SetModelBlur (src/Filter.c:732) | `static`; nothing in its file calls it | nothing | TIES |
| MakeModelBlurTexture (src/Filter.c:741) | `static`; nothing in its file calls it | nothing | TIES |
| ItemMng_LoadFile_ItemList (src/ItemMng.c:139) | `static`; nothing in its file calls it | nothing | TIES |
| EasyTitle (src/Title.c:3975) | `static`; nothing in its file calls it | nothing | TIES |
| FECard_GetPad (src/FrontEnd/FrontEnd_Card.c:155) | `static`; nothing in its file calls it | nothing | TIES |
| PlayMorph (src/Miz.c:77) | `static`; nothing in its file calls it | nothing | TIES |
| SetCircleTexture (src/TexEffect.c:216) | `static`; nothing in its file calls it | nothing | TIES |
| SND_QuitReverb (src/Sound/SndReverb.c:482) | `static`; nothing in its file calls it | nothing | TIES |
| TestVagStm (src/Sound/VagStm.c:1088) | `static`; nothing in its file calls it | nothing | TIES |
| SFX_SetMsg (src/sfx/Sfx.c:692) | `static`; nothing in its file calls it | nothing | TIES |
| SfxCalc_MakeMatrixFromDir_LEGACY (src/sfx/SfxCommon.c:831) | `static`; nothing in its file calls it | nothing | TIES |
| SfxDebug_TmrGraph_GetSum (src/sfx/SfxDebug_TmrGraph.c:116) | `static`; nothing in its file calls it | nothing | TIES |
| SfxDraw_SetVertex5 (src/sfx/SfxDraw.c:1896) | `static`; nothing in its file calls it | nothing | TIES |
| SfxMdl_GetTexScroll (src/sfx/SfxModel.c:322) | `static` | nothing | TIES |
| GetPacketBuf (src/menu/menu_util.c:2698) | `static`; nothing in its file calls it | nothing | TIES |
| Menu_SettingRestore (src/menu/menu_util.c:4823) | `static` | nothing | TIES |
| IsDmyFunc (src/menu/menu_util.c:6289) | `static`; nothing in its file calls it | nothing | TIES |
| Menu_GetDialogResult (src/menu/menu_util.c:7079) | `static` | nothing | TIES |
| Menu_ResetDialog (src/menu/menu_util.c:7083) | `static` | nothing | TIES |
| Menu_IsDialogUse (src/menu/menu_util.c:7088) | `static` | nothing | TIES |
| Menu_SetDialogMsgStr (src/menu/menu_util.c:7197) | `static` | nothing | TIES |
| MenuCtrlMng_GetTexList (src/menu/MenuCtrl.c:1200) | `static`; nothing in its file calls it | nothing | TIES |
| MenuItemMng_GetPacketBuf (src/menu/MenuItem.c:1361) | `static`; nothing in its file calls it | nothing | TIES |
| MGFontPrintXY (src/MiniGame/MGFont.c:45) | `static`; nothing in its file calls it | nothing | TIES |
| MGSGHMenuChoise (src/MiniGame/TMKSpriteInit.c:4426) | `static`; nothing in its file calls it | nothing | TIES |
| Menu_TD_SetPos (src/menu/MenuTD.c:216) | `static`; nothing in its file calls it | nothing | TIES |
| MmoFsFontSetColor (src/fslib/fsmmo/MmoFsFont.c:214) | `static` | nothing | TIES |
| MmoFsFontSetScale (src/fslib/fsmmo/MmoFsFont.c:232) | `static` | nothing | TIES |
| MmoFsFontGetLineHeight (src/fslib/fsmmo/MmoFsFont.c:266) | `static`; nothing in its file calls it | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | `static`; nothing in its file calls it | nothing | TIES |
| MmoFsFontReplaceText (src/fslib/fsmmo/MmoFsFont.c:589) | `static`; nothing in its file calls it | nothing | TIES |
<!-- /linkage -->

Functions that nothing calls and the image lacks, taken out whole and then one
statement or local at a time. Only the rows that do not break a witness are
listed; the count is of all.

<!-- removed -->
170 rows, 0 untested: 147 breaks, 19 TIES, 4 COUNTER ONLY

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| LoadMenuLoop (src/Load.c:484) | without LoadMenuIndex = 0; | nothing | TIES |
| LoadMenuLoop (src/Load.c:484) | without LoadDefaultCamera[0] = 0; | nothing | TIES |
| SetSurroundVolume (fslib/lib/fslibsdsynth.c:3918) | without SinFunc = _Sinf511; | nothing | TIES |
| SetSurroundVolume (fslib/lib/fslibsdsynth.c:3918) | without else { *Vol_l = n_velo * CosFunc(-n_pan) / 127; *Vol_r = -n_ | counter: 0 equal intervals lost, 0 won; off by 473, as landed 469 | COUNTER ONLY |
| GetAllBindPath (src/Binder.c:263) | taken out | counter: 1 equal intervals lost, 0 won; off by 180, as landed 100 | COUNTER ONLY |
| UpdateSandEffect (src/SandEffect.c:148) | without SandClutBuf[0] = 0; | nothing | TIES |
| ItemMng_LoadFile_ItemList (src/ItemMng.c:139) | without s_pBuff_ItemList = NULL; | nothing | TIES |
| PlayMorph (src/Miz.c:77) | without MorphMng[0].Frame = 0.0f; | nothing | TIES |
| SetState (src/sfx/SfxMng.c:511) | taken out | counter: 0 equal intervals lost, 0 won; off by 1297, as landed 1282 | COUNTER ONLY |
| MG2PMode2PDiceThrowPlayer2 (src/MiniGame/GameFunc.c:2401) | without pDie | counter: 0 equal intervals lost, 0 won; off by 413, as landed 412 | COUNTER ONLY |
| MmoFsFontGetLineHeight (src/fslib/fsmmo/MmoFsFont.c:266) | taken out | nothing | TIES |
| MmoFsFontGetLineHeight (src/fslib/fsmmo/MmoFsFont.c:266) | without *pHeight = sCurrentP->pCCM->fontHeight * sCurrentP->scaleY[1 | nothing | TIES |
| MmoFsFontGetLineHeight (src/fslib/fsmmo/MmoFsFont.c:266) | without return FSFONT_OK; | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | taken out | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without tmp | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without lineWidth | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without dummy | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without height | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without args | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without ret | nothing | TIES |
| MmoFsFontDrawTextInRect (src/fslib/fsmmo/MmoFsFont.c:500) | without BeginText(); | nothing | TIES |
| MmoFsFontReplaceText (src/fslib/fsmmo/MmoFsFont.c:589) | taken out | nothing | TIES |
| MmoFsFontReplaceText (src/fslib/fsmmo/MmoFsFont.c:589) | without args | nothing | TIES |
<!-- /removed -->

The places of the helpers of five files: each helper put at every other place
between two functions that has the free lines.

<!-- places -->
25 rows, 0 untested: 16 TIES, 9 COUNTER ONLY

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| ClearDss (src/Dss.c) | 1 places with room | 1 equal: behind DssPlayDmg | TIES |
| GetFreeDss (src/Dss.c) | 1 places with room | 1 equal: behind DssPlayDmg | TIES |
| EneTimerProc (src/Ene.c) | 1 places with room | 1 break the counter alone | COUNTER ONLY |
| EnePadProc (src/Ene.c) | 2 places with room | 2 break the counter alone | COUNTER ONLY |
| GetFreeEneSave (src/Ene.c) | 2 places with room | 1 equal: behind EnePadProc; 1 break the counter alone | TIES |
| EnePullInProc (src/Ene.c) | 1 places with room | 1 break the counter alone | COUNTER ONLY |
| MakeOffsetZMatrix (src/DrawOT.c) | 1 places with room | 1 equal: behind GetFreeDrawOT | TIES |
| CheckMirrorModel (src/DrawOT.c) | 1 places with room | 1 equal: behind GetFreeDrawOT | TIES |
| _GetAnimTime (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetAnimNumH (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetAnimNumV (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetAnimH (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetTexW (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetTexH (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 18 break the counter alone | TIES |
| _GetButtonTex (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 8 break the counter alone; 10 break more | TIES |
| _GetEne (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 2 equal: behind _GetMaxHp, behind FECard_Enable_Draw; 14 break the counter alone; 4 break more | TIES |
| _GetMaxHp (src/FrontEnd/FrontEnd_Card.c) | 10 places with room | 1 equal: behind FECard_Enable_Draw; 9 break the counter alone | TIES |
| _GetEquipCard (src/FrontEnd/FrontEnd_Card.c) | 4 places with room | 4 break the counter alone | COUNTER ONLY |
| _GetCardTex (src/FrontEnd/FrontEnd_Card.c) | 3 places with room | 3 break the counter alone | COUNTER ONLY |
| _GetEquipCardTex (src/FrontEnd/FrontEnd_Card.c) | 20 places with room | 20 break the counter alone | COUNTER ONLY |
| _GetEquipButton (src/FrontEnd/FrontEnd_Card.c) | 10 places with room | 2 break the counter alone; 8 break more | COUNTER ONLY |
| Rand01 (src/sfx/SfxBugs.c) | 4 places with room | 4 break the counter alone | COUNTER ONLY |
| MakeMatrixFromPYRPos (src/sfx/SfxBugs.c) | 4 places with room | 4 break the counter alone | COUNTER ONLY |
| PtnToAngle (src/sfx/SfxBugs.c) | 4 places with room | 1 equal: behind _InitMng; 3 break the counter alone | TIES |
| RandScale (src/sfx/SfxBugs.c) | 4 places with room | 1 equal: behind _InitMng; 3 break the counter alone | TIES |
<!-- /places -->

Helpers that the image has no copy of, each as a macro where it is called. Only
the rows that do not break a witness are listed; the count is of all.

<!-- helpers -->
638 rows, 0 untested: 499 breaks, 69 COUNTER ONLY, 36 TIES, 34 no macro

| Item | Test | What differs | Verdict |
| --- | --- | --- | --- |
| SetMorphTarget (src/Anim.c:221) | a macro | compile: not a struct/union/class | no macro |
| FixToFloat (src/Model.c:1026) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 124, as landed 88 | COUNTER ONLY |
| GetFrameSize (src/Vram.c:68) | a macro | compile: no three free lines ahead of its first call | no macro |
| BindEeToIopRpc (fslib/lib/fslibsd.c:212) | a macro | nothing | TIES |
| CheckMyControl (src/My.c:1155) | a macro | counter: 0 equal intervals lost, 0 won; off by 101, as landed 100 | COUNTER ONLY |
| SetMyStairsAnim (src/MyAct.c:1481) | a macro | nothing | TIES |
| SetMyStairsAnim (src/MyAct.c:1481) | a macro with a local for each argument | nothing | TIES |
| SetMyMoveParam (src/MyThk.c:388) | a macro | counter: 0 equal intervals lost, 0 won; off by 98, as landed 87 | COUNTER ONLY |
| SetMyMoveParam (src/MyThk.c:388) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 98, as landed 87 | COUNTER ONLY |
| ClearDss (src/Dss.c:35) | a macro | nothing | TIES |
| ClearDss (src/Dss.c:35) | a macro with a local for each argument | nothing | TIES |
| CheckCylinderHit (src/Damage.c:162) | a macro | compile: object 'r_m' redefined | no macro |
| CheckCylinderHit (src/Damage.c:162) | a macro with a local for each argument | compile: object 'r_m' redefined | no macro |
| EneTimerProc (src/Ene.c:576) | a macro | nothing | TIES |
| EneTimerProc (src/Ene.c:576) | a macro with a local for each argument | nothing | TIES |
| EnePadProc (src/Ene.c:892) | a macro | counter: 0 equal intervals lost, 0 won; off by 19, as landed 15 | COUNTER ONLY |
| EnePadProc (src/Ene.c:892) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 19, as landed 15 | COUNTER ONLY |
| EnePullInProc (src/Ene.c:1136) | a macro | nothing | TIES |
| EnePullInProc (src/Ene.c:1136) | a macro with a local for each argument | nothing | TIES |
| CheckClothStop (src/ClothSimulator.c:9) | a macro | nothing | TIES |
| RtaMngReadBnd (src/Rta.c:63) | a macro | counter: 0 equal intervals lost, 0 won; off by 168, as landed 169 | COUNTER ONLY |
| IsScript (fslib/lib/fslibscr.c:118) | a macro | nothing | TIES |
| ReplaceText (fslib/lib/FsFont.c:66) | a macro | compile: illegal implicit conversion from 'unsigned short[512]' to | no macro |
| BeginText (fslib/lib/FsFont.c:84) | a macro | nothing | TIES |
| IsHex (fslib/lib/FsFont.c:118) | a macro | nothing | TIES |
| IsHex (fslib/lib/FsFont.c:118) | a macro with a local for each argument | nothing | TIES |
| SetRubyScale (fslib/lib/FsFont.c:616) | a macro with a local for each argument | nothing | TIES |
| _SetGifTag (fslib/lib/FsFontDraw.c:609) | a macro | compile: pointer/array required | no macro |
| _ConvY (fslib/lib/FsFontDraw.c:639) | a macro | nothing | TIES |
| IsMBTrail (src/Msg.c:174) | a macro | counter: 0 equal intervals lost, 0 won; off by 95, as landed 88 | COUNTER ONLY |
| IsMBTrail (src/Msg.c:174) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 98, as landed 88 | COUNTER ONLY |
| KnMsgMng_Free (src/KuonMsg.c:164) | a macro | nothing | TIES |
| KnMsgMng_Delete (src/KuonMsg.c:171) | a macro | nothing | TIES |
| ListMng_Free (src/List.c:119) | a macro | counter: 0 equal intervals lost, 0 won; off by 83, as landed 77 | COUNTER ONLY |
| ListMng_Free (src/List.c:119) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 81, as landed 77 | COUNTER ONLY |
| ListMng_ExchangeNode (src/List.c:428) | a macro | counter: 0 equal intervals lost, 0 won; off by 99, as landed 77 | COUNTER ONLY |
| ListMng_ExchangeNode (src/List.c:428) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 96, as landed 77 | COUNTER ONLY |
| SetDarkFilterOn (src/Filter.c:750) | a macro | counter: 0 equal intervals lost, 0 won; off by 102, as landed 103 | COUNTER ONLY |
| SetDarkFilterOff (src/Filter.c:757) | a macro | counter: 0 equal intervals lost, 0 won; off by 106, as landed 103 | COUNTER ONLY |
| SetTVSwitch (src/Filter.c:2699) | a macro | counter: 1 equal intervals lost, 0 won; off by 106, as landed 103 | COUNTER ONLY |
| SetTVNoise (src/Filter.c:2709) | a macro | counter: 1 equal intervals lost, 0 won; off by 106, as landed 103 | COUNTER ONLY |
| SetTVFlash (src/Filter.c:2717) | a macro | counter: 1 equal intervals lost, 0 won; off by 106, as landed 103 | COUNTER ONLY |
| CountUpIconFlick (src/msg_util.c:165) | a macro | counter: 0 equal intervals lost, 0 won; off by 4, as landed 1 | COUNTER ONLY |
| _IsItem (src/ItemMng.c:86) | a macro with a local for each argument | nothing | TIES |
| _IsHeartItem (src/ItemMng.c:93) | a macro | counter: 0 equal intervals lost, 0 won; off by 91, as landed 95 | COUNTER ONLY |
| _InitItemData (src/ItemMng.c:759) | a macro | compile: a preprocessor line in the body | no macro |
| CheckDecide (src/Title.c:3952) | a macro | counter: 0 equal intervals lost, 0 won; off by 222, as landed 214 | COUNTER ONLY |
| CheckCancel (src/Title.c:3957) | a macro | counter: 0 equal intervals lost, 0 won; off by 222, as landed 214 | COUNTER ONLY |
| CheckStart (src/Title.c:3962) | a macro | counter: 0 equal intervals lost, 0 won; off by 222, as landed 214 | COUNTER ONLY |
| _GetAnimTime (src/FrontEnd/FrontEnd_Card.c:105) | a macro with a local for each argument | counter: 2 equal intervals lost, 0 won; off by 7, as landed 13 | COUNTER ONLY |
| _GetCardTex (src/FrontEnd/FrontEnd_Card.c:398) | a macro with a local for each argument | counter: 2 equal intervals lost, 0 won; off by 14, as landed 13 | COUNTER ONLY |
| _GetEquipCardTex (src/FrontEnd/FrontEnd_Card.c:411) | a macro | counter: 2 equal intervals lost, 0 won; off by 26, as landed 13 | COUNTER ONLY |
| _GetEquipCardTex (src/FrontEnd/FrontEnd_Card.c:411) | a macro with a local for each argument | counter: 2 equal intervals lost, 0 won; off by 28, as landed 13 | COUNTER ONLY |
| SetHairScale (src/P004Thk.c:98) | a macro | nothing | TIES |
| SetHairScale (src/P004Thk.c:98) | a macro with a local for each argument | nothing | TIES |
| LoadMovieMessage (src/Movie.c:75) | a macro | counter: 0 equal intervals lost, 0 won; off by 35, as landed 35 | COUNTER ONLY |
| LoadMovieMessage (src/Movie.c:75) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 34, as landed 35 | COUNTER ONLY |
| ClearMovieMessage (src/Movie.c:103) | a macro | counter: 0 equal intervals lost, 0 won; off by 32, as landed 35 | COUNTER ONLY |
| StartMovie (src/Movie.c:217) | a macro | counter: 0 equal intervals lost, 0 won; off by 42, as landed 35 | COUNTER ONLY |
| SetWaterSurface (src/Mirror.c:535) | a macro | nothing | TIES |
| SetWaterSurface (src/Mirror.c:535) | a macro with a local for each argument | nothing | TIES |
| _ExecReverb (src/Sound/SndReverb.c:269) | a macro | nothing | TIES |
| _ExecReverb (src/Sound/SndReverb.c:269) | a macro with a local for each argument | nothing | TIES |
| _RemoveReverb (src/Sound/SndReverb.c:275) | a macro | nothing | TIES |
| _RemoveReverb (src/Sound/SndReverb.c:275) | a macro with a local for each argument | nothing | TIES |
| _GetBankParam (src/Sound/SndVoice.c:884) | a macro | nothing | TIES |
| _GetBankParam (src/Sound/SndVoice.c:884) | a macro with a local for each argument | nothing | TIES |
| RandSpread (src/sfx/PtclMng.c:302) | a macro | counter: 0 equal intervals lost, 0 won; off by 420, as landed 332 | COUNTER ONLY |
| RandSpread (src/sfx/PtclMng.c:302) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 376, as landed 332 | COUNTER ONLY |
| RAND_RANGE (src/sfx/PtclMng.c:308) | a macro | counter: 0 equal intervals lost, 0 won; off by 372, as landed 332 | COUNTER ONLY |
| IntoAngle (src/sfx/PtclMng.c:333) | a macro | compile: no three free lines ahead of its first call | no macro |
| FreePtcl (src/sfx/PtclMng.c:589) | a macro | counter: 0 equal intervals lost, 0 won; off by 334, as landed 332 | COUNTER ONLY |
| FreePtcl (src/sfx/PtclMng.c:589) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 321, as landed 332 | COUNTER ONLY |
| MakeHandle (src/sfx/PtclMng.c:1056) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 342, as landed 332 | COUNTER ONLY |
| IsDrawable (src/sfx/PtclMng.c:1302) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 340, as landed 332 | COUNTER ONLY |
| MakeMatrixScale (src/sfx/PtclMng.c:1308) | a macro | counter: 0 equal intervals lost, 0 won; off by 346, as landed 332 | COUNTER ONLY |
| CutToUV (src/sfx/PtclMng.c:1317) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 342, as landed 332 | COUNTER ONLY |
| IsProg96To100 (src/sfx/PtclMng.c:1778) | a macro | counter: 0 equal intervals lost, 0 won; off by 346, as landed 332 | COUNTER ONLY |
| IsProgInFog (src/sfx/PtclMng.c:1788) | a macro | counter: 0 equal intervals lost, 0 won; off by 353, as landed 332 | COUNTER ONLY |
| MakeMatrixPYR (src/sfx/PtclMng.c:6175) | a macro | compile: ')' expected | no macro |
| MakeMatrixPYR (src/sfx/PtclMng.c:6175) | a macro with a local for each argument | compile: ')' expected | no macro |
| MakeMatrixPYRT (src/sfx/PtclMng.c:6181) | a macro | compile: ')' expected | no macro |
| MakeMatrixPYRT (src/sfx/PtclMng.c:6181) | a macro with a local for each argument | compile: ')' expected | no macro |
| HitCheckLine (src/sfx/SfxCommon.c:513) | a macro | compile: pointer/array required | no macro |
| SetPolarPos (src/sfx/SfxCommon.c:1262) | a macro | nothing | TIES |
| IntoAngle_PI (src/sfx/SfxDraw.c:699) | a macro | counter: 0 equal intervals lost, 0 won; off by 475, as landed 470 | COUNTER ONLY |
| IntoAngle_PI (src/sfx/SfxDraw.c:699) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 475, as landed 470 | COUNTER ONLY |
| Clamp (src/sfx/SfxDraw.c:711) | a macro | counter: 0 equal intervals lost, 0 won; off by 474, as landed 470 | COUNTER ONLY |
| Clamp (src/sfx/SfxDraw.c:711) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 471, as landed 470 | COUNTER ONLY |
| CalcFog (src/sfx/SfxDraw.c:724) | a macro | compile: identifier 'Clamp(...)' redeclared | no macro |
| CalcFog (src/sfx/SfxDraw.c:724) | a macro with a local for each argument | compile: identifier 'Clamp(...)' redeclared | no macro |
| GetState (src/sfx/SfxMng.c:228) | a macro | counter: 0 equal intervals lost, 0 won; off by 1290, as landed 1282 | COUNTER ONLY |
| GetState (src/sfx/SfxMng.c:228) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1287, as landed 1282 | COUNTER ONLY |
| MakeHandle (src/sfx/SfxMng.c:232) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1287, as landed 1282 | COUNTER ONLY |
| CheckHandle (src/sfx/SfxMng.c:242) | a macro | nothing | TIES |
| Rand01 (src/sfx/SfxMng.c:246) | a macro | compile: no free line ahead of its first call | no macro |
| IntoAngle (src/sfx/SfxMng.c:254) | a macro | compile: no free line ahead of its first call | no macro |
| GetCharCenter (src/sfx/SfxMng.c:260) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1288, as landed 1282 | COUNTER ONLY |
| IsActive (src/sfx/SfxMng.c:289) | a macro | counter: 0 equal intervals lost, 0 won; off by 1284, as landed 1282 | COUNTER ONLY |
| IsActive (src/sfx/SfxMng.c:289) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1281, as landed 1282 | COUNTER ONLY |
| FreeSfx (src/sfx/SfxMng.c:541) | a macro | counter: 0 equal intervals lost, 0 won; off by 1302, as landed 1282 | COUNTER ONLY |
| FreeSfx (src/sfx/SfxMng.c:541) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1301, as landed 1282 | COUNTER ONLY |
| MatrixFree (src/sfx/SfxMng.c:595) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1322, as landed 1282 | COUNTER ONLY |
| StateOf (src/sfx/SfxMng.c:1544) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1305, as landed 1282 | COUNTER ONLY |
| IsHitGround (src/sfx/SfxMng.c:2803) | a macro | counter: 0 equal intervals lost, 0 won; off by 1298, as landed 1282 | COUNTER ONLY |
| IsPlay (src/sfx/SfxMng.c:3313) | a macro | counter: 0 equal intervals lost, 0 won; off by 1296, as landed 1282 | COUNTER ONLY |
| IsPlay (src/sfx/SfxMng.c:3313) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 1294, as landed 1282 | COUNTER ONLY |
| GetMdlMngIdx (src/sfx/SfxModel.c:19) | a macro | nothing | TIES |
| GetMdlMngIdx (src/sfx/SfxModel.c:19) | a macro with a local for each argument | nothing | TIES |
| KnMenuMng_Delete (src/menu/KuonMenu.c:163) | a macro | nothing | TIES |
| KnMenuMng_Store (src/menu/KuonMenu.c:729) | a macro | compile: identifier 'KnMenuMng_SetPadRepeat(...)' redeclared | no macro |
| KnMenuMng_Restore (src/menu/KuonMenu.c:748) | a macro | counter: 0 equal intervals lost, 0 won; off by 7, as landed 3 | COUNTER ONLY |
| KnMenuMng_SetCallMenu (src/menu/KuonMenu.c:779) | a macro | compile: identifier 'KnMenuMng_SetCallFade(...)' redeclared | no macro |
| KnMenuMng_SetCallMenu (src/menu/KuonMenu.c:779) | a macro with a local for each argument | compile: identifier 'KnMenuMng_SetCallFade(...)' redeclared | no macro |
| MenuCtrl_GetCalA (src/menu/KuonMenu.c:828) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 9, as landed 3 | COUNTER ONLY |
| KnMenuMng_EndSound (src/menu/KuonMenu.c:944) | a macro | counter: 0 equal intervals lost, 0 won; off by 19, as landed 3 | COUNTER ONLY |
| KnMenuMng_EndSound (src/menu/KuonMenu.c:944) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 19, as landed 3 | COUNTER ONLY |
| SetCtrlStateOrder (src/menu/Menu.c:148) | a macro with a local for each argument | counter: 1 equal intervals lost, 0 won; off by 1, as landed 0 | COUNTER ONLY |
| Menu_MemocaCheckStart (src/menu/menu_util.c:2663) | a macro | counter: 0 equal intervals lost, 0 won; off by 893, as landed 886 | COUNTER ONLY |
| Menu_MemocaCheckStart (src/menu/menu_util.c:2663) | a macro with a local for each argument | counter: 0 equal intervals lost, 0 won; off by 877, as landed 886 | COUNTER ONLY |
| Menu_SetMemocaPortState (src/menu/menu_util.c:2674) | a macro | counter: 0 equal intervals lost, 0 won; off by 904, as landed 886 | COUNTER ONLY |
| Menu_SettingRestore (src/menu/menu_util.c:4823) | a macro | compile: undefined identifier 'stg_str_key' | no macro |
| Menu_GetDialogResult (src/menu/menu_util.c:7079) | a macro | compile: undefined identifier 's_aDialogResult' | no macro |
| Menu_GetDialogResult (src/menu/menu_util.c:7079) | a macro with a local for each argument | compile: undefined identifier 's_aDialogResult' | no macro |
| Menu_ResetDialog (src/menu/menu_util.c:7083) | a macro | compile: undefined identifier 's_now_dialog_id' | no macro |
| Menu_ResetDialog (src/menu/menu_util.c:7083) | a macro with a local for each argument | compile: undefined identifier 's_now_dialog_id' | no macro |
| Menu_IsDialogUse (src/menu/menu_util.c:7088) | a macro | compile: undefined identifier 's_DialogUseCounter' | no macro |
| Menu_SetDialogMsgStr (src/menu/menu_util.c:7197) | a macro | compile: undefined identifier 's_now_dialog_id' | no macro |
| Menu_SetDialogMsgStr (src/menu/menu_util.c:7197) | a macro with a local for each argument | compile: undefined identifier 's_now_dialog_id' | no macro |
| MakeMatrixFromPYRPos (src/sfx/SfxBugs.c:323) | a macro | compile: ')' expected | no macro |
| MakeMatrixFromPYRPos (src/sfx/SfxBugs.c:323) | a macro with a local for each argument | compile: ')' expected | no macro |
| PtnToAngle (src/sfx/SfxBugs.c:428) | a macro | counter: 1 equal intervals lost, 0 won; off by 7, as landed 0 | COUNTER ONLY |
| PtnToAngle (src/sfx/SfxBugs.c:428) | a macro with a local for each argument | counter: 1 equal intervals lost, 0 won; off by 7, as landed 0 | COUNTER ONLY |
| __sghEneThk_Marking (src/MiniGame/sgh/sghEneThk.c:1289) | a macro | compile: no three free lines ahead of its first call | no macro |
| __sghMap_MainMapInit (src/MiniGame/sgh/sghMap.c:216) | a macro | compile: a preprocessor line in the body | no macro |
| DeleteList (src/menu/MenuTD.c:130) | a macro | nothing | TIES |
| DeleteList (src/menu/MenuTD.c:130) | a macro with a local for each argument | nothing | TIES |
| VecToRgba (src/sfx/SfxScriptIF.c:12) | a macro | compile: ')' expected | no macro |
| VecToRgba (src/sfx/SfxScriptIF.c:12) | a macro with a local for each argument | compile: ')' expected | no macro |
<!-- /helpers -->
