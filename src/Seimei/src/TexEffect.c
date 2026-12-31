#include "Script.h"
#include "TexEffect.h"
#include "Debug.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "Packet.h"
#include "Tex.h"
#include "sce/math.h"
#include "sce/stdlib.h"
#include "sce/string.h"

typedef struct {
    unsigned char Use;
    unsigned char unused[3];
    short x;
    short y;
    short w;
    short h;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} BLOOD_STAIN_MNG; /* derived name */

typedef struct {
    short x;
    short y;
    short w;
    short h;
    float Ang;
    float Acc;
} BLOOD_CONTROL_MNG; /* derived name */

typedef struct {
    unsigned char BloodStain;
    unsigned char CrackState;
    unsigned char unused[2];
    void *lpCrackTexList;
    float CrackCenter[2];
    float CrackScale;
    float CrackScaleMax;
    float CrackSpeed;
    float FloorScale;
} TEX_EFFECT_MNG; /* derived name */

/* A random number from -1 to 1. */
#define RAND_RATE() (2.0f * ((float)(rand() % 10001) / 10000.0f) - 1.0f) /* derived name */

/* A 32-bit framebuffer in the memory of a texture, and the window that fills it. Derived names. */
#define FRAME_TEX(tex0)                                                                            \
    ((unsigned long)((tex0).TBP0 / 32) | ((unsigned long)(tex0).TBW << 16) |                       \
     ((unsigned long)(tex0).PSM << 24) | ((unsigned long)0xff000000 << 32))
#define XYOFFSET(w, h)                                                                             \
    ((unsigned long)((2048 - (w) / 2) * 16) | ((unsigned long)((2048 - (h) / 2) * 16) << 32))
#define SCISSOR(w, h) (((unsigned long)((w) - 1) << 16) | ((unsigned long)((h) - 1) << 48))
#define XYZ(x, y)                                                                                  \
    ((unsigned long)(x) | ((unsigned long)(y) << 16) | ((unsigned long)0xffffffff << 32))

static TEX_SCROLL_MNG TexScrollMng[32];
static BLOOD_CONTROL_MNG BloodControlMng[16];
static BLOOD_STAIN_MNG BloodStainMng[512];
static TEX_EFFECT_MNG TexEffectMng;

static void UpdateBloodStain(void);
static unsigned int *MakeBloodStainTexture(unsigned int *lpCurDMA, TEX_MNG *lpSrcTexMng,
                                           TEX_MNG *lpAlphaTexMng);
static unsigned int *MakeCrackTexture(unsigned int *lpCurDMA, TEX_MNG *lpSrcTexMng,
                                      TEX_MNG *lpAlphaTexMng, float CenterS, float CenterT,
                                      float Scale);
static unsigned int *ReplaceDrawEnv(unsigned int *lpCurDMA, TEX_MNG *lpTexMng);
static unsigned int *RestoreDrawEnv(unsigned int *lpCurDMA);

void InitTextureScroll(void)
{
    TEX_SCROLL_MNG *lpTexScrollMng;

    for (lpTexScrollMng = TexScrollMng; lpTexScrollMng < &TexScrollMng[32]; lpTexScrollMng++) {
        lpTexScrollMng->st[0] = 0.0f;
        lpTexScrollMng->st[1] = 0.0f;
        lpTexScrollMng->phase[0] = 0.0f;
        lpTexScrollMng->phase[1] = 0.0f;
        lpTexScrollMng->SinPhase[0] = 0.0f;
        lpTexScrollMng->SinPhase[1] = 0.0f;
        lpTexScrollMng->SinAmplitude[0] = 0.0f;
        lpTexScrollMng->SinAmplitude[1] = 0.0f;
        lpTexScrollMng->SinWavelength[0] = 1.0f;
        lpTexScrollMng->SinWavelength[1] = 1.0f;
    }
}

