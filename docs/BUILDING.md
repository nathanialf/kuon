# Building

## Requirements

- x86-64 Linux that can run 32-bit binaries (wibo is one).
- `python3` with `venv`, `curl`, `git`.
- `mips-linux-gnu-objdump` (Debian/Ubuntu: `binutils-mips-linux-gnu`) for
  `tools/quick_diff.py`'s listings; the build itself does not use it.
- Your own dump of the USA disc of Kuon (SLUS-21007) as an ISO.

## Steps

```sh
mkdir -p baserom
ln -s "/path/to/your/Kuon (USA).iso" baserom/Kuon_USA.iso
./build.sh
```

`./build.sh` runs `tools/setup.sh` when the toolchain is missing (a venv,
wibo, and Metrowerks CodeWarrior for PlayStation 2 from decompme/compilers,
into `tools/cc/`), `tools/extract_elf.py` when the boot ELF has not been
extracted (it checks the ELF's SHA-1 against `config/sha1sums.aug2.txt`),
then `tools/build.sh gate`. The last line is the gate's:

```
gate: OK [usa] build/aug2/kuon.elf SHA-1 daaee74780e8294dd27f06c8649a1d08a141734b (1409200 bytes)
```

## What the build does

1. `tools/gen_ninja.py` writes `build.ninja`: one compile per source named
   in `config/matched.aug2.txt`, with the flags `config/flags.aug2.txt` gives
   its path prefix.
2. `tools/gen_data_inc.py` writes, from your own base ELF, the initialisers
   no tracked source holds (`config/data.aug2.txt` names them) to
   `build/aug2/inc/`; the sources include them.
3. `mwccps2.exe` compiles each source under wibo to
   `build/aug2/obj/<path with / as __>.o`.
4. `tools/gen_link.py` writes, from your own base ELF, one stub object per
   address range no row claims (`build/aug2/stubs/gap_<addr>.o`), with the
   symbols the compiled objects need, and the linker command file
   `build/aug2/kuon.lcf` placing sources and stubs in address order.
5. `mwldps2.exe` links `build/aug2/kuon.elf`.
6. `tools/check_elf.py --gate` compares its SHA-1 with the base's and, on
   a mismatch, names the first differing addresses and the source that
   owns them.

ninja does not know every dependency of a stub; after editing
`config/matched.aug2.txt` or adding a file run `tools/build.sh regen`, and
after pulling run `tools/build.sh gate-all`, which starts from a clean
build directory.

## Working on a function

`docs/MATCH.md` is the method. The mechanics:

```sh
$EDITOR src/unknown/FUN_00132270.c
.venv/bin/python -I tools/quick_diff.py src/unknown/FUN_00132270.c
# when it prints `ok`, add the rows it prints to config/matched.aug2.txt
tools/build.sh regen && .venv/bin/ninja
```

Equal bytes do not show that the text is the developer's. The base's line
table shows some of what is still different:

```sh
tools/build.sh lines src/Seimei/src/Pad.c   # one file, the detail on the terminal
tools/build.sh lines                        # every landed game file: a summary, and build/aug2/line_check.txt
```

A `text` verdict means the function is written differently here, whatever the
line breaks: another statement, a split or a merged one. `unclear` has to be
looked at. `format` is only `tools/format.sh`'s line breaks, and `rows` only
the number of lines between rows. It is a report, not part of the gate, and
equal rows do not prove equal text (the docstring of `tools/line_check.py`).

## Hooks

`tools/install_hooks.sh` (run by `setup.sh`) installs a pre-commit hook
(`check_no_rom.sh`, `check_dev_native.py`, `format.sh --check`, then
`tools/build.sh gate-all` and `progress-all` when a staged path can affect
the build) and a pre-push hook (the gate on the pushed tip).
