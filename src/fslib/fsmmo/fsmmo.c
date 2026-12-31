/*
 * fsmmo.c: the movie message: its file, its time and what it draws.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */

#include "fsmmo.h"
#include "MmoFont.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/stddef.h"
#include "sce/string.h"

#define FONT_NUM 3
#define BLUR_MAX 8
#define UV_SCALE 1000.0f

/* pixel formats */
#define PSM_T8 0x13
#define PSM_T4 0x14
#define PSM_T8H 0x1B
#define PSM_T4HL 0x24
#define PSM_T4HH 0x2C

/* an entry's type */
#define ENTRY_TEXT 0
#define ENTRY_TEXT2 1
#define ENTRY_TEXTURE 2

#define RESOURCE_CALCED 1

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
    unsigned int size;
    unsigned int wnum;
    unsigned int dummy0;
    unsigned int dummy1;
    TM2_TEX0 tex0;
    unsigned long tex1;
} TM2_HEADER;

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

typedef struct {
    float x;
    float y;
} POINT;

typedef struct {
    float x;
    float y;
    float w;
    float h;
} RECT;

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} COLOR;

typedef struct {
    float x;
    float y;
    float z;
    float rhw;
    unsigned int color;
    float u;
    float v;
} VERTEX;

/* one moment of a movement; the next one follows it */
typedef struct {
    unsigned int time;
    unsigned int reserve0;
    unsigned char isEnd;
    unsigned char prm;
    unsigned char reserve1[6];
    RECT rect;
} SCREEN_KEY;

typedef struct {
    unsigned int time;
    unsigned int reserve0;
    unsigned char isEnd;
    unsigned char prm;
    unsigned char reserve1[18];
    COLOR color;
} COLOR_KEY;

typedef struct {
    unsigned short keyNum[2]; /* the screen's, the colour's */
    unsigned char type;
    unsigned char align;
    unsigned char reserve0[2];
    unsigned int keyOffset[2];
    unsigned int dataOffset;
    unsigned int startTime;
    unsigned char reserve1[8];

    union {
        unsigned int fontID;

        struct {
            unsigned short x;
            unsigned short y;
            unsigned short w;
            unsigned short h;
        } uv;
    } u;

    unsigned char reserve2[4];
    char isFixed;
    unsigned char reserve3[19];
} ENTRY;

typedef struct {
    unsigned int magic;
    unsigned int endTime;
    unsigned short entryNum;
    unsigned char reserve0;
    unsigned char frameRate;
    unsigned int fontOffset;
    unsigned char reserve1[16];
} FILE_HEADER;

typedef struct {
    unsigned int texOffset[4];
    unsigned int ccmOffset[4];
} FONT_TABLE;

typedef struct _RESOURCE_ST {
    struct _RESOURCE_ST *pNext;
    ENTRY *pEntry;
    void (*pCalc)(struct _RESOURCE_ST *pRes);
    void (*pDraw)(struct _RESOURCE_ST *pRes);
    void *pScreenKey;
    void *pColorKey;
    void *pData;
    int isHidden;

    union {
        struct {
            POINT pos;
            POINT reserve;
            COLOR color;
            unsigned char flag;
            unsigned char reserve1[11];
            POINT blur[BLUR_MAX];
        } text;

        struct {
            POINT pos[4];
            COLOR color[4];
            POINT uv[4];
            unsigned char reserve[16];
        } tex;
    } u;
} RESOURCE;

typedef struct {
    float time;
    float frameTime;
    FILE_HEADER *pHeader;
    ENTRY *pEntry;
    int reserve;
    unsigned char *pWork;
    RESOURCE *pTop;
    struct _FS_CCM_HEADER_ST *pCCM[FONT_NUM];
    void *pTex[FONT_NUM];
    int reserve1;
    POINT textPos;
    int blurNum;
} MMO_DATA;

typedef float (*PRM_FUNC)(void *pKey, unsigned int time);

static MMO_DATA sMmoData;

