# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 756 | 3853 | 19.62 % |
| code bytes in functions | 150652 | 1144544 | 13.16 % |
| code range from source | 151564 | 1164852 | 13.01 % |
| data range from source | 20364 | 242252 | 8.41 % |
| bss range from source | 17552 | 8436480 | 0.21 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 747 / 747 | 149492 / 149492 |
| unassigned | 0 / 3097 | 0 / 993892 |