void UpdateTextureScroll(void)
{
    TEX_SCROLL *lpTexScrollPrm = lpDebugParam->TexScroll;
    TEX_SCROLL_MNG *lpTexScrollMng = TexScrollMng;
    int i;
    int j;

    if (GameSt.Pause) {
        return;
    }

    for (i = 0; i < 32; i++, lpTexScrollPrm++, lpTexScrollMng++) {
        for (j = 0; j < 2; j++) {
            if (lpTexScrollPrm->Type[j]) {
                switch (lpTexScrollPrm->Type[j]) {
                case 1:
                    lpTexScrollMng->st[j] += lpTexScrollPrm->Speed[j];
                    if (lpTexScrollMng->st[j] > 1.0f) {
                        lpTexScrollMng->st[j] -= 1.0f;
                    }
                    if (lpTexScrollMng->st[j] < 0.0f)
                        lpTexScrollMng->st[j] += 1.0f;
                    break;
                case 2:
                    lpTexScrollMng->phase[j] += PI * lpTexScrollPrm->Speed[j];
                    if (lpTexScrollMng->phase[j] > PI)
                        lpTexScrollMng->phase[j] -= 2.0f * PI;
                    if (lpTexScrollMng->phase[j] < -PI) {
                        lpTexScrollMng->phase[j] += 2.0f * PI;
                    }
                    lpTexScrollMng->st[j] =
                        lpTexScrollPrm->Amplitude[j] * sinf(lpTexScrollMng->phase[j]);
                    break;
                case 3:
                    lpTexScrollMng->st[j] += lpTexScrollPrm->Speed[j];
                    if (lpTexScrollMng->st[j] > 2.0f)
                        lpTexScrollMng->st[j] = 2.0f;
                    if (lpTexScrollMng->st[j] < -1.0f)
                        lpTexScrollMng->st[j] = -1.0f;
                    break;
                }
            } else {
                lpTexScrollMng->st[j] = 0.0f;
            }
            if (lpTexScrollPrm->Wave[j]) {
                lpTexScrollMng->SinPhase[j] += lpTexScrollPrm->SinSpeed[j];
                if (lpTexScrollMng->SinPhase[j] >= 1.0f) {
                    lpTexScrollMng->SinPhase[j] -= 1.0f;
                }
                lpTexScrollMng->SinAmplitude[j] = lpTexScrollPrm->SinAmplitude[j];
                lpTexScrollMng->SinWavelength[j] = lpTexScrollPrm->SinWavelength[j];
            } else {
                lpTexScrollMng->SinPhase[j] = 0.0f;
                lpTexScrollMng->SinAmplitude[j] = 0.0f;
                lpTexScrollMng->SinWavelength[j] = 1.0f;
            }
        }
    }
}

TEX_SCROLL_MNG *GetTextureScroll(unsigned int Index)
{
    return Index < 32 ? &TexScrollMng[Index] : NULL;
}

void SetBloodDripScroll(int Mode, int Index)
{
    TEX_SCROLL *lpTexScrollPrm = &lpDebugParam->TexScroll[Index];
    TEX_SCROLL_MNG *lpTexScrollMng = &TexScrollMng[Index];

    lpTexScrollPrm->Type[1] = 3;
    switch (Mode) {
    case 0:
        lpTexScrollPrm->Speed[1] = 0.0f;
        lpTexScrollMng->st[1] = 2.0f;
        break;
    case 1:
        lpTexScrollPrm->Speed[1] = -0.0006f;
        break;
    }
}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists lpMdlPacketMem, which nothing left here uses, as used between the variables of
 * MakeCircleTexture and those of SetBloodDripScroll. Lines 208 to 256 are free. Each of these has
 * the one use that lists it; the form of the uses and the name are derived, and what the function
 * did is not known.
 */
unsigned int *SetCircleTexture(void) /* derived name */
{
    return lpMdlPacketMem;
}

