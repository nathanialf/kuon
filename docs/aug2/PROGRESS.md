# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 971 | 3853 | 25.20 % |
| code bytes in functions | 190672 | 1144544 | 16.66 % |
| code range from source | 192236 | 1164852 | 16.50 % |
| data range from source | 21128 | 242252 | 8.72 % |
| bss range from source | 111448 | 8436480 | 1.32 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 124 / 124 | 18964 / 18964 |
| sce | 847 / 847 | 171708 / 171708 |
| unassigned | 0 / 2882 | 0 / 953872 |
