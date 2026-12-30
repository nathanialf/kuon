# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 333 | 3853 | 8.64 % |
| code bytes in functions | 91388 | 1144544 | 7.98 % |
| code range from source | 91852 | 1164852 | 7.89 % |
| data range from source | 7944 | 242252 | 3.28 % |
| bss range from source | 572 | 8436480 | 0.01 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 35 / 35 | 7196 / 7196 |
| sce | 298 / 298 | 84192 / 84192 |
| unassigned | 0 / 3520 | 0 / 1053156 |
