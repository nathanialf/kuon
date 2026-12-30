# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 496 | 3856 | 12.86 % |
| code bytes in functions | 89224 | 1145876 | 7.79 % |
| code range from source | 89564 | 1165548 | 7.68 % |
| data range from source | 6944 | 243092 | 2.86 % |
| bss range from source | 8464 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 257 / 257 | 70784 / 70784 |
| unknown | 239 / 239 | 18440 / 18440 |
| unassigned | 0 / 3360 | 0 / 1056652 |
