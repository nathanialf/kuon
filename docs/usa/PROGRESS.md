# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 23 | 3856 | 0.60 % |
| code bytes in functions | 3464 | 1145876 | 0.30 % |
| code range from source | 3468 | 1165548 | 0.30 % |
| data range from source | 40 | 243092 | 0.02 % |
| bss range from source | 0 | 8436480 | 0.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 12 / 12 | 3112 / 3112 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3833 | 0 / 1142412 |
