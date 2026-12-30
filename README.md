# kuon

A matching decompilation of Kuon (FromSoftware, 2004, PlayStation 2): C
source that, compiled and linked with the developer's own tools, gives the
boot ELF of the USA disc (SLUS-21007, `SLUS_210.07`) byte for byte.

No game data is in this repository. You bring your own disc image; the
build reads the ELF from it, and everything not yet written as source is
taken from that ELF at build time (`docs/LEGAL.md`).

## State

Every commit links a complete ELF with Metrowerks' linker and its SHA-1
equals the disc's (`daaee74780e8294dd27f06c8649a1d08a141734b`). How much of
it comes from source is in `docs/aug2/PROGRESS.md` and on the dashboard
(`docs/index.html`). The ELF is stripped, so functions are named by address
until something in the image names them.

## Build

```sh
mkdir -p baserom
ln -s "/path/to/your/Kuon (USA).iso" baserom/Kuon_USA.iso
./build.sh
```

x86-64 Linux, `python3`, `curl`. `./build.sh` fetches wibo and Metrowerks
CodeWarrior for PlayStation 2 from public archives, extracts the ELF,
builds and runs the gate. Details: `docs/BUILDING.md`.

## How it is done

- The method for a function: `docs/MATCH.md`.
- The end state and how the tree gets there: `docs/FINISHING.md`.
- Which compiler and linker, and how that was measured: `docs/DECISIONS.md`,
  `docs/TARGETS.md`.
- The tools: `tools/README.md`.

The code is written as the game's programmers would have written it.
Nothing in a source file exists only to steer the compiler
(`tools/check_dev_native.py`).

## Related

Mulberry (https://github.com/weirdbeardgame/Mulberry) is an independent
decompilation of the same game. This project shares no code with it.

## License

The tools and the source written here are under the MIT license
(`LICENSE`). Kuon is the property of its owners.
