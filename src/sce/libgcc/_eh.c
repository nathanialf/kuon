/*
 * libgcc.a member _eh.o: exception handling, compiled from GCC's own text as
 * the archive's Makefile does it, with the member's name defined. The text is
 * under the GPL with libgcc's exception and is not in this repository:
 * tools/setup.sh fetches it at a pinned commit (docs/LEGAL.md). Nothing calls
 * the member and the link removes its code; its register masks stay in
 * `.reginfo` (docs/DECISIONS.md, "libgcc's `_eh.o` lands from GCC's text").
 */
#define IN_LIBGCC2
#define L_eh
#include "../../../tools/cc/gcc-2.96-20000731/libgcc2.c"
