# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 581 | 3853 | 15.08 % |
| code bytes in functions | 131684 | 1144544 | 11.51 % |
| code range from source | 132812 | 1164852 | 11.40 % |
| data range from source | 9536 | 242252 | 3.94 % |
| bss range from source | 92652 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 129 / 129 | 20248 / 20248 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3272 | 0 / 1012860 |
