# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 629 | 3853 | 16.32 % |
| code bytes in functions | 144052 | 1144544 | 12.59 % |
| code range from source | 145380 | 1164852 | 12.48 % |
| data range from source | 9584 | 242252 | 3.96 % |
| bss range from source | 92632 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 177 / 177 | 32616 / 32616 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3224 | 0 / 1000492 |
