# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 582 | 3853 | 15.11 % |
| code bytes in functions | 131548 | 1144544 | 11.49 % |
| code range from source | 132676 | 1164852 | 11.39 % |
| data range from source | 9632 | 242252 | 3.98 % |
| bss range from source | 93816 | 8436480 | 1.11 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 130 / 130 | 20112 / 20112 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3271 | 0 / 1012996 |