unsigned int *MakeCircleTexture(unsigned int *lpCurDMA, unsigned char *FileName, float Scale)
{
    DRAWENV *lpDrawEnv =
        lpDrawMng->dbBufID == 0 ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    TEX_MNG *lpSrcTexMng;
    TEX_MNG *lpAlphaTexMng;
    int w;
    int h;
    sceGsTex0 tex0;

    lpSrcTexMng = GetTexMngByName(NULL, (char *)FileName);
    if (lpSrcTexMng == NULL) {
        return lpCurDMA;
    }
    lpAlphaTexMng = GetTexMngByName(NULL, "circle.tm2");
    if (lpAlphaTexMng == NULL) {
        return lpCurDMA;
    }
    lpCurDMA = MakeTexPacket(lpCurDMA, lpSrcTexMng);

    tex0 = lpAlphaTexMng->lpTm2->tex0;
    lpAlphaTexMng->lpTm2->tex0.TBP0 += 1024;
    lpAlphaTexMng->lpTm2->tex0.CBP += 1024;
    lpCurDMA = MakeTexPacket(lpCurDMA, lpAlphaTexMng);

    w = 1 << lpSrcTexMng->lpTm2->tex0.TW;
    h = 1 << lpSrcTexMng->lpTm2->tex0.TH;

    *lpCurDMA++ = DMA_CNT(21);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(21);

    *lpCurDMA++ = 11;
    *lpCurDMA++ = GIF_PRIM(1, 0x56);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;

    *((unsigned long *)lpCurDMA)++ = FRAME_TEX(lpSrcTexMng->lpTm2->tex0);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = XYOFFSET(w, h);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = SCISSOR(w, h);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = (unsigned long)1 << 32;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex1;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = 5;
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(2, 0, 2, 1, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = 0x80808080 | ((unsigned long)0x3f800000 << 32);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x42;
    *lpCurDMA++ = 0;

    *((float *)lpCurDMA)++ = 0.5f - 0.5f / Scale;
    *((float *)lpCurDMA)++ = 0.5f - 0.5f / Scale;
    *((unsigned long *)lpCurDMA)++ = XYZ((2048 - w) * 16, (2048 - h) * 16);
    *((float *)lpCurDMA)++ = 0.5f + 0.5f / Scale;
    *((float *)lpCurDMA)++ = 0.5f + 0.5f / Scale;
    *((unsigned long *)lpCurDMA)++ = XYZ((w + 2048) * 16, (h + 2048) * 16);

    *lpCurDMA++ = 5;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->frame1;
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->xyoffset1;
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->scissor1;
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    lpAlphaTexMng->lpTm2->tex0 = tex0;

    return lpCurDMA;
}

/* Clears the stains and scatters the points that leave them. */
static void ResetBloodStain(void) /* derived name */
{
    BLOOD_CONTROL_MNG *lpBloodMng = BloodControlMng;
    int i;

    memset(BloodStainMng, 0, sizeof(BloodStainMng));

    for (i = 0; i < 16; i++, lpBloodMng++) {
        lpBloodMng->x = rand() % 4096 - 2048;
        lpBloodMng->y = rand() % 4096 - 2048;
        lpBloodMng->w = 192;
        lpBloodMng->h = 192;
        lpBloodMng->Ang = PI * RAND_RATE();
        lpBloodMng->Acc = 0.0f;
    }
    TexEffectMng.BloodStain = 1;
}

void InitBloodStain(void)
{
    TexEffectMng.BloodStain = 0;
    TexEffectMng.CrackState = 0;
    if (GameSt.sceneNo == 81) {
        TexEffectMng.CrackCenter[0] = 0.0f;
        TexEffectMng.CrackCenter[1] = -0.5f;
        TexEffectMng.CrackScaleMax = 2.0f;
        TexEffectMng.CrackSpeed = 0.002f;
    } else {
        TexEffectMng.CrackCenter[0] = 35.0f / 256.0f;
        TexEffectMng.CrackCenter[1] = -52.0f / 256.0f;
        TexEffectMng.CrackScaleMax = 2.0f;
        TexEffectMng.CrackSpeed = 0.005f;
    }
    TexEffectMng.CrackScale = 0.0f;
    TexEffectMng.FloorScale = 0.0f;
    TexEffectMng.lpCrackTexList = NULL;

    if (GameSt.sceneNo == 81 || GameSt.sceneNo == 83)
        ResetBloodStain();
}

int CheckBloodStain(void)
{
    return TexEffectMng.BloodStain;
}

void SetBloodPoolScale(float Scale)
{
    TexEffectMng.FloorScale = Scale;
}

unsigned int *MakeBloodStain(unsigned int *lpCurDMA)
{
    TEX_MNG *lpSrcTexMng = GetTexMngByName(NULL, "s0080_010.tm2");
    TEX_MNG *lpAlphaTexMng = GetTexMngByName(NULL, "s0080_015.tm2");

    if (!GameSt.Pause)
        UpdateBloodStain();
    lpCurDMA = MakeBloodStainTexture(lpCurDMA, lpSrcTexMng, lpAlphaTexMng);

    if (TexEffectMng.FloorScale < 1.0f) {
        lpSrcTexMng = GetTexMngByName(NULL, "s0080_018.tm2");
        lpAlphaTexMng = GetTexMngByName(NULL, "s0080_021.tm2");
        lpCurDMA = MakeCrackTexture(lpCurDMA, lpSrcTexMng, lpAlphaTexMng, 0.0f, 0.0f,
                                    TexEffectMng.FloorScale);
    }

    return RestoreDrawEnv(lpCurDMA);
}

void SetCrackWall(void *lpTexList)
{
    TexEffectMng.lpCrackTexList = lpTexList;
}

int CheckCrackWall(struct _mdlmng *lpMdlMng)
{
    if (!TexEffectMng.BloodStain) {
        return 0;
    }

    if (lpMdlMng->lpMdlData->lpTexList == TexEffectMng.lpCrackTexList) {
        return 1;
    }
    return 0;
}

unsigned int *MakeCrackWall(unsigned int *lpCurDMA)
{
    TEX_MNG *lpSrcTexMng;
    TEX_MNG *lpAlphaTexMng;

    lpSrcTexMng = GetTexMngByName(NULL, "s0080_016.tm2");
    if (TexEffectMng.CrackState)
        lpAlphaTexMng = GetTexMngByName(NULL, "s0080_020.tm2");
    else
        lpAlphaTexMng = GetTexMngByName(NULL, "s0080_019.tm2");

    lpCurDMA = MakeCrackTexture(lpCurDMA, lpSrcTexMng, lpAlphaTexMng, TexEffectMng.CrackCenter[0],
                                TexEffectMng.CrackCenter[1], TexEffectMng.CrackScale);

    if (!GameSt.Pause) {
        if (CheckEventFlag(424)) {
            TexEffectMng.CrackScale += TexEffectMng.CrackSpeed;
            if (TexEffectMng.CrackScale > TexEffectMng.CrackScaleMax) {
                TexEffectMng.CrackScale = 0.0f;
                TexEffectMng.CrackState = !TexEffectMng.CrackState;
            }
        }
    }

    return RestoreDrawEnv(lpCurDMA);
}

/* The first stain that is not in use. */
static BLOOD_STAIN_MNG *GetFreeBloodStain(void) /* derived name */
{
    BLOOD_STAIN_MNG *lpStainMng = BloodStainMng;
    int i;

    for (i = 0; i < 512; i++, lpStainMng++) {
        if (!lpStainMng->Use) {
            return lpStainMng;
        }
    }
    return NULL;
}

static void UpdateBloodStain(void)
{
    BLOOD_STAIN_MNG *lpStainMng = BloodStainMng;
    BLOOD_CONTROL_MNG *lpBloodMng = BloodControlMng;
    int i;
    int Add;

    /* The stains fade and shrink. */
    for (i = 0; i < 512; i++, lpStainMng++) {
        if (lpStainMng->Use) {
            if (lpStainMng->a > 1)
                lpStainMng->a--;
            else
                lpStainMng->Use = 0;
            lpStainMng->w -= 8;
            lpStainMng->h -= 8;
        }
    }

    for (i = 0; i < 16; i++, lpBloodMng++) {
        lpStainMng = GetFreeBloodStain();
        if (lpStainMng != NULL) {
            lpStainMng->Use = 1;
            lpStainMng->x = lpBloodMng->x;
            lpStainMng->y = lpBloodMng->y;
            lpStainMng->w = lpBloodMng->w;
            lpStainMng->h = lpBloodMng->h;
            lpStainMng->r = 128;
            lpStainMng->g = 128;
            lpStainMng->b = 128;
            lpStainMng->a = 32;

            lpBloodMng->x += (short)(16.0f * cosf(lpBloodMng->Ang));
            if (lpBloodMng->x > 2048)
                lpBloodMng->x -= 4096;
            if (lpBloodMng->x < -2048)
                lpBloodMng->x += 4096;
            lpBloodMng->y += (short)(16.0f * sinf(lpBloodMng->Ang));
            if (lpBloodMng->y > 2048)
                lpBloodMng->y -= 4096;
            if (lpBloodMng->y < -2048)
                lpBloodMng->y += 4096;

            lpBloodMng->Acc += DEG2RAD(0.5f) * RAND_RATE();
            if (lpBloodMng->Acc > DEG2RAD(5.0f))
                lpBloodMng->Acc = DEG2RAD(5.0f);
            else if (lpBloodMng->Acc < -DEG2RAD(5.0f))
                lpBloodMng->Acc = -DEG2RAD(5.0f);
            lpBloodMng->Ang += lpBloodMng->Acc;
            lpBloodMng->Ang = NORMALIZE_ANGLE(lpBloodMng->Ang);
            Add = rand() % 3 - 1;
            if (Add == 1)
                Add += rand() % 2;
            lpBloodMng->w += Add;
            if (lpBloodMng->w > 768)
                lpBloodMng->w = 768;
            else if (lpBloodMng->w < 64)
                lpBloodMng->w = 64;
            lpBloodMng->h = lpBloodMng->w;
        }
    }
}

static unsigned int *MakeBloodStainTexture(unsigned int *lpCurDMA, TEX_MNG *lpSrcTexMng,
                                           TEX_MNG *lpAlphaTexMng)
{
    BLOOD_STAIN_MNG *lpStainMng = BloodStainMng;
    int i;

    if (lpSrcTexMng == NULL || lpAlphaTexMng == NULL) {
        return lpCurDMA;
    }

    lpCurDMA = ReplaceDrawEnv(lpCurDMA, lpSrcTexMng);

    *lpCurDMA++ = DMA_CNT(5);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(5);

    *lpCurDMA++ = 4;
    *lpCurDMA++ = GIF_PRIM(1, 0x56);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex1;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(2, 0, 0, 1, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    for (i = 0; i < 512; i++, lpStainMng++) {
        if (lpStainMng->Use) {
            *lpCurDMA++ = DMA_CNT(4);
            *lpCurDMA++ = 0;

            *lpCurDMA++ = 0;
            *lpCurDMA++ = VIF_DIRECTHL(4);

            *lpCurDMA++ = 2;
            *lpCurDMA++ = GIF_REGLIST(3);
            *lpCurDMA++ = 0x421;
            *lpCurDMA++ = 0;

            *lpCurDMA++ = *(unsigned int *)&lpStainMng->r;
            *((float *)lpCurDMA)++ = 1.0f;
            *((float *)lpCurDMA)++ = 0.0f;
            *((float *)lpCurDMA)++ = 0.0f;
            *((unsigned long *)lpCurDMA)++ = XYZ(2048 * 16 + lpStainMng->x - lpStainMng->w,
                                                 2048 * 16 + lpStainMng->y - lpStainMng->h);

            *lpCurDMA++ = *(unsigned int *)&lpStainMng->r;
            *((float *)lpCurDMA)++ = 1.0f;
            *((float *)lpCurDMA)++ = 1.0f;
            *((float *)lpCurDMA)++ = 1.0f;
            *((unsigned long *)lpCurDMA)++ = XYZ(2048 * 16 + lpStainMng->x + lpStainMng->w,
                                                 2048 * 16 + lpStainMng->y + lpStainMng->h);
        }
    }

    return lpCurDMA;
}

static unsigned int *MakeCrackTexture(unsigned int *lpCurDMA, TEX_MNG *lpSrcTexMng,
                                      TEX_MNG *lpAlphaTexMng, float CenterS, float CenterT,
                                      float Scale)
{
    int w;
    int h;

    if (lpSrcTexMng == NULL || lpAlphaTexMng == NULL) {
        return lpCurDMA;
    }
    w = 1 << lpSrcTexMng->lpTm2->tex0.TW;
    h = 1 << lpSrcTexMng->lpTm2->tex0.TH;

    lpCurDMA = ReplaceDrawEnv(lpCurDMA, lpSrcTexMng);

    *lpCurDMA++ = DMA_CNT(10);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(10);

    *lpCurDMA++ = 6;
    *lpCurDMA++ = GIF_PRIM(1, 0x56);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpAlphaTexMng->lpTm2->tex1;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = 5;
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(2, 0, 2, 1, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = 0x80808080 | ((unsigned long)0x3f800000 << 32);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x42;
    *lpCurDMA++ = 0;

    CenterS /= Scale;
    CenterT /= Scale;
    Scale = 0.5f * (1.0f / Scale - 1.0f);
    *((float *)lpCurDMA)++ = CenterS - Scale;
    *((float *)lpCurDMA)++ = CenterT - Scale;
    *((unsigned long *)lpCurDMA)++ = XYZ((2048 - w) * 16, (2048 - h) * 16);
    *((float *)lpCurDMA)++ = 1.0f + (CenterS + Scale);
    *((float *)lpCurDMA)++ = 1.0f + (CenterT + Scale);
    *((unsigned long *)lpCurDMA)++ = XYZ((w + 2048) * 16, (h + 2048) * 16);

    return lpCurDMA;
}

/* Draws go to the texture until RestoreDrawEnv. */
static unsigned int *ReplaceDrawEnv(unsigned int *lpCurDMA, TEX_MNG *lpTexMng)
{
    int w = 1 << lpTexMng->lpTm2->tex0.TW;
    int h = 1 << lpTexMng->lpTm2->tex0.TH;

    *lpCurDMA++ = DMA_CNT(6);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(6);

    *lpCurDMA++ = 5;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = FRAME_TEX(lpTexMng->lpTm2->tex0);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = XYOFFSET(w, h);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = SCISSOR(w, h);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = (unsigned long)1 << 32;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    return lpCurDMA;
}

static unsigned int *RestoreDrawEnv(unsigned int *lpCurDMA)
{
    DRAWENV *lpDrawEnv =
        lpDrawMng->dbBufID == 0 ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;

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
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->frame1;
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->xyoffset1;
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->scissor1;
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;

    return lpCurDMA;
}
