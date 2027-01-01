# What `usa` has that `aug2` has not

The USA retail ELF (2004-09-01) against the preview build (2004-08-02), both
built from the sources of `main`. Sources: `tools/build.sh gate-all`,
`docs/aug2/progress.json` and `docs/usa/progress.json` (sizes), the classes of
`tools/relay_symbols.py usa`, and the `VERSION_USA` blocks of the files named. Every
one of those blocks names `pal` too, which has the same text there
(`docs/pal/DIFFERENCES.md`).
The relay pairs 3853 of `aug2`'s 3854 functions, all but `_kExitTLBHandler`
(`tlbtrap.s`), whose source is the same: 3834 are equal but for relocated operands, 16
have another text, and three come out differently from the same text.

## Functions with another text

| function | file | `aug2` | `usa` | change | what it is |
|---|---|---:|---:|---:|---|
| `main` | `Main.c` | 1048 | 1116 | +68 | calls `ck01Check` after the IOP reboot; leaves after the common sounds are loaded when the check worked and reported something |
| `UpdateBlast` | `Blast.c` | equal size | | 0 | tutorial message 120067 for 120068 |
| `Menu_TD_CallOrder` | `menu/MenuTD.c` | 92 | 128 | +36 | messages 120052 and 120055 become 120120 |
| `KnMenuMng_Update` | `menu/KuonMenu.c` | 2168 | 2168 | 0 | the new argument of `Menu_SetDialogMsg` |
| `Menu_SetDialogMsg` | `menu/menu_util.c` | 232 | 244 | +12 | a fifth parameter, kept in a new static |
| `Menu_DialogUpdate` | | 284 | 320 | +36 | reads both keys first and lets them change places when that static is set |
| `MI_Gene1_Setting` | | 104 | 116 | +12 | the default settings also set `GameSt.VoiceLanguage` to 1 |
| `MI_Evrfrm_Load` | | 16512 | 16680 | +168 | the new argument; 1 at one call, the question of message 100504 before a memory card is formatted, 0 at every other |
| `MI_Get_Memoca` | | 5904 | 5968 | +64 | the new argument |
| `MI_Decide_ItemScrl` | | 2288 | 2320 | +32 | the same |
| `MI_Decide_Top` | | 664 | 672 | +8 | the same |
| `Menu_CallMemocaStateDialog` | | 580 | 588 | +8 | the same |
| `MI_Evrfrm_ItemStr` | | 2876 | 2884 | +8 | the same |
| `MI_Decide_Memoca` | | 736 | 736 | 0 | the same |
| `MI_Decide_Equip` | | 760 | 760 | 0 | the same |
| `MI_Evrfrm_GoTtl` | | 292 | 292 | 0 | the same |

The names of the new parameter (`key_swap`), its static (`s_key_swap`) and the
locals of `main` are derived; the ELF is stripped.

## The same text, other registers

`SetScreenPointLight`, `KnMenuModelMng_Draw` and `MenuItemMng_Update` have no
block. They come out as each ELF has them from the state of the compiler's
process. In `usa` they are what one run of the compiler over the files in link
order gives. In `aug2` they are what it gives when it has compiled `sghKoma.c`
before. `usa` too needs that file a second time, at the end, but for
`__sghKoma_AnimeMove` alone, which is equal in the two (`docs/DECISIONS.md`, "The developer's
compiler process"; `compiled_before` and `compiled_again` in
`tools/kuon_version.py`).

## Libraries

- Every library function of `aug2` is in `usa` from the same source with the
  same compiler and flags.
- `usa` adds one function, `ck01Check` (`src/sce/ck01/ck01.c`, 244 bytes at
  0x21c7f8), and the IOP module it loads from memory (`ck01_irx`, 857 bytes at
  0x250880, `src/sce/ck01/ck01_irx.s`). It is compiled by ee-gcc 2.9 and linked
  behind the game. The module is not written out in the tree: its bytes are
  read from the user's ELF at build time. Its own name is `ck01` and it imports
  `cdvdman`. The function's name is derived. `pal` has the function and the module
  too, from the same source; `aug2`, `kor` and `jpn` do not (searched by the
  module's bytes).

## Data

- The 60 content tables of `config/data.aug2.txt` have the same values in both
  ELFs (the files `tools/gen_data_inc.py` writes for the two are equal).
- `usa` adds `ck01_irx` and the static `s_key_swap` at 0x25827c. The static
  before it, `s_nokoribi`, stands before the function `Menu_DialogUpdate` in
  `usa` and behind it in `aug2`, by the order of the two in memory.
- The rest of the data is the shared sources' own.

## The file

The gate is the whole file. Its section names, symbol table and `.debug` are
empty or absent, by the linker's `-keeplocal off` in place of `-g`. Nothing of it
comes from the user's ELF: the register masks of `.reginfo` are those of the
objects, libgcc's `_eh.o` among them (`docs/DECISIONS.md`, "libgcc's `_eh.o`
lands from GCC's text").
