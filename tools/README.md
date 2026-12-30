# tools

| tool | what it does |
|---|---|
| `setup.sh` | idempotent host setup: the venv from `requirements.txt`; wibo, the Metrowerks compiler and linker and ee-gcc into `tools/cc/`; the git hooks |
| `kuon_version.py` | the target slug (`VERSION`, or the first configured), its paths, the disc table, the compiler build |
| `extract_elf.py` | reads the boot ELF from the user's disc image into `baserom/<slug>/` and checks or records its SHA-1 |
| `survey_elf.py` | scans the stripped ELF for function boundaries: `config/functions.<slug>.txt`, and `docs/SURVEY.md` with `--md` |
| `gen_ninja.py` | writes `build.ninja` from `config/matched.<slug>.txt` and `config/flags.<slug>.txt`; fails on a source no row names |
| `gen_link.py` | writes the stub objects for unclaimed ranges from the user's ELF, and the linker command file and object list |
| `check_elf.py` | `--gate`: the rebuilt ELF's SHA-1 against the base's; on failure the first differing addresses and their owners |
| `quick_diff.py` | compiles one source and compares each of its functions with the base at its address; prints the rows to claim |
| `progress.py` | `docs/<slug>/progress.json` and `PROGRESS.md`, only on a tree that passes the gate |
| `build.sh` | `setup`, `regen`, `gate`, `gate-all`, `progress`, `progress-all`, `survey`, `clean` |
| `format.sh` | clang-format over `src/` (`--check` in the hook) |
| `check_no_rom.sh` | IP-safety scan of staged or tracked files |
| `check_dev_native.py` | refuses compiler-steering constructs in `src/`; exceptions in `dev_native_allow.txt` |
| `install_hooks.sh` | installs the pre-commit and pre-push hooks |

`../build.sh` runs setup and extraction when needed, then the gate.
`tools/cc/` is fetched by `setup.sh` and is not tracked.

## config

| file | what it holds |
|---|---|
| `sha1sums.aug2.txt` | the base ELF's SHA-1; never edited |
| `matched.aug2.txt` | `<lo> <hi> <section> <source>`: the ranges tracked source produces |
| `functions.aug2.txt` | `<address> <size>`: the function table from `survey_elf.py` |
| `symbol_addrs.aug2.txt` | `<name> <address>` for names that are not `FUN_<addr>` or `D_<addr>` |
| `flags.aug2.txt` | compiler (`mwcc` or `eegcc`) and flags by source path prefix |
