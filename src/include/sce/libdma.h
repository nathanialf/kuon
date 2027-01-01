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
} DmaEnv;                /* derived name */

/* A tag of a source chain, a quadword. The records down to sceDmaChan have the members the
   game's debug information gives for them (Vu1.c). */
typedef struct _sceDmaTag {
    unsigned short qwc;
    unsigned char mark;
    unsigned char id;
    struct _sceDmaTag *next;
    unsigned int p[2];
} sceDmaTag;

/* D_CHCR: STR is the start bit, which the DMAC clears at the end of the transfer. */
typedef struct {
    unsigned int DIR : 1;
    unsigned int p0 : 1;
    unsigned int MOD : 2;
    unsigned int ASP : 2;
    unsigned int TTE : 1;
    unsigned int TIE : 1;
    unsigned int STR : 1;
    unsigned int p1 : 7;
    unsigned int TAG : 16;
} tD_CHCR;

/* A channel's register block. */
typedef struct {
    tD_CHCR chcr; /* 0x00 */
    unsigned int p0[3];
    void *madr; /* 0x10 */
    unsigned int p1[3];
    unsigned int qwc; /* 0x20 */
    unsigned int p2[3];
    sceDmaTag *tadr; /* 0x30 */
    unsigned int p3[3];
    void *as0; /* 0x40 */
    unsigned int p4[3];
    void *as1; /* 0x50 */
    unsigned int p5[3];
    unsigned int p6[4];
    unsigned int p7[4];
    void *sadr; /* 0x80 */
    unsigned int p8[3];
} sceDmaChan;

sceDmaChan *sceDmaGetChan(unsigned int id);
int sceDmaReset(int mode);
int sceDmaPutEnv(DmaEnv *env);
DmaEnv *sceDmaGetEnv(DmaEnv *env);
int sceDmaPutStallAddr(unsigned int addr);
void sceDmaSend(sceDmaChan *ch, void *tag);
void sceDmaSendN(sceDmaChan *ch, unsigned int addr, int size);
void sceDmaSendI(sceDmaChan *ch, unsigned int addr, int size);
void sceDmaRecv(sceDmaChan *ch);
void sceDmaRecvN(sceDmaChan *ch, unsigned int addr, int size);
void sceDmaRecvI(sceDmaChan *ch, unsigned int addr, int size);
int sceDmaSync(sceDmaChan *ch, int mode, int timeout);
int sceDmaWatch(sceDmaChan *ch, unsigned int addr, int mode, int timeout);
int sceDmaPause(sceDmaChan *ch);
int sceDmaRestart(sceDmaChan *ch, int chcr);

#endif /* SCE_LIBDMA_LIBDMA_H */
