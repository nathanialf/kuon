# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 307 | 3853 | 7.97 % |
| code bytes in functions | 85352 | 1144544 | 7.46 % |
| code range from source | 85724 | 1164852 | 7.36 % |
| data range from source | 7800 | 242252 | 3.22 % |
| bss range from source | 0 | 8436480 | 0.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 298 / 298 | 84192 / 84192 |
| unassigned | 0 / 3546 | 0 / 1059192 |
