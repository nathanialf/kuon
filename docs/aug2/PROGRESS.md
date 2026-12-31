# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 642 | 3853 | 16.66 % |
| code bytes in functions | 144680 | 1144544 | 12.64 % |
| code range from source | 146128 | 1164852 | 12.54 % |
| data range from source | 10236 | 242252 | 4.23 % |
| bss range from source | 117372 | 8436480 | 1.39 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 190 / 190 | 33244 / 33244 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3211 | 0 / 999864 |
