# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 659 | 3853 | 17.10 % |
| code bytes in functions | 136876 | 1144544 | 11.96 % |
| code range from source | 137672 | 1164852 | 11.82 % |
| data range from source | 11540 | 242252 | 4.76 % |
| bss range from source | 15472 | 8436480 | 0.18 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 650 / 650 | 135716 / 135716 |
| unassigned | 0 / 3194 | 0 / 1007668 |
