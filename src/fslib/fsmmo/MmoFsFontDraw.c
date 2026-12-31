/*
 * MmoFsFontDraw.c: the font library's drawing side: one DMA packet per character, sent
 * through the GIF channel here or linked into the game's own chain.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "MmoFsFontDraw.h"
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
    unsigned char bfTransTex : 1;
    unsigned char bfDummy : 3;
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
#define PSM_CT32 0x00
#define PSM_CT24 0x01
#define PSM_CT16 0x02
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
#define GS_TEXFLUSH 0x3F
#define GS_BITBLTBUF 0x50
#define GS_TRXPOS 0x51
#define GS_TRXREG 0x52
#define GS_TRXDIR 0x53

/* the general buffer of the current font (derived name) */
#define SET_SYSINFO() s_pSysInfo = (FSFONT_SYSINFO *)sCurrentP->aGeneralBuffer

/*
 * The header of one of the current font's textures (derived name). pTex is the
 * first member of the font, and it is read here through the header's own type.
 */
#define GET_TM2_HEAD(id) ((*(struct _FS_TM2_HEADER_ST ***)&sCurrentP)[id])

/* empties the DMA buffer and starts it with an empty tag (derived name) */
#define RESET_DMA_BUFFER()                                                                         \
    {                                                                                              \
        SET_SYSINFO();                                                                             \
        s_pSysInfo->pDmaCurrent = s_pSysInfo->pDmaBuffer;                                          \
        s_pSysInfo->pDmaLatest = s_pSysInfo->pDmaCurrent;                                          \
        _SetDmaTag(s_pSysInfo->pDmaCurrent, 0x20000000, 0, 0);                                     \
        s_pSysInfo->usEntryStrNum = 0;                                                             \
        s_pSysInfo->ucBfTransTexId = 255;                                                          \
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
static void _TransTextureFromFileInMemory(unsigned int *pTm2);
static void _TransTexture(void *pImage, unsigned int uiTbp, unsigned int uiTbw, unsigned int uiPsm,
                          unsigned int uiW, unsigned int uiH);
static void _SendPacketByDma(void);
static void _SetDrawCondition(void);

static FSFONT_SYSINFO *s_pSysInfo = NULL;
static struct _FS_FONT_ST *sCurrentP = NULL;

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
    uiSize *= 16;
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
static unsigned int _ConvY(float y)
{
    y = 224.0f - y;
    if (s_pSysInfo->bfFfmd == 1)
        y /= 2.0f;
    return (2048.0f - y) * 16.0f;
}

/* derived name */
static void *_SetXYZ2(void *p, float x, float y)
{
    unsigned short *ps = (unsigned short *)p;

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

/* two VIF codes; derived name */
static void *_SetVifCode(void *p, unsigned int code0, unsigned int code1)
{
    unsigned int *pu = (unsigned int *)p;

    *pu++ = code0;
    *pu++ = code1;
    return pu;
}

/* sends the texture's file when it is not the one in the GS; derived name */
static void _CheckTexture(int texID, unsigned int *pTm2)
{
    SET_SYSINFO();
    if (s_pSysInfo->bfTransTex) {
        if (s_pSysInfo->ucBfTransTexId != texID) {
            _TransTextureFromFileInMemory(pTm2);
            s_pSysInfo->ucBfTransTexId = texID;
        }
    }
}

unsigned int MmoFsFont_GetDmaBufferSize(unsigned int uiStrNum, int iUseItalicFlag)
{
    unsigned int uiTransSize = 11;
    unsigned int uiSize = 0;

    SET_SYSINFO();
    if (iUseItalicFlag == 0) {
        uiSize += 7;
    } else {
        uiSize += 9;
    }
    if (!s_pSysInfo->bfMode) {
        uiSize += 1;
        uiTransSize += 2;
    }
    if (s_pSysInfo->bfTransTex == 1)
        uiSize += uiTransSize;
    uiSize *= uiStrNum;
    uiSize += 5;
    uiSize *= 16;
    return uiSize;
}

void MmoFsFont_SetDmaBuffer(void *pDmaBuffer, unsigned int uiDmaBufferSize)
{
    SET_SYSINFO();
    if (uiDmaBufferSize < MmoFsFont_GetDmaBufferSize(1, 0)) {
        pDmaBuffer = NULL;
        uiDmaBufferSize = 0;
    }
    s_pSysInfo->pDmaBuffer = pDmaBuffer;
    s_pSysInfo->uiDmaBufferSize = uiDmaBufferSize;
}

void MmoFsFont_SetMode(FSFONT_MODE Mode, int iNum)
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
    case FSFONT_MODE_TRANSTEX:
        s_pSysInfo->bfTransTex = iNum & 1;
        break;
    }
}

