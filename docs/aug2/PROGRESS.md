# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 988 | 3853 | 25.64 % |
| code bytes in functions | 193016 | 1144544 | 16.86 % |
| code range from source | 194624 | 1164852 | 16.71 % |
| data range from source | 21164 | 242252 | 8.74 % |
| bss range from source | 120680 | 8436480 | 1.43 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 864 / 864 | 174052 / 174052 |
| unassigned | 0 / 2865 | 0 / 951528 |
