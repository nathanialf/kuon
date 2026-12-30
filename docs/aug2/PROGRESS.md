# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 584 | 3853 | 15.16 % |
| code bytes in functions | 131656 | 1144544 | 11.50 % |
| code range from source | 132788 | 1164852 | 11.40 % |
| data range from source | 9820 | 242252 | 4.05 % |
| bss range from source | 92632 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 132 / 132 | 20220 / 20220 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3269 | 0 / 1012888 |
