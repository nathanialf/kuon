# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 268 | 3856 | 6.95 % |
| code bytes in functions | 71136 | 1145876 | 6.21 % |
| code range from source | 71492 | 1165548 | 6.13 % |
| data range from source | 6748 | 243092 | 2.78 % |
| bss range from source | 8448 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 257 / 257 | 70784 / 70784 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3588 | 0 / 1074740 |
