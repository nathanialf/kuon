# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3498 | 3853 | 90.79 % |
| code bytes in functions | 996344 | 1144544 | 87.05 % |
| code range from source | 1011892 | 1164852 | 86.87 % |
| data range from source | 206790 | 242252 | 85.36 % |
| bss range from source | 8367950 | 8436480 | 99.19 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2417 / 2653 | 790392 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 950 / 950 | 186720 / 186720 |
| unassigned | 0 / 119 | 0 / 45412 |
