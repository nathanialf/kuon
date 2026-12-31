# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 692 | 3853 | 17.96 % |
| code bytes in functions | 159760 | 1144544 | 13.96 % |
| code range from source | 161436 | 1164852 | 13.86 % |
| data range from source | 9664 | 242252 | 3.99 % |
| bss range from source | 94800 | 8436480 | 1.12 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 240 / 240 | 48324 / 48324 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3161 | 0 / 984784 |
