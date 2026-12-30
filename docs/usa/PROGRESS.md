# Progress: USA retail (SLUS-21007)

Written by `tools/progress.py` on a tree that passes the gate (`build/usa/kuon.elf` SHA-1 `daaee74780e8294dd27f06c8649a1d08a141734b`).

| | matched | total | |
|---|---:|---:|---:|
| functions | 805 | 3856 | 20.88 % |
| code bytes in functions | 146328 | 1145876 | 12.77 % |
| code range from source | 147036 | 1165548 | 12.62 % |
| data range from source | 17796 | 243092 | 7.32 % |
| bss range from source | 12896 | 8436480 | 0.15 % |

The function table is a scan of the stripped ELF (`tools/survey_elf.py`), so the totals are that scan's. Everything not from source is written from the user's own ELF at build time.

| directory | functions | bytes |
|---|---:|---:|
| sce | 537 / 537 | 121716 / 121716 |
| unknown | 268 / 268 | 24612 / 24612 |
| unassigned | 0 / 3051 | 0 / 999548 |
