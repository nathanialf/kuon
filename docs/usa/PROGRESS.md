# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 521 | 3856 | 13.51 % |
| code bytes in functions | 113964 | 1145876 | 9.95 % |
| code range from source | 114656 | 1165548 | 9.84 % |
| data range from source | 9688 | 243092 | 3.99 % |
| bss range from source | 12220 | 8436480 | 0.14 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 510 / 510 | 113612 / 113612 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3335 | 0 / 1031912 |
