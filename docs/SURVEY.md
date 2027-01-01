# Survey of the base ELF (aug2)

Written by `tools/survey_elf.py --md` from the user's own base ELF. Every
number here is that tool's output; nothing is copied from the disc.

| | |
|---|---|
| file size | 5678284 bytes |
| loaded segment | 0x100000 to 0x257880 in the file, to 0xa63380 in memory |
| `_gp` (`.reginfo`) | 0x25f4f0 |
| code | 0x100000 to 0x21c634 |
| functions (symbol table) | 3853 |
| code bytes in functions | 1144544 |
| distinct `jal` targets | 2450 |
| functions of 16 instructions or fewer | 1301 |

## SDK archives named in the image

- `PsIIlibcdvd 2800`
- `PsIIlibdma  2800`
- `PsIIlibgraph2800`
- `PsIIlibipu  2800`
- `PsIIlibkernl2800`
- `PsIIlibmc   2800`
- `PsIIlibpad  2800`
- `PsIIlibsdr  2800`
- `PsIIlibvu0  2800`

## Source file names in the image's strings

- `PtclMng.c`
- `SfxDomanString.c`
- `SfxDraw.c`
- `SfxFileIO.c`
- `SfxFog.c`
- `SfxMng.c`

## Section layout

The ELF has one loaded section (the linker's `main` segment, `docs/DECISIONS.md`
D2), so the original objects' sections are not delimited. Known cuts: code
ends at 0x21c634; the file's data ends at 0x257880; from there to
0xa63380 is zero-initialised (`.sbss` first: the gp-relative loads the
matched functions make land just past the file's data).
