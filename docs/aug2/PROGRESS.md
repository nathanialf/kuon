# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 626 | 3853 | 16.25 % |
| code bytes in functions | 139976 | 1144544 | 12.23 % |
| code range from source | 141344 | 1164852 | 12.13 % |
| data range from source | 10584 | 242252 | 4.37 % |
| bss range from source | 93516 | 8436480 | 1.11 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 174 / 174 | 28540 / 28540 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3227 | 0 / 1004568 |
