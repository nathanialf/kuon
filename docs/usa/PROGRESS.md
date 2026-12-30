# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 105 | 3856 | 2.72 % |
| code bytes in functions | 15976 | 1145876 | 1.39 % |
| code range from source | 16140 | 1165548 | 1.38 % |
| data range from source | 628 | 243092 | 0.26 % |
| bss range from source | 2808 | 8436480 | 0.03 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 94 / 94 | 15624 / 15624 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3751 | 0 / 1129900 |
