# kuon, branch `usa`

A source tree for Kuon (FromSoftware, 2004, PlayStation 2) that rebuilds the
boot ELF of the USA retail disc, SLUS-21007 (`SLUS_210.07`, `VER = 1.02`), with the
developer's own compiler and linker. It builds this one target. Work goes on on
[`main`](https://github.com/nathanialf/kuon), which builds all five from one set of
sources; its `README.md`, "Targets and branches", lists them.

All 3856 functions come from source (`docs/usa/PROGRESS.md`).
The gate compares the whole file: the rebuilt ELF has the disc's SHA-1,
`daaee74780e8294dd27f06c8649a1d08a141734b`. The ELF is stripped; the names are
those of the preview build of 2004-08-02 (branch `aug2`), carried over by pairing the two
ELFs (`docs/TARGETS.md`, "Names for the other targets").

No game data is in this repository. You bring your own disc image (`docs/LEGAL.md`).

## Build

```sh
git clone -b usa https://github.com/nathanialf/kuon.git
cd kuon
mkdir -p baserom
ln -s "/path/to/your/preview-build image" baserom/Kuon_Aug2.bin
ln -s "/path/to/your/USA retail image" baserom/Kuon_USA.iso
./build.sh
```

It ends with `gate: OK [usa]`. The host needs x86-64 Linux that runs 32-bit
programs; `docs/BUILDING.md` lists the packages and describes each step.

The content tables' values come from this disc's ELF, their types and names from the
preview build's, which has debug information: the build needs both images.

## Where this tree comes from

**This target never had a complete single-target tree of its own.** Until
2026-12-31 this branch was the matching of the stripped USA ELF by itself. It stopped at
`12c67cd` with 805 of 3856 functions from source and stubs for the rest
(`git show 12c67cd:docs/usa/PROGRESS.md`).
All 3856 of its functions came from source for the first time on `main` (`6e5d8d8`),
from the sources it shares with the preview build. The commit on top of those
is that text for this one target: `main`'s sources with the version blocks
resolved, as the compiler gets them there. Its message names the commit it was taken from.

No branch is merged into `main`, nor `main` into one. `tools/`, `build.sh`, `.github/`,
`docs/index.html`, `.clang-format` and `.gitignore` are `main`'s, file for file
(`tools/check_shared_layer.sh`), but for the two lists of allowed sites in `tools/`, which are
this tree's own.

## Documents

`docs/usa/` is this target's. The others in `docs/` are `main`'s as they were when they were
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
