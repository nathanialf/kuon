/*
 * Packet.h
 *
 * The words of a VIF1 DMA chain and of the GS packets it carries. The image does not name its
 * headers: this one's name is derived from its contents.
 */
#ifndef SEIMEI_PACKET_H
#define SEIMEI_PACKET_H

#include "sce/libpkt.h"

/* The quadwords that hold size bytes. */
#define QWC(size) (((size) >> 4) + (((size) & 15) ? 1 : 0)) /* derived name */

/* DMA tags. */
#define DMA_CNT(qwc) (0x10000000 | (qwc))  /* derived name */
#define DMA_NEXT(qwc) (0x20000000 | (qwc)) /* derived name */
#define DMA_REF(qwc) (0x30000000 | (qwc))  /* derived name */
#define DMA_CALL(qwc) (0x50000000 | (qwc)) /* derived name */
#define DMA_RET(qwc) (0x60000000 | (qwc))  /* derived name */
#define DMA_END(qwc) (0x70000000 | (qwc))  /* derived name */

/* VIF codes, and the formats and flags of UNPACK. */
#define VIF_STCYCL(wl, cl) (0x01000000 | ((wl) << 8) | (cl)) /* derived name */
#define VIF_OFFSET(offset) (0x02000000 | (offset))           /* derived name */
#define VIF_BASE(base) (0x03000000 | (base))                 /* derived name */
#define VIF_MSCNT 0x17000000                                 /* derived name */
#define VIF_MSCALF(addr) (0x15000000 | (addr))               /* derived name */
#define VIF_DIRECT(qwc) (0x50000000 | (qwc))                 /* derived name */
#define VIF_DIRECTHL(qwc) (0x51000000 | (qwc))               /* derived name */
#define VIF_UNPACK(format, num, addr)                                                              \
    (((0x60 | (format)) << 24) | ((num) << 16) | (addr)) /* derived name */
#define V2_16 5                                          /* derived name */
#define V3_8 10                                          /* derived name */
#define V4_32 12                                         /* derived name */
#define V4_16 13                                         /* derived name */
#define V4_8 14                                          /* derived name */
#define VIF_TOP 0x8000                                   /* derived name */
#define VIF_USN 0x4000                                   /* derived name */

/* The second word of a GIF tag of the packed format that sets PRIM. */
#define GIF_PRIM(nreg, prim) (((nreg) << 28) | ((prim) << 15) | 0x4000) /* derived name */

/* The same of one that leaves PRIM alone. */
#define GIF_PACKED(nreg) ((nreg) << 28) /* derived name */

/* The register a packed tag names when each quadword brings its own register's address.  Derived
   name. */
#define GS_AD 14

/* The first word of a GIF tag that ends its packet, and the second word of one that carries an image. */
#define GIF_EOP(nloop) (0x8000 | (nloop)) /* derived name */
/* The second word of a GIF tag of the register-list format. */
#define GIF_REGLIST(nreg) (((nreg) << 28) | 0x04000000) /* derived name */
#define GIF_IMAGE 0x08000000                            /* derived name */

#define PSMCT16S 10 /* derived name */

/* GS registers by address, and the value of ALPHA. */
#define GS_RGBAQ 1       /* derived name */
#define GS_CLAMP_1 8     /* derived name */
#define GS_XYOFFSET_1 24 /* derived name */
#define GS_SCISSOR_1 64  /* derived name */
#define GS_FRAME_1 76    /* derived name */
#define GS_ZBUF_1 78     /* derived name */
#define GS_TEX0_1 6      /* derived name */
#define GS_TEX1_1 20     /* derived name */
#define GS_TEST_1 71     /* derived name */
#define GS_FOGCOL 61     /* derived name */
#define GS_TEXFLUSH 63   /* derived name */
#define GS_ALPHA_1 66    /* derived name */
#define GS_BITBLTBUF 80  /* derived name */
#define GS_TRXPOS 81     /* derived name */
#define GS_TRXREG 82     /* derived name */
#define GS_TRXDIR 83     /* derived name */
#define GS_SET_XYOFFSET(ofx, ofy)                                                                  \
    ((unsigned long)(ofx) | ((unsigned long)(ofy) << 32)) /* derived name */
#define GS_SET_SCISSOR(x0, x1, y0, y1)                                                             \
    ((unsigned long)(x0) | ((unsigned long)(x1) << 16) | ((unsigned long)(y0) << 32) |             \
     ((unsigned long)(y1) << 48)) /* derived name */
#define GS_ALPHA(a, b, c, d, fix)                                                                  \
    ((unsigned long)((a) | ((b) << 2) | ((c) << 4) | ((d) << 6)) |                                 \
     ((unsigned long)(fix) << 32)) /* derived name */

#endif /* SEIMEI_PACKET_H */
