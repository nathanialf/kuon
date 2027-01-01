/*
 * disp.c: the movie's display: the packets that draw a picture and the interrupt handlers.
 * The image has no debug record of this file: the functions and variables carry the image's
 * names, the rest (file, types, members, parameters, macros) is derived.
 */
#include "disp.h"

#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/libdma.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libpkt.h"
#include "mpg.h"
#include "voBuf.h"

#define PHYS(p) ((unsigned int)(p) & 0x0fffffff)
#define UNCACHED(p) (PHYS(p) | 0x20000000)

/* a picture's macroblock, 32 bits a pixel */
#define MB_SIZE (16 * 16 * 4)

/* GS register numbers */
#define GS_PRIM 0x00
#define GS_RGBAQ 0x01
#define GS_XYZ2 0x05
#define GS_TEXFLUSH 0x3f
#define GS_ALPHA_1 0x42
#define GS_BITBLTBUF 0x50
#define GS_TRXPOS 0x51
#define GS_TRXREG 0x52
#define GS_TRXDIR 0x53

/* PRIM's fields: a sprite, blended, textured by texel coordinates */
#define PRIM_SPRITE 6
#define PRIM_ABE 0x40
#define PRIM_FST 0x100

#define SET_RGBAQ(r, g, b, a, q)                                                                   \
    ((unsigned long)(r) | ((unsigned long)(g) << 8) | ((unsigned long)(b) << 16) |                 \
     ((unsigned long)(a) << 24) | ((unsigned long)(q) << 32))
#define SET_XYZ(x, y, z)                                                                           \
    ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)(z) << 32))
#define SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm)                                              \
    ((unsigned long)(sbp) | ((unsigned long)(sbw) << 16) | ((unsigned long)(spsm) << 24) |         \
     ((unsigned long)(dbp) << 32) | ((unsigned long)(dbw) << 48) | ((unsigned long)(dpsm) << 56))
#define SET_TRXPOS(ssax, ssay, dsax, dsay, dir)                                                    \
    ((unsigned long)(ssax) | ((unsigned long)(ssay) << 16) | ((unsigned long)(dsax) << 32) |       \
     ((unsigned long)(dsay) << 48) | ((unsigned long)(dir) << 59))
#define SET_TRXREG(rrw, rrh) ((unsigned long)(rrw) | ((unsigned long)(rrh) << 32))

typedef union {
    unsigned long ul[2];
    u_long128 q;
} GifTagWords;

/* one register a loop, the address and data pairs; the second is the last of its packet */
#define GIFTAG_AD {0x1000000000000000, 14}
#define GIFTAG_AD_EOP {0x1000000000008000, 14}

/* volatile: the threads set it, vblankHandler reads it */
static volatile int isCountVblank = 0;
/* volatile: vblankHandler sets it, handler_endimage clears it */
static volatile int isFrameEnd = 0;
/* volatile: vblankHandler writes it and reads it back from memory */
static volatile int handler_error = 0;

/* volatile: vblankHandler writes it, the threads read it */
volatile int g_mpg_oddeven = 0;
/* volatile: vblankHandler counts it up, the threads read it */
volatile int g_mpg_vblankCount = 0;

void clearGsMem(void *packet, int r, int g, int b, int width, int height)
{
    GifTagWords giftag = {GIFTAG_AD_EOP};
    sceGifPacket pkt;
    unsigned int *buf = packet;
    sceDmaChan *gif;

    gif = sceDmaGetChan(2);

    *(u_long128 *)&mpg_GetDBuff()->giftag0 = 0;
    __asm__ __volatile__("sync");
    mpg_GetDBuff()->giftag0.NLOOP = 8;
    mpg_GetDBuff()->giftag0.EOP = 1;
    mpg_GetDBuff()->giftag0.NREG = 1;
    mpg_GetDBuff()->giftag0.REGS0 = 14;
    sceGsSetDefDrawEnv(&mpg_GetDBuff()->draw0, 0, width,
                       (((height / 2 + 31) & ~31) + ((height + 31) & ~31)) * 2, 0, 0);
    *(unsigned long *)&mpg_GetDBuff()->draw0.xyoffset1 = 0;
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceGsPutDrawEnv(&mpg_GetDBuff()->giftag0);

    sceGifPkInit(&pkt, buf);
    sceGifPkReset(&pkt);
    sceGifPkEnd(&pkt, 0, 0, 0);
    sceGifPkOpenGifTag(&pkt, giftag.q);
    sceGifPkAddGsAD(&pkt, GS_PRIM, PRIM_SPRITE);
    sceGifPkAddGsAD(&pkt, GS_RGBAQ, SET_RGBAQ(r, g, b, 0, 0));
    sceGifPkAddGsAD(&pkt, GS_XYZ2, SET_XYZ(0, 0, 0));
    sceGifPkAddGsAD(&pkt, GS_XYZ2, SET_XYZ(g_MPG_MAX_WIDTH << 4, (g_MPG_MAX_HEIGHT * 5) << 4, 0));
    sceGifPkCloseGifTag(&pkt);
    sceGifPkTerminate(&pkt);
    FlushCache(0);
    sceGsSyncPath(0, 0);
    sceDmaSend(gif, pkt.base);
    sceGsSyncPath(0, 0);
}

