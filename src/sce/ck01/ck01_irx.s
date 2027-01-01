/* The IOP module `ck01`, as the disc's ELF holds it: a content of the image,
   written at build time from the user's own ELF (config/data.usa.txt). */
	.data
	.align	4
	.globl	ck01_irx_start	/* derived name */
ck01_irx_start:
	.include "ck01_irx/ck01_irx.inc"
	.globl	ck01_irx_end	/* derived name */
ck01_irx_end:
