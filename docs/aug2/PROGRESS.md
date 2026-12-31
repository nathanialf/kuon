# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 648 | 3853 | 16.82 % |
| code bytes in functions | 144792 | 1144544 | 12.65 % |
| code range from source | 146292 | 1164852 | 12.56 % |
| data range from source | 10816 | 242252 | 4.46 % |
| bss range from source | 620004 | 8436480 | 7.35 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 196 / 196 | 33356 / 33356 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3205 | 0 / 999752 |
