# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1415 | 3853 | 36.72 % |
| code bytes in functions | 301096 | 1144544 | 26.31 % |
| code range from source | 304968 | 1164852 | 26.18 % |
| data range from source | 24348 | 242252 | 10.05 % |
| bss range from source | 660400 | 8436480 | 7.83 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 594 / 594 | 132872 / 132872 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2438 | 0 / 843448 |
