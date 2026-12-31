# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3737 | 3853 | 96.99 % |
| code bytes in functions | 1072784 | 1144544 | 93.73 % |
| code range from source | 1089340 | 1164852 | 93.52 % |
| data range from source | 240448 | 242252 | 99.26 % |
| bss range from source | 8428834 | 8436480 | 99.91 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2558 / 2653 | 831980 / 893180 |
| fslib | 227 / 227 | 53184 / 53184 |
| sce | 952 / 952 | 187620 / 187620 |
| unassigned | 0 / 21 | 0 / 10560 |
