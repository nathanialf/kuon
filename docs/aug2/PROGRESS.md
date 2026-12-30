# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 602 | 3853 | 15.62 % |
| code bytes in functions | 115616 | 1144544 | 10.10 % |
| code range from source | 116320 | 1164852 | 9.99 % |
| data range from source | 9048 | 242252 | 3.73 % |
| bss range from source | 15452 | 8436480 | 0.18 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 593 / 593 | 114456 / 114456 |
| unassigned | 0 / 3251 | 0 / 1028928 |
