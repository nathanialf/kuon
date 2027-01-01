# What `kor` differs from `aug2` in

The Korean retail ELF (2004-04-16) against the preview build (2004-08-02), both
built from the sources of `main`. Sources: `tools/build.sh gate-all`, the
functions of the two rebuilt ELFs compared by their link maps with relocated
fields masked as `tools/relay_symbols.py` masks them, and the `VERSION_KOR`
blocks of the files named. `kor` is the older of the two (`docs/TARGETS.md`,
"In order of time"), so most of it is what the developer had not added yet.

Of `aug2`'s named functions 13 are not in `kor`: the ten `MI_*_LangType`,
`ChangeLanguageSound`, `RestartMapSe` and `FsFontSetMaxChar`. 109 others have
other instructions, 60 of them for the bit order of one record. The masked
comparison does not see an address or a constant loaded in halves, so functions
that differ only in such a one are named apart. No block names `usa` too: where
`usa` has another text than `aug2`, `kor` has `aug2`'s.

## One record: the pad's bits

`PADBIT` (`Pad.h`) has `Rright` before `Rdown` in `kor`, the order of the pad's
own bits (0x2000 circle, 0x4000 cross), and the other way round in `aug2`. So
circle decides and cross cancels in `kor`. Three functions of `Title.c` and
`GetAnalogPad` (`Pad.c`) have the bits as masks and change with it. The
functions that use the record have no block for it.

Functions of equal size that change by this alone: `MGPad.c` 32, `sghPad.c` 10,
`MyAct.c` 4, `Riddle.c` 3, `Peep.c` 2, and one each in `MyThk.c`, `My.c`,
`Ene.c`, `Map.c`, `MenuTD.c`, `Dizzy.c`, `fslibpa2.c`; `GetKeyState` and
`MI_Evrfrm_MapTex` (`menu_util.c`), and most of `TitleControl`.

## The voice language

`aug2` lets the player choose Japanese or English voices; `kor` has the
Japanese ones only. Absent in `kor`:

- the ten `MI_*_LangType`, their row of the menu's function table, the static
  `stg_str_lang` and case 72 of `MI_Evrfrm_HelpStr` (`menu/menu_util.c`);
- `ChangeLanguageSound` and `RestartMapSe` (`Sound/Sec.c`) and their call when
  the settings menu closes (`Memu_CtrlFunc`);
- `VoiceLanguage` and `LastLanguage` of `GAME_ST` (`Main.h`, 44 bytes for 48)
  and `VoiceLanguage` of `SAVE_SYSTEM` (`MemoryCard.h`, same size), and the
  statements that set them in `Main.c`, `Game.c` and `MemoryCard.c`;
- the English file names in `Sound/Sec.c`, `Sound/VagStm.c` and `Movie.c`.

| function | file | `aug2` | `kor` |
|---|---|---:|---:|
| `SetKuonMovie` | `Movie.c` | 1316 | 844 |
| `SND_SecLoadPlayer`, `SND_SecLoadMap`, `SND_SecLoadSpirit` | `Sound/Sec.c` | 92, 220, 104 | 56, 128, 72 |
| `PlayVoiceVagStm`, `PlayBgmVagStm` | `Sound/VagStm.c` | 348, 172 | 308, 108 |
| `InitGameSt` | `Main.c` | 216 | 200 |
| `ResetGameData` | `Game.c` | 980 | 972 |
| `MakeSaveData`, `CopyLoadData` | `MemoryCard.c` | 784, 436 | 768, 420 |
| `Memu_CtrlFunc` | `menu/menu_util.c` | 2036 | 1916 |
| `MI_Evrfrm_HelpStr` | | 2852 | 2756 |
| `Menu_SettingStore`, `MI_Gene2_Setting`, `MI_Get_Setting` | | 128 | 116 |
| `MI_Set_Setting`, `MI_Gene2_SldBar`, `MI_Gene2_KeyType`, `MI_Gene2_Vib`, `MI_Gene2_Stereo` | | 168 | 156 |

## Messages that appear letter by letter

In `aug2` the message manager counts the letters shown and the font library
draws that many, the last one faded. `kor` cuts the string at the place the
counter has reached.

