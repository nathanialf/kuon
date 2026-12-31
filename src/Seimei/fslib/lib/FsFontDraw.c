/*
 * FsFontDraw.c
 *
 * The font library's drawing side: one DMA packet per character, sent through
 * the GIF channel here or linked into the game's own chain.
 */
#include "FsFontDraw.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/stddef.h"
#include "sce/stdlib.h"

/* what the library keeps in the font's aGeneralBuffer (type name derived) */
typedef struct {
    void *pDmaBuffer;
    unsigned int uiDmaBufferSize;
    void *pDmaCurrent;
    void *pDmaLatest;
    void *pCodeBuffer;
    unsigned int uiCodeBufferSize;
    void *pCodeCurrent;
    unsigned short usEntryStrNum;
    unsigned short usStrNum;
    unsigned short usCodeEntryNum;
    unsigned char bfMode : 1;
    unsigned char bfConText : 1;
    unsigned char bfDmaOverDraw : 1;
    unsigned char bfFfmd : 1;
    unsigned char bfDummy : 4;
    unsigned char ucBfTransTexId;
    char cDmy[26];
    unsigned short usBegin;
} FSFONT_SYSINFO;

/* a GIF tag (type name derived) */
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long dummy : 30;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs;
} GIF_TAG;

struct _FS_TM2_TEX0_ST {
    unsigned long TBP0 : 14;
    unsigned long TBW : 6;
    unsigned long PSM : 6;
    unsigned long TW : 4;
    unsigned long TH_L : 2;
    unsigned long TH_H : 2;
    unsigned long TCC : 1;
    unsigned long TFX : 2;
    unsigned long CBP : 14;
    unsigned long CPSM : 4;
    unsigned long CSM : 1;
    unsigned long CSA : 5;
    unsigned long CLD : 3;
};

struct _FS_TM2_TEX1_ST {
    unsigned long LCM : 1;
    unsigned long dummy0 : 1;
    unsigned long MXL : 3;
    unsigned long MMAG : 1;
    unsigned long MMIN : 3;
    unsigned long MTBA : 1;
    unsigned long dummy1 : 9;
    unsigned long L : 2;
    unsigned long dummy2 : 11;
    unsigned long K : 12;
    unsigned long dummy3 : 20;
};

struct _FS_TM2_TEXINFO_ST {
    struct _FS_TM2_TEX0_ST tex0;
    struct _FS_TM2_TEX1_ST tex1;
};

struct _FS_TM2_HEADER_ST {
    unsigned int size;
    unsigned int wnum;
    unsigned int dummy0;
    unsigned int dummy1;
    struct _FS_TM2_TEXINFO_ST texinfo;
};

/* the same header as _LoadTm2 reads it (type names derived) */
typedef struct {
    unsigned long tbp0 : 14;
    unsigned long tbw : 6;
    unsigned long psm : 6;
    unsigned long tw : 4;
    unsigned long th : 4;
    unsigned long tcc : 1;
    unsigned long tfx : 2;
    unsigned long cbp : 14;
    unsigned long cpsm : 4;
    unsigned long csm : 1;
    unsigned long csa : 5;
    unsigned long cld : 3;
} TM2_TEX0;
typedef struct {
    unsigned long lcm : 1;
    unsigned long blank1 : 1;
    unsigned long mxl : 3;
    unsigned long mmag : 1;
    unsigned long mmin : 3;
    unsigned long mtba : 1;
    unsigned long blank2 : 9;
    unsigned long l : 2;
    unsigned long dummy0 : 11;
    unsigned long k : 12;
    unsigned long dummy1 : 20;
} TM2_TEX1;
typedef struct {
    TM2_TEX0 tex0;
    TM2_TEX1 tex1;
} TM2_TEX;
typedef struct {
    unsigned int size;
    unsigned int wnum;
    unsigned int dummy0;
    unsigned int dummy1;
    TM2_TEX tex;
} TM2_HEADER;
/* pixel formats (derived names) */
#define PSM_T8 0x13
#define PSM_T4 0x14
#define PSM_T8H 0x1B
#define PSM_T4HL 0x24
#define PSM_T4HH 0x2C
/* GS registers (derived names) */
#define GS_TEX0_1 0x06
#define GS_TEX0_2 0x07
#define GS_TEX1_1 0x14
#define GS_TEX1_2 0x15
/* the general buffer of the current font (derived name) */
#define SET_SYSINFO() s_pSysInfo = (FSFONT_SYSINFO *)sCurrentP->aGeneralBuffer
/* empties the DMA buffer (derived name) */
#define RESET_DMA_BUFFER()                                                                         \
    {                                                                                              \
        SET_SYSINFO();                                                                             \
        s_pSysInfo->pDmaCurrent = s_pSysInfo->pDmaBuffer;                                          \
        s_pSysInfo->pDmaLatest = s_pSysInfo->pDmaCurrent;                                          \
        s_pSysInfo->usEntryStrNum = 0;                                                             \
    }
/* empties the code buffer (derived name) */
#define RESET_CODE_BUFFER()                                                                        \
    {                                                                                              \
        SET_SYSINFO();                                                                             \
        s_pSysInfo->pCodeCurrent = s_pSysInfo->pCodeBuffer;                                        \
        s_pSysInfo->usCodeEntryNum = 0;                                                            \
    }
/* waits until the GIF channel and path 3 are idle (derived name) */
#define WAIT_GIF()                                                                                 \
    while ((*D2_CHCR & 0x100) || (*GIF_STAT & 0xC00))                                              \
        ;
static void _MakeDmaPacketTriangleStrip(int texID, float *pos, unsigned int *color, float *uv,
                                        float offsetTop);
static void _MakeDmaPacketSprite(int texID, float *pos, unsigned int *color, float *uv);
static void _MakeDmaPacketSpritePieces(int texID, float *pos, unsigned int *color, float *uv,
                                       int *pieces, int range);
static void _LoadTm2(unsigned int *pTm2, unsigned long *tex0, unsigned long *tex1);
static void _SendPacketByDma(void);
static void _SetDrawCondition(void);
static FSFONT_SYSINFO *s_pSysInfo = NULL;
static struct _FS_FONT_ST *sCurrentP = NULL;
static int s_send_tex_flag = 0;
static float BugPath[300][64][2];
/* makes the latest packet the chain's end or its return; derived name */
static void _CloseDmaPacket(void)
{
    unsigned int *pTag;
    SET_SYSINFO();
    pTag = (unsigned int *)s_pSysInfo->pDmaLatest;
    pTag[0] &= 0x8FFFFFFF;
    if (!s_pSysInfo->bfMode)
        pTag[0] |= 0x60000000;
    else
        pTag[0] |= 0x70000000;
    pTag[1] = 0;
}
/* makes room for a packet; derived name */
static int _CheckDmaBuffer(unsigned int uiSize)
{
    SET_SYSINFO();
    if (s_pSysInfo->uiDmaBufferSize -
            ((unsigned int)s_pSysInfo->pDmaCurrent - (unsigned int)s_pSysInfo->pDmaBuffer) <
        uiSize) {
        if (s_pSysInfo->bfMode == 1) {
            if (s_pSysInfo->bfDmaOverDraw) {
                _CloseDmaPacket();
                _SendPacketByDma();
            } else {
                return -1;
            }
        } else {
            return -1;
        }
    }
    return 0;
}
/* sends the texture's file when it is not the one in the GS; derived name */
static void _TransTexture(int texID, unsigned int *pTm2)
{
    SET_SYSINFO();
    if (texID == 2)
        s_send_tex_flag = 1;
    if (s_pSysInfo->bfMode == 1) {
        if (s_pSysInfo->ucBfTransTexId != texID)
            _LoadTm2(pTm2, NULL, NULL);
        s_pSysInfo->ucBfTransTexId = texID;
    }
}
unsigned int FsFont_GetDmaBufferSize(unsigned int uiStrNum, int iUseItalicFlag)
{
    unsigned int uiSize = 0;


    SET_SYSINFO();





    if (iUseItalicFlag == 0) {
        uiSize += 7;
    } else {
        uiSize += 9;
    }







    uiSize *= uiStrNum;




    return (uiSize + 6) * 16;
}













void FsFont_SetDmaBuffer(void *pDmaBuffer, unsigned int uiDmaBufferSize)
{
    SET_SYSINFO();

    s_pSysInfo->pDmaBuffer = pDmaBuffer;
    s_pSysInfo->uiDmaBufferSize = uiDmaBufferSize;
}