void MmoFontDrawRect(int texID, float *pos, unsigned int *color, float *uv, float offsetTop)
{
    SET_SYSINFO();
    _CheckTexture(texID, (unsigned int *)sCurrentP->pTex[texID]);

    if (offsetTop == 0.0f) {
        _MakeDmaPacketSprite(texID, pos, color, uv);
    } else {
        _MakeDmaPacketTriangleStrip(texID, pos, color, uv, offsetTop);
    }
}

int MmoFsFontBegin(void)
{
    SET_SYSINFO();

    if (s_pSysInfo->usBegin++)
        return 0;

    RESET_CODE_BUFFER();
    RESET_DMA_BUFFER();
    s_pSysInfo->usStrNum = 0;
    _SetDrawCondition();

    return 0;
}

int MmoFsFontEnd(void)
{
    SET_SYSINFO();

    if (s_pSysInfo->usBegin == 0)
        return 0;
    if (--s_pSysInfo->usBegin > 0)
        return 0;

    _CloseDmaPacket();

    if (s_pSysInfo->bfMode == 1) {
        if (s_pSysInfo->usEntryStrNum > 0)
            _SendPacketByDma();
    }

    return 0;
}

static void _SetDrawCondition(void)
{
    unsigned int uiTransSize = 4;
    void *pDmaCur;

    SET_SYSINFO();
    if (s_pSysInfo->pDmaBuffer) {
        pDmaCur = s_pSysInfo->pDmaCurrent;
        if (!s_pSysInfo->bfMode)
            uiTransSize++;
        s_pSysInfo->pDmaLatest = pDmaCur;
        pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiTransSize,
                             (unsigned int)pDmaCur + (uiTransSize + 1) * 16);
        if (!s_pSysInfo->bfMode) {
            pDmaCur = _SetVifCode(pDmaCur, 0, 0);
            pDmaCur = _SetVifCode(pDmaCur, 0, 0x51000000 | 4);
        }
        pDmaCur = _SetGifTag(pDmaCur, 3, 1, NULL, 0, 1, 14);
        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 9 : 8, 5);
        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 72 : 71, 0x31001);
        pDmaCur = _SetAD(pDmaCur, s_pSysInfo->bfConText ? 67 : 66, 68);
        s_pSysInfo->pDmaCurrent = pDmaCur;
    }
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

