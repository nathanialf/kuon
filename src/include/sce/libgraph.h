/*
 * sce/libgraph.h
 *
 * The library's declarations, under the public name of the header for them
 * (libgraph.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBGRAPH_LIBGRAPH_H
#define SCE_LIBGRAPH_LIBGRAPH_H

/* The packet records are made of the registers of eestruct.h, which the
   including file includes first. */

/* The record sceGsGetGParam hands back (graph001.o's .data), laid out from
   the offsets sceGsResetGraph writes; graph003, graph004, graph005, graph009
   and graph011 read it.  graph005 and graph009 test two of its shorts in one
   doubleword load, which shows its alignment. */
typedef struct {   /* field names derived */
    short inter;   /* 0x0 */
    short omode;   /* 0x2 */
    short ffmd;    /* 0x4 */
    short version; /* 0x6, the GS revision out of CSR bits 16..23 */
    int intcUsed;  /* 0x8, set while graph001 owns the INTC 2 handler */
    int handler;   /* 0xC, the handler id RemoveIntcHandler takes */
} __attribute__((aligned(8))) sceGsGParam;

/* PMODE, SMODE2, DISPFB, DISPLAY and BGCOLOR as bit fields, a doubleword each: the
   members are those the game's debug information gives. */
typedef struct {
    unsigned int EN1 : 1;
    unsigned int EN2 : 1;
    unsigned int CRTMD : 3;
    unsigned int MMOD : 1;
    unsigned int AMOD : 1;
    unsigned int SLBG : 1;
    unsigned int ALP : 8;
    unsigned int p0 : 16;
    unsigned int p1;
} tGS_PMODE;

typedef struct {
    unsigned int INT : 1;
    unsigned int FFMD : 1;
    unsigned int DPMS : 2;
    unsigned int p0 : 28;
    unsigned int p1;
} tGS_SMODE2;

typedef struct {
    unsigned int FBP : 9;
    unsigned int FBW : 6;
    unsigned int PSM : 5;
    unsigned int p0 : 12;
    unsigned int DBX : 11;
    unsigned int DBY : 11;
    unsigned int p1 : 10;
} tGS_DISPFB2;

typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int p0 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int p1 : 9;
} tGS_DISPLAY2;

typedef struct {
    unsigned int R : 8;
    unsigned int G : 8;
    unsigned int B : 8;
    unsigned int p0 : 8;
    unsigned int p1;
} tGS_BGCOLOR;

typedef struct {
    tGS_PMODE pmode;      /* 0x00 */
    tGS_SMODE2 smode2;    /* 0x08 */
    tGS_DISPFB2 dispfb;   /* 0x10 */
    tGS_DISPLAY2 display; /* 0x18 */
    tGS_BGCOLOR bgcolor;  /* 0x20 */
} sceGsDispEnv;

/* Four (register-address, data) pairs: TEXFLUSH-or-NOP, TEX1_1, TEX0_1, CLAMP_1. */
typedef struct {             /* field names derived */
    long long texflush;      /* 0x00 */
    long long texflush_addr; /* 0x08 */
    long long tex1;          /* 0x10 */
    long long tex1_addr;     /* 0x18 */
    long long tex0;          /* 0x20 */
    long long tex0_addr;     /* 0x28 */
    long long clamp;         /* 0x30 */
    long long clamp_addr;    /* 0x38 */
} sceGsTexEnv;

/* Eight registers of the drawing environment, each with its address; the
   members are those the game's debug information gives. */
typedef struct {
    sceGsFrame frame1;          /* 0x00 */
    unsigned long frame1addr;   /* 0x08 */
    sceGsZbuf zbuf1;            /* 0x10 */
    long zbuf1addr;             /* 0x18 */
    sceGsXyoffset xyoffset1;    /* 0x20 */
    long xyoffset1addr;         /* 0x28 */
    sceGsScissor scissor1;      /* 0x30 */
    long scissor1addr;          /* 0x38 */
    sceGsPrmodecont prmodecont; /* 0x40 */
    long prmodecontaddr;        /* 0x48 */
    sceGsColclamp colclamp;     /* 0x50 */
    long colclampaddr;          /* 0x58 */
    sceGsDthe dthe;             /* 0x60 */
    long dtheaddr;              /* 0x68 */
    sceGsTest test1;            /* 0x70 */
    long test1addr;             /* 0x78 */
} sceGsDrawEnv;

/* The sprite that clears the frame, sceGsSetDefClear's: six registers, each
   with its address; the members are those the game's debug information gives. */
