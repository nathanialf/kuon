/*
 * sce/libpkt/libpkt.h
 *
 * Declarations of the entry points this tree calls, under the public name
 * of the PS2 SDK and newlib header for them (libpkt.h).  Each one is
 * the signature of the member that defines the symbol in sce/.  Nothing here
 * is copied from an SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SCE_LIBPKT_LIBPKT_H
#define SCE_LIBPKT_LIBPKT_H

/* The GIF packet every sceGifPk call builds in place: the next word to write,
   the buffer start, and the DMA tag and GIF tag the open calls leave for the
   close calls to patch with their counts.  The names are the public API's by
   function; none is attested by a string or by a build of known source. */
typedef struct {          /* field names derived */
    unsigned int *cur;    /* 0x00, the next word to write */
    unsigned int *base;   /* 0x04, where sceGifPkReset rewinds to */
    unsigned int *dmaTag; /* 0x08, the open DMA tag */
    unsigned int *gifTag; /* 0x0C, the open GIF tag */
} sceGifPacket;

typedef unsigned int u_long128 __attribute__((mode(TI)));

unsigned int *sceGifPkTerminate(sceGifPacket *pkt);

#endif /* SCE_LIBPKT_LIBPKT_H */
