# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 329 | 3853 | 8.54 % |
| code bytes in functions | 87848 | 1144544 | 7.68 % |
| code range from source | 88276 | 1164852 | 7.58 % |
| data range from source | 7848 | 242252 | 3.24 % |
| bss range from source | 0 | 8436480 | 0.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 31 / 31 | 3656 / 3656 |
| sce | 298 / 298 | 84192 / 84192 |
| unassigned | 0 / 3524 | 0 / 1056696 |
