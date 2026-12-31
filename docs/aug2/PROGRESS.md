# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 830 | 3853 | 21.54 % |
| code bytes in functions | 169384 | 1144544 | 14.80 % |
| code range from source | 170452 | 1164852 | 14.63 % |
| data range from source | 20636 | 242252 | 8.52 % |
| bss range from source | 22712 | 8436480 | 0.27 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 3023 | 0 / 975160 |
