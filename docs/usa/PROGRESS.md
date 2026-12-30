# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 529 | 3856 | 13.72 % |
| code bytes in functions | 116436 | 1145876 | 10.16 % |
| code range from source | 117144 | 1165548 | 10.05 % |
| data range from source | 10036 | 243092 | 4.13 % |
| bss range from source | 12348 | 8436480 | 0.15 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 518 / 518 | 116084 / 116084 |
| unknown | 11 / 11 | 352 / 352 |
| unassigned | 0 / 3327 | 0 / 1029440 |