#define WAIT_GIF()                                                                                 \
    while ((*D2_CHCR & 0x100) || (*GIF_STAT & 0xC00))                                              \
        ;

static void *SetGifTag(void *p, int nloop, int eop, int pre, int prim, int flg, int nreg,
                       unsigned long regs) /* derived name */
{
    GIF_TAG *pTag = (GIF_TAG *)p;

    pTag->nloop = nloop;
    pTag->eop = eop;
    pTag->dummy = 0;
    pTag->pre = pre;
    pTag->prim = prim;
    pTag->flg = flg;
    pTag->nreg = nreg;
    pTag->regs = regs;
    return (char *)p + 16;
}

static void *SetAD(void *p, unsigned long addr, unsigned long data) /* derived name */
{
    unsigned long *pl = (unsigned long *)p;

    *pl++ = data;
    *pl++ = addr;
    return pl;
}

static void *SetWord(void *p, unsigned int x, unsigned int y, unsigned int z,
                     unsigned int w) /* derived name */
{
    unsigned int *pu = (unsigned int *)p;

    *pu++ = x;
    *pu++ = y;
    *pu++ = z;
    *pu++ = w;
    return pu;
}

void fsmmo_LoadTm2(unsigned int *pTm2, unsigned long *tex0, unsigned long *tex1);

void fsmmo_DrawSprite(RECT *pRect, RECT *pUV, RESOURCE *pRes)
{
    unsigned long packet[24];
    unsigned long tex0;
    float q = 1.0f;
    void *p = packet;
    unsigned int uiQ = *(unsigned int *)&q;

    if (640.0f < pRect->x || 448.0f < pRect->y || pRect->w < 0.0f || pRect->h < 0.0f)
        return;
    WAIT_GIF();
    fsmmo_LoadTm2((unsigned int *)pRes->pData, &tex0, NULL);
    p = SetAD(p, 0, 0x7000000B);
    p = SetGifTag(p, 1, 1, 1, 0x5E, 0, 10, 0x52521EEEEE);
    p = SetAD(p, 63, 0);
    p = SetAD(p, 8, 5);
    p = SetAD(p, 71, 0x71001);
    p = SetAD(p, 66, 68);
    p = SetAD(p, 6, tex0);
    p = SetWord(p, pRes->u.tex.color[0].r, pRes->u.tex.color[0].g, pRes->u.tex.color[0].b,
                pRes->u.tex.color[0].a);
    p = SetWord(p, *(unsigned int *)&pUV->x, *(unsigned int *)&pUV->y, uiQ, 0);
    p = SetWord(p, (1728.0f + pRect->x) * 16.0f, (1824.0f + pRect->y) * 16.0f, 0x1000000, 0);
    p = SetWord(p, *(unsigned int *)&pUV->w, *(unsigned int *)&pUV->h, uiQ, 0);
    p = SetWord(p, (1728.0f + pRect->w) * 16.0f, (1824.0f + pRect->h) * 16.0f, 0x1000000, 0);
    WAIT_GIF();
    FlushCache(0);
    *D2_QWC = 0;
    *D2_MADR = 0;
    *D2_TADR = (int)packet;
    FlushCache(0);
    *D2_CHCR = 0x145;
    WAIT_GIF();
}

