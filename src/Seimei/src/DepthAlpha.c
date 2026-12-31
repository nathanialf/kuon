#include "DepthAlpha.h"
#include "DrawMng.h"
#include "Memory.h"
#include "Packet.h"
#include "Tex.h"
#include "Vram.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/libgraph.h"
#include "sce/string.h"

#define DEPTH_W 512     /* derived name: the size of the screen */
#define DEPTH_H 448     /* derived name */
#define DEPTH_BLOCK 8   /* derived name: the depth is sampled once a block of 8 x 8 pixels */
#define DEPTH_BP 0x2A00 /* derived name: where the copy of the frame and its alpha are built */

/* GS pixel formats. */
#define PSMCT24 1 /* derived name */
#define PSMT8H 27 /* derived name */
#define PSMZ24 49 /* derived name */

/* GS registers by address. */
#define GS_RGBAQ 1      /* derived name */
#define GS_FRAME_1 76   /* derived name */
#define GS_BITBLTBUF 80 /* derived name */
#define GS_TRXPOS 81    /* derived name */
#define GS_TRXREG 82    /* derived name */
#define GS_TRXDIR 83    /* derived name */

/* Values of GS registers.  Derived names. */
#define GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm)                                           \
    ((unsigned long)(sbp) | ((unsigned long)(sbw) << 16) | ((unsigned long)(spsm) << 24) |         \
     ((unsigned long)(dbp) << 32) | ((unsigned long)(dbw) << 48) | ((unsigned long)(dpsm) << 56))
#define GS_SET_TRXREG(rrw, rrh) ((unsigned long)(rrw) | ((unsigned long)(rrh) << 32))
#define GS_SET_FRAME(fbp, fbw, psm, fbmsk)                                                         \
    ((unsigned long)((fbp) | ((fbw) << 16) | ((psm) << 24)) | ((unsigned long)(fbmsk) << 32))
#define GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx)                                               \
    ((unsigned long)(tbp) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) |          \
     ((unsigned long)(tw) << 26) | ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34) |    \
     ((unsigned long)(tfx) << 35))

static unsigned char AlphaData[DEPTH_W * DEPTH_H];
static unsigned int DMABuf[4096];
static int FOCUS_Z;

static void MakeDepthAlphaTexture(void);
static unsigned int *CopyFrameBuffer(unsigned int *lpCurDMA, int Mode);
static unsigned int *DrawBlurTexture(unsigned int *lpCurDMA);

void DrawDepthOfField(void)
{
    unsigned int *lpCurDMA = DMABuf;

    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}

    MakeDepthAlphaTexture();

    lpCurDMA = LoadImage(DEPTH_BP, DEPTH_W / 64, PSMT8H, 0, 0, DEPTH_W, DEPTH_H, AlphaData,
                         GetTexSize(DEPTH_W, DEPTH_H, PSMT8H), lpCurDMA);
    lpCurDMA = CopyFrameBuffer(lpCurDMA, 0);
    lpCurDMA = DrawBlurTexture(lpCurDMA);
    lpCurDMA = CopyFrameBuffer(lpCurDMA, 1);

    *lpCurDMA++ = DMA_END(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    FlushCache(0);

    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}

    *D1_QWC = 0;
    *D1_MADR = 0;
    *D1_TADR = (int)DMABuf;
    *D1_CHCR = 0x145;

    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}
}

static void MakeDepthAlphaTexture(void)
{
    u_long128 *dst;
    sceGsStoreImage gs_simage;
    unsigned char *lpZPixel;
    unsigned char *lpAPixel;
    int cntW;
    int cntH;
    int numW;
    int numH;
    int Pixel;

    dst = MemAlloc(DEPTH_W * DEPTH_H * 3);
    sceGsSetDefStoreImage(&gs_simage, 7168, DEPTH_W / 64, PSMZ24, 0, 0, DEPTH_W, DEPTH_H);
    FlushCache(0);
    sceGsExecStoreImage(&gs_simage, dst);
    sceGsSyncPath(0, 0);

    memset(AlphaData, 32, sizeof(AlphaData));

    lpAPixel = AlphaData;
    lpZPixel = (unsigned char *)dst + 12;
    cntH = DEPTH_H / DEPTH_BLOCK;
    while (cntH--) {
        lpZPixel += DEPTH_W * 3 * 4;
        cntW = DEPTH_W / DEPTH_BLOCK;
        while (cntW--) {
            Pixel = lpZPixel[2];
            Pixel -= FOCUS_Z;
            if (Pixel < 0) {
                Pixel = -Pixel;
            }
            if (Pixel > 63) {
                Pixel = 63;
            }

            numW = DEPTH_BLOCK;
            while (numW--) {
                *lpAPixel++ = Pixel >> 1;
            }
            lpZPixel += DEPTH_BLOCK * 3;
        }
        lpZPixel += DEPTH_W * 3 * 3;

        numH = DEPTH_BLOCK - 1;
        while (numH--) {
            memcpy(lpAPixel, lpAPixel - DEPTH_W, DEPTH_W);
            lpAPixel += DEPTH_W;
        }
    }

    MemFree(dst);
}

