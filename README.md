# kuon

A matching decompilation of Kuon (FromSoftware, 2004, PlayStation 2): C
source that, compiled and linked with the developer's own tools, gives the
game's boot ELF.

There are five targets. `main` builds all of them from
one set of sources (`docs/DECISIONS.md` D7); each also has a branch of its own
("Targets and branches", below):

| slug | base ELF | what every commit proves |
|---|---|---|
| `aug2` | the preview build of 2004-08-02 | the loaded segment is equal: address, size, every byte; so is the rest of the file but for three named rows (`config/open.aug2.txt`) |
| `usa` | the USA retail disc, SLUS-21007 | the whole file has the disc's SHA-1 |
| `pal` | the European disc, SLES-53411 | the same |
| `kor` | the Korean disc, SLKA-25171 | the same |
| `jpn` | the Japanese disc, SLPS-25329 | the same |

Every known release, preview and promotional disc, held or not, is listed in
`docs/TARGETS.md`, "Known versions".

The base ELF of `aug2` is not stripped: its own symbol
table and debug sections name every function, its source file and its lines.
The tree uses those names and the developer's own file layout.

No game data is in this repository. You bring your own disc image; the
build reads the ELF from it, takes the values of the game's content tables
from that ELF (`docs/LEGAL.md`) and compares the result with it.

## State

Every function of the five ELFs comes from source, and the build takes nothing
from your ELF but the content tables' values. The figures are in
`docs/<slug>/PROGRESS.md` and on the dashboard page (`docs/index.html`).

Outside the loaded segment the rebuilt `aug2` file differs from the base in the
numbers the compiler put into 1078 symbol names, in the order of some symbols
and of the type records, and in one file's type records. The gate names these
and holds everything else equal (`config/open.aug2.txt`,
`docs/aug2/WHOLE_FILE.md`). What is left is in `docs/FINISHING.md`. Which text no
image attests is in `docs/AUDIT.md`, and which names in `docs/NAMES.md`.

## Build

```sh
mkdir -p baserom
ln -s "/path/to/your/preview-build image" baserom/Kuon_Aug2.bin
./build.sh
```

You need x86-64 Linux that runs 32-bit programs, with the 32-bit C library;
`python3` (3.9 or later) with `venv`; `git`, `curl`, `tar`, `xz`; a C compiler
and `make`. On Debian or Ubuntu:

```sh
sudo apt install python3-venv git curl xz-utils gcc make libc6-dev libc6-i386
```

`./build.sh` fetches wibo, Metrowerks CodeWarrior for PlayStation 2 and ee-gcc
from public archives, each checked against a pinned SHA-256, builds the VU
assembler `dvp-as` from public source, extracts the ELF, builds and runs the
gate. The first run takes a few minutes and about 1 GB of disk, most of it
temporary. It ends with `gate: OK [aug2]`.
For the USA retail ELF link your image of that disc as
`baserom/Kuon_USA.iso` beside the other, which it needs too, and run
`VERSION=usa ./build.sh`; for the European one the same with
`baserom/Kuon_PAL.iso` and `VERSION=pal`, for the Korean one with
`baserom/Kuon_KOR.iso` and `VERSION=kor`. Details: `docs/BUILDING.md`.

## Layout

- `Seimei/`: the game, in the developer's own directories
  (`C:\cs4\Seimei\` in the debug information; the root of the repository
  stands for `C:\cs4`).
- `src/fslib/`: FromSoftware's libraries that carry no debug information in
  the base.
- `src/sce/`: Sony's SDK libraries and the C runtime, written from the bytes.
- `src/include/`: the headers of `src/sce/`.

## Targets and branches

A target is a slug: `aug2` (the preview build of 2004-08-02), `usa`, `pal`, `jpn`
or `kor` (the retail discs). A tree builds the targets that have a
`config/sha1sums.<slug>.txt`; `VERSION=<slug>` picks one. Each has its own
`config/*.<slug>.*`, `baserom/<slug>/`, `build/<slug>/` and `docs/<slug>/`; its source
differences are the `VERSION_<SLUG>` blocks of the shared files.

| branch | targets | |
|---|---|---|
| `main` | `aug2` (`SLUS_210.07`, preview), `usa` (SLUS-21007, `SLUS_210.07`), `pal` (SLES-53411, `SLES_534.11`), `jpn` (SLPS-25329, `SLPS_253.29`), `kor` (SLKA-25171, `SLKA_251.71`) | this document; all five gate here |
| `aug2` | `aug2` | the single-target tree as it was at `3abbbc8`, the last commit of `main` before a second target joined, with all 3853 functions from source; then the corrections `main` made to this target's text, and main's shared layer |
| `usa` | `usa` | no complete single-target tree ever existed: the branch's own matching stopped at `12c67cd` with 805 of 3856 functions. The rest was done on `main` (`6e5d8d8`), and the branch ends in main's text for this target |
| `pal` | `pal` | the same: the branch held the disc's configuration and no source (`75a28bd`); every function was first built from source on `main` (`8c704bb`) |
| `jpn` | `jpn` | the same (`cffcb7d`; on `main` `ebb3893`) |
| `kor` | `kor` | the same (`b5ebbad`; on `main` `ee2531d`) |

"Main's text for this target" is the shared sources with the version blocks
resolved, which is what the compiler gets on `main`; a branch has no such blocks.
No release is tagged yet. Until `<slug>-v1.0.0` is, a branch takes what `main`
corrects; from then on it is history: new work lands on `main`, and a fix to
its target is ported to it as a hotfix release. No branch is merged into `main`
(nor `main` into one). Each carries the shared build layer, file for file:
`tools/` without its two lists of allowed sites, `build.sh`, `.github/`,
`docs/index.html`, `.clang-format` and `.gitignore`. `tools/check_shared_layer.sh`
checks it against `main`, and `tools/carry_to_branch.sh` brings it over
(`docs/BUILDING.md`, "The target branches").

## How it is done

- The method for a function: `docs/MATCH.md`.
- The end state and how the tree gets there: `docs/FINISHING.md`.
- Which compiler and linker, how that was measured, and every ruling:
  `docs/DECISIONS.md`, `docs/TARGETS.md`.
- The tools: `tools/README.md`.

The aim is the developer's source and the developer's bytes. Equal bytes are
necessary and not sufficient (`docs/MATCH.md`, "The standard"). Nothing in a
source file exists only to steer the compiler (`tools/check_dev_native.py`).

## Related

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
decompilation of the same game. This project shares no code with it.

## License

The tools and the source written here are under the MIT license
(`LICENSE`). Kuon is the property of its owners.
