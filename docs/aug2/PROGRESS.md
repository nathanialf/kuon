# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 576 | 3853 | 14.95 % |
| code bytes in functions | 130400 | 1144544 | 11.39 % |
| code range from source | 131496 | 1164852 | 11.29 % |
| data range from source | 9536 | 242252 | 3.94 % |
| bss range from source | 92632 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3277 | 0 / 1014144 |
