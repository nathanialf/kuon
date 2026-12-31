# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 947 | 3853 | 24.58 % |
| code bytes in functions | 187892 | 1144544 | 16.42 % |
| code range from source | 189412 | 1164852 | 16.26 % |
| data range from source | 21124 | 242252 | 8.72 % |
| bss range from source | 104544 | 8436480 | 1.24 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 823 / 823 | 168928 / 168928 |
| unassigned | 0 / 2906 | 0 / 956652 |
