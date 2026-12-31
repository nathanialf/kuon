# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 657 | 3853 | 17.05 % |
| code bytes in functions | 147680 | 1144544 | 12.90 % |
| code range from source | 149212 | 1164852 | 12.81 % |
| data range from source | 10272 | 242252 | 4.24 % |
| bss range from source | 118400 | 8436480 | 1.40 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 205 / 205 | 36244 / 36244 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3196 | 0 / 996864 |
