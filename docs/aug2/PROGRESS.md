# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1036 | 3853 | 26.89 % |
| code bytes in functions | 201080 | 1144544 | 17.57 % |
| code range from source | 202824 | 1164852 | 17.41 % |
| data range from source | 21464 | 242252 | 8.86 % |
| bss range from source | 120808 | 8436480 | 1.43 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 912 / 912 | 182116 / 182116 |
| unassigned | 0 / 2817 | 0 / 943464 |
