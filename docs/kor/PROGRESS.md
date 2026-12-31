# Progress: Korean retail (SLKA-25171)

Written by `tools/progress.py` on a tree that passes the gate (`build/kor/kuon.elf` SHA-1 `681ff3bb7e34d5c147d1d99aea4a01cf01a223e8`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3842 | 3842 | 100.00 % |
| code bytes in functions | 1142260 | 1142260 | 100.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's.

| bytes of the segment | objects | linker | content tables | total |
|---|---:|---:|---:|---:|
| code | 1143500 | 18328 | 0 | 1161828 |
| data | 90087 | 4302 | 147815 | 242204 |
| bss | 8300499 | 1581 | 0 | 8302080 |

`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words `config/link.kor.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF at build time (`config/data.kor.txt`; the strings such a table points to are counted under objects). Nothing else of the segment comes from that ELF.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2640 / 2640 | 890292 / 890292 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 954 / 954 | 188224 / 188224 |
