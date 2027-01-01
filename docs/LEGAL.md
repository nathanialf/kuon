# Legal notes

What this repository may contain, what it must never contain, and which
references its source is written from.

This is a community decompilation project. It is not affiliated with,
endorsed by, or sponsored by FromSoftware, Inc., Agetec, Inc., Sony
Interactive Entertainment Inc., or any of their affiliates. *Kuon* and
*PlayStation 2* are trademarks of their respective owners.

## What is in this repository

- C source written for this project, which the original compiler turns
  into the instructions of the game's boot ELF.
- Build scripts and tooling written for this project.
- Documentation written for this project.
- Configuration that describes how the user's own disc image is checked
  and how the rebuilt ELF is compared. `<slug>` is `aug2`, `usa`, `pal`, `jpn` or
  `kor`: the SHA-1 of the expected ELF
  (`config/sha1sums.<slug>.txt`), the list of the ELF's functions as address
  and size (`config/functions.<slug>.txt`), the sources in link order and
  the linker command file (`config/link_order.<slug>.txt`,
  `config/link.<slug>.lcf`), or, on a branch that still has stubs, the address
  ranges tracked source produces and the few names with their addresses that the
  base's own table does not give (`config/matched.<slug>.txt`,
  `config/symbol_addrs.<slug>.txt`), the compiler flags per source prefix
  (`config/flags.<slug>.txt`), and the names of the variables whose values
  are written at build time (`config/data.<slug>.txt`, on `main`).
- The progress data (`docs/<slug>/progress.json`): each function's address
  and size, and whether source produces it. On `aug2` it also gives each
  function's name and source file, unmatched functions included, by the
  maintainer's ruling of 2026-12-31 (`docs/DECISIONS.md` D7 amended;
  `publish_unmatched_names` in `tools/kuon_version.py`).
- The comparison of the whole rebuilt file with the base
  (`docs/aug2/WHOLE_FILE.md`): sizes and counts per section and per source
  file. The names, types and lines of the base that differ stay in the
  untracked detail under `build/` (`tools/file_report.py`).
- The survey of the ELF's structure (`docs/SURVEY.md`): sizes, counts, the
  SDK archive versions and the source file names the image's strings
  carry. Those are facts about the file, in the way a linker map's
  addresses are.

## What is not in this repository, and must never be added

- The disc image (`.iso`, `.bin`, `.cue` or any other form), in whole or
  in part.
- A boot ELF (`SLUS_210.07`, retail or preview, `SLES_534.11`,
  `SLPS_253.29` or `SLKA_251.71`) in any form, or any part of
  its bytes; the IOP modules under the disc's `IOP/` directory.
- Audio, video, images, textures, models, text or other assets from the
  disc (`ALL.BND`, the `.PSS` movies).
- The game's content tables (next section).
- Symbol tables, strings or other identifier tables, and any debug
  string, asset or code blob, copied verbatim or in bulk out of the ELF or
  the disc. That includes the listings `tools/debug_dump.py`,
  `tools/line_check.py` and `tools/counter_check.py` write from the preview
  build's symbol table, `.debug` and `.line`: they go under `baserom/` and
  `build/`, which are gitignored. The one ruled exception is the function
  names in the progress data, above.
- Any code believed to derive from leaked source, a leaked SDK, or a
  leaked SDK header.

`.gitignore` and `tools/check_no_rom.sh` (run by the pre-commit hook) make
it harder to commit such material by accident. They do not replace care. If
you suspect a file in this repository breaks these rules, open an issue
tagged `legal`.

## Stubs and data

On `main` nothing is a stub: every byte of the loaded segment is compiled from
tracked source, written by the linker, or the value of a content table (next
section). On a branch whose tree is incomplete, every address range no tracked
source produces is taken from the user's own ELF at build time and written as
an object under `build/<slug>/stubs/`, which is gitignored. Nothing of those
bytes is tracked, as C, as assembly or otherwise.

### Content tables and constants in code

