# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 607 | 3853 | 15.75 % |
| code bytes in functions | 121884 | 1144544 | 10.65 % |
| code range from source | 122588 | 1164852 | 10.52 % |
| data range from source | 10072 | 242252 | 4.16 % |
| bss range from source | 15452 | 8436480 | 0.18 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 598 / 598 | 120724 / 120724 |
| unassigned | 0 / 3246 | 0 / 1022660 |
