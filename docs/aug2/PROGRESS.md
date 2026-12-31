# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 992 | 3853 | 25.75 % |
| code bytes in functions | 194300 | 1144544 | 16.98 % |
| code range from source | 195924 | 1164852 | 16.82 % |
| data range from source | 21164 | 242252 | 8.74 % |
| bss range from source | 120680 | 8436480 | 1.43 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 868 / 868 | 175336 / 175336 |
| unassigned | 0 / 2861 | 0 / 950244 |
