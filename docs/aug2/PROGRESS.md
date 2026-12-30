# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 633 | 3853 | 16.43 % |
| code bytes in functions | 145964 | 1144544 | 12.75 % |
| code range from source | 147328 | 1164852 | 12.65 % |
| data range from source | 9592 | 242252 | 3.96 % |
| bss range from source | 92632 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 181 / 181 | 34528 / 34528 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3220 | 0 / 998580 |
