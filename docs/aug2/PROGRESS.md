# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1564 | 3853 | 40.59 % |
| code bytes in functions | 326308 | 1144544 | 28.51 % |
| code range from source | 331156 | 1164852 | 28.43 % |
| data range from source | 25020 | 242252 | 10.33 % |
| bss range from source | 674676 | 8436480 | 8.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 612 / 612 | 138852 / 138852 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2289 | 0 / 818236 |
