/*
 * sce/tconfig.h
 *
 * What GCC's build writes for its target and libgcc2.c includes, under GCC's
 * name for it: the EE's values, for the member src/sce/libgcc/_eh.c.
 */
#ifndef SCE_LIBGCC_TCONFIG_H
#define SCE_LIBGCC_TCONFIG_H

#define BITS_PER_UNIT 8
#define BITS_PER_WORD 64
#define UNITS_PER_WORD 8
#define BYTES_BIG_ENDIAN 0
#define WORDS_BIG_ENDIAN 0
#define STACK_GROWS_DOWNWARD

/* the general and FPU registers and the compiler's others */
#define FIRST_PSEUDO_REGISTER 76
#define DWARF_FRAME_REGISTERS FIRST_PSEUDO_REGISTER

/* the compiler writes .eh_frame */
#define DWARF2_UNWIND_INFO 1

/* no libc headers of the toolchain here */
#define inhibit_libc

#define PARAMS(args) args

#endif /* SCE_LIBGCC_TCONFIG_H */
