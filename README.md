# kuon

A matching decompilation of Kuon (FromSoftware, 2004, PlayStation 2): C
source that, compiled and linked with the developer's own tools, gives the
game's boot ELF.

There are five targets, one branch each (`docs/DECISIONS.md` D7):

| slug | branch | base ELF | what every commit proves |
|---|---|---|---|
| `aug2` | `main` | the preview build of 2004-08-02 | the loaded segment is equal: address, size, every byte |
| `usa` | `usa` | the USA retail disc, SLUS-21007 | the whole file has the disc's SHA-1 |
| `pal` | `pal` | the European disc, SLES-53411 | the same; ready, not started: no source yet |
| `jpn` | `jpn` | the Japanese disc, SLPS-25329 | the same; ready, not started: no source yet |
| `kor` | `kor` | the Korean disc, SLKA-25171 | the same; ready, not started: no source yet |

Every known release, preview and promotional disc, held or not, is listed in
`docs/TARGETS.md`, "Known versions".

This branch is `jpn`, not started: it has the target's configuration and no
source. The base ELF is stripped, so functions are named by address until
something in the image names them.

No game data is in this repository. You bring your own disc image; the
build reads the ELF from it, and everything not yet written as source is
taken from that ELF at build time (`docs/LEGAL.md`).

## State

Nothing comes from source yet (`docs/jpn/PROGRESS.md`). The whole ELF is
written as stubs from your own ELF at build time (`tools/gen_link.py`) and
linked with the developer's linker, and the result has the disc's SHA-1.
What the ELF is, how it compares with the other targets and what is needed
before the first source: `docs/TARGETS.md`, "The Japanese and Korean ELFs".

## Build

```sh
mkdir -p baserom
ln -s "/path/to/your/Japanese disc image" baserom/Kuon_JPN.iso
./build.sh
```

x86-64 Linux, `python3`, `curl`. `./build.sh` fetches wibo, Metrowerks
CodeWarrior for PlayStation 2 and ee-gcc from public archives, extracts the
ELF, builds and runs the gate. The other targets are on branches `main`,
`usa`, `pal` and `kor`,
each with its own `README.md`. Details: `docs/BUILDING.md`.

## How it is done

- The method for a function: `docs/MATCH.md`.
- The end state and how the tree gets there: `docs/FINISHING.md`.
- Which compiler and linker, how that was measured, and every ruling:
  `docs/DECISIONS.md`, `docs/TARGETS.md`.
- The tools: `tools/README.md`.

The aim is the developer's source and the developer's bytes. Equal bytes are
necessary and not sufficient (`docs/DECISIONS.md`, ruling of 2026-12-31 on
`inline`). Nothing in a source file exists only to steer the compiler
(`tools/check_dev_native.py`).

## Related

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
decompilation of the same game. This project shares no code with it.

## License

The tools and the source written here are under the MIT license
(`LICENSE`). Kuon is the property of its owners.
