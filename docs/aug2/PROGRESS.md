# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 621 | 3853 | 16.12 % |
| code bytes in functions | 137972 | 1144544 | 12.05 % |
| code range from source | 139328 | 1164852 | 11.96 % |
| data range from source | 10564 | 242252 | 4.36 % |
| bss range from source | 93516 | 8436480 | 1.11 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 169 / 169 | 26536 / 26536 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3232 | 0 / 1006572 |