static unsigned int *CopyFrameBuffer(unsigned int *lpCurDMA, int Mode)
{
    DRAWENV *lpDrawEnv;

    if (lpDrawMng->dbBufID == 1) {
        lpDrawEnv = &lpDrawMng->dbBuf.draw0;
    } else {
        lpDrawEnv = &lpDrawMng->dbBuf.draw1;
    }

    *lpCurDMA++ = DMA_CNT(7);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(7);

    *lpCurDMA++ = 6;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    if (Mode == 0) {
        *((unsigned long *)lpCurDMA)++ =
            GS_SET_BITBLTBUF(lpDrawEnv->frame1.FBP << 5, 8, PSMCT24, DEPTH_BP, 8, PSMCT24);
        *((unsigned long *)lpCurDMA)++ = GS_BITBLTBUF;
    } else {
        *((unsigned long *)lpCurDMA)++ =
            GS_SET_BITBLTBUF(DEPTH_BP, 8, PSMCT24, lpDrawEnv->frame1.FBP << 5, 8, PSMCT24);
        *((unsigned long *)lpCurDMA)++ = GS_BITBLTBUF;
    }
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TRXPOS;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TRXREG(DEPTH_W, DEPTH_H);
    *((unsigned long *)lpCurDMA)++ = GS_TRXREG;
    *((unsigned long *)lpCurDMA)++ = 2;
    *((unsigned long *)lpCurDMA)++ = GS_TRXDIR;

    if (Mode == 0) {
        *((unsigned long *)lpCurDMA)++ = GS_SET_FRAME(DEPTH_BP >> 5, 8, 0, 0xFF000000);
        *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    } else {
        *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->frame1;
        *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    }
    return lpCurDMA;
}

/* The copy of the frame, drawn eight times beside itself through its alpha. */
static unsigned int *DrawBlurTexture(unsigned int *lpCurDMA)
{
    int ShiftX[8] = {2, -2, 2, -2, 3, -3, 0, 0};
    int ShiftY[8] = {2, 2, -2, -2, 0, 0, 3, -3};
    int i;
    DRAWENV *lpDrawEnv;

    if (lpDrawMng->dbBufID == 1) {
        lpDrawEnv = &lpDrawMng->dbBuf.draw0;
    } else {
        lpDrawEnv = &lpDrawMng->dbBuf.draw1;
    }

    *lpCurDMA++ = DMA_CNT(7);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(7);

    *lpCurDMA++ = 0x8000 | 6;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ =
        GS_SET_TEX0(lpDrawEnv->frame1.FBP << 5, 8, PSMCT24, 9, 9, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 1, 1, 32);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = 0x3F80000080808080;
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    for (i = 0; i < 8; i++) {
        *lpCurDMA++ = DMA_CNT(5);
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECTHL(5);

        *lpCurDMA++ = 0x8000 | 2;
        *lpCurDMA++ = GIF_PRIM(2, 0x1D6);
        *lpCurDMA++ = 0x43;
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = (ShiftX[i] + 2048 - DEPTH_W / 2) << 4;
        *lpCurDMA++ = (ShiftY[i] + 2048 - DEPTH_H / 2) << 4;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;

        *lpCurDMA++ = DEPTH_W << 4;
        *lpCurDMA++ = DEPTH_H << 4;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = (ShiftX[i] + 2048 + DEPTH_W / 2) << 4;
        *lpCurDMA++ = (ShiftY[i] + 2048 + DEPTH_H / 2) << 4;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }
    return lpCurDMA;
}
