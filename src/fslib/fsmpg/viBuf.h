/*
 * src/fslib/fsmpg/viBuf.h
 *
 * The video-in ring: 2048-byte sectors the demuxer fills and the IPU's input
 * DMA drains, and the time stamps of what is in it.  The type and field names
 * are derived.
 */

#ifndef VIBUF_H
#define VIBUF_H

/* one time stamp pair and the bytes of the ring it covers */
typedef struct TimeStamp {
    long pts; /* 0x00, -1 when there is none */
    long dts; /* 0x08 */
    int pos;  /* 0x10 */
    int len;  /* 0x14, 0 when the slot is free */
} TimeStamp;

typedef struct ViBuf {
    char *data;           /* 0x00 */
    long *tag;            /* 0x04, the DMA tags over the ring, uncached */
    int n;                /* 0x08, the ring's sectors */
    int dmaStart;         /* 0x0C, the sector the DMA is on */
    int dmaN;             /* 0x10, the sectors chained and not yet read */
    int readBytes;        /* 0x14, the bytes written after those */
    int buffSize;         /* 0x18, the ring's bytes */
    unsigned int inMadr;  /* 0x1C, the channels' registers viBufStopDMA keeps */
    unsigned int inTadr;  /* 0x20 */
    unsigned int inQwc;   /* 0x24 */
    unsigned int inChcr;  /* 0x28 */
    unsigned int outMadr; /* 0x2C */
    unsigned int outQwc;  /* 0x30 */
    unsigned int outChcr; /* 0x34 */
    unsigned int ipuBp;   /* 0x38 */
    unsigned int ipuCtrl; /* 0x3C */
    int sema;             /* 0x40 */
    int isActive;         /* 0x44 */
    long totalBytes;      /* 0x48 */
    TimeStamp *ts;        /* 0x50 */
    int tsN;              /* 0x54 */
    int tsCount;          /* 0x58 */
    int tsWrite;          /* 0x5C, the slot the next stamp goes to */
} ViBuf;

int viBufCreate(ViBuf *f, char *data, long *tag, int n, TimeStamp *ts, int tsN);
int viBufReset(ViBuf *f);
void viBufBeginPut(ViBuf *f, char **ptr0, int *len0, char **ptr1, int *len1);
void viBufEndPut(ViBuf *f, int size);
int viBufAddDMA(ViBuf *f);
int viBufStopDMA(ViBuf *f);
int viBufRestartDMA(ViBuf *f);
int viBufDelete(ViBuf *f);
int viBufCount(ViBuf *f);
void viBufFlush(ViBuf *f);
int viBufPutTs(ViBuf *f, TimeStamp *ts);
int viBufGetTs(ViBuf *f, TimeStamp *ts);

#endif /* VIBUF_H */
