# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 421 | 3856 | 10.92 % |
| code bytes in functions | 104224 | 1145876 | 9.10 % |
| code range from source | 104792 | 1165548 | 8.99 % |
| data range from source | 9316 | 243092 | 3.83 % |
| bss range from source | 8616 | 8436480 | 0.10 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 410 / 410 | 103872 / 103872 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3435 | 0 / 1041652 |
