# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1657 | 3853 | 43.01 % |
| code bytes in functions | 340516 | 1144544 | 29.75 % |
| code range from source | 345612 | 1164852 | 29.67 % |
| data range from source | 33364 | 242252 | 13.77 % |
| bss range from source | 690940 | 8436480 | 8.19 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 614 / 614 | 139168 / 139168 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 2196 | 0 / 804028 |
