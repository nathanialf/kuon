# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 3524 | 3853 | 91.46 % |
| code bytes in functions | 1006636 | 1144544 | 87.95 % |
| code range from source | 1022408 | 1164852 | 87.77 % |
| data range from source | 207042 | 242252 | 85.47 % |
| bss range from source | 8373210 | 8436480 | 99.25 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 2462 / 2653 | 804500 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 931 / 931 | 182904 / 182904 |
| unassigned | 0 / 138 | 0 / 49228 |
