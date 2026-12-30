# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 596 | 3853 | 15.47 % |
| code bytes in functions | 134932 | 1144544 | 11.79 % |
| code range from source | 136112 | 1164852 | 11.68 % |
| data range from source | 9964 | 242252 | 4.11 % |
| bss range from source | 92648 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 144 / 144 | 23496 / 23496 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3257 | 0 / 1009612 |
