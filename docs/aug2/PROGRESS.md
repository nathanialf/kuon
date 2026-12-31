# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1426 | 3853 | 37.01 % |
| code bytes in functions | 303812 | 1144544 | 26.54 % |
| code range from source | 307760 | 1164852 | 26.42 % |
| data range from source | 24488 | 242252 | 10.11 % |
| bss range from source | 662572 | 8436480 | 7.85 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 605 / 605 | 135588 / 135588 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2427 | 0 / 840732 |
