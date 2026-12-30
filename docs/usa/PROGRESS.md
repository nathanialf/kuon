# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 132 | 3856 | 3.42 % |
| code bytes in functions | 22048 | 1145876 | 1.92 % |
| code range from source | 22280 | 1165548 | 1.91 % |
| data range from source | 792 | 243092 | 0.33 % |
| bss range from source | 8440 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 121 / 121 | 21696 / 21696 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3724 | 0 / 1123828 |