The line is the sibling ICO project's (maintainer's ruling of 2026-12-31,
`docs/DECISIONS.md`): between content tables and constants in code.

- **Content tables** are bulk records with no program in them to re-derive:
  item lists, file-name lists, the save icon and its record, layouts, strings
  in bulk, the IOP modules embedded in the image's data. Their
  values are never committed in any form. They are generated at build time
  from the user's own ELF, with only types, counts and names committed
  (`config/data.aug2.txt`, `tools/gen_data_inc.py`, into `build/`).
- **VU1 microprograms** are programs, not tables: the developers wrote
  them as assembler sources (the image's labels name them, for example
  `C:\cs4\Seimei\vu1\MC_ClipFogAmbi.GSP`). As in ICO, they are
  reconstructed from the bytes as DVP assembler sources and assembled at
  build time (`docs/DECISIONS.md`, ruling of 2026-12-31).
- **Constants in code** are the values the developer initialised in a source
  file beside the functions that use them: a position, an area, a colour, an
  offset, a pair of ids, a small table. They are part of the code and are
  typed in its C, as the instructions' own constants are.

A count or size derived from a table is an ordinary fact about it.
`tools/check_content.py` refuses a bulk table typed into a source; its limits
are not the rule, and a content table under them is still generated.

## The SDK libraries in the ELF

The start of either ELF's code is Sony's SDK for the PlayStation 2 (the
archives and versions are listed in `docs/SURVEY.md`), linked in by the
developer. This project has no licence to that SDK and uses none of it: no
headers, no libraries, no documentation, in any version, however obtained.
Source for those functions is written from the instructions in the user's
ELF, as every other function is. The sibling ICO project's `sce/` tree was
written the same way from that game's ELF; where one of its functions
compiles to the bytes this ELF holds, its source may be carried over, and
it is proven here by the gate like any other. Header names follow the
SDK's public naming, and each declaration is the signature of the function
our source defines.

## The compiler and the linker

The game was built with Metrowerks CodeWarrior for PlayStation 2. The
compiler and linker builds this tree uses, and `wibo` to run them, are
downloaded by `tools/setup.sh` from the public `decompme/compilers` and
`decompals/wibo` repositories into gitignored `tools/cc/`; the VU assembler
`dvp-as` is built there from the public `ps2dev/binutils-gdb` sources. They are not
part of this repository and are not redistributed by it.

One member of the compiler's runtime library, libgcc's `_eh.o`, is compiled
from GCC's own source. `tools/setup.sh` fetches the eleven files it takes from
the public mirror `gcc-mirror/gcc`, at commit
`6ead1e9971df29c9e71b19d3f2faae33c78e13e0` and with a pinned SHA-256 each, into
gitignored `tools/cc/gcc-2.96-20000731/`. They are the Free Software
Foundation's, under the GNU General Public License version 2 or later, and
`libgcc2.c` has the exception that permits linking its compiled form with other
programs. They are never committed: the repository holds a source that includes
`libgcc2.c` (`src/sce/libgcc/_eh.c`) and the target's settings, both written
here, and `tools/check_no_rom.sh` refuses the text and anything under
`tools/cc/`.

## Other projects

[Mulberry](https://github.com/weirdbeardgame/Mulberry) (MIT) is an existing,
independent matching decompilation of the same game. This tree copies no code,
no symbol list and no configuration from it. What was read of it is recorded in
`docs/DECISIONS.md`: its build files name the same compiler family and linker
as this project's, at another build (3.0b52, where this project measured
3.0b38). Its README states that it accepts no AI contributions, so nothing from
this tree is offered to it.

Published reverse-engineering material may be consulted as a reference for
naming and structure: conference talks, articles, public decompilations of
clean provenance, public descriptions of PlayStation 2 hardware and file
formats. Read, understand, then re-derive from the disassembly. Never
paste their code, comments or symbol tables into this repository.

## Identifiers as references: facts, not expression

