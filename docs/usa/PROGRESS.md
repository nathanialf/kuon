# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 438 | 3856 | 11.36 % |
| code bytes in functions | 105836 | 1145876 | 9.24 % |
| code range from source | 106424 | 1165548 | 9.13 % |
| data range from source | 9356 | 243092 | 3.85 % |
| bss range from source | 10680 | 8436480 | 0.13 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 427 / 427 | 105484 / 105484 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3418 | 0 / 1040040 |
