# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3744 | 3853 | 97.17 % |
| code bytes in functions | 1074860 | 1144544 | 93.91 % |
| code range from source | 1091452 | 1164852 | 93.70 % |
| data range from source | 240496 | 242252 | 99.28 % |
| bss range from source | 8428854 | 8436480 | 99.91 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2558 / 2653 | 831980 / 893180 |
| fslib | 234 / 234 | 55260 / 55260 |
| sce | 952 / 952 | 187620 / 187620 |
| unassigned | 0 / 14 | 0 / 8484 |
