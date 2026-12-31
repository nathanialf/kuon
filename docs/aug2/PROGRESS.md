# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 638 | 3853 | 16.56 % |
| code bytes in functions | 142332 | 1144544 | 12.44 % |
| code range from source | 143772 | 1164852 | 12.34 % |
| data range from source | 10704 | 242252 | 4.42 % |
| bss range from source | 619956 | 8436480 | 7.35 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 186 / 186 | 30896 / 30896 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3215 | 0 / 1002212 |
