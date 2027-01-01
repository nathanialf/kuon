# Names

Which names of the tree an image gives, and why the others are derived
(`docs/FINISHING.md`, F13 and F19). The tables between the markers are written by
`tools/names_report.py --write`; `--list` prints every derived name with its
file and line.

## What gives a name

- `aug2`'s `.symtab` names every function and variable that was linked; its
  `.debug` names the source files, the records and enumerations that have a
  tag, their members and enumerators, the variables the link removed, and the
  parameters and locals the compiler kept. It does not record typedefs,
  macros, labels, or functions without code of their own (`tools/debug_dump.py`).
- Strings in an image: what `__FUNCTION__` left (`ListMng_Alloc`,
  `RemakeTexPacket`, `RemakeMdlPacket`, `RtaMemAlloc`), and messages (`CallRpcSyncWait`).
- The game's own IOP drivers on the discs, which keep their symbol table:
  `FSSDIVAG.IRX` (`_GetInfo`, `_LinkInfo`, `_UnlinkInfo` of `fsspummng.c`),
  `FSMFSTRM.IRX` (`_CallRpcSyncWait` of `fsmfstrm.c`), `FSSD.IRX` (`MemCopy`).
- Sony's public API, the C library and libgcc have public names. They count as
  public below and carry no mark.

Everything else is derived. A derived name of the game or of a library's
inside carries a mark: a comment with the word `derived` on its definition,
above its group, or at the head of its file. A mark stands on no name the base
has. `tools/names_report.py --check` tests both.

`FUN_` and `D_` names: 16 and two, all in
`src/sce/libkernl/kpatch/osdsrc.c`. They are addresses in the console's kernel,
which is on no disc of the game.

Locals and parameters are counted and not marked one by one. The base's
`.debug` lists what the compiler kept, and `tools/build.sh report` finds no
function that differs from it in names or types; those in the table are the
ones it kept nowhere.

## The inventory

<!-- names_report: begin -->
| Directory | function | variable | record or enumeration tag | typedef | member | enumerator | constant | macro | local | parameter | label |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `Seimei/fslib/lib` | 40 |  |  | 33 |  | 53 | 86 | 21 | 22 | 3 | 2 |
| `Seimei/lib` | 3 |  |  | 2 |  |  |  | 1 |  |  |  |
| `Seimei/src` | 169 | 2 | 2 | 189 | 8 | 62 | 311 | 94 | 197 | 149 | 3 |
| `Seimei/src/FrontEnd` | 14 |  |  |  |  | 14 | 11 |  | 7 | 2 |  |
| `Seimei/src/MiniGame` | 17 |  |  | 22 |  | 30 | 54 | 5 | 103 | 3 |  |
| `Seimei/src/Sound` | 16 |  |  | 27 |  | 30 | 22 | 14 | 5 | 2 |  |
| `Seimei/src/menu` | 51 | 1 |  |  |  |  | 14 | 28 | 60 | 431 | 2 |
| `Seimei/src/sfx` | 101 | 2 |  | 7 |  | 20 | 101 | 43 | 79 | 9 |  |
| `src/fslib/fsmfstrm` | 2 |  |  | 6 | 42 | 8 | 8 |  |  |  |  |
| `src/fslib/fsmmo` | 32 |  | 1 | 23 | 42 | 1 | 50 | 8 |  |  |  |
| `src/fslib/fsmpg` | 17 |  | 9 | 12 | 86 | 10 | 48 | 13 |  |  |  |
| `src/fslib/fssdivag` |  |  |  | 4 | 5 |  | 3 |  |  |  |  |
| `src/include` | 2 |  | 3 | 20 | 212 |  | 22 |  |  |  |  |
| `src/sce/ck01` | 1 |  |  |  |  |  |  |  |  |  |  |
| `src/sce/libcdvd` |  |  |  | 5 | 13 |  |  |  |  |  |  |
| `src/sce/libdev` |  |  |  | 2 | 18 |  |  |  |  |  |  |
| `src/sce/libdma` |  |  |  |  |  |  |  | 1 |  |  |  |
| `src/sce/libgraph` |  |  |  | 4 | 1 |  | 1 | 3 |  |  | 2 |
| `src/sce/libipu` |  |  |  | 1 | 2 |  | 1 |  |  |  |  |
| `src/sce/libkernl` | 20 | 28 |  | 58 | 153 |  | 59 | 6 |  |  | 14 |
| `src/sce/libmc` |  |  |  | 5 | 16 |  |  |  |  |  | 44 |
| `src/sce/libmpeg` | 2 |  | 1 | 9 | 20 | 7 |  |  |  |  | 1 |
| `src/sce/libpad` |  |  | 1 | 2 | 24 |  | 1 |  |  |  | 5 |
| `src/sce/libsdr` |  |  |  | 1 | 1 |  |  |  |  |  |  |
| `src/sce/libvu0` |  |  |  | 1 |  |  |  |  |  |  |  |
| **all** | 487 | 33 | 17 | 433 | 643 | 235 | 792 | 237 | 473 | 599 | 73 |

