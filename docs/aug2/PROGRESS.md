# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1398 | 3853 | 36.28 % |
| code bytes in functions | 296188 | 1144544 | 25.88 % |
| code range from source | 299972 | 1164852 | 25.75 % |
| data range from source | 23888 | 242252 | 9.86 % |
| bss range from source | 660340 | 8436480 | 7.83 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 577 / 577 | 127964 / 127964 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2455 | 0 / 848356 |
