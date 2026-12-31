# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1689 | 3853 | 43.84 % |
| code bytes in functions | 351472 | 1144544 | 30.71 % |
| code range from source | 356728 | 1164852 | 30.62 % |
| data range from source | 33620 | 242252 | 13.88 % |
| bss range from source | 721668 | 8436480 | 8.55 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 646 / 2653 | 150124 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 157 | 0 / 50016 |
