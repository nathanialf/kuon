# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 2103 | 3853 | 54.58 % |
| code bytes in functions | 492412 | 1144544 | 43.02 % |
| code range from source | 500400 | 1164852 | 42.96 % |
| data range from source | 52640 | 242252 | 21.73 % |
| bss range from source | 6401068 | 8436480 | 75.87 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 1041 / 2653 | 290276 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 931 / 931 | 182904 / 182904 |
| unassigned | 0 / 138 | 0 / 49228 |
