# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 68 | 3856 | 1.76 % |
| code bytes in functions | 9464 | 1145876 | 0.83 % |
| code range from source | 9544 | 1165548 | 0.82 % |
| data range from source | 108 | 243092 | 0.04 % |
| bss range from source | 1144 | 8436480 | 0.01 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 57 / 57 | 9112 / 9112 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3788 | 0 / 1136412 |
