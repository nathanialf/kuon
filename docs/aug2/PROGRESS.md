# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 990 | 3853 | 25.69 % |
| code bytes in functions | 193368 | 1144544 | 16.89 % |
| code range from source | 194984 | 1164852 | 16.74 % |
| data range from source | 21164 | 242252 | 8.74 % |
| bss range from source | 120680 | 8436480 | 1.43 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 866 / 866 | 174404 / 174404 |
| unassigned | 0 / 2863 | 0 / 951176 |
