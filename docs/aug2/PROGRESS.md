# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 996 | 3853 | 25.85 % |
| code bytes in functions | 194824 | 1144544 | 17.02 % |
| code range from source | 196452 | 1164852 | 16.86 % |
| data range from source | 21204 | 242252 | 8.75 % |
| bss range from source | 120808 | 8436480 | 1.43 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 872 / 872 | 175860 / 175860 |
| unassigned | 0 / 2857 | 0 / 949720 |
