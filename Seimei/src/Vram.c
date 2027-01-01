#include "Vram.h"
#include "DrawMng.h"
#ifdef VERSION_PAL
#include "Main.h"
#endif
#include "Model.h"
#include "Packet.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"

/* The pixel storage formats of the GS. */
#define PSMCT32 0   /* derived name */
#define PSMCT24 1   /* derived name */
#define PSMCT16 2   /* derived name */
#define PSMCT16S 10 /* derived name */
#define PSMT8 19    /* derived name */
#define PSMT4 20    /* derived name */
#define PSMT8H 27   /* derived name */
#define PSMT4HL 36  /* derived name */
#define PSMT4HH 44  /* derived name */
#define PSMZ32 48   /* derived name */
#define PSMZ24 49   /* derived name */
#define PSMZ16 50   /* derived name */
#define PSMZ16S 58  /* derived name */

static VRAMMNG VramMngSt;
VRAMMNG *lpVramMng = &VramMngSt;
static int GetFrameSize(int w, int h, int psm);
static int GetZBufSize(int w, int h, int zpsm);
static int GetClutByte(int cpsm);



void InitVramMng(int w, int h, int psm, int zpsm)
{
    int BufferSize = GetFrameSize(w, h, psm) / 4 / 2048;



    sceGsSetDefDBuff((void *)&lpDrawMng->dbBuf, psm, w, h, 3, zpsm, 1);


    lpDrawMng->dbBuf.draw0.frame1.FBP = BufferSize;
    lpDrawMng->dbBuf.draw1.frame1.FBP = 0;

    lpDrawMng->dbBuf.draw0.frame1.FBMSK = 0xFF000000;
    lpDrawMng->dbBuf.draw1.frame1.FBMSK = 0xFF000000;

    lpDrawMng->dbBuf.draw0.zbuf1.ZBP = BufferSize * 2;
    lpDrawMng->dbBuf.draw1.zbuf1.ZBP = BufferSize * 2;

    lpDrawMng->dbBuf.disp[0].dispfb.FBP = 0;
    lpDrawMng->dbBuf.disp[1].dispfb.FBP = BufferSize;
#ifdef VERSION_PAL
    if (GameSt.Pal50Hz) {
        lpDrawMng->dbBuf.disp[0].display.DY = 104;
        lpDrawMng->dbBuf.disp[1].display.DY = 104;
    }
#endif
    sceGsSwapDBuff((void *)&lpDrawMng->dbBuf, lpDrawMng->dbBufID);





    lpDrawMng->dbBufID = !lpDrawMng->dbBufID;

    lpVramMng->base = GetZBufSize(w, h, zpsm) + GetFrameSize(w, h, psm) * 2;
    lpVramMng->addr = lpVramMng->base;
}





/* The bytes of a frame buffer. */
static int GetFrameSize(int w, int h, int psm) /* derived name */
{
    switch (psm)
    {
    case PSMCT32:
        return w * h * 4;
    case PSMCT24:
        return w * h * 4;
    case PSMCT16:
    case PSMCT16S:
        return w * h * 2;
    }
    return w * h * 4;
}





/* The bytes of a depth buffer. */
static int GetZBufSize(int w, int h, int zpsm) /* derived name */
{
    switch (zpsm)
    {
    case PSMZ32:
        return w * h * 4;
    case PSMZ24:
        return w * h * 4;
    case PSMZ16:
    case PSMZ16S:
        return w * h * 2;
    }
    return w * h * 4;
}





int GetTexSize(int w, int h, int psm)
{
    switch (psm)
    {
    case PSMCT32:
    case PSMCT24:
    case PSMZ32:
    case PSMZ24:
        if (w < h && w <= 64) { return w * h * 8; }
        return w * h * 4;
    case PSMCT16:
    case PSMCT16S:
    case PSMZ16:
    case PSMZ16S:

        if (w < h && w <= 64) { return w * h * 4; }
        return w * h * 2;
    case PSMT8:
    case PSMT8H:

        if (w < h && w <= 64) { return w * h * 2; }

        if (w / h == 8) { return w * h / 2 * 4; }
        return w * h;

    case PSMT4:
    case PSMT4HL:
    case PSMT4HH:
        if (w < h && w <= 64) { return w * h / 2 * 2; }

        if (w / h == 4) { return w * h / 2 * 2; }

        return w / h == 8 ? w * h / 2 * 4 : w * h / 2;

    }
    return w * h;
}






int GetClutSize(int psm, int cpsm)
{
    switch (psm) {
    case PSMT8:
    case PSMT8H:
        return GetClutByte(cpsm) * 256;
    case PSMT4:
    case PSMT4HL:
    case PSMT4HH:
        return GetClutByte(cpsm) * 16;
    }
    return 0;
}





/* The bytes of a CLUT entry. */
static int GetClutByte(int cpsm) /* derived name */
{
    switch (cpsm)
    {
    case PSMCT32:
        return 4;
    case PSMCT16:
        return 2;
    case PSMCT16S:
        return 2;
    }
    return 0;
}





int GetVramAddr(int align)
{
    lpVramMng->addr = align * ((lpVramMng->addr + align - 1) / align);
    return (lpVramMng->addr + align - 1) / align;
}






void SetNextVramAddr(int size)
{
    lpVramMng->addr += size;



}






void ResetVramAddr(void)
{
    lpVramMng->addr = lpVramMng->base;
}







void ClearZBuffer(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;

    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(4);

    *lpCurDMA++ = 1;
    *lpCurDMA++ = GIF_PRIM(1, 6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0x32001;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(1);
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0x72007000;
    *((unsigned long *)lpCurDMA)++ = 0x8E009000;

    lpMdlPacketMem = lpCurDMA;
}
