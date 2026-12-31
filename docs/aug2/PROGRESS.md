# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3726 | 3853 | 96.70 % |
| code bytes in functions | 1067444 | 1144544 | 93.26 % |
| code range from source | 1083924 | 1164852 | 93.05 % |
| data range from source | 240448 | 242252 | 99.26 % |
| bss range from source | 8428834 | 8436480 | 99.91 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2558 / 2653 | 831980 / 893180 |
| fslib | 216 / 216 | 47844 / 47844 |
| sce | 952 / 952 | 187620 / 187620 |
| unassigned | 0 / 32 | 0 / 15900 |
