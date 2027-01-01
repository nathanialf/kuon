# What `jpn` differs from `aug2` in

The Japanese retail ELF (2004-02-13) against the preview build (2004-08-02),
both built from the sources of `main`. Sources: the functions of
the two builds compared by their link maps with relocated fields masked, and the
`VERSION_JPN` blocks of the files named. `jpn` is the oldest of the five
(`docs/TARGETS.md`, "In order of time"): most of it is what the developer had
not added yet. Where it has `kor`'s text, one block names both.

Of `aug2`'s functions 20 are not in `jpn`: the ten `MI_*_LangType`,
`ChangeLanguageSound`, `RestartMapSe`, `FsFontSetMaxChar`, `InitSaveEvent`,
`RtaMngInitialize`, `MsgMng_Initialize`, `FontPrintInRect`, `MGTopMenuText`, and
`GetMdlObjWMat` and `GetDist_`, which `jpn` has as static functions of `Rta.c`
(`GetDist_` of `KnMenuWind.c` too). Five are in `jpn` only: `vsnprintf` and
`vsnprintf_r` of Sony's libc, and `LoadMovieMessage`, `SetMovieMessageMovie` and
`ClearMovieMessage` (`Movie.c`), which `aug2` expands. 281 others have other
instructions: 52 of `MGPad.c`, 41 of `GameFunc.c`, 30 each of `menu_util.c` and
`TMKSpriteInit.c`, 12 of `sghMsg.c`, 10 of `sghPad.c`, 9 of `Title.c`, 8 of
`Msg.c`, 5 or fewer in each other file.

## `RhrCheckHit`

On the disc `RhrCheckHit` (`Rta.c`, 0x169940) calls `GetMdlObjWMat` and `GetDist_`,
which the file's other functions have expanded. Its 668 bytes are `aug2`'s but for
addresses. The shared text gives both: its helper `RhrCheckHitParam` has the
keyword `inline` (`docs/INLINE_PROOF.md`, case F).

## Text of one and two byte characters

`aug2`'s messages are arrays of 16-bit characters; `jpn`'s are Shift JIS strings
of `char`. So `_MSG_DATA_ST`, the message manager's three string pointers and its
selection list are `char *` (`Msg.h`), a message is copied by `strcpy`
(`msg_util.h`, `MenuTD.c`), `Msg.c` has a test for the lead byte, and numbers and
names are put in by `sprintf` and `vsnprintf` where `aug2` calls
`FsFontReplaceText` (`MGFont.c`, `FrontEnd_Card.c`). The files are
`msg\*.fmg`, 15 for 19 (`KuonMsg.c`), and `font/Font.ccm` (`Font.c`). An item's
name comes from the item list and not from a message (`ItemMng.c`).

`GameFunc.c` and `sghMsg.c` have the mini game's messages in the program
(`MGMsg.h`); `aug2` looks them up by number (`MGInit.c`, `MiniGame.c`). As in
`kor`, a message that appears letter by letter is cut at the counter
(`Msg.c`, `FsFont.c`).

## One record: the pad's bits

`PADBIT` (`Pad.h`) has the pad's own order, as in `kor`: circle decides, cross
cancels. It changes the functions of `MGPad.c`, `sghPad.c` and others that have
no block of their own.

## The voice language

Absent as in `kor` (`docs/kor/DIFFERENCES.md`): the menu's row, the two functions
of `Sec.c`, the two bytes of `GAME_ST` and the English file names.

## The menus and the title

- `Title.c`: `TexPosInfo` has 99 rows for 119, `TitleMessageInfo` 63 for 65;
  the title's difficulty and chapter pictures and its two logos differ.
- `TMKSpriteInit.c`: 82 sprites for 108 and 30 textures for 33
  (`MiniGame.h`); each function's table has another length.
- `menu_util.c`: the item list, the memory card's dialogs and the help lines.
  In two dialogs of `MI_Get_Memoca` message 100498 follows either branch, and
  `MI_Evrfrm_Load` sets `s_fixed_end_state` for `s_memoca_decide_state`.
- `MenuItem.c`, `MenuTD.c`: text is drawn by the font library itself, in a record
  of four floats.

## The rest

- `File.c`: no kind for a message file, so every kind behind it is one less
  (`FileType.h`); `ReadFile` (`util.c`) has no parameter for the kind.
- `Movie.c`: one message file, the staff roll's, read by `main` for the third
  character's film; the film names are arrays of 128.
- `TmpMenuMng_Init`, `MsgMng_Init`, `RtaMngInit`: the first call clears what
  `aug2`'s `*_Initialize` clear.
- `Rta.c`: `GetDist_` takes `const float *`, which the order of the loads in
  `RtaMngUpdate_CalcRta` shows.
- `PtclMng.c`: the extra data is taken from the effect once, not from each
  particle.
- `Event0034.c`, `P027Thk.c`, `MyThk.c`, `Pad.c`, `Map.c`: a case or a test
  added or moved later.
- `SetAllBindInfo` (`Binder.c`): room for 2240 files for 3200, as in `kor`.
- The save's name is `BISLPS-25329-KUON` (`MemoryCard.c`).

## The VU1 program

`Seimei/vu1/MC_MultiBase.vsm` is two quadwords longer in `jpn`: a primitive list
is sent to the GS first only when bit 0 of its header's word is set. The other
programs are the same.

## Data

Of the 60 content tables of `config/data.aug2.txt` five have other values:
`IconSys` (`MemoryCard.c`), `szTexFileName` (`MGLoad.c`), `MGInitTexInfo.a_table`
(`MGInit.c`, 82 rows), `TexPosInfo` and `TitleMessageInfo` (`Title.c`, 99 and 63
rows). They are read from the user's ELF at build time like the others
(`config/data.jpn.txt`, the last three by their address). The title cursor's
small table, `CursorInfo` (`Title.c`), has places of its own and is typed, as in every
target.

## The file

The link has another order of the game's files (`config/link_order.jpn.txt`), and
the command file's stack and heap size are -1, where the others have numbers
(`config/link.jpn.lcf`; the four words of `crt0`). The files were compiled in the
other targets' order nevertheless (`compiled_in_order_of` in
`tools/kuon_version.py`).
