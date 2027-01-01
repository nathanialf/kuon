# kuon, branch `jpn`

A source tree for Kuon (FromSoftware, 2004, PlayStation 2) that rebuilds the
boot ELF of the Japanese disc, SLPS-25329 (`SLPS_253.29`, `VER = 1.10`), with the
developer's own compiler and linker. It builds this one target. Work goes on on
[`main`](https://github.com/nathanialf/kuon), which builds all five from one set of
sources; its `README.md`, "Targets and branches", lists them.

All 3842 functions come from source (`docs/jpn/PROGRESS.md`).
The gate compares the whole file: the rebuilt ELF has the disc's SHA-1,
`da035f4d0075fa441ebb2a202e1d7785f40b5769`. The ELF is stripped; the names are
those of the preview build of 2004-08-02 (branch `aug2`), carried over by pairing the two
ELFs (`docs/TARGETS.md`, "Names for the other targets").

No game data is in this repository. You bring your own disc image (`docs/LEGAL.md`).

## Build

```sh
git clone -b jpn https://github.com/nathanialf/kuon.git
cd kuon
mkdir -p baserom
ln -s "/path/to/your/preview-build image" baserom/Kuon_Aug2.bin
ln -s "/path/to/your/Japanese image" baserom/Kuon_JPN.iso
./build.sh
```

It ends with `gate: OK [jpn]`. The host needs x86-64 Linux that runs 32-bit
programs; `docs/BUILDING.md` lists the packages and describes each step.

The content tables' values come from this disc's ELF, their types and names from the
preview build's, which has debug information: the build needs both images.

## Where this tree comes from

**This target never had a complete single-target tree of its own.** On
2026-12-31 this branch held the disc's configuration and no source (`cffcb7d`).
All 3842 of its functions came from source for the first time on `main` (`ebb3893`),
from the sources it shares with the preview build. The commit on top of those
is that text for this one target: `main`'s sources with the version blocks
resolved, as the compiler gets them there. Its message names the commit it was taken from.

No branch is merged into `main`, nor `main` into one. `tools/`, `build.sh`, `.github/`,
`docs/index.html`, `.clang-format` and `.gitignore` are `main`'s, file for file
(`tools/check_shared_layer.sh`), but for the two lists of allowed sites in `tools/`, which are
this tree's own.

## Documents

`docs/jpn/` is this target's. The others in `docs/` are `main`'s as they were when they were
carried over: where they say `main` they mean that branch, and the version blocks
and the other targets' files they name are there, not here.

## Layout

- `Seimei/`: the game, in the developer's own directories (`C:\cs4\Seimei\` in the
  preview build's debug information).
- `src/fslib/`: FromSoftware's libraries that carry no debug information.
- `src/sce/`, `src/include/`: Sony's SDK libraries and the C runtime, written from the
  bytes, and their headers.
- `config/`: the link order, the linker command file, the flags, the list of content tables.

## License

The tools and the source written here are under the MIT license (`LICENSE`). Kuon is
the property of its owners. This project is not affiliated with them.
