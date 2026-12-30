# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 394 | 3856 | 10.22 % |
| code bytes in functions | 93304 | 1145876 | 8.14 % |
| code range from source | 93860 | 1165548 | 8.05 % |
| data range from source | 8532 | 243092 | 3.51 % |
| bss range from source | 8448 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 383 / 383 | 92952 / 92952 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3462 | 0 / 1052572 |