| Kind | Derived | of these in a version's text | Public | Why it stays |
|---|---:|---:|---:|---|
| function | 487 | 3 | 15 | never emitted: its calls are expanded in place and `.symtab` has only what was linked; or a later version's |
| variable | 33 | 3 | 58 | a later version's own; an array sized at compile time; a kernel patch's, linked as bytes without symbols |
| record or enumeration tag | 17 | 0 | 23 | in a file without `.debug` (`src/`), or no emitted function used the record |
| typedef | 433 | 0 | 128 | `.debug` has the record without a name when it had no tag: a typedef's name is not recorded |
| member | 643 | 3 | 140 | the record is in a file without `.debug` (`src/`), or in none the base's `.debug` lists |
| enumerator | 235 | 1 | 8 | the enumeration is not in `.debug`: no function the base has used its type |
| constant | 792 | 97 | 402 | `#define` names are gone after the preprocessor |
| macro | 237 | 11 | 124 | the same, with parameters |
| local | 473 | 38 | 0 | the compiler records a local it kept; one it removed or an expanded function's is nowhere |
| parameter | 599 | 20 | 0 | an expanded function's, or one the compiler dropped |
| label | 73 | 0 | 40 | no table records a label |
<!-- names_report: end -->

## Variables the link removed

`.debug` names 71 variables in 30 files that no function of the linked
image uses, so the link left them out. The names and types are `.debug`'s and
the rebuilt file's `.debug` has the same (`docs/aug2/WHOLE_FILE.md`). `.debug`
lists a file's initialised variables first, in the order of the file, and the
others behind them; that tells which had an initialiser. Its value is in no
image: `usa`, `pal`, `jpn` and `kor` are rebuilt whole and their link leaves out the same
variables (`build/<slug>/kuon.elf.xMAP`), so no other image shows more. The
`0`, `""` or `{0}` in the source stands for the unknown value. Two exceptions:
`HALF_SCREEN_W` and `HALF_SCREEN_H` are constants the code was compiled with,
and `lpDebugSystem` is set to the only record of its type, by inference.

| File (`Seimei/`) | With an initialiser | Without |
|---|---|---|
| `src/Camera.c` |  | `s_aVibrationActDat` |
| `src/Debug.c` | `lpDebugSystem` |  |
| `src/Draw.c` | `RegsNum` | `RegsData` |
| `src/Filter.c` |  | `ModelBlurMng` |
| `src/Font.c` | `bUseFontColor` |  |
| `src/FrontEnd/FrontEnd_Card.c` | `s_aScale` |  |
| `src/ItemMng.c` | `s_pBuff_ItemList`, `s_szDmyComment` |  |
| `src/List.c` |  | `g_ListMng` |
| `src/Load.c` | `LoadDefaultCamera`, `LoadMenuIndex` |  |
| `src/Map.c` | `PartsTypeStr` |  |
| `src/MathUtil.c` |  | `MRX0` |
| `src/MiniGame/MGSprite.c` |  | `g_stSpriteDraw` |
| `src/MiniGame/sgh/sghMode.c` |  | `XYZ_ENUM` |
| `src/Mirror.c` | `WaterInfo_51_4`, `WaterInfo_6_4`, `WaterInfo_72_0`, `WaterInfo_77_1`, `WaterInfo_84_3`, `WaterInfo_86_3` |  |
| `src/Miz.c` |  | `MorphMng` |
| `src/Msg.c` |  | `g_MsgMng` |
| `src/MsgFile.c` |  | `s_MsgFileMng` |
| `src/SandEffect.c` |  | `RandomTableX`, `RandomTableY`, `SandClutBuf`, `SandEffectMng` |
| `src/ShadowVolume.c` |  | `ShadowTextureBuffer` |
| `src/Sound/VagStm.c` | `s_CurFile`, `s_strVagFiles` |  |
| `src/Title.c` | `EasyTitleIndex` |  |
| `src/menu/KnMenuWind.c` | `power_time`, `top_rata_add` |  |
| `src/menu/Menu.c` |  | `g_MenuMng` |
| `src/menu/MenuCtrl.c` |  | `g_MenuCtrlMng` |
| `src/menu/MenuItem.c` |  | `g_MenuItemMng` |
| `src/menu/menu_util.c` | `aItemNameNothingMsg`, `aItemNoteNothingMsg`, `aTmpBtnGuide2`, `bar_tex`, `book_cursor_d`, `book_cursor_u`, `book_doc_id`, `check_slot_0`, `check_slot_1`, `checking_on`, `ctrler_data`, `equip_cursor_d`, `equip_cursor_u`, `item_cursor_d`, `item_cursor_u`, `pMenuMapTexList`, `s_aTmpMemocaPlayStateStr`, `s_aTmpMsgDlgStr`, `s_mc_retry_num`, `s_memoca_state_init_checking`, `s_menu_equip_type`, `s_menu_map_now_map_id`, `s_menu_map_old_tex_id`, `s_menu_map_text_id`, `s_now_data`, `s_now_mode`, `s_now_port`, `select_memoca_slot` |  |
| `src/sfx/SfxDebug_TmrGraph.c` | `s_aCPUCountColor` |  |
| `src/sfx/SfxDraw.c` | `HALF_SCREEN_H`, `HALF_SCREEN_W` |  |
| `src/sfx/SfxFileIO.c` | `s_num_sfxt` |  |
| `src/sfx/SfxFlicker.c` | `s_zoffset` |  |

`CL_CHOICE` and `CL_UNCHOICE` of `MGMsg.h` are left out of `GameFunc.c` and
`MGInit.c` in the same way; `sghMsg.c` uses them, so their values are known.
