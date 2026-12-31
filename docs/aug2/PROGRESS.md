# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (the loaded segment of `build/aug2/kuon.elf` equals the base's: 1407104 bytes at 0x100000, SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 2934 | 3853 | 76.15 % |
| code bytes in functions | 868400 | 1144544 | 75.87 % |
| code range from source | 880756 | 1164852 | 75.61 % |
| data range from source | 195838 | 242252 | 80.84 % |
| bss range from source | 8117278 | 8436480 | 96.22 % |

The function list is the base ELF's own symbol table (`tools/survey_elf.py`), so the totals are that table's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 1872 / 2653 | 666264 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 931 / 931 | 182904 / 182904 |
| unassigned | 0 / 138 | 0 / 49228 |
