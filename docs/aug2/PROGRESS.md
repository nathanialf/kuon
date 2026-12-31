# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1723 | 3853 | 44.72 % |
| code bytes in functions | 355456 | 1144544 | 31.06 % |
| code range from source | 360920 | 1164852 | 30.98 % |
| data range from source | 42208 | 242252 | 17.42 % |
| bss range from source | 723752 | 8436480 | 8.58 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 680 / 2653 | 154108 / 893180 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 157 | 0 / 50016 |
