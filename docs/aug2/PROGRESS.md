# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 671 | 3853 | 17.42 % |
| code bytes in functions | 151088 | 1144544 | 13.20 % |
| code range from source | 152680 | 1164852 | 13.11 % |
| data range from source | 10384 | 242252 | 4.29 % |
| bss range from source | 118468 | 8436480 | 1.40 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 219 / 219 | 39652 / 39652 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3182 | 0 / 993456 |
