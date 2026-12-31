# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 1529 | 3853 | 39.68 % |
| code bytes in functions | 315420 | 1144544 | 27.56 % |
| code range from source | 320044 | 1164852 | 27.48 % |
| data range from source | 24384 | 242252 | 10.07 % |
| bss range from source | 672440 | 8436480 | 7.97 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 577 / 577 | 127964 / 127964 |
| fslib | 131 / 131 | 19232 / 19232 |
| sce | 821 / 821 | 168224 / 168224 |
| unassigned | 0 / 2324 | 0 / 829124 |
