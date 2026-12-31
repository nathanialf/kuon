# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 972 | 3853 | 25.23 % |
| code bytes in functions | 190776 | 1144544 | 16.67 % |
| code range from source | 192340 | 1164852 | 16.51 % |
| data range from source | 21160 | 242252 | 8.73 % |
| bss range from source | 111448 | 8436480 | 1.32 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 848 / 848 | 171812 / 171812 |
| unassigned | 0 / 2881 | 0 / 953768 |
