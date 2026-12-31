# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3772 | 3853 | 97.90 % |
| code bytes in functions | 1086716 | 1144544 | 94.95 % |
| code range from source | 1103408 | 1164852 | 94.73 % |
| data range from source | 240545 | 242252 | 99.30 % |
| bss range from source | 8434462 | 8436480 | 99.98 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2572 / 2653 | 835352 / 893180 |
| fslib | 248 / 248 | 63744 / 63744 |
| sce | 952 / 952 | 187620 / 187620 |
