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

void sceGifPkInit(sceGifPacket *pkt, unsigned int *buf);
unsigned int *sceGifPkReset(sceGifPacket *pkt);
unsigned int *sceGifPkTerminate(sceGifPacket *pkt);
void sceGifPkCnt(sceGifPacket *pkt, unsigned int opt1, unsigned int opt2, unsigned int flag);
void sceGifPkRef(sceGifPacket *pkt, unsigned int addr, unsigned int count, unsigned int opt1,
                 unsigned int opt2, unsigned int flag);
void sceGifPkEnd(sceGifPacket *pkt, unsigned int opt1, unsigned int opt2, unsigned int flag);
unsigned int *sceGifPkReserve(sceGifPacket *pkt, int count);
void sceGifPkOpenGifTag(sceGifPacket *pkt, u_long128 tag);
void sceGifPkCloseGifTag(sceGifPacket *pkt);
void sceGifPkAddGsAD(sceGifPacket *pkt, unsigned int addr, unsigned long data);

#endif /* SCE_LIBPKT_LIBPKT_H */
