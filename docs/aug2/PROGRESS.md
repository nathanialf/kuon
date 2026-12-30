# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 315 | 3853 | 8.18 % |
| code bytes in functions | 86556 | 1144544 | 7.56 % |
| code range from source | 86936 | 1164852 | 7.46 % |
| data range from source | 7800 | 242252 | 3.22 % |
| bss range from source | 16 | 8436480 | 0.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 17 / 17 | 2364 / 2364 |
| sce | 298 / 298 | 84192 / 84192 |
| unassigned | 0 / 3538 | 0 / 1057988 |
