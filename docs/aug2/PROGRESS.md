# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3853 | 3853 | 100.00 % |
| code bytes in functions | 1144544 | 1144544 | 100.00 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's.

| bytes of the segment | objects | linker | content tables | total |
|---|---:|---:|---:|---:|
| code | 1146420 | 18432 | 0 | 1164852 |
| data | 90357 | 4284 | 147611 | 242252 |
| bss | 8434947 | 1533 | 0 | 8436480 |

`objects`: compiled from tracked source. `linker`: the alignment between the objects and the words `config/link.aug2.lcf` writes. `content tables`: compiled from source whose values are read from the user's own ELF at build time (`config/data.aug2.txt`; the strings such a table points to are counted under objects). Nothing else of the segment comes from that ELF.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2653 / 2653 | 893180 / 893180 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 952 / 952 | 187620 / 187620 |
