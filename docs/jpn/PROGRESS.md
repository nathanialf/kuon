# Progress: Japanese retail (SLPS-25329)

Written by `tools/progress.py` on a tree that passes the gate (`build/jpn/kuon.elf` SHA-1 `da035f4d0075fa441ebb2a202e1d7785f40b5769`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3842 | 3842 | 100.00 % |
| code bytes in functions | 1133924 | 1133924 | 100.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's.

| bytes of the segment | objects | linker | content tables | total |
|---|---:|---:|---:|---:|
| code | 1135168 | 18260 | 0 | 1153428 |
| data | 92007 | 5299 | 143698 | 241004 |
| bss | 8295555 | 1405 | 0 | 8296960 |

`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words `config/link.jpn.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF at build time (`config/data.jpn.txt`; the strings such a table points to are counted under objects). Nothing else of the segment comes from that ELF.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2638 / 2638 | 881748 / 881748 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 956 / 956 | 188432 / 188432 |