static void _MakeDmaPacketSprite(int texID, float *pos, unsigned int *color, float *uv)
{
    void *pDmaCur;
    unsigned int uiTransSize = 6;
    struct _FS_TM2_HEADER_ST *pTm2Head = GET_TM2_HEAD(texID);
    unsigned int uiPrim;
    unsigned long regs;

    SET_SYSINFO();
    if (1280.0f < pos[0] || pos[2] < -640.0f || pos[1] < -100.0f || 548.0f < pos[3])
        return;
    if (!s_pSysInfo->bfMode)
        uiTransSize++;
    if (_CheckDmaBuffer(uiTransSize + 1))
        return;

    pDmaCur = s_pSysInfo->pDmaCurrent;
    s_pSysInfo->pDmaLatest = pDmaCur;

    pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiTransSize,
                         (unsigned int)pDmaCur + (uiTransSize + 1) * 16);

    if (!s_pSysInfo->bfMode) {
        pDmaCur = _SetVifCode(pDmaCur, 0, 0);
        pDmaCur = _SetVifCode(pDmaCur, 0, 0x51000000 | 6);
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
    unsigned int uiTransSize = 8;
    struct _FS_TM2_HEADER_ST *pTm2Head = GET_TM2_HEAD(texID);
    unsigned int uiPrim;
    unsigned long regs;

    SET_SYSINFO();
    if (!s_pSysInfo->bfMode)
        uiTransSize++;
    if (_CheckDmaBuffer(uiTransSize + 1))
        return;

    pDmaCur = s_pSysInfo->pDmaCurrent;
    s_pSysInfo->pDmaLatest = pDmaCur;

    pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiTransSize,
                         (unsigned int)pDmaCur + (uiTransSize + 1) * 16);

    if (!s_pSysInfo->bfMode) {
        pDmaCur = _SetVifCode(pDmaCur, 0, 0);
        pDmaCur = _SetVifCode(pDmaCur, 0, 0x51000000 | 8);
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

void MmoFontSetRefCurrentPtr(struct _FS_FONT_ST *pCurrent)
{
    sCurrentP = pCurrent;
}

void MmoFontSetRefStatePtr(struct _FS_FONT_DRAW_STATE_ST *pState) {}

static void _TransTextureFromFileInMemory(unsigned int *pTm2)
{
    TM2_HEADER *thp = (TM2_HEADER *)pTm2;
    TM2_TEX *pTex;
    char *pData = (char *)pTm2 + 32;
    char *pClut;
    unsigned int uiW;
    unsigned int uiH;

    if (!thp)
        return;
    pTex = &thp->tex;
    uiW = 1 << pTex->tex0.tw;
    uiH = 1 << pTex->tex0.th;
    _TransTexture(pData, pTex->tex0.tbp0, pTex->tex0.tbw, pTex->tex0.psm, uiW, uiH);
    pClut = pData + thp->wnum;
    switch (pTex->tex0.psm) {
    case PSM_T8:
    case PSM_T8H:
        _TransTexture(pClut, pTex->tex0.cbp, 1, pTex->tex0.cpsm, 16, 16);
        break;
    case PSM_T4:
    case PSM_T4HH:
    case PSM_T4HL:
        _TransTexture(pClut, pTex->tex0.cbp, 1, pTex->tex0.cpsm, 8, 2);
        break;
    default:
        break;
    }
}

static void _TransTexture(void *pImage, unsigned int uiTbp, unsigned int uiTbw, unsigned int uiPsm,
                          unsigned int uiW, unsigned int uiH)
{
    void *pDmaCur;
    unsigned int uiSendSize;
    unsigned int uiAddr = uiTbp;
    unsigned int uiSize;
    unsigned int uiHeadSize = 6;
    unsigned int uiFlushSize = 2;
    unsigned int uiNum = uiW * uiH;
    float fByte;

    SET_SYSINFO();
    switch (uiPsm) {
    case PSM_CT32:
        fByte = 4.0f;
        break;
    case PSM_CT24:
        fByte = 3.0f;
        break;
    case PSM_CT16:
        fByte = 2.0f;
        break;
    case PSM_T8:
    case PSM_T8H:
        fByte = 1.0f;
        break;
    case PSM_T4:
    case PSM_T4HH:
    case PSM_T4HL:
        fByte = 0.5f;
        break;
    default:
        return;
    }
    uiSize = uiNum * fByte;
    if (!s_pSysInfo->bfMode) {
        uiHeadSize++;
        uiFlushSize++;
    }
    while (1) {
        if (uiSize == 0)
            return;
        if (uiSize < 0x7FFF0)
            uiSendSize = uiSize;
        else
            uiSendSize = 0x7FFF0;
        uiSize -= uiSendSize;
        uiH = uiSendSize / uiW / fByte;
        if (_CheckDmaBuffer(uiHeadSize + 1 + 1 + uiFlushSize + 1))
            return;
        pDmaCur = s_pSysInfo->pDmaCurrent;
        pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiHeadSize,
                             (unsigned int)pDmaCur + (uiHeadSize + 1) * 16);
        if (!s_pSysInfo->bfMode) {
            pDmaCur = _SetVifCode(pDmaCur, 0, 0);
            pDmaCur = _SetVifCode(pDmaCur, 0, 0x51000000 | 6);
        }
        pDmaCur = _SetGifTag(pDmaCur, 4, 0, NULL, 0, 1, 14);
        pDmaCur = _SetAD(pDmaCur, GS_BITBLTBUF,
                         (unsigned long)uiAddr << 32 | (unsigned long)uiTbw << 48 |
                             (unsigned long)uiPsm << 56);
        pDmaCur = _SetAD(pDmaCur, GS_TRXPOS, 0);
        pDmaCur = _SetAD(pDmaCur, GS_TRXREG, (unsigned long)uiW | (unsigned long)uiH << 32);
        pDmaCur = _SetAD(pDmaCur, GS_TRXDIR, 0);
        pDmaCur = _SetGifTag(pDmaCur, uiSendSize / 16, 1, NULL, 2, 0, 0);
        pDmaCur = _SetDmaTag(pDmaCur, 0x30000000, uiSendSize / 16, (unsigned int)pImage);
        s_pSysInfo->pDmaLatest = pDmaCur;
        pDmaCur = _SetDmaTag(pDmaCur, 0x20000000, uiFlushSize,
                             (unsigned int)pDmaCur + (uiFlushSize + 1) * 16);
        if (!s_pSysInfo->bfMode) {
            pDmaCur = _SetVifCode(pDmaCur, 0, 0);
            pDmaCur = _SetVifCode(pDmaCur, 0, 0x51000000 | 2);
        }
        pDmaCur = _SetGifTag(pDmaCur, 1, 1, NULL, 0, 1, 14);
        pDmaCur = _SetAD(pDmaCur, GS_TEXFLUSH, 0);
        s_pSysInfo->pDmaCurrent = pDmaCur;
        s_pSysInfo->usEntryStrNum++;
        uiAddr += uiSendSize / 2 / 64;
        pImage = (char *)pImage + uiSendSize;
    }
}