typedef struct {
    sceGsTest testa;  /* 0x00 */
    long testaaddr;   /* 0x08 */
    sceGsPrim prim;   /* 0x10 */
    long primaddr;    /* 0x18 */
    sceGsRgbaq rgbaq; /* 0x20 */
    long rgbaqaddr;   /* 0x28 */
    sceGsXyz xyz2a;   /* 0x30 */
    long xyz2aaddr;   /* 0x38 */
    sceGsXyz xyz2b;   /* 0x40 */
    long xyz2baddr;   /* 0x48 */
    sceGsTest testb;  /* 0x50 */
    long testbaddr;   /* 0x58 */
} sceGsClear;

/* The host-to-local transfer packet sceGsSetDefLoadImage fills (graph015):
   a GIF tag, four (data, address) register pairs, the image's GIF tag. */
typedef struct {
    sceGifTag giftag0;        /* 0x00 */
    sceGsBitbltbuf bitbltbuf; /* 0x10 */
    long bitbltbufaddr;       /* 0x18 */
    sceGsTrxpos trxpos;       /* 0x20 */
    long trxposaddr;          /* 0x28 */
    sceGsTrxreg trxreg;       /* 0x30 */
    long trxregaddr;          /* 0x38 */
    sceGsTrxdir trxdir;       /* 0x40 */
    long trxdiraddr;          /* 0x48 */
    sceGifTag giftag1;        /* 0x50 */
} sceGsLoadImage;

/* The local-to-host transfer packet sceGsSetDefStoreImage fills (graph016):
   four VIF codes, a GIF tag, five (data, address) register pairs. */
typedef struct {
    unsigned int vifcode[4];  /* 0x00 */
    sceGifTag giftag;         /* 0x10 */
    sceGsBitbltbuf bitbltbuf; /* 0x20 */
    long bitbltbufaddr;       /* 0x28 */
    sceGsTrxpos trxpos;       /* 0x30 */
    long trxposaddr;          /* 0x38 */
    sceGsTrxreg trxreg;       /* 0x40 */
    long trxregaddr;          /* 0x48 */
    sceGsFinish finish;       /* 0x50 */
    long finishaddr;          /* 0x58 */
    sceGsTrxdir trxdir;       /* 0x60 */
    long trxdiraddr;          /* 0x68 */
} sceGsStoreImage;

int sceGsExecLoadImage(void *pkt, void *img);
int sceGsExecStoreImage(void *pkt, void *img);

/* The double buffer sceGsSetDefDBuff fills and sceGsSwapDBuff flips: the two
   display environments, then each frame's GIF tag, draw environment and
   clear list. */
typedef struct {
    sceGsDispEnv disp[2]; /* 0x000 */
    sceGifTag giftag0;    /* 0x050 */
    sceGsDrawEnv draw0;   /* 0x060 */
    sceGsClear clear0;    /* 0x0E0 */
    sceGifTag giftag1;    /* 0x140 */
    sceGsDrawEnv draw1;   /* 0x150 */
    sceGsClear clear1;    /* 0x1D0 */
} sceGsDBuff;

sceGsGParam *sceGsGetGParam(void);
unsigned long sceGsGetIMR(void);
void sceGsPutDispEnv(void *disp);
int sceGsPutDrawEnv(void *pkt);
unsigned long sceGsPutIMR(unsigned long imr);
void sceGsResetGraph(short mode, short inter, short omode, short ffmd);
void sceGsResetPath(void);
int sceGsSetDefAlphaEnv(long long *pkt, int pabe);

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);

int sceGsSetDefClear(sceGsClear *cl, short ztst, short x, short y, short w, short h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                     unsigned int z);

void sceGsSetDefDBuff(sceGsDBuff *db, short psm, short w, short h, short ztst, short zpsm,
                      short flag);

int sceGsSetDefDrawEnv(sceGsDrawEnv *env, short psm, short w, short h, short ztst, short zpsm);

int sceGsSetDefLoadImage(sceGsLoadImage *di, short dbp, short dbw, short dpsm, short dsax,
                         short dsay, short rrw, short rrh);

int sceGsSetDefStoreImage(sceGsStoreImage *di, short sbp, short sbw, short spsm, short ssax,
                          short ssay, short rrw, short rrh);

int sceGsSetDefTexEnv(sceGsTexEnv *env, short flush, short tbp, short tbw, short psm, short tw,
                      short th, short tfx, short cbp, short cpsm, short cld, short flt);

void sceGsSetHalfOffset(void *draw, short x, short y, short half);
int sceGsSwapDBuff(void *db, int id);
int sceGsSyncPath(int mode, unsigned short timeout);
int sceGsSyncV(int mode);
short sceGszbufaddr(short psm, short width, short height);

#endif /* SCE_LIBGRAPH_LIBGRAPH_H */
