# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 147 | 3856 | 3.81 % |
| code bytes in functions | 23864 | 1145876 | 2.08 % |
| code range from source | 24116 | 1165548 | 2.07 % |
| data range from source | 1152 | 243092 | 0.47 % |
| bss range from source | 8444 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 136 / 136 | 23512 / 23512 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3709 | 0 / 1122012 |
