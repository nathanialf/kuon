# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3856 | 3856 | 100.00 % |
| code bytes in functions | 1145876 | 1145876 | 100.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's.

| bytes of the segment | objects | linker | content tables | total |
|---|---:|---:|---:|---:|
| code | 1147116 | 18432 | 0 | 1165548 |
| data | 90357 | 4267 | 148468 | 243092 |
| bss | 8434951 | 1529 | 0 | 8436480 |

`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words `config/link.usa.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF at build time (`config/data.usa.txt`; the strings such a table points to are counted under objects). Nothing else of the segment comes from that ELF.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2653 / 2653 | 893664 / 893664 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 955 / 955 | 188468 / 188468 |
