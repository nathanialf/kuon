# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 605 | 3853 | 15.70 % |
| code bytes in functions | 136376 | 1144544 | 11.92 % |
| code range from source | 137624 | 1164852 | 11.81 % |
| data range from source | 9992 | 242252 | 4.12 % |
| bss range from source | 92908 | 8436480 | 1.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 153 / 153 | 24940 / 24940 |
| sce | 452 / 452 | 111436 / 111436 |
| unassigned | 0 / 3248 | 0 / 1008168 |
