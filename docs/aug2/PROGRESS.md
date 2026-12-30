# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 778 | 3853 | 20.19 % |
| code bytes in functions | 154140 | 1144544 | 13.47 % |
| code range from source | 155088 | 1164852 | 13.31 % |
| data range from source | 20368 | 242252 | 8.41 % |
| bss range from source | 23740 | 8436480 | 0.28 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 769 / 769 | 152980 / 152980 |
| unassigned | 0 / 3075 | 0 / 990404 |
