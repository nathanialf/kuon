# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 982 | 3853 | 25.49 % |
| code bytes in functions | 191388 | 1144544 | 16.72 % |
| code range from source | 192976 | 1164852 | 16.57 % |
| data range from source | 21164 | 242252 | 8.74 % |
| bss range from source | 112488 | 8436480 | 1.33 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 858 / 858 | 172424 / 172424 |
| unassigned | 0 / 2871 | 0 / 953156 |
