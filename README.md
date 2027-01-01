# kuon, branch `aug2`

A source tree for Kuon (FromSoftware, 2004, PlayStation 2) that rebuilds the
boot ELF of the preview build of 2004-08-02 (`SLUS_210.07`, `VER = 1.00`), with the
developer's own compiler and linker. It builds this one target. Work goes on on
[`main`](https://github.com/nathanialf/kuon), which builds all five from one set of
sources; its `README.md`, "Targets and branches", lists them.

All 3853 functions come from source (`docs/aug2/PROGRESS.md`).
The gate compares the loaded segment (address, size, every byte; 1407104 bytes,
SHA-1 `294a1d49a96589c9caf68837b8d914b7a1ba2ce1`) and then the rest of the file but for
the rows of `config/open.aug2.txt`, which it prints with their reasons. This is the
one ELF of the five that is not stripped: its symbol table and debug sections
name every function, its source file and its lines, and the tree uses them.

No game data is in this repository. You bring your own disc image (`docs/LEGAL.md`).

## Build

```sh
git clone -b aug2 https://github.com/nathanialf/kuon.git
cd kuon
mkdir -p baserom
ln -s "/path/to/your/preview-build image" baserom/Kuon_Aug2.bin
./build.sh
```

It ends with `gate: OK [aug2]`. The host needs x86-64 Linux that runs 32-bit
programs; `docs/BUILDING.md` lists the packages and describes each step.

## Where this tree comes from

The history of this branch is that of the single-target tree: up to `3abbbc8`, the
last commit of `main` before a second target joined it, `main` built the preview
build alone, and there it had all 3853 functions from source. What follows
is what `main` corrected in this target's text afterwards, without the blocks of
the other targets, and the build layer all branches share.

No branch is merged into `main`, nor `main` into one. `tools/`, `build.sh`, `.github/`,
`docs/index.html`, `.clang-format` and `.gitignore` are `main`'s, file for file
(`tools/check_shared_layer.sh`), but for the two lists of allowed sites in `tools/`, which are
this tree's own.

## Documents

`docs/aug2/` is this target's. The others in `docs/` are `main`'s as they were when they were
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
