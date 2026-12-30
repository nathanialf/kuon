# Progress: preview build of 2004-08-02 (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/aug2/kuon.elf` SHA-1 `7124b436f61ebbe5944e4b50b7d4c04475711c11`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 449 | 3853 | 11.65 % |
| code bytes in functions | 109100 | 1144544 | 9.53 % |
| code range from source | 109756 | 1164852 | 9.42 % |
| data range from source | 9048 | 242252 | 3.73 % |
| bss range from source | 10800 | 8436480 | 0.13 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| Seimei | 9 / 9 | 1160 / 1160 |
| sce | 440 / 440 | 107940 / 107940 |
| unassigned | 0 / 3404 | 0 / 1035444 |