void FsFont_SetMode(FSFONT_MODE Mode, int iNum)
{
    SET_SYSINFO();

    switch (Mode) {

    case FSFONT_MODE_TRANS:

        s_pSysInfo->bfMode = iNum & 1;
        break;
    case FSFONT_MODE_CONTEXT:

        s_pSysInfo->bfConText = iNum & 1;
        break;

    case FSFONT_MODE_DMAOVERDRAW:
        s_pSysInfo->bfDmaOverDraw = iNum & 1;
        break;

    case FSFONT_MODE_FFMD:
        s_pSysInfo->bfFfmd = iNum & 1;



        break;
    }
}














void FontDrawRect(int texID, float *pos, unsigned int *color, float *uv, float offsetTop)
{
    int pieces[2];

    SET_SYSINFO();


    _TransTexture(texID, (unsigned int *)sCurrentP->pTex[texID]);



    if (offsetTop == 0.0f) {

        if (sCurrentP->piecePixel == 0) {


            _MakeDmaPacketSprite(texID, pos, color, uv);
        }

        else {
            pieces[0] = ((int)(pos[2] - pos[0]) + sCurrentP->piecePixel - 1) / sCurrentP->piecePixel;
            pieces[1] = ((int)((pos[3] - pos[1]) * 0.5f) + sCurrentP->piecePixel - 1) / sCurrentP->piecePixel;
            if (pieces[0] < 1) pieces[0] = 1;
            if (pieces[0] > 8) pieces[0] = 8;
            if (pieces[1] < 1) pieces[1] = 1;
            if (pieces[1] > 8) pieces[1] = 8;
            _MakeDmaPacketSpritePieces(texID, pos, color, uv, pieces, sCurrentP->moveRange);
        }
    }
    else {
        _MakeDmaPacketTriangleStrip(texID, pos, color, uv, offsetTop);
    }



}










int FsFontBegin(void)
{

    SET_SYSINFO();


    if (s_pSysInfo->usBegin++) return 0;


    RESET_CODE_BUFFER();
    RESET_DMA_BUFFER();


    s_pSysInfo->usStrNum = 0;


    s_pSysInfo->ucBfTransTexId = 255;


    _SetDrawCondition();

    return 0;
}








int FsFontEnd(void)
{

    SET_SYSINFO();


    if (s_pSysInfo->usBegin == 0) return 0;
    if (--s_pSysInfo->usBegin > 0) return 0;


    _CloseDmaPacket();


    if (s_pSysInfo->bfMode == 1) {


        if (s_pSysInfo->usEntryStrNum > 0) _SendPacketByDma();
    }

    return 0;
}










void FsFontReSetSendTexFlag(void)
{
    s_send_tex_flag = 0;
}
int FsFontGetSendTexFlag(void) { return s_send_tex_flag; }
































































































































































/* a DMA tag; derived name */
static void *_SetDmaTag(void *p, unsigned int id, unsigned int qwc, unsigned int addr)
{
    unsigned int *pu = (unsigned int *)p;

    *pu++ = id | (qwc & 0xFFFF);
    *pu++ = addr;
    *(unsigned long *)pu = 0;
    return pu + 2;
}

/* derived name */
static void *_SetGifTag(void *p, int nloop, int eop, unsigned int *pPrim, int flg, int nreg,
                        unsigned long regs)
{
    GIF_TAG *pTag = (GIF_TAG *)p;

    pTag->nloop = nloop;
    pTag->eop = eop;
    pTag->dummy = 0;
    pTag->pre = pPrim ? 1 : 0;
    if (pPrim)
        pTag->prim = *pPrim & 0x7FF;
    else
        pTag->prim = 0;
    pTag->flg = flg;
    pTag->nreg = nreg;
    pTag->regs = regs;
    return (char *)p + 16;
}

/* a register's value and its address; derived name */
static void *_SetAD(void *p, unsigned long addr, unsigned long data)
{
    unsigned long *pl = (unsigned long *)p;

    *pl++ = data;
    *pl++ = addr;
    return pl;
}

/* a screen height in GS coordinates; derived name */
static int _ConvY(float y)
{
    y = 224.0f - y;
    if (s_pSysInfo->bfFfmd == 1)
        y /= 2.0f;
    return (2048.0f - y) * 16.0f;
}

/* derived name */
static void *_SetXYZ2(void *p, float x, float y)
{
    short *ps = (short *)p;

    SET_SYSINFO();
    *ps++ = (1728.0f + x) * 16.0f;
    *ps++ = _ConvY(y);
    *(unsigned int *)ps = 0x1000000;
    return ps + 2;
}

