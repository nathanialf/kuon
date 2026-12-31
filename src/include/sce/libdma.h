/*
 * sce/libdma.h
 *
 * Declarations of the entry points of libdma.a, under the public name of the
 * PS2 SDK header for them (libdma.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBDMA_LIBDMA_H
#define SCE_LIBDMA_LIBDMA_H

/* The channel-environment record sceDmaPutEnv writes to D_CTRL, D_PCR,
   D_SQWC, D_RBOR and D_RBSR: the first three bytes select the D_CTRL STS,
   STD and MFD fields through sceDmaPutEnv's code tables, the fourth is the
   release cycle (0 = off). */
typedef struct {         /* field names derived */
    unsigned char sts;   /* 0x00 */
    unsigned char std;   /* 0x01 */
    unsigned char mfd;   /* 0x02 */
    unsigned char rcyc;  /* 0x03 */
    unsigned short cde;  /* 0x04, D_PCR's upper half */
    unsigned short cpc;  /* 0x06, D_PCR's lower half */
    unsigned short sqwc; /* 0x08, D_SQWC's lower half */
    unsigned short tqwc; /* 0x0A, D_SQWC's upper half */
    void *rbadr;         /* 0x0C ring buffer address, to D_RBOR */
    int rbsize;          /* 0x10 ring buffer size, to D_RBSR */
} DmaEnv;

/* A channel's register block: the 144 bytes, the offsets and the field names
   the game's debug information gives for it (Vu1.c). */
typedef struct DmaChan {
    volatile int chcr; /* 0x00, volatile: the DMAC clears the start bit */
    unsigned int p0[3];
    int madr; /* 0x10 */
    unsigned int p1[3];
    int qwc; /* 0x20 */
    unsigned int p2[3];
    int tadr; /* 0x30 */
    unsigned int p3[3];
    int as0; /* 0x40 */
    unsigned int p4[3];
    int as1; /* 0x50 */
    unsigned int p5[3];
    unsigned int p6[4];
    unsigned int p7[4];
    int sadr; /* 0x80 */
    unsigned int p8[3];
} DmaChan;

DmaChan *sceDmaGetChan(unsigned int id);
int sceDmaReset(int mode);
int sceDmaPutEnv(DmaEnv *env);
DmaEnv *sceDmaGetEnv(DmaEnv *env);
int sceDmaPutStallAddr(unsigned int addr);
void sceDmaSend(DmaChan *ch, unsigned int addr);
void sceDmaSendN(DmaChan *ch, unsigned int addr, int size);
void sceDmaSendI(DmaChan *ch, unsigned int addr, int size);
void sceDmaRecv(DmaChan *ch);
void sceDmaRecvN(DmaChan *ch, unsigned int addr, int size);
void sceDmaRecvI(DmaChan *ch, unsigned int addr, int size);
int sceDmaSync(DmaChan *ch, int mode, int timeout);
int sceDmaWatch(DmaChan *ch, unsigned int addr, int mode, int timeout);
int sceDmaPause(DmaChan *ch);
int sceDmaRestart(DmaChan *ch, int chcr);

#endif /* SCE_LIBDMA_LIBDMA_H */
