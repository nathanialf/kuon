# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 381 | 3856 | 9.88 % |
| code bytes in functions | 89096 | 1145876 | 7.78 % |
| code range from source | 89628 | 1165548 | 7.69 % |
| data range from source | 8260 | 243092 | 3.40 % |
| bss range from source | 8448 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 370 / 370 | 88744 / 88744 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3475 | 0 / 1056780 |
