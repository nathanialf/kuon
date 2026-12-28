# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 20 | 3856 | 0.52 % |
| code bytes in functions | 2400 | 1145876 | 0.21 % |
| code range from source | 2404 | 1165548 | 0.21 % |
| data range from source | 40 | 243092 | 0.02 % |
| bss range from source | 0 | 8436480 | 0.00 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 9 / 9 | 2048 / 2048 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3836 | 0 / 1143476 |
