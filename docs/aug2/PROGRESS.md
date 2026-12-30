# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 829 | 3853 | 21.52 % |
| code bytes in functions | 169260 | 1144544 | 14.79 % |
| code range from source | 170328 | 1164852 | 14.62 % |
| data range from source | 20636 | 242252 | 8.52 % |
| bss range from source | 23752 | 8436480 | 0.28 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 820 / 820 | 168100 / 168100 |
| unassigned | 0 / 3024 | 0 / 975284 |
