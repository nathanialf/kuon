# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 457 | 3856 | 11.85 % |
| code bytes in functions | 107044 | 1145876 | 9.34 % |
| code range from source | 107664 | 1165548 | 9.24 % |
| data range from source | 9372 | 243092 | 3.86 % |
| bss range from source | 10680 | 8436480 | 0.13 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 446 / 446 | 106692 / 106692 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3399 | 0 / 1038832 |
