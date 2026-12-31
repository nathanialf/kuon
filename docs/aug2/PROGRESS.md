# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 728 | 3853 | 18.89 % |
| code bytes in functions | 170540 | 1144544 | 14.90 % |
| code range from source | 172324 | 1164852 | 14.79 % |
| data range from source | 10044 | 242252 | 4.15 % |
| bss range from source | 92632 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 276 / 276 | 59104 / 59104 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3125 | 0 / 974004 |
