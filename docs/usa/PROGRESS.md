# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 419 | 3856 | 10.87 % |
| code bytes in functions | 103916 | 1145876 | 9.07 % |
| code range from source | 104484 | 1165548 | 8.96 % |
| data range from source | 9256 | 243092 | 3.81 % |
| bss range from source | 8448 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 408 / 408 | 103564 / 103564 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3437 | 0 / 1041960 |