void setImageTag(char *tag, char *image, int field, int width, int height, unsigned long **color)
{
    sceGifPacket pkt;
    GifTagWords giftag = {GIFTAG_AD};
    GifTagWords endtag = {GIFTAG_AD_EOP};
    int mbw = width >> 4;
    int mbh = height >> 4;
    unsigned int bw;
    unsigned int bp;
    unsigned long *p;
    int i;
    int j;
    int x;
    int y;
    int w;
    int h;

    sceGifPkInit(&pkt, (unsigned int *)UNCACHED(tag));
    sceGifPkReset(&pkt);
    bw = (g_MPG_MAX_WIDTH + 63) & 0xffffffc0;
    bp = field * (bw * ((g_MPG_MAX_HEIGHT + 31) & 0xffffffe0) / 64);
    bw /= 64;

    sceGifPkCnt(&pkt, 0, 0, 0);
    sceGifPkOpenGifTag(&pkt, giftag.q);
    sceGifPkAddGsAD(&pkt, GS_BITBLTBUF, SET_BITBLTBUF(0, 0, 0, bp, bw, 0));
    sceGifPkAddGsAD(&pkt, GS_TRXREG, SET_TRXREG(16, 16));
    sceGifPkCloseGifTag(&pkt);

    for (i = 0; i < mbw; i++) {
        for (j = 0; j < mbh; j++) {
            sceGifPkCnt(&pkt, 0, 0, 0);
            sceGifPkOpenGifTag(&pkt, giftag.q);
            sceGifPkAddGsAD(&pkt, GS_TRXPOS,
                            SET_TRXPOS(0, 0, (unsigned int)(i * 16), (unsigned int)(j * 16), 0));
            sceGifPkAddGsAD(&pkt, GS_TRXDIR, 0);
            sceGifPkCloseGifTag(&pkt);
            p = (unsigned long *)sceGifPkReserve(&pkt, 4);
            p[0] = 0x0800000000000000 | (MB_SIZE / 16);
            p[1] = 0;
            sceGifPkRef(&pkt, PHYS(image), MB_SIZE / 16, 0, 0, 0);
            image += MB_SIZE;
        }
    }

    x = (2048 - g_MPG_DISP_WIDTH / 2) << 4;
    y = (2048 - g_MPG_DISP_HEIGHT / 2) << 4;
    w = g_MPG_DISP_WIDTH << 4;
    h = g_MPG_DISP_HEIGHT << 4;
    sceGifPkEnd(&pkt, 0, 0, 0);
    sceGifPkOpenGifTag(&pkt, endtag.q);
    sceGifPkAddGsAD(&pkt, GS_TEXFLUSH, 0);
    sceGifPkAddGsAD(&pkt, GS_ALPHA_1, 0x44);
    sceGifPkAddGsAD(&pkt, GS_PRIM, PRIM_SPRITE | PRIM_ABE | PRIM_FST);
    if (color) {
        *color = (unsigned long *)PHYS(pkt.cur);
    }
    sceGifPkAddGsAD(&pkt, GS_RGBAQ, SET_RGBAQ(0, 0, 0, 0, 1));
    sceGifPkAddGsAD(&pkt, GS_XYZ2, SET_XYZ(x, y, 0));
    sceGifPkAddGsAD(&pkt, GS_XYZ2, SET_XYZ(x + w, y + h, 0));
    sceGifPkCloseGifTag(&pkt);
    sceGifPkTerminate(&pkt);
}

int vblankHandler(int cause)
{
    sceDmaChan *gif;
    int *tag;

    gif = sceDmaGetChan(2);
    g_mpg_oddeven = (*GS_CSR >> 13) & 1;
    if (isCountVblank) {
        g_mpg_vblankCount++;
        handler_error = sceGsSyncPath(1, 0);
        if (handler_error == 0) {
            tag = voBufGetTag(mpg_GetVoBuff());
            if (!tag) {
                __asm__ __volatile__("sync");
                __asm__ __volatile__("ei");
                return 0;
            }
            if (!g_mpg_oddeven && *tag == VO_STATE_READY) {
                sceGsSwapDBuff(mpg_GetDBuff(), g_mpg_vblankCount >> 1);
                sceGsSyncPath(0, 0);
                sceDmaSend(gif, tag + !((g_mpg_vblankCount >> 1) & 1) * MPG_PACKET_WORDS +
                                    MPG_TAG_HEAD / 4);
                *tag = VO_STATE_EMPTY;
                isFrameEnd = 1;
                mpg_CallRegisteredVSyncIntrFunc(g_mpg_vblankCount >> 1);
            }
        }
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

int handler_endimage(int channel)
{
    if (isFrameEnd) {
        voBufDecCount(mpg_GetVoBuff());
        isFrameEnd = 0;
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

void startDisplay(int field)
{
    while (sceGsSyncV(0) == field) {}
    isCountVblank = 1;
    g_mpg_vblankCount = 0;
}

void endDisplay(void)
{
    isCountVblank = 0;
}

void mpg_DefMain(void *arg)
{
    while (1) {
        mpg_SwitchThread();
    }
}
