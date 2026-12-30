# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 598 | 3853 | 15.52 % |
| code bytes in functions | 133900 | 1144544 | 11.70 % |
| code range from source | 135132 | 1164852 | 11.60 % |
| data range from source | 9632 | 242252 | 3.98 % |
| bss range from source | 94844 | 8436480 | 1.12 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 146 / 146 | 22464 / 22464 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3255 | 0 / 1010644 |
