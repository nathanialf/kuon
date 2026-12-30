# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 548 | 3856 | 14.21 % |
| code bytes in functions | 122068 | 1145876 | 10.65 % |
| code range from source | 122792 | 1165548 | 10.54 % |
| data range from source | 17572 | 243092 | 7.23 % |
| bss range from source | 12880 | 8436480 | 0.15 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 537 / 537 | 121716 / 121716 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3308 | 0 / 1023808 |