Facts observable in a copy you legally own (a source file name in the
image's strings, a struct field's offset and size, an array's stride, an
SDK archive's version string) may inform original code: read, understand,
re-derive. Never commit the source artifact, and never paste a table of
identifiers in bulk.

- **Allowed:** reading the legally owned disc and ELF, or a public decomp
  of clean provenance, and re-deriving names and shapes into your own
  code.
- **Forbidden:** committing the disc image, the ELF, asset bytes, or a
  symbol, string or debug table in whole or in bulk; and any use of leaked
  source or leaked SDKs (below).

## Forbidden inputs

These may never be used as inputs to this project, even indirectly:

- Sony's PlayStation 2 SDK, its headers, libraries or documentation, in
  any version, however obtained.
- Leaked source code from any party, including any FromSoftware title.
- Paid asset extractors that bundle game data.

Pre-release builds of the game are not in that list (maintainer's ruling,
2026-12-30, `docs/DECISIONS.md` D7): a preview or prototype disc the user
holds is read the way the retail disc is, its ELF's own symbol table and
debug sections included, at build time and never tracked. The names they
give are facts about that file. They inform the code: a function, a variable
and a source file carry the name the image gives (D7 as amended 2026-12-31).
The table and the debug listings themselves are not committed.

If you have ever read any of the above, say so on your first pull request
so your contributions can be reviewed for provenance.

## The discs and the ELFs

`main` targets the preview build of 2004-08-02 (`aug2`),
the USA retail disc, `SLUS-21007`, published by Agetec (`usa`), the European
disc, `SLES-53411` (`pal`), the Japanese disc, `SLPS-25329` (`jpn`), and the
Korean disc, `SLKA-25171`, published by YBM Sisa.com (`kor`). For
each, the build reads two files of the user's own image
(`tools/extract_elf.py`): `SYSTEM.CNF`, to find the boot file, and the boot
ELF it names (`SLUS_210.07` for `aug2` and `usa`, `SLES_534.11` for `pal`, `SLPS_253.29` for `jpn`, `SLKA_251.71` for `kor`), which it hashes, writes under gitignored
`baserom/<slug>/` and compares the rebuilt ELF against. The build reads no other
file of the disc. `tools/irx_survey.py`, which no build runs, reads the game's own four
IOP modules and prints sizes, counts and hashes (`docs/IRX.md`). By hand, the symbol tables of the game's own IOP drivers,
which three of the discs carry, were read for the names of a few functions
(`docs/NAMES.md`); no table and no module is tracked.

The preview build's ELF is not stripped. Its symbol table and debug sections
are read from the user's copy at build time, and names in this tree come from
them. The retail ELFs are stripped; `usa`, `pal`, `jpn` and `kor` are built from the same
sources and have their names. On all five, a name invented from context is marked `/* derived name
*/`. No address is copied from any file other than the user's own ELF: every
address under `config/` was found in it by this tree's tools.

## What you need to build

You must legally own a copy of the build you want to rebuild (the preview
build for `aug2`; that and the USA retail disc of *Kuon* for `usa`, or the
European one for `pal`, the Korean one for `kor`, the Japanese one for `jpn`) and supply
the disc image yourself. The build checks the boot ELF's SHA-1 before it
proceeds and refuses any other file (`config/sha1sums.<slug>.txt`). A SHA-1
is a fingerprint, not a copy of the work; the disc and the ELF remain the
property of their rightsholders.

This project gives no instructions for obtaining a disc image. The only
legitimate source is a personal dump of a disc you own, made in compliance
with the law where you live.

## Why decompilation projects can exist

Projects of this kind have a long history (Super Mario 64, Ocarina of
Time, Majora's Mask, Paper Mario, Sly Cooper, Jak and Daxter, ICO and many
more). They produce original source code by reverse engineering,
distribute no copyrighted assets, and require users to bring their own
copy. This project follows the same model. This document states the
project's rules; it is not legal advice.

If you represent a rightsholder and have a concern, please open a GitHub
issue.
