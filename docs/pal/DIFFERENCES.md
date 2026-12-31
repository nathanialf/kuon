# What `pal` differs from `aug2` in

The European retail ELF (2005-06-17) against the preview build (2004-08-02), both
built from the sources of `main`. Sources: `tools/build.sh gate-all`, the
functions of the two rebuilt ELFs compared by their link maps with relocated
fields masked as "The PAL ELF" of `docs/TARGETS.md` says, the same with `pal`'s
text compiled by `aug2`'s compiler, and the `VERSION_PAL` blocks of the files
named. The masked comparison does not see an address or a constant loaded in
halves.

Every function of `aug2` is in `pal`. 250 have other instructions:

- 129 by the compiler alone. The text is the same and 3.0b38 writes both alike;
  `pal`'s game is compiled by 3.0b52 (`docs/DECISIONS.md`, "`pal` on `main`").
- 119 by another text, or by the size of a record.
- 2, `_kTLBException` and `_kDebugException` (`tlbtrap.s`), by a stack address
  the linker places.

## What `usa` has too

Where `usa` has another text than `aug2`, `pal` has `usa`'s. The blocks name both:
`Menu_SetDialogMsg` and its callers in `menu/menu_util.c` and
`menu/KuonMenu.c`, `Menu_TD_CallOrder` (`menu/MenuTD.c`), `UpdateBlast`
(`Blast.c`), and `ck01Check` with its module and its call in `main`
(`docs/usa/DIFFERENCES.md`).

## The questions at the start

`main` calls `SelectLanguage` before the title: English, French or German text,
then the display, 50 or 60 Hz. The answers are the last two bytes of `GAME_ST`
(`Main.h`), which the other targets leave unused: `TextLanguage` (1 English, 2
French, 3 German) and `Pal50Hz`.

| function | file | size | what it is |
|---|---|---:|---|
| `SelectLanguage` | `Title.c` | 576 | the two questions and their keys |
| `DrawSelectLanguage` | | 1312 | the first question's picture |
| `DrawSelectDisplay` | | 2504 | the second's, in the language chosen |
| `DrawDisplay` | | 1352 | what the choice of the display shows |
| `SetTitleLanguage` | | 1244 | the title's message table, by language |
| `fspad_PadGetState` | `fslibpa2.c` | 40 | the state of a port |

Every name in the table is derived; the ELF is stripped. `DrawSelectDisplay`
draws its strings from a buffer of 32 characters. The German question has 38, so
the original overruns it.

The other text that knows the display: `ResetDraw` starts the GS in mode 3 (PAL)
for 2 (`Draw.c`), `InitVramMng` moves the picture down at 50 Hz (`Vram.c`),
`InitGameSt` sets the two bytes (`Main.c`), and the movies have files of their
own (below).

## Three languages

By `GameSt.TextLanguage`, a file name with `F` or `G` in it for French or German:

| function | file | `aug2` | `pal` | what it reads |
|---|---|---:|---:|---|
| `KnMsgMng_Alloc` | `KuonMsg.c` | 644 | 1692 | the 18 message files |
| `LoadTitleTexture` | `Title.c` | 264 | 536 | `title`, `select` |
| `LoadLoadingTexture` | `Load.c` | 504 | 608 | the loading pictures |
| `LoadSceneData` | `Scene.c` | 676 | 860 | the maps of scenes 1, 10, 71 and 84 |
| `KnMenuModelMng_ReLoadMdl` | `menu/KnMenuModel.c` | 1236 | 1732 | the pictures of documents 45 and 46 |
| `MenuReLoadFile`, `Menu_ReLoadSetTex` | `menu/menu_util.c` | 276, 1408 | 468, 1600 | the menu's textures, the maps |
| `MGLoadTexture` | `MiniGame/MGLoad.c` | 24 | 148 | the board game's textures |

The font is `font/Europe/` for `font/English/` (`Font.c`).

Text is placed by its measured width where `aug2` has a fixed x:

- the player order, the closing questions and the tutorial of the board game,
  22 functions of `GameFunc.c` and three of `sghMsg.c`; the pause questions of
  `sghMsg_Execute` are a function of their own there (`PrintPause`, 512 bytes);
- `DrawMessage` (`Title.c`, 568 to 1176 bytes).

Pictures follow the language: `TitleDraw` (9648 to 10608) and its table of 119
places. The board game has eight more sprites, used in German (`SPRITE_NUM` 116
for 108, `MiniGame.h`). That count is in 20 functions of `MGPad.c`, two of
`MGSprite.c`, `InitMiniGameData` and all 30 changed ones of `TMKSpriteInit.c`,
which also have other lists of what is shown.

## The movies

`SetKuonMovie` (`Movie.c`, 1316 to 996 bytes) takes the file by display, voice
and language from two tables: `.pas` files at 50 Hz, `mso/fr/` and `mso/ge/` for
the French and German text. The movie library's stream type is 3 at 50 Hz and 2
at 60. Movie 5, `indie.pss`, is the publisher's; the title plays it at the start
in place of the Agetec picture.

## Other changes

| function | file | `aug2` | `pal` | what it is |
|---|---|---:|---:|---|
| `PadControl` | `Pad.c` | 128 | 176 | the game pauses when the pad is pulled out |
| `ChangeAnimParam` | `Anim.c` | 984 | 984 | the frames are chosen by `if`, not by the macro, and `GetAnimParam` returns a `void *` |
| `SetAllBindInfo` | `Binder.c` | 800 | 800 | room for 3216 files for 3200 |
| `InitS0010Event000`, `InitS0041Event000` | `Event0010.c`, `Event0041.c` | 252 | 296 | an item's model is freed |
| `InitS0031Event000` | `Event0031.c` | 8 | 36 | sets the event flags 1360 and 1026 |
| `SCR_GetItem2` | `Script.c` | 60 | 76 | leaves item 20045 out |
| `MI_Evrfrm_BtnGuide` | `menu/menu_util.c` | 1108 | 1116 | an empty guide is written as zeros |
| `TitleControl`, `TitleLoop` | `Title.c` | 10548, 1036 | 10508, 1068 | the start above; the opening movie is not asked for in two states (`MoviePlay`); the story's length by the lines of its language (26, 26, 16) |

The save is `BESLES-53411-KUON` (`SAVE_NAME`, `MemoryCard.c`).

## Data

Of the 60 content tables of `config/data.aug2.txt` two have other values,
`MGInitTexInfo.a_table` (`MGInit.c`, 116 rows) and `TexPosInfo` (`Title.c`, 119
rows). `MGInitTexInfo.a_tableG`, the German sprites, is `pal`'s own.
`config/data.pal.txt` gives the three by their address in the user's ELF, since
nothing in it names them; the values are read at build time like the others'.

## The file

The gate is the whole file, as for `usa`: the linker's `-keeplocal off` in place
of `-g`. Nothing of it comes from the user's ELF but the content tables' values.
