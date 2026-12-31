# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1655 | 3853 | 42.95 % |
| code bytes in functions | 340200 | 1144544 | 29.72 % |
| code range from source | 345284 | 1164852 | 29.64 % |
| data range from source | 25360 | 242252 | 10.47 % |
| bss range from source | 690940 | 8436480 | 8.19 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 612 / 612 | 138852 / 138852 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 2198 | 0 / 804344 |
