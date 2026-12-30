# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 612 | 3853 | 15.88 % |
| code bytes in functions | 138484 | 1144544 | 12.10 % |
| code range from source | 139780 | 1164852 | 12.00 % |
| data range from source | 9668 | 242252 | 3.99 % |
| bss range from source | 94928 | 8436480 | 1.13 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 160 / 160 | 27048 / 27048 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3241 | 0 / 1006060 |
