# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1718 | 3853 | 44.59 % |
| code bytes in functions | 354960 | 1144544 | 31.01 % |
| code range from source | 360384 | 1164852 | 30.94 % |
| data range from source | 33640 | 242252 | 13.89 % |
| bss range from source | 723748 | 8436480 | 8.58 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 675 / 2653 | 153612 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 157 | 0 / 50016 |
