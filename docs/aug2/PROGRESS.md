# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 2547 | 3853 | 66.10 % |
| code bytes in functions | 672264 | 1144544 | 58.74 % |
| code range from source | 682684 | 1164852 | 58.61 % |
| data range from source | 176076 | 242252 | 72.68 % |
| bss range from source | 6600820 | 8436480 | 78.24 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 1485 / 2653 | 470128 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 931 / 931 | 182904 / 182904 |
| unassigned | 0 / 138 | 0 / 49228 |
