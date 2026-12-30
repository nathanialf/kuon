# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 525 | 3856 | 13.62 % |
| code bytes in functions | 95396 | 1145876 | 8.33 % |
| code range from source | 95736 | 1165548 | 8.21 % |
| data range from source | 6972 | 243092 | 2.87 % |
| bss range from source | 8464 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 257 / 257 | 70784 / 70784 |
| unknown | 268 / 268 | 24612 / 24612 |
| unassigned | 0 / 3331 | 0 / 1050480 |
