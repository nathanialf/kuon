# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 318 | 3853 | 8.25 % |
| code bytes in functions | 87496 | 1144544 | 7.64 % |
| code range from source | 87908 | 1164852 | 7.55 % |
| data range from source | 7984 | 242252 | 3.30 % |
| bss range from source | 12860 | 8436480 | 0.15 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 20 / 20 | 3304 / 3304 |
| sce | 298 / 298 | 84192 / 84192 |
| unassigned | 0 / 3535 | 0 / 1057048 |
