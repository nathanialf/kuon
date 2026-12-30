# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 144 | 3856 | 3.73 % |
| code bytes in functions | 23732 | 1145876 | 2.07 % |
| code range from source | 23984 | 1165548 | 2.06 % |
| data range from source | 1152 | 243092 | 0.47 % |
| bss range from source | 8444 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 133 / 133 | 23380 / 23380 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3712 | 0 / 1122144 |
