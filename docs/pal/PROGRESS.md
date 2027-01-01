# Progress: PAL retail (SLES-53411)

Written by `tools/progress.py` on a tree that passes the gate (`build/pal/kuon.elf` SHA-1 `bd495fc0bb5b905b2459ac2441622d19c33bad42`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3863 | 3863 | 100.00 % |
| code bytes in functions | 1165044 | 1165044 | 100.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's.

| bytes of the segment | objects | linker | content tables | total |
|---|---:|---:|---:|---:|
| code | 1166284 | 18496 | 0 | 1184780 |
| data | 93568 | 5312 | 150708 | 249588 |
| bss | 8438087 | 1465 | 0 | 8439552 |

`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words `config/link.pal.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF at build time (`config/data.pal.txt`; the strings such a table points to are counted under objects). Nothing else of the segment comes from that ELF.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2660 / 2660 | 912832 / 912832 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 955 / 955 | 188468 / 188468 |