/* derived name */
static void *_SetST(void *p, float s, float t)
{
    float *pf = (float *)p;

    *pf++ = s;
    *pf++ = t;
    return pf;
}

/* derived name */
static void *_SetRGBAQ(void *p, unsigned int rgba, float q)
{
    unsigned int *pu = (unsigned int *)p;

    *pu++ = rgba;
    *pu++ = *(unsigned int *)&q;
    return pu;
}

static void _SetDrawCondition(void)
{
    void *pDmaCur;



    SET_SYSINFO();


    if (s_pSysInfo->pDmaBuffer) {
        pDmaCur = s_pSysInfo->pDmaCurrent;













        s_pSysInfo->pDmaLatest = pDmaCur;


        pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, 5, (unsigned int)pDmaCur + (5 + 1) * 16);







        if (!s_pSysInfo->bfMode)









            ((unsigned int *)pDmaCur)[-1] = 0x51000000 | 5;




        pDmaCur = _SetGifTag(pDmaCur, 4, 1, NULL, 0, 1, 14);


        pDmaCur = _SetAD(pDmaCur, 63, 0);


        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 9 : 8, 0);






        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 72 : 71, 0x31001);






        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 67 : 66, 68);





        s_pSysInfo->pDmaCurrent = pDmaCur; }
}
























































































































static void _SendPacketByDma(void)
{

    SET_SYSINFO();






    WAIT_GIF();


    *D2_QWC = 0;
    *D2_MADR = 0;
    *D2_TADR = (int)s_pSysInfo->pDmaBuffer;

    FlushCache(0);


    *D2_CHCR = 0x145;



    WAIT_GIF();


    RESET_DMA_BUFFER();
}











static void _LoadTm2(unsigned int *pTm2, unsigned long *tex0, unsigned long *tex1)
{
    TM2_HEADER *thp;
    sceGsLoadImage li;
    unsigned short w;
    unsigned short h;
    int m;

    thp = (TM2_HEADER *)pTm2;
    w = 1 << thp->tex.tex0.tw;
    h = 1 << thp->tex.tex0.th;


    WAIT_GIF();

    if (thp->tex.tex0.psm == PSM_T8) m = 2;
    else if (thp->tex.tex0.psm == PSM_T8H) m = 2;
    else if (thp->tex.tex0.psm == PSM_T4) m = 1;
    else if (thp->tex.tex0.psm == PSM_T4HH) m = 1;
    else if (thp->tex.tex0.psm == PSM_T4HL) m = 1;
    else m = 8;
    if (m * (w * h) >= 0x80000) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.tbp0, thp->tex.tex0.tbw, thp->tex.tex0.psm, 0, 0, w,
                             h / 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + 32);

        WAIT_GIF();
        sceGsSetDefLoadImage(&li, thp->tex.tex0.tbp0, thp->tex.tex0.tbw, thp->tex.tex0.psm, 0,
                             h / 2, w, h / 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + m * (w * h) / 4 + 32);
        WAIT_GIF();
    }
    else {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.tbp0, thp->tex.tex0.tbw, thp->tex.tex0.psm, 0, 0, w,
                             h);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + 32);

        WAIT_GIF();
    }

    if (thp->tex.tex0.psm == PSM_T8) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.cbp, 1, thp->tex.tex0.cpsm, 0, 0, 16, 16);

        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }
    else if (thp->tex.tex0.psm == PSM_T8H) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.cbp, 1, thp->tex.tex0.cpsm, 0, 0, 16, 16);

        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }
    else if (thp->tex.tex0.psm == PSM_T4) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.cbp, 1, thp->tex.tex0.cpsm, 0, 0, 8, 2);

        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }
    else if (thp->tex.tex0.psm == PSM_T4HH) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.cbp, 1, thp->tex.tex0.cpsm, 0, 0, 8, 2);

        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }
    else if (thp->tex.tex0.psm == PSM_T4HL) {
        sceGsSetDefLoadImage(&li, thp->tex.tex0.cbp, 1, thp->tex.tex0.cpsm, 0, 0, 8, 2);

        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }

    if (tex0) *tex0 = ((unsigned long *)pTm2)[2];
    if (tex1) *tex1 = ((unsigned long *)pTm2)[3];
}












