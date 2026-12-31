# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 679 | 3853 | 17.62 % |
| code bytes in functions | 157748 | 1144544 | 13.78 % |
| code range from source | 159372 | 1164852 | 13.68 % |
| data range from source | 9612 | 242252 | 3.97 % |
| bss range from source | 94784 | 8436480 | 1.12 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 227 / 227 | 46312 / 46312 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3174 | 0 / 986796 |