| function | file | `aug2` | `kor` | what it is |
|---|---|---:|---:|---|
| `FsFontSetMaxChar` | `FsFont.c` | 108 | none | and `maxChar`, `lastAlpha` of the draw state |
| `FsFontInit` | | 508 | 476 | does not set them |
| `FontDrawChar` | | 1276 | 1152 | no fading; its second parameter is the caller's `lineWidthAry`, which it does not use |
| `FontDrawTextInRect` | | 988 | 880 | counts nothing |
| `MsgMng_Draw` | `Msg.c` | 896 | 816 | does not call `FsFontSetMaxChar` |
| `MsgMng_Update` | | 2688 | 2616 | ends the string at the counter; waits 3 frames a letter for 2 |
| `MsgMng_Alloc`, `MsgMng_SendMsg` | | 464, 340 | 456, 340 | `_MSG_DATA_ST` has 56 bytes for 88: no `print_msg_len`, no `dmy` |
| `KnMsgMng_SendMsgExEx` | `KuonMsg.c` | 280 | 280 | the same record |

## Korean text

| function | file | `aug2` | `kor` | what it is |
|---|---|---:|---:|---|
| `FontGetLineSize` | `FsFont.c` | 1108 | 1116 | a character the font has not is an error; `aug2` goes on to the next |
| `FontPrintXY`, `FontPrintInRect` | `Font.c` | equal size | | a buffer of 512 bytes for 768 |
| `TitleDraw` | `Title.c` | 9648 | 9576 | chapters and difficulty: one picture below level 4, two from there on (`aug2` two and three); the difficulty's words move in x only; the story has 16 lines for 26 and scrolls 0.2 a frame for 0.3 |
| `TitleControl` | | 10548 | 10548 | the story lasts 2800 frames for 2666 |
| `MGTutorialText2View`, `MGTutorialText3View` | `GameFunc.c` | 584, 404 | 524, 524 | other lines |
| `MGOrderPlayerText0` to `3`, `MGOrderCPUText1` to `3`, `MGOrderLastView` | | 232 to 904 | 220 to 896 | the opponent's name stands at 408 for 395 and is not narrowed |
| `__sghMsg_OrderPlayer`, `__sghMsg_OrderPlayerCast`, `__sghMsg_OrderPlayerEnd` | `sghMsg.c` | 516, 524, 700 | 508, 516, 692 | the same |

With the same instructions and other places on the screen: the eight functions
of the two-player order and `MGTutorialOnmoreText`, `MGComplsionText`,
`MGMainMenuText`, `MGTopMenuText` (`GameFunc.c`), `sghMsg_Execute`
(`sghMsg.c`), and the title cursor's table (`CursorInfo`, `Title.c`). With other
file names: `KuonMsg.c` and `Font.c` (`hangle` for `english`), `Title.c`
(`title_kr.tex`, `select_kr.tex`, the publisher's `YBM.tm2` for `agetec.tm2`),
`Movie.c` (`mso/kr/`), `MemoryCard.c` (`BKSLKA-25171-KUON`).

## The rest

- `SetAllBindInfo` (`Binder.c`): room for 2240 files for 3200.
- `_kTLBException` and `_kDebugException` (`tlbtrap.s`) hold a stack address the
  linker places; their source is the same.
- `SetScreenPointLight`, `KnMenuModelMng_Draw`, `MenuItemMng_Update` and
  `__sghKoma_AnimeMove` have `aug2`'s registers, so the state of the compiler's
  process is `aug2`'s and not `usa`'s (`compiled_before` in
  `tools/kuon_version.py`; `docs/DECISIONS.md`, "`kor` on `main`").
- Every library function of `aug2` is in `kor` from the same source with the
  same compiler and flags, `FsFont.c` and `fslibpa2.c` above apart. `usa`'s disc
  check is not in it.

## Data

Of the 60 content tables of `config/data.aug2.txt` four have other values:
`IconSys` (`MemoryCard.c`), `MGInitTexInfo.a_table` (`MGInit.c`), `TexPosInfo`
and `TitleMessageInfo` (`Title.c`; 78 rows for 65). They are read from the
user's ELF at build time like the others (`config/data.kor.txt`). `CursorInfo`
(`Title.c`) has values of its own too and is typed, as in every target.

## The file

The gate is the whole file, as for `usa`: the linker's `-keeplocal off` in place
of `-g`. Nothing of it comes from the user's ELF: the register masks of
`.reginfo` are those of the objects, libgcc's `_eh.o` among them.
