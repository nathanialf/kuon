# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1433 | 3853 | 37.19 % |
| code bytes in functions | 307076 | 1144544 | 26.83 % |
| code range from source | 311084 | 1164852 | 26.71 % |
| data range from source | 24524 | 242252 | 10.12 % |
| bss range from source | 662576 | 8436480 | 7.85 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 612 / 612 | 138852 / 138852 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2420 | 0 / 837468 |