static void _MakeDmaPacketSpritePieces(int texID, float *pos, unsigned int *color, float *uv,
                                       int *pieces, int range)
{ int countX; int countY; float PosX[9]; float PosY[9]; float TexS[9]; float TexT[9];
    unsigned int uiTransSize;
    unsigned int uiPacketSize;
    void *pDmaCur;
    struct _FS_TM2_HEADER_ST *pTm2Head;
    unsigned int uiPrim;
    float RandPosX;
    float RandPosY;
    uiPacketSize = uiTransSize = pieces[0] * pieces[1] * 2 + 5;
    uiPacketSize++;
    pTm2Head = (struct _FS_TM2_HEADER_ST *)sCurrentP->pTex[texID];



















    if (_CheckDmaBuffer(uiPacketSize))
        return;

    pDmaCur = s_pSysInfo->pDmaCurrent;


    s_pSysInfo->pDmaLatest = pDmaCur;


    pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiTransSize,
                         (unsigned int)pDmaCur + (uiTransSize + 1) * 16);






    if (!s_pSysInfo->bfMode) {









        ((unsigned int *)pDmaCur)[-1] = 0x51000000 | uiTransSize;
    }





    uiPrim = 0x5E | ((unsigned long)s_pSysInfo->bfConText << 9);

    pDmaCur = _SetGifTag(pDmaCur, 3, 0, &uiPrim, 0, 1, 14);











    pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? GS_TEX1_2 : GS_TEX1_1,
                     *(long *)&pTm2Head->texinfo.tex1);




    pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? GS_TEX0_2 : GS_TEX0_1,
                     *(long *)&pTm2Head->texinfo.tex0);




    *((unsigned int *)pDmaCur)++ = color[0];
    *((float *)pDmaCur)++ = 1.0f;
    *((long *)pDmaCur)++ = 1;






    pDmaCur = _SetGifTag(pDmaCur, pieces[0] * pieces[1], 1, NULL, 1, 4, 0x5252);











    PosX[0] = pos[0]; PosX[pieces[0]] = pos[2];
    PosY[0] = pos[1]; PosY[pieces[1]] = pos[3];
    TexS[0] = uv[0]; TexS[pieces[0]] = uv[2];
    TexT[0] = uv[1]; TexT[pieces[1]] = uv[3];
    for (countX = 1; countX < pieces[0]; countX++) {
        PosX[countX] = PosX[0] + countX * (PosX[pieces[0]] - PosX[0]) / pieces[0];
        TexS[countX] = TexS[0] + countX * (TexS[pieces[0]] - TexS[0]) / pieces[0];
    }
    for (countY = 1; countY < pieces[1]; countY++) {
        PosY[countY] = PosY[0] + countY * (PosY[pieces[1]] - PosY[0]) / pieces[1];
        TexT[countY] = TexT[0] + countY * (TexT[pieces[1]] - TexT[0]) / pieces[1];
    }


    for (countY = 0; countY < pieces[1]; countY++) {
        for (countX = 0; countX < pieces[0]; countX++) {

            RandPosX = BugPath[range][(countY + countX * pieces[0]) * 2][0];
            RandPosY = BugPath[range][(countY + countX * pieces[0]) * 2][1];






            pDmaCur = _SetST(pDmaCur, TexS[countX], TexT[countY]);


            pDmaCur = _SetXYZ2(pDmaCur, RandPosX + PosX[countX], RandPosY + PosY[countY]);


            pDmaCur = _SetST(pDmaCur, TexS[countX + 1], TexT[countY + 1]);


            pDmaCur = _SetXYZ2(pDmaCur, RandPosX + PosX[countX + 1], RandPosY + PosY[countY + 1]);
        }
    }

    s_pSysInfo->pDmaCurrent = pDmaCur;

    s_pSysInfo->usStrNum++;
    s_pSysInfo->usEntryStrNum++;
}













