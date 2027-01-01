# The VU1 microprograms

The `.vutext` section of `aug2` (0x21c680 to 0x2246d0, 32848 bytes) holds 20 programs for the PlayStation 2's vector
unit VU1. They are assembler sources under `Seimei/vu1/`, assembled at build
time by `dvp-as` (`docs/BUILDING.md`). `docs/MATCH.md` is the method for C; this
page says what differs here.

## Where the text comes from

- It is reconstructed from the bytes of the user's own ELF. Nothing is taken
  from Sony's samples or SDK, and no raw disassembly is committed: every block
  says what it does (`docs/LEGAL.md`, `docs/DECISIONS.md` "VU1 microprograms are
  source").
- 17 programs carry a label of the form `__v_C__cs4_Seimei_vu1_<NAME>_GSP_4`
  (the base's `.symtab`). It names a source `C:\cs4\Seimei\vu1\<NAME>.GSP` and is
  the start label of Sony's VCL, a tool that schedules vector unit code. What the
  tree holds for them is VCL's output: its schedule and its registers. The `.GSP`
  before it is not recoverable from the bytes.
- `MC_Matrix`, `MC_Scissor` and `MC_ScissorTriangle` carry no such label, and
  their instructions wait with `nop`s written in place. They are taken to be
  written by hand; their file names are derived.
- The other names, all labels included, are the image's. The extension `.vsm`
  and the name `Vu1Prog.dsm` are derived.

## Layout of the source

`Vu1Prog.dsm` is one assembly unit. The base shows that there was one: dvp-as
numbers its own labels (`.dma.<n>`, `.vif.<n>`, `.vu.<n>`), and the 194 in the
base's symbol table have 194 different numbers from 1 to 257 through all the
programs. It holds a frame per program, in the order of the image:

```
	.global Vu1ProgMCClipAmbi
Vu1ProgMCClipAmbi:
	DMAret *
	MPG 0x40, *
	.include "MC_ClipFogAmbi.vsm"
	.EndMPG
	.EndDmaData
```

`DMAret *` is the DMA tag, `MPG` the VIF code that loads the program at an
address of VU1's micro memory; dvp-as fills in both sizes. The first program's
frame also sets the VIF's registers. `Vu1SendProg` in `Seimei/src/Vu1.c`
sends eight of the packets, and `GetMicroCodeMPG` there has each program's
address in C. Programs with the same address take each other's place.

A `.vsm` holds one program: the upper instruction, the lower instruction, then
a `;` comment. In VCL's output the steps of several vertices overlap, so a
comment names one step of one vertex.

- **`.align 4` at the end** of the 17 VCL programs is VCL's. 11 of them have an
  odd number of instructions, and the pair of zero words after their last one is
  this alignment.
- **Branches out of a program.** `MC_Scissor.vsm` calls into the two other
  hand-written programs. Two calls to `MC_MulMatrix` give "operand out of range"
  (-1027 and -1033): the field wraps round in the 2048 instructions of the
  micro memory. The two warnings are expected.

## VU1's data memory

Addresses in quadwords. The C that sends the data is in `Seimei/src/Draw.c`
(`SetCameraPacket` and the functions around it), `Shadow.c` and `Vmd.c`; each
address stands there in a `VIF_UNPACK`.

| address | what | sent by |
|---|---|---|
| 0 | fog: scale, offset, limits | `DrawVmdModel` |
| 1 | texture scroll, or the first wave constants; the colour of a drop shadow | `SetTexScrollPacket`, `SetTexScrollSfxPacket`, `DrawDropShadowModel` |
| 2 | wave constants | `SetTexScrollPacket`, `SetTexScrollSfxPacket` |
| 4 to 7 | world to screen | `SetCameraPacket`, `DrawShadowModel` |
| 8 to 11 | world to clip | `SetCameraPacket`, `DrawShadowModel` |
| 12 to 15 | light directions; for shadows, a texture matrix | `SetDirLightPacket`, `SetShadowTexMatrixPacket` |
| 16 to 19 | light colours, 19 the ambient colour; for shadows, a second texture matrix | `SetDirLightPacket`, `SetAmbientLightPacket`, `SetShadowTexMatrixPacket` |
| 20 to 27 | point lights: positions, then colours | `SetPointLightPacket` |
| 28 | the number of matrices of the object | `DrawVmdObject` and its siblings |
| 29 | scales of positions and normals | `SetVmdData`, `DrawShadowModel` |
| 30, 31 | words the programs keep themselves: cull words, which buffer is in use | `DrawShadowObject` clears 30 |
| 32 and up | the matrices of the object, four each | `DrawVmdObject` and its siblings |
| 240 to 303 | a sine table | `SetTexScrollPacket`, `SetTexScrollSfxPacket` |
| 904 to 907 | clip to screen, for the scissor programs | `DrawVmdObject` |
| 1022 | morph rates | `DrawVmdMorphObject` |

From 304 on are the two buffers of `BASE 304` and `OFFSET 360`
(`Vu1Prog.dsm`), which hold the vertices.

## Check

One program differs by target: `MC_MultiBase.vsm` has a `VERSION_JPN` block
(`docs/jpn/DIFFERENCES.md`). The gate compares the bytes. Names are not in the loaded segment, so they are
compared apart: every symbol of `build/aug2/obj/Seimei__vu1__Vu1Prog.o` in
`.vutext` against the base's `.symtab`, by name, offset and binding. Measured
2026-12-31: 365 of 365, none left over on either side. In the linked file
`tools/build.sh report` compares every symbol, these included;
`tools/quick_diff.py`, `lines` and `counters` are for C.

The base has no `.DVP.overlay` section (`readelf -S`), and neither has our
linked ELF: `mwldps2` drops the ones dvp-as writes. So the base does not show
the path of the assembler's input or its line numbers.