void fsmmo_LoadTm2(unsigned int *pTm2, unsigned long *tex0, unsigned long *tex1)
{
    TM2_HEADER *thp;
    sceGsLoadImage li;
    unsigned short w;
    unsigned short h;
    int m;

    thp = (TM2_HEADER *)pTm2;

    w = 1 << thp->tex0.tw;
    h = 1 << thp->tex0.th;

    if (thp->tex0.psm == PSM_T8)
        m = 2;
    else if (thp->tex0.psm == PSM_T8H)
        m = 2;
    else if (thp->tex0.psm == PSM_T4)
        m = 1;
    else if (thp->tex0.psm == PSM_T4HH)
        m = 1;
    else if (thp->tex0.psm == PSM_T4HL)
        m = 1;
    else
        m = 8;

    if (m * (w * h) >= 0x80000) {
        sceGsSetDefLoadImage(&li, thp->tex0.tbp0, thp->tex0.tbw, thp->tex0.psm, 0, 0, w, h / 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + 32);
        WAIT_GIF();
        sceGsSetDefLoadImage(&li, thp->tex0.tbp0, thp->tex0.tbw, thp->tex0.psm, 0, h / 2, w, h / 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + m * (w * h) / 4 + 32);
        WAIT_GIF();
    } else {
        sceGsSetDefLoadImage(&li, thp->tex0.tbp0, thp->tex0.tbw, thp->tex0.psm, 0, 0, w, h);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + 32);
        WAIT_GIF();
    }

    if (thp->tex0.psm == PSM_T8) {
        sceGsSetDefLoadImage(&li, thp->tex0.cbp, 1, thp->tex0.cpsm, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    } else if (thp->tex0.psm == PSM_T8H) {
        sceGsSetDefLoadImage(&li, thp->tex0.cbp, 1, thp->tex0.cpsm, 0, 0, 16, 16);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    } else if (thp->tex0.psm == PSM_T4) {
        sceGsSetDefLoadImage(&li, thp->tex0.cbp, 1, thp->tex0.cpsm, 0, 0, 8, 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    } else if (thp->tex0.psm == PSM_T4HH) {
        sceGsSetDefLoadImage(&li, thp->tex0.cbp, 1, thp->tex0.cpsm, 0, 0, 8, 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    } else if (thp->tex0.psm == PSM_T4HL) {
        sceGsSetDefLoadImage(&li, thp->tex0.cbp, 1, thp->tex0.cpsm, 0, 0, 8, 2);
        FlushCache(0);
        sceGsExecLoadImage(&li, (char *)thp + thp->wnum + 32);
        WAIT_GIF();
    }

    if (tex0)
        *tex0 = ((unsigned long *)pTm2)[2];
    if (tex1)
        *tex1 = ((unsigned long *)pTm2)[3];
}

int fsmmo_GetMemorySize(void *lpFile)
{
    FILE_HEADER *pHeader = (FILE_HEADER *)lpFile;
    int size = 0;

    size += pHeader->entryNum * (sizeof(RESOURCE) + 16);
    return size;
}

static int Analyze(void);

int fsmmo_Initialize(void *lpFile, void *lpWork)
{
    int i;
    FONT_TABLE *pTable;

    memset(&sMmoData, 0, sizeof(sMmoData));
    if (lpFile && lpWork) {
        sMmoData.pHeader = (FILE_HEADER *)lpFile;
        sMmoData.pWork = (unsigned char *)lpWork;
        switch (sMmoData.pHeader->frameRate) {
        default:
            sMmoData.frameTime = 16.666666f;
            break;
        case 1:
            sMmoData.frameTime = 19.999998f;
            break;
        case 2:
            sMmoData.frameTime = 33.333332f;
            break;
        case 3:
            sMmoData.frameTime = 39.999996f;
            break;
        }
        if (sMmoData.pHeader->fontOffset) {
            pTable = (FONT_TABLE *)((char *)sMmoData.pHeader + sMmoData.pHeader->fontOffset);
            for (i = 0; i < FONT_NUM; i++) {
                if (pTable->ccmOffset[i] && pTable->texOffset[i]) {
                    sMmoData.pCCM[i] = (struct _FS_CCM_HEADER_ST *)((char *)sMmoData.pHeader +
                                                                    pTable->ccmOffset[i]);
                    sMmoData.pTex[i] = (char *)sMmoData.pHeader + pTable->texOffset[i];
                }
            }
            Font_Initialize();
        }
        sMmoData.blurNum = 0;
        return Analyze();
    } else {
        return -1;
    }
}

int fsmmo_Exec(void)
{
    RESOURCE *pRes;

    if (sMmoData.pTop == NULL || sMmoData.pHeader == NULL ||
        sMmoData.pHeader->endTime < (unsigned int)sMmoData.frameTime)
        return -1;
    memset(&sMmoData.textPos, 0, sizeof(sMmoData.textPos));
    for (pRes = sMmoData.pTop; pRes; pRes = pRes->pNext) {
        pRes->pCalc(pRes);
        if (!pRes->isHidden)
            pRes->pDraw(pRes);
    }
    sMmoData.time += sMmoData.frameTime;
    return sMmoData.pHeader->endTime < (unsigned int)sMmoData.time;
}

void fsmmo_SetBlurNum(unsigned int num)
{
    if (num > BLUR_MAX)
        num = BLUR_MAX;
    sMmoData.blurNum = num;
}

static void CalcTexture(RESOURCE *pRes);
static void CalcText(RESOURCE *pRes);
static void DrawResTexture(RESOURCE *pRes);
static void DrawResText(RESOURCE *pRes);

static RESOURCE *CreateResource(ENTRY *pEntry) /* derived name */
{
    RESOURCE *pRes = (RESOURCE *)(((int)sMmoData.pWork + 15) / 16 * 16);

    sMmoData.pWork = (unsigned char *)pRes + sizeof(RESOURCE);
    if (!pRes)
        return NULL;
    memset(pRes, 0, sizeof(RESOURCE));
    pRes->pEntry = pEntry;
    return pRes;
}

static void AddResource(RESOURCE *pRes) /* derived name */
{
    RESOURCE *p = sMmoData.pTop;
    RESOURCE *pNext;

    if (!p) {
        sMmoData.pTop = pRes;
    } else {
        for (pNext = p->pNext; pNext; pNext = pNext->pNext)
            p = pNext;
        p->pNext = pRes;
    }
}

static int Analyze(void)
{
    int num;
    ENTRY *pEntry;
    RESOURCE *pRes;

    sMmoData.pEntry = (ENTRY *)(sMmoData.pHeader + 1);
    num = sMmoData.pHeader->entryNum;
    pEntry = sMmoData.pEntry;
    while (num--) {
        pRes = CreateResource(pEntry);
        if (!pRes)
            break;
        switch (pEntry->type) {
        case ENTRY_TEXTURE:
            pRes->pCalc = CalcTexture;
            pRes->pDraw = DrawResTexture;
            pRes->isHidden = 1;
            pRes->pScreenKey = (char *)pRes->pEntry + pRes->pEntry->keyOffset[0];
            if (pRes->pEntry->dataOffset)
                pRes->pData = (char *)pRes->pEntry + pRes->pEntry->dataOffset;
            else
                pRes->pData = NULL;
            pRes->u.tex.uv[0].x = pRes->u.tex.uv[2].x = pRes->pEntry->u.uv.x / UV_SCALE;
            pRes->u.tex.uv[1].x = pRes->u.tex.uv[3].x =
                (pRes->pEntry->u.uv.x + pRes->pEntry->u.uv.w) / UV_SCALE;
            pRes->u.tex.uv[0].y = pRes->u.tex.uv[1].y = pRes->pEntry->u.uv.y / UV_SCALE;
            pRes->u.tex.uv[2].y = pRes->u.tex.uv[3].y =
                (pRes->pEntry->u.uv.y + pRes->pEntry->u.uv.h) / UV_SCALE;
            break;
        case ENTRY_TEXT:
        case ENTRY_TEXT2:
            pRes->pCalc = CalcText;
            pRes->pDraw = DrawResText;
            pRes->isHidden = 1;
            pRes->pScreenKey = (char *)pRes->pEntry + pRes->pEntry->keyOffset[0];
            pRes->pColorKey = (char *)pRes->pEntry + pRes->pEntry->keyOffset[1];
            pRes->pData = (char *)pRes->pEntry + pRes->pEntry->dataOffset;
            break;
        }
        AddResource(pRes);
        pEntry++;
    }
    return sMmoData.pTop == NULL ? -1 : 0;
}

int fsmmo_Calc(unsigned int time, ENTRY *pEntry, VERTEX *pVertex);

static void SetColor(COLOR *pColor, unsigned int *pSrc) /* derived name */
{
    pColor->r = *pSrc;
    pColor->g = *pSrc >> 8;
    pColor->b = *pSrc >> 16;
    pColor->a = *pSrc >> 24;
}

static void CalcTexture(RESOURCE *pRes)
{
    VERTEX vertex[4];

    if (!fsmmo_Calc(sMmoData.time, pRes->pEntry, vertex))
        pRes->isHidden = 1;
    else
        pRes->isHidden = 0;
    memcpy(&pRes->u.tex.pos[0], &vertex[0], sizeof(POINT));
    memcpy(&pRes->u.tex.pos[1], &vertex[1], sizeof(POINT));
    memcpy(&pRes->u.tex.pos[2], &vertex[2], sizeof(POINT));
    memcpy(&pRes->u.tex.pos[3], &vertex[3], sizeof(POINT));
    SetColor(&pRes->u.tex.color[0], &vertex[0].color);
    SetColor(&pRes->u.tex.color[1], &vertex[1].color);
    SetColor(&pRes->u.tex.color[2], &vertex[2].color);
    SetColor(&pRes->u.tex.color[3], &vertex[3].color);
}

static void CalcText(RESOURCE *pRes)
{
    VERTEX vertex[4];
    int i;

    if (!fsmmo_Calc(sMmoData.time, pRes->pEntry, vertex)) {
        pRes->isHidden = 1;
        return;
    }
    pRes->isHidden = 0;
    if (pRes->pEntry->isFixed) {
        memcpy(&pRes->u.text.pos, &vertex[0], sizeof(POINT));
    } else {
        if (*(unsigned short *)pRes->pData == '\n')
            pRes->u.text.pos.x = vertex[0].x;
        else
            pRes->u.text.pos.x = sMmoData.textPos.x;
        pRes->u.text.pos.y = sMmoData.textPos.y;
    }
    if (!(pRes->u.text.flag & RESOURCE_CALCED)) {
        pRes->u.text.flag |= RESOURCE_CALCED;
        for (i = 0; i < BLUR_MAX; i++)
            memcpy(&pRes->u.text.blur[i], &pRes->u.text.pos, sizeof(POINT));
    }
    SetColor(&pRes->u.text.color, &vertex[0].color);
}

static void DrawResTexture(RESOURCE *pRes)
{
    RECT rect = {pRes->u.tex.pos[0].x, pRes->u.tex.pos[0].y, pRes->u.tex.pos[3].x,
                 pRes->u.tex.pos[3].y};
    RECT uv = {pRes->u.tex.uv[0].x, pRes->u.tex.uv[0].y, pRes->u.tex.uv[3].x, pRes->u.tex.uv[3].y};

    fsmmo_DrawSprite(&rect, &uv, pRes);
}

static void DrawResText(RESOURCE *pRes)
{
    float width;
    float height;
    float pos[2] = {pRes->u.text.pos.x, pRes->u.text.pos.y};
    int i;
    unsigned short *str;
    unsigned int fontID;
    int align = 0;
    unsigned char alpha;

    fontID = pRes->pEntry->u.fontID;
    if (fontID > FONT_NUM - 1)
        fontID = FONT_NUM - 1;
    Font_Begin();
    Font_SetTexture(sMmoData.pCCM[fontID], sMmoData.pTex[fontID]);
    switch (pRes->pEntry->align & 0xF) {
    case 0:
        align |= 0x20;
        break;
    case 1:
        break;
    case 2:
        align |= 0x10;
        break;
    }
    switch ((pRes->pEntry->align >> 4) & 0xF) {
    case 0:
        align |= 0x80;
        break;
    }
    Font_SetAlignment(align);
    Font_SetMargin(0.0f, 5.0f);
    if (*(unsigned short *)pRes->pData != '\n') {
        width = 0.0f;
        height = 0.0f;
        str = (unsigned short *)pRes->pData;
        Font_GetSize(&width, &height, str);
        if (640.0f < pos[0] || pos[0] + (int)width < 0.0f || 448.0f < pos[1] ||
            pos[1] + (int)height < 0.0f) {
            Font_Print2Xy(pos[0], pos[1], (unsigned short *)L" ");
        } else {
            unsigned char color[4] = {pRes->u.text.color.r, pRes->u.text.color.g,
                                      pRes->u.text.color.b, pRes->u.text.color.a};

            if (sMmoData.blurNum) {
                alpha = color[3];
                color[3] = alpha / (unsigned char)(sMmoData.blurNum + 1);
                MmoFsFontSetBaseColor(*(unsigned int *)color);
                for (i = sMmoData.blurNum - 1; i >= 0; i--) {
                    float blurPos[2] = {pos[0], pos[1]};

                    if (i % 2 == 0) {
                        blurPos[1] += 0.8f * ((i + 2) / 2);
                        Font_Print2Xy(blurPos[0], blurPos[1], str);
                    } else {
                        blurPos[1] -= 0.8f * ((i + 2) / 2);
                        Font_Print2Xy(blurPos[0], blurPos[1], str);
                    }
                }
                color[3] = alpha - color[3] * sMmoData.blurNum;
            }
            MmoFsFontSetBaseColor(*(unsigned int *)color);
            Font_Print2Xy(pos[0], pos[1], str);
        }
        for (i = sMmoData.blurNum - 1; i >= 0; i--) {
            if (i == 0)
                memcpy(&pRes->u.text.blur[0], pos, sizeof(POINT));
            else
                memcpy(&pRes->u.text.blur[i], &pRes->u.text.blur[i - 1], sizeof(POINT));
        }
        Font_GetPos(&sMmoData.textPos.x, &sMmoData.textPos.y);
    } else {
        Font_Print2Xy(pos[0], pos[1], (unsigned short *)pRes->pData);
        Font_GetPos(&sMmoData.textPos.x, &sMmoData.textPos.y);
        sMmoData.textPos.x = pos[0];
    }
    Font_End();
}

static float GetLinearPrm(void *pKey, unsigned int time);
static float GetEaseInPrm(void *pKey, unsigned int time);
static float GetEaseOutPrm(void *pKey, unsigned int time);
static float GetSlowEaseInPrm(void *pKey, unsigned int time);
static float GetSlowEaseOutPrm(void *pKey, unsigned int time);

static PRM_FUNC GetSplinePrm[] = {GetLinearPrm, GetEaseInPrm, GetEaseOutPrm, GetSlowEaseInPrm,
                                  GetSlowEaseOutPrm};

static void Calc_Screen(unsigned int time, SCREEN_KEY *pKey, VERTEX *pVertex, unsigned char align);

static COLOR CalcColor(void *lpKey, unsigned int time) /* derived name */
{
    COLOR_KEY *pKey = (COLOR_KEY *)lpKey;
    unsigned char c[4];
    PRM_FUNC pFunc = GetSplinePrm[pKey->prm];
    float prm;

    if (pFunc) {
        prm = pFunc(lpKey, time);
        c[0] = pKey[0].color.r + prm * ((float)pKey[1].color.r - (float)pKey[0].color.r);
        c[1] = pKey[0].color.g + prm * ((float)pKey[1].color.g - (float)pKey[0].color.g);
        c[2] = pKey[0].color.b + prm * ((float)pKey[1].color.b - (float)pKey[0].color.b);
        c[3] = pKey[0].color.a + prm * ((float)pKey[1].color.a - (float)pKey[0].color.a);
    }
    return *(COLOR *)c;
}

int fsmmo_Calc(unsigned int time, ENTRY *pEntry, VERTEX *pVertex)
{
    int i;
    unsigned int n;
    SCREEN_KEY *pKey;

    if (time < pEntry->startTime)
        return 0;
    time -= pEntry->startTime;
    for (i = 0; i < 2; i++) {
        if (pEntry->keyOffset[i]) {
            pKey = (SCREEN_KEY *)((char *)pEntry + pEntry->keyOffset[i]);
            pKey++;
            n = pEntry->keyNum[i] - 1;
            while (n) {
                if (time < pKey->time)
                    break;
                n--;
                pKey++;
            }
            if (n) {
                if (pKey[-1].isEnd == 1)
                    return 0;
                if (i == 0) {
                    Calc_Screen(time, pKey - 1, pVertex, pEntry->align);
                } else {
                    COLOR color = CalcColor(pKey - 1, time);

                    pVertex[0].color = pVertex[1].color = pVertex[2].color = pVertex[3].color =
                        color.a << 24 | color.r << 16 | color.g << 8 | color.b;
                }
            } else {
                return 0;
            }
        }
    }
    return 1;
}

static RECT CalcRect(void *lpKey, unsigned int time) /* derived name */
{
    SCREEN_KEY *pKey = (SCREEN_KEY *)lpKey;
    float v[4];
    PRM_FUNC pFunc = GetSplinePrm[pKey->prm];
    float prm;

    if (pFunc) {
        prm = pFunc(lpKey, time);
        v[0] = pKey[0].rect.x + prm * (pKey[1].rect.x - pKey[0].rect.x);
        v[1] = pKey[0].rect.y + prm * (pKey[1].rect.y - pKey[0].rect.y);
        v[2] = pKey[0].rect.w + prm * (pKey[1].rect.w - pKey[0].rect.w);
        v[3] = pKey[0].rect.h + prm * (pKey[1].rect.h - pKey[0].rect.h);
    }
    return *(RECT *)v;
}

static void AlignRect(float *r, unsigned char align) /* derived name */
{
    switch (align & 0xF) {
    default:
        r[0] -= r[2] / 2.0f;
        break;
    case 1:
        break;
    case 2:
        r[0] -= r[2];
        break;
    }
    switch ((align >> 4) & 0xF) {
    default:
        r[1] -= r[3] / 2.0f;
        break;
    case 1:
        break;
    case 2:
        r[1] -= r[3];
        break;
    }
}

static void Calc_Screen(unsigned int time, SCREEN_KEY *pKey, VERTEX *pVertex, unsigned char align)
{
    RECT src = CalcRect(pKey, time);
    float r[4] = {src.x, src.y, src.w, src.h};

    AlignRect(r, align);
    pVertex[0].z = pVertex[1].z = pVertex[2].z = pVertex[3].z = 0.0f;
    pVertex[0].rhw = pVertex[1].rhw = pVertex[2].rhw = pVertex[3].rhw = 1.0f;
    pVertex[0].x = pVertex[2].x = -0.5f + r[0];
    pVertex[1].x = pVertex[3].x = -0.5f + (r[0] + r[2]);
    pVertex[0].y = pVertex[1].y = -0.5f + r[1];
    pVertex[2].y = pVertex[3].y = -0.5f + (r[1] + r[3]);
}

/* how far the time is between a key and the next, 0 to 1 */
static float GetRate(void *pKey, unsigned int time) /* derived name */
{
    SCREEN_KEY *p = (SCREEN_KEY *)pKey;
    float length = p[1].time - p[0].time;
    float now = time - p[0].time;

    return now / length;
}

static float GetLinearPrm(void *pKey, unsigned int time)
{
    return GetRate(pKey, time);
}

static float GetEaseInPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (2.0f - t);
    return t;
}

static float GetEaseOutPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * t;
    return t;
}

static float GetSlowEaseInPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (t * (t - 3.0f) + 3.0f);
    return t;
}

static float GetSlowEaseOutPrm(void *pKey, unsigned int time)
{
    float t = GetRate(pKey, time);

    t = t * (t * t);
    return t;
}