static void _MakeDmaPacketSprite(int texID, float *pos, unsigned int *color, float *uv)
{
    void *pDmaCur;

    struct _FS_TM2_HEADER_ST *pTm2Head = (struct _FS_TM2_HEADER_ST *)sCurrentP->pTex[texID];
    unsigned int uiPrim;
    unsigned long regs;

















    if (_CheckDmaBuffer(7))
        return;

    pDmaCur = s_pSysInfo->pDmaCurrent;


    s_pSysInfo->pDmaLatest = pDmaCur;


    pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, 6, (unsigned int)pDmaCur + (6 + 1) * 16);







    if (!s_pSysInfo->bfMode) {









        ((unsigned int *)pDmaCur)[-1] = 0x51000000 | 6;

    }




    uiPrim = 0x5E | ((unsigned long)s_pSysInfo->bfConText << 9);

    pDmaCur = _SetGifTag(pDmaCur, 1, 0, &uiPrim, 0, 1, 14);











    pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? GS_TEX1_2 : GS_TEX1_1,
                     *(long *)&pTm2Head->texinfo.tex1);







    regs = 0x525210;
    if (!s_pSysInfo->bfConText)
        regs |= GS_TEX0_1;
    else
        regs |= GS_TEX0_2;

    pDmaCur = _SetGifTag(pDmaCur, 1, 1, NULL, 1, 6, regs);











    *(long *)pDmaCur = *(long *)&pTm2Head->texinfo.tex0;
    pDmaCur = (char *)pDmaCur + 8;

    pDmaCur = _SetRGBAQ(pDmaCur, color[0], 1.0f);


    pDmaCur = _SetST(pDmaCur, uv[0], uv[1]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[0], pos[1]);


    pDmaCur = _SetST(pDmaCur, uv[2], uv[3]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[2], pos[3]);

    s_pSysInfo->pDmaCurrent = pDmaCur;

    s_pSysInfo->usStrNum++;
    s_pSysInfo->usEntryStrNum++;
}












static void _MakeDmaPacketTriangleStrip(int texID, float *pos, unsigned int *color, float *uv,
                                        float offsetTop)
{
    void *pDmaCur;

    struct _FS_TM2_HEADER_ST *pTm2Head = (struct _FS_TM2_HEADER_ST *)sCurrentP->pTex[texID];
    unsigned int uiPrim;
    unsigned long regs;













    if (_CheckDmaBuffer(9))
        return;

    pDmaCur = s_pSysInfo->pDmaCurrent;


    s_pSysInfo->pDmaLatest = pDmaCur;


    pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, 8, (unsigned int)pDmaCur + (8 + 1) * 16);







    if (!s_pSysInfo->bfMode) {









        ((unsigned int *)pDmaCur)[-1] = 0x51000000 | 8;

    }




    uiPrim = 0x5C | ((unsigned long)s_pSysInfo->bfConText << 9);

    pDmaCur = _SetGifTag(pDmaCur, 1, 0, &uiPrim, 0, 1, 14);











    pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? GS_TEX1_2 : GS_TEX1_1,
                     *(long *)&pTm2Head->texinfo.tex1);







    regs = 0x5252525210;
    if (!s_pSysInfo->bfConText)
        regs |= GS_TEX0_1;
    else
        regs |= GS_TEX0_2;

    pDmaCur = _SetGifTag(pDmaCur, 1, 1, NULL, 1, 10, regs);











    *(long *)pDmaCur = *(long *)&pTm2Head->texinfo.tex0;
    pDmaCur = (char *)pDmaCur + 8;

    pDmaCur = _SetRGBAQ(pDmaCur, color[0], 1.0f);



    pDmaCur = _SetST(pDmaCur, uv[0], uv[1]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[0] + offsetTop, pos[1]);



    pDmaCur = _SetST(pDmaCur, uv[2], uv[1]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[2] + offsetTop, pos[1]);



    pDmaCur = _SetST(pDmaCur, uv[0], uv[3]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[0], pos[3]);



    pDmaCur = _SetST(pDmaCur, uv[2], uv[3]);


    pDmaCur = _SetXYZ2(pDmaCur, pos[2], pos[3]);

    s_pSysInfo->pDmaCurrent = pDmaCur;

    s_pSysInfo->usStrNum++;
    s_pSysInfo->usEntryStrNum++;
}




































































































































































void FontSetRefCurrentPtr(struct _FS_FONT_ST *pCurrent)
{
    sCurrentP = pCurrent;
}









void FontSetRefStatePtr(struct _FS_FONT_DRAW_STATE_ST *pState) {}







void FsFontInitBugPath(void)
{
    int i;
    int j;
    int k;
    float Pos;
    for (k = 0; k < 2; k++) {
        for (j = 0; j < 64; j++) {
            Pos = 0.0f;
            for (i = 0; i < 300; i++) {
                BugPath[i][j][k] = Pos;
                if (i < 100)
                    Pos += 0.0001f * (i * (rand() % 200 - 100));
                else
                    Pos += 0.01f * (rand() % 200 - 100);
            }
        }
    }

}
