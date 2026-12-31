#include "Anim.h"
#include "Debug.h"
#include "Dizzy.h"
#include "Draw.h"
#include "Font.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "FsFont.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MathUtil.h"
#include "Memory.h"
#include "Packet.h"
#include "Pad.h"
#include "Sound/Sec.h"
#include "Sound/SndVoice.h"
#include "Sound/VagStm.h"
#include "Tex.h"
#include "menu/MenuTD.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdlib.h"

#define DIZZY_FILTER_NUM 4 /* derived name */
#define DIZZY_WORM_NUM 50  /* derived name */

#define PI 3.14159265f /* derived name */

/* A random number from 0 to 1. */
#define RAND() ((float)(rand() % 1001) * 0.001f) /* derived name */

/* A random number from min to max, of floats and of integers. */
#define RAND_RANGE(min, max) ((min) + ((max) - (min)) * RAND())         /* derived name */
#define RAND_RANGE_INT(min, max) ((min) + rand() % ((max) - (min) + 1)) /* derived name */

typedef struct {
    unsigned char Use;
    unsigned char Mode;
    unsigned char Cnt;
    unsigned char unused;
    unsigned char R;
    unsigned char G;
    unsigned char B;
    unsigned char A;
    float Ang;
    float Range;
    float Size;
    float PosX;
    float PosY;
} DIZZY_WORM; /* derived name */

typedef struct {
    short Counter;
    unsigned char BGM;
    unsigned char FontAlpha;
} GAMEOVER_MNG; /* derived name */

static DIZZY_FILTER_MNG DizzyFilterMng[DIZZY_FILTER_NUM];
static DIZZY_WORM DizzyWorm[DIZZY_WORM_NUM][DIZZY_WORM_NUM];
static DIZZY_WORM DizzyWormBase[DIZZY_WORM_NUM];
static DIZZY_FILTER_MNG GameOverFilterMng;
static int LastDizzyMode;
static GAMEOVER_MNG GameOverMng;

static unsigned int *MakeCircleFrameTexture(unsigned int *lpPacket);
static int CheckGameOverKey(void);
static unsigned int *DrawGameOverTexture(unsigned int *lpPacket, unsigned char Alpha);

int SetAppearEffect(float *Pos, float Size)
{
    sceVu0IVECTOR Screen;
    short SizeH;
    DIZZY_FILTER_MNG *lpDizzyMng;

    sceVu0RotTransPers(Screen, lpDrawMng->wsMat, Pos, 0);

    SizeH = Size * 2.0f * 4.0f * 8192.0f / (float)Screen[3];

    lpDizzyMng = SetDizzyFilter(DIZZY_APPEAR, (Screen[0] >> 4) - 1792, (Screen[1] >> 4) - 1824,
                                SizeH * 4 / 5, SizeH);
    if (lpDizzyMng == NULL) {
        return -1;
    }
    return lpDizzyMng - DizzyFilterMng;
}

void UpdateAppearEffect(int Index, float *Pos, float Size)
{
    sceVu0IVECTOR Screen;
    DIZZY_FILTER_MNG *lpDizzyMng = &DizzyFilterMng[Index];

    if (Index == -1) {
        return;
    }

    sceVu0RotTransPers(Screen, lpDrawMng->wsMat, Pos, 0);

    lpDizzyMng->PosX = (Screen[0] >> 4) - 1792;
    lpDizzyMng->PosY = (Screen[1] >> 4) - 1824;
    lpDizzyMng->HalfSizeH = Size * 4.0f * 8192.0f / (float)Screen[3];
    lpDizzyMng->HalfSizeW = lpDizzyMng->HalfSizeH * 4 / 5;
}

void DeleteAppearEffect(int Index)
{
    DIZZY_FILTER_MNG *lpDizzyMng = &DizzyFilterMng[Index];

    if (Index == -1) {
        return;
    }
    lpDizzyMng->Counter = 1;
}

void InitDizzyFilter(void)
{
    DIZZY_FILTER_MNG *lpDizzyMng;

    for (lpDizzyMng = DizzyFilterMng; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
         lpDizzyMng++) {
        lpDizzyMng->Mode = 0;
    }
    GameOverFilterMng.Mode = 0;

    LastDizzyMode = 0;
    GameSt.DizzyTest = 0;
}

void SetDizzy(int Mode)
{
    if (Mode != LastDizzyMode) {
        GameSt.DizzyTest = Mode;
    }
    LastDizzyMode = Mode;

    if (Mode) {
        Menu_TD_CallOrder(120071, 923, 1);
    }
}

void SetLightDizzy(int Mode)
{
    if (Mode) {
        if (!DizzyFilterMng[1].Mode)
            SetDizzyFilter(DIZZY_LIGHT, 256, 224, 512, 448);
    } else {
        DizzyFilterMng[1].Counter = 1;
    }
}

DIZZY_FILTER_MNG *SetDizzyFilter(unsigned char Mode, short PosX, short PosY, short SizeW,
                                 short SizeH)
{
    DIZZY_FILTER_MNG *lpDizzyMng;

    switch (Mode) {
    case DIZZY_FULL:
        lpDizzyMng = &DizzyFilterMng[0];
        InitDizzyWorm();
        break;
    case DIZZY_APPEAR:
        for (lpDizzyMng = &DizzyFilterMng[2]; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
             lpDizzyMng++) {
            if (!lpDizzyMng->Mode)
                break;
        }
        if (lpDizzyMng >= &DizzyFilterMng[DIZZY_FILTER_NUM])
            return NULL;
        break;
    case DIZZY_GAMEOVER:
        lpDizzyMng = &GameOverFilterMng;
        break;
    case DIZZY_LIGHT:
        lpDizzyMng = &DizzyFilterMng[1];
        break;
    default:
        return NULL;
    }

    lpDizzyMng->Mode = Mode;
    lpDizzyMng->Flag = 0;
    if (Mode != DIZZY_GAMEOVER)
        lpDizzyMng->Alpha = 0;
    else
        lpDizzyMng->Alpha = 112;
    lpDizzyMng->Counter = 0;
    lpDizzyMng->Rate = 0.0f;
    switch (Mode) {
    case DIZZY_APPEAR:
        lpDizzyMng->Max = 200.0f;
        lpDizzyMng->Add = 5.0f;
        break;
    case DIZZY_GAMEOVER:
        lpDizzyMng->Max = 400.0f;
        lpDizzyMng->Add = 4.0f;
        break;
    default:
        lpDizzyMng->Max = 200.0f * RAND();
        lpDizzyMng->Add = 1.0f + RAND();
        break;
    }
    lpDizzyMng->PosX = PosX;
    lpDizzyMng->PosY = PosY;
    lpDizzyMng->HalfSizeW = SizeW / 2;
    lpDizzyMng->HalfSizeH = SizeH / 2;
    lpDizzyMng->lpMdlMng = NULL;

    return lpDizzyMng;
}

void UpdateDizzyFilter(void)
{
    DIZZY_FILTER_MNG *lpDizzyMng;

    if (GameSt.DizzyTest == 1 || GameSt.DizzyTest == 2) {
        if (!DizzyFilterMng[0].Mode) {
            SetDizzyFilter(DIZZY_FULL, 256, 224, 512, 448);
        }
    } else {
        DizzyFilterMng[0].Counter = 1;
    }

    for (lpDizzyMng = DizzyFilterMng; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
         lpDizzyMng++) {
        if (!lpDizzyMng->Mode) {
            continue;
        }

        if (lpDizzyMng->Flag == 0) {
            if ((lpDizzyMng->Rate += lpDizzyMng->Add) >= lpDizzyMng->Max) {
                lpDizzyMng->Flag = 1;
                if (lpDizzyMng->Mode != DIZZY_APPEAR) {
                    lpDizzyMng->Max = -(200.0f * RAND());
                    lpDizzyMng->Add = -(1.0f + RAND());
                } else {
                    lpDizzyMng->Max = -200.0f;
                    lpDizzyMng->Add = -5.0f;
                }
            }
        } else {
            if ((lpDizzyMng->Rate += lpDizzyMng->Add) <= lpDizzyMng->Max) {
                lpDizzyMng->Flag = 0;
                if (lpDizzyMng->Mode != DIZZY_APPEAR) {
                    lpDizzyMng->Max = 200.0f * RAND();
                    lpDizzyMng->Add = 1.0f + RAND();
                } else {
                    lpDizzyMng->Max = 200.0f;
                    lpDizzyMng->Add = 5.0f;
                }
            }
        }

        if (lpDizzyMng->Counter == 0) {
            if (++lpDizzyMng->Alpha >= (lpDizzyMng->Mode != DIZZY_LIGHT ? 96 : 64))
                lpDizzyMng->Counter = 240;
        } else if (lpDizzyMng->Counter == 1) {
            if (--lpDizzyMng->Alpha == 0) {
                lpDizzyMng->Mode = 0;
            }
        }
    }
}

void DrawDizzyFilter(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    DRAWENV *lpDraw = lpDrawMng->dbBufID ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    DIZZY_FILTER_MNG *lpDizzyMng;
    unsigned int Mode = 0;
    float GapScl = 1.0f; /* derived name */

    if (!GameSt.Pause) {
        UpdateDizzyFilter();
    }

    for (lpDizzyMng = DizzyFilterMng; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
         lpDizzyMng++) {
        Mode |= lpDizzyMng->Mode;
    }
    if (!Mode) {
        return;
    }

    if (Mode & DIZZY_APPEAR) {
        lpPacket = MakeCircleFrameTexture(lpPacket);
    }

    for (lpDizzyMng = DizzyFilterMng; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
         lpDizzyMng++) {
        if (!lpDizzyMng->Mode) {
            continue;
        }

        *lpPacket++ = DMA_CNT(17);
        *lpPacket++ = 0;
        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(17);

        *lpPacket++ = 8;
        *lpPacket++ = GIF_PRIM(1, 0x54);
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
        *((unsigned long *)lpPacket)++ = GS_SET_ZBUF(lpDraw->zbuf1.ZBP, lpDraw->zbuf1.PSM, 1);
        *((unsigned long *)lpPacket)++ = GS_ZBUF_1;
        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_TEST_1;
        if (lpDizzyMng->Mode == DIZZY_APPEAR)
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
        else
            *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 2, 1, lpDizzyMng->Alpha);
        *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
        *((unsigned long *)lpPacket)++ = 0x20;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;
        if (lpDizzyMng->Mode == DIZZY_APPEAR)
            *((unsigned long *)lpPacket)++ = GS_SET_TEX0(0x2A00, 8, PSMCT32, 9, 9, 1, 0);
        else
            *((unsigned long *)lpPacket)++ =
                GS_SET_TEX0(lpDraw->frame1.FBP * 2048 / 64, 8, PSMCT24, 9, 9, 1, 0);
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;
        *((unsigned long *)lpPacket)++ = 5;
        *((unsigned long *)lpPacket)++ = GS_CLAMP_1;
        if (lpDizzyMng->Mode == DIZZY_APPEAR)
            *((unsigned long *)lpPacket)++ =
                GS_SET_RGBAQ(128, 128, 128, lpDizzyMng->Alpha, 0x3F800000);
        else
            *((unsigned long *)lpPacket)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
        *((unsigned long *)lpPacket)++ = GS_RGBAQ;

        *lpPacket++ = 4;
        *lpPacket++ = 0x24000000;
        *lpPacket++ = 0x42;
        *lpPacket++ = 0;

        {
            int Gap = (int)(lpDizzyMng->Rate * GapScl);
            int Pos[2][2];
            unsigned int Tex[2][2];

            Pos[0][0] = (lpDizzyMng->PosX + 1788 - lpDizzyMng->HalfSizeW) << 4;
            Pos[0][1] = (lpDizzyMng->PosX + 1796 + lpDizzyMng->HalfSizeW) << 4;
            Pos[1][0] = (lpDizzyMng->PosY + 1820 - lpDizzyMng->HalfSizeH) << 4;
            Pos[1][1] = (lpDizzyMng->PosY + 1828 + lpDizzyMng->HalfSizeH) << 4;
            *(float *)&Tex[0][0] = (float)(lpDizzyMng->PosX - lpDizzyMng->HalfSizeW) / 512.0f;
            *(float *)&Tex[0][1] = (float)(lpDizzyMng->PosX + lpDizzyMng->HalfSizeW) / 512.0f;
            *(float *)&Tex[1][0] = (float)(lpDizzyMng->PosY - lpDizzyMng->HalfSizeH) / 512.0f;
            *(float *)&Tex[1][1] = (float)(lpDizzyMng->PosY + lpDizzyMng->HalfSizeH) / 512.0f;

            *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][0], Tex[1][0]);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ(Pos[0][0] - Gap, Pos[1][0] + Gap, 0xFFFFFFFF);
            *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][1], Tex[1][0]);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ(Pos[0][1] - Gap, Pos[1][0] - Gap, 0xFFFFFFFF);
            *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][0], Tex[1][1]);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ(Pos[0][0] + Gap, Pos[1][1] + Gap, 0xFFFFFFFF);
            *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][1], Tex[1][1]);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ(Pos[0][1] + Gap, Pos[1][1] - Gap, 0xFFFFFFFF);
        }

        *lpPacket++ = 0x8000 | 2;
        *lpPacket++ = 0x10000000;
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpDraw->zbuf1;
        *((unsigned long *)lpPacket)++ = GS_ZBUF_1;
        *((unsigned long *)lpPacket)++ = 0;
        *((unsigned long *)lpPacket)++ = GS_CLAMP_1;
    }
    lpMdlPacketMem = lpPacket;
}

/* The last frame with a circle for its alpha, for the circles around what appears. */
static unsigned int *MakeCircleFrameTexture(unsigned int *lpPacket)
{
    DRAWENV *lpDraw = lpDrawMng->dbBufID ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    DIZZY_FILTER_MNG *lpDizzyMng;
    TEX_MNG *lpTexMng;

    lpTexMng = GetTexMngByName(NULL, "filter01.tm2");
    if (!lpTexMng) {
        return lpPacket;
    }
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);

    *lpPacket++ = DMA_CNT(11);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(11);

    *lpPacket++ = 10;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
    *((unsigned long *)lpPacket)++ =
        GS_SET_BITBLTBUF(lpDraw->frame1.FBP * 2048 / 64, 8, PSMCT24, 0x2A00, 8, PSMCT24);
    *((unsigned long *)lpPacket)++ = GS_BITBLTBUF;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TRXPOS;
    *((unsigned long *)lpPacket)++ = GS_SET_TRXREG(512, 448);
    *((unsigned long *)lpPacket)++ = GS_TRXREG;
    *((unsigned long *)lpPacket)++ = 2;
    *((unsigned long *)lpPacket)++ = GS_TRXDIR;
    *((unsigned long *)lpPacket)++ = GS_SET_FRAME(0x2A00 >> 5, 8, PSMCT32, 0x00FFFFFF);
    *((unsigned long *)lpPacket)++ = GS_FRAME_1;
    *((unsigned long *)lpPacket)++ = GS_SET_ZBUF(lpDraw->zbuf1.ZBP, lpDraw->zbuf1.PSM, 1);
    *((unsigned long *)lpPacket)++ = GS_ZBUF_1;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEST_1;
    *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 0);
    *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
    *((unsigned long *)lpPacket)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpPacket)++ = GS_RGBAQ;

    for (lpDizzyMng = &DizzyFilterMng[1]; lpDizzyMng < &DizzyFilterMng[DIZZY_FILTER_NUM];
         lpDizzyMng++) {
        if (lpDizzyMng->Mode != DIZZY_APPEAR)
            continue;

        *lpPacket++ = DMA_CNT(6);
        *lpPacket++ = 0;
        *lpPacket++ = 0;
        *lpPacket++ = VIF_DIRECTHL(6);

        *lpPacket++ = 2;
        *lpPacket++ = GIF_PRIM(1, 0x56);
        *lpPacket++ = 14;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex0;
        *((unsigned long *)lpPacket)++ = GS_TEX0_1;
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex1;
        *((unsigned long *)lpPacket)++ = GS_TEX1_1;

        *lpPacket++ = 2;
        *lpPacket++ = 0x24000000;
        *lpPacket++ = 0x42;
        *lpPacket++ = 0;

        *((unsigned long *)lpPacket)++ = GS_SET_ST(0, 0);
        *((unsigned long *)lpPacket)++ =
            GS_SET_XYZ((lpDizzyMng->PosX + 1792 - lpDizzyMng->HalfSizeW) << 4,
                       (lpDizzyMng->PosY + 1824 - lpDizzyMng->HalfSizeH) << 4, 0xFFFFFFFF);
        *((unsigned long *)lpPacket)++ = GS_SET_ST(0x3F800000, 0x3F800000);
        *((unsigned long *)lpPacket)++ =
            GS_SET_XYZ((lpDizzyMng->PosX + 1792 + lpDizzyMng->HalfSizeW) << 4,
                       (lpDizzyMng->PosY + 1824 + lpDizzyMng->HalfSizeH) << 4, 0xFFFFFFFF);
    }

    *lpPacket++ = DMA_CNT(2);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(2);

    *lpPacket++ = 1;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    if (lpDrawMng->dbBufID == 0)
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpDrawMng->dbBuf.draw0.frame1;
    else
        *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpDrawMng->dbBuf.draw1.frame1;
    *((unsigned long *)lpPacket)++ = GS_FRAME_1;

    return lpPacket;
}

void DrawDizzyMask(void) {}

void InitDizzyWorm(void)
{
    int i;
    int j;

    for (i = 0; i < lpDebugParam->DizzyEffect.Num; i++) {
        for (j = DIZZY_WORM_NUM - 1; j >= 0; j--) {
            DizzyWorm[i][j].Use = 0;
        }

        DizzyWormBase[i].Mode = rand() % 2;
        DizzyWormBase[i].Ang = 2.0f * PI * RAND() - PI;
        DizzyWormBase[i].Range =
            RAND_RANGE(lpDebugParam->DizzyEffect.RangeMin, lpDebugParam->DizzyEffect.RangeMax);
        DizzyWormBase[i].Size =
            RAND_RANGE(lpDebugParam->DizzyEffect.SizeMin, lpDebugParam->DizzyEffect.SizeMax);
        DizzyWormBase[i].R = RAND_RANGE_INT(lpDebugParam->DizzyEffect.ColorRMin,
                                            lpDebugParam->DizzyEffect.ColorRMax);
        DizzyWormBase[i].G = RAND_RANGE_INT(lpDebugParam->DizzyEffect.ColorGMin,
                                            lpDebugParam->DizzyEffect.ColorGMax);
        DizzyWormBase[i].B = RAND_RANGE_INT(lpDebugParam->DizzyEffect.ColorBMin,
                                            lpDebugParam->DizzyEffect.ColorBMax);
        DizzyWormBase[i].A = RAND_RANGE_INT(lpDebugParam->DizzyEffect.ColorAMin,
                                            lpDebugParam->DizzyEffect.ColorAMax);
        DizzyWormBase[i].Cnt = rand() % 4;
    }
}

/*
 * The link stripped this function and the next: nothing calls them and the image has no code of them.
 * InitDebug sets a length, a speed, a range step and a size step for the worms, and InitDizzyWorm
 * their bases; nothing left in the image reads any of them, and 127 lines are free here. The order of
 * the variables in the debug information says that the last user of the worms had lpDebugParam and
 * DizzyWorm, and one before it DizzyFilterMng and DizzyWormBase as well. How they moved and were drawn
 * is inference.
 */
void UpdateDizzyWorm(void) /* derived name */
{
    DIZZY_WORM *lpBase;
    int i, j;

    for (i = 0; i < lpDebugParam->DizzyEffect.Num; i++) {
        for (j = lpDebugParam->DizzyEffect.Length - 1; j > 0; j--) {
            DizzyWorm[i][j] = DizzyWorm[i][j - 1];
        }

        lpBase = &DizzyWormBase[i];
        if (lpBase->Mode)
            lpBase->Ang += lpDebugParam->DizzyEffect.Speed;
        else
            lpBase->Ang -= lpDebugParam->DizzyEffect.Speed;
        lpBase->Range += lpDebugParam->DizzyEffect.RangeDiff;
        lpBase->Size += lpDebugParam->DizzyEffect.SizeDiff;
        lpBase->PosX = (float)DizzyFilterMng[0].PosX + lpBase->Range * cosf(lpBase->Ang);
        lpBase->PosY = (float)DizzyFilterMng[0].PosY + lpBase->Range * sinf(lpBase->Ang);

        DizzyWorm[i][0] = *lpBase;
        DizzyWorm[i][0].Use = 1;
    }
}

/* The link stripped this function: see UpdateDizzyWorm. */
unsigned int *DrawDizzyWorm(unsigned int *lpPacket) /* derived name */
{
    DIZZY_WORM *lpWorm;
    int i, j;

    for (i = 0; i < lpDebugParam->DizzyEffect.Num; i++) {
        for (j = 0; j < lpDebugParam->DizzyEffect.Length; j++) {
            lpWorm = &DizzyWorm[i][j];
            if (!lpWorm->Use)
                continue;

            *lpPacket++ = DMA_CNT(3);
            *lpPacket++ = 0;
            *lpPacket++ = 0;
            *lpPacket++ = VIF_DIRECTHL(3);

            *lpPacket++ = GIF_EOP(1);
            *lpPacket++ = GIF_PRIM(4, 0x46) | GIF_REGLIST(0);
            *lpPacket++ = 0xF441;
            *lpPacket++ = 0;

            *((unsigned long *)lpPacket)++ =
                GS_SET_RGBAQ(lpWorm->R, lpWorm->G, lpWorm->B, lpWorm->A, 0x3F800000);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ((int)(lpWorm->PosX + 1792.0f - lpWorm->Size) << 4,
                           (int)(lpWorm->PosY + 1824.0f - lpWorm->Size) << 4, 0xFFFFFFFF);
            *((unsigned long *)lpPacket)++ =
                GS_SET_XYZ((int)(lpWorm->PosX + 1792.0f + lpWorm->Size) << 4,
                           (int)(lpWorm->PosY + 1824.0f + lpWorm->Size) << 4, 0xFFFFFFFF);
            *((unsigned long *)lpPacket)++ = 0;
        }
    }
    return lpPacket;
}

void SetGameOver(void)
{
    if (!GameOverFilterMng.Mode) {
        SetDizzyFilter(DIZZY_GAMEOVER, 256, 224, 512, 448);
        GameSt.Pause = 2;

        FECard_Enable_Draw(0);

        SND_VoiceFadeOffAll();
        SND_SecRemoveMap();

        if (!CheckVagStmState(0)) {
            PlayBgmVagStm(0, 4);
            GameOverMng.BGM = 1;
        } else {
            SetVagStmFade(0, 1, 60);
            GameOverMng.BGM = 0;
        }
        if (CheckVagStmState(5))
            SetVagStmFade(5, 1, 30);
        GameOverMng.Counter = 0;
        GameOverMng.FontAlpha = 0;
    }
}

void DrawGameOver(void)
{
    unsigned int *lpPacket = lpMdlPacketMem;
    DRAWENV *lpDraw = lpDrawMng->dbBufID ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    DIZZY_FILTER_MNG *lpDizzyMng = &GameOverFilterMng;
    unsigned short *lpMsg;

    if (!GameOverFilterMng.Mode) {
        return;
    }

    switch (lpDizzyMng->Flag) {
    case 0:
        if ((lpDizzyMng->Rate += lpDizzyMng->Add) >= lpDizzyMng->Max) {
            lpDizzyMng->Flag = 1;
            lpDizzyMng->Max = 0.0f;
            lpDizzyMng->Add = -4.0f;
            lpDizzyMng->Counter = 0;
        }
        break;
    case 1:
        if ((lpDizzyMng->Rate += lpDizzyMng->Add) <= lpDizzyMng->Max) {
            lpDizzyMng->Rate = 0.0f;
            lpDizzyMng->Flag = 2;
        }
        break;
    case 2:
        if (--lpDizzyMng->Alpha == 0) {
            lpDizzyMng->Flag = 3;
        }
        break;
    case 3:
        if (CheckGameOverKey()) {
            lpDizzyMng->Flag = 4;
        }
    case 4:
        FontDrawBegin(0);
        SetFontColor((FONT_COLOR){127, 127, 127, GameOverMng.FontAlpha});
        FsFontSetScale(1.5f, 1.5f);
        if (lpMsg = KnMsgMng_GetMsgStr(120040)) {
            float w, h;
            FsFontGetSize(&w, &h, lpMsg, 0);
            FontPrintXY(0.5f * (512.0f - w), 200.0f, (char *)lpMsg);
        }
        SetFontColor((FONT_COLOR){127, 127, 127, 127});
        FontDrawEnd();
        if (GameOverMng.FontAlpha < 127)
            GameOverMng.FontAlpha++;
        break;
    }

    if (!GameOverMng.BGM && !CheckVagStmState(0)) {
        PlayBgmVagStm(0, 4);
        GameOverMng.BGM = 1;
    }

    if (lpDizzyMng->Flag) {
        if (lpDizzyMng->Counter < 128)
            lpDizzyMng->Counter++;
        lpPacket = DrawGameOverTexture(lpPacket, lpDizzyMng->Counter);
    }

    *lpPacket++ = DMA_CNT(17);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(17);

    *lpPacket++ = 8;
    *lpPacket++ = GIF_PRIM(1, 0x54);
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
    *((unsigned long *)lpPacket)++ = GS_SET_ZBUF(lpDraw->zbuf1.ZBP, lpDraw->zbuf1.PSM, 1);
    *((unsigned long *)lpPacket)++ = GS_ZBUF_1;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEST_1;
    *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 2, 1, lpDizzyMng->Alpha);
    *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
    *((unsigned long *)lpPacket)++ = 0x20;
    *((unsigned long *)lpPacket)++ = GS_TEX1_1;
    *((unsigned long *)lpPacket)++ =
        GS_SET_TEX0(lpDraw->frame1.FBP * 2048 / 64, 8, PSMCT24, 9, 9, 1, 0);
    *((unsigned long *)lpPacket)++ = GS_TEX0_1;
    *((unsigned long *)lpPacket)++ = 5;
    *((unsigned long *)lpPacket)++ = GS_CLAMP_1;
    *((unsigned long *)lpPacket)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpPacket)++ = GS_RGBAQ;

    *lpPacket++ = 4;
    *lpPacket++ = 0x24000000;
    *lpPacket++ = 0x42;
    *lpPacket++ = 0;

    {
        int Gap = (int)(lpDizzyMng->Rate);
        int Pos[2][2];
        unsigned int Tex[2][2];

        Pos[0][0] = (lpDizzyMng->PosX + 1788 - lpDizzyMng->HalfSizeW) << 4;
        Pos[0][1] = (lpDizzyMng->PosX + 1796 + lpDizzyMng->HalfSizeW) << 4;
        Pos[1][0] = (lpDizzyMng->PosY + 1820 - lpDizzyMng->HalfSizeH) << 4;
        Pos[1][1] = (lpDizzyMng->PosY + 1828 + lpDizzyMng->HalfSizeH) << 4;
        *(float *)&Tex[0][0] = (float)(lpDizzyMng->PosX - lpDizzyMng->HalfSizeW) / 512.0f;
        *(float *)&Tex[0][1] = (float)(lpDizzyMng->PosX + lpDizzyMng->HalfSizeW) / 512.0f;
        *(float *)&Tex[1][0] = (float)(lpDizzyMng->PosY - lpDizzyMng->HalfSizeH) / 512.0f;
        *(float *)&Tex[1][1] = (float)(lpDizzyMng->PosY + lpDizzyMng->HalfSizeH) / 512.0f;

        *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][0], Tex[1][0]);
        *((unsigned long *)lpPacket)++ = GS_SET_XYZ(Pos[0][0] - Gap, Pos[1][0] + Gap, 0xFFFFFFFF);
        *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][1], Tex[1][0]);
        *((unsigned long *)lpPacket)++ = GS_SET_XYZ(Pos[0][1] - Gap, Pos[1][0] - Gap, 0xFFFFFFFF);
        *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][0], Tex[1][1]);
        *((unsigned long *)lpPacket)++ = GS_SET_XYZ(Pos[0][0] + Gap, Pos[1][1] + Gap, 0xFFFFFFFF);
        *((unsigned long *)lpPacket)++ = GS_SET_ST(Tex[0][1], Tex[1][1]);
        *((unsigned long *)lpPacket)++ = GS_SET_XYZ(Pos[0][1] + Gap, Pos[1][1] - Gap, 0xFFFFFFFF);
    }

    *lpPacket++ = 0x8000 | 2;
    *lpPacket++ = 0x10000000;
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpDraw->zbuf1;
    *((unsigned long *)lpPacket)++ = GS_ZBUF_1;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_CLAMP_1;

    lpMdlPacketMem = lpPacket;
}

static unsigned int *DrawGameOverTexture(unsigned int *lpPacket, unsigned char Alpha)
{
    TEX_MNG *lpTexMng = GetTexMngByName(NULL, "gameover.tm2");

    if (!lpTexMng) {
        return lpPacket;
    }
    lpPacket = MakeTexPacket(lpPacket, lpTexMng);

    *lpPacket++ = DMA_CNT(10);
    *lpPacket++ = 0;
    *lpPacket++ = 0;
    *lpPacket++ = VIF_DIRECTHL(10);

    *lpPacket++ = 6;
    *lpPacket++ = GIF_PRIM(1, 0x56);
    *lpPacket++ = 14;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEXFLUSH;
    *((unsigned long *)lpPacket)++ = 0;
    *((unsigned long *)lpPacket)++ = GS_TEST_1;
    *((unsigned long *)lpPacket)++ = GS_ALPHA(0, 1, 0, 1, 128);
    *((unsigned long *)lpPacket)++ = GS_ALPHA_1;
    *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex0;
    *((unsigned long *)lpPacket)++ = GS_TEX0_1;
    *((unsigned long *)lpPacket)++ = *(unsigned long *)&lpTexMng->lpTm2->tex1;
    *((unsigned long *)lpPacket)++ = GS_TEX1_1;
    *((unsigned long *)lpPacket)++ = GS_SET_RGBAQ(128, 128, 128, Alpha, 0x3F800000);
    *((unsigned long *)lpPacket)++ = GS_RGBAQ;

    *lpPacket++ = 2;
    *lpPacket++ = 0x24000000;
    *lpPacket++ = 0x42;
    *lpPacket++ = 0;

    *((unsigned long *)lpPacket)++ = GS_SET_ST(0, 0);
    *((unsigned long *)lpPacket)++ = GS_SET_XYZ(1792 << 4, 1824 << 4, 0xFFFFFFFF);
    *((unsigned long *)lpPacket)++ = GS_SET_ST(0x3F800000, 0x3F800000);
    *((unsigned long *)lpPacket)++ = GS_SET_XYZ(2304 << 4, 2272 << 4, 0xFFFFFFFF);

    return lpPacket;
}

/* Never emitted: expanded in DrawGameOver.  Derived name. */
static int CheckGameOverKey(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport]; /* derived name */

    if (lpPad->edge.bit.start || lpPad->edge.bit.Rright) {
        if (GameOverMng.BGM) {
            StopVagStm(0);
        }
        SetGoToTitleFade();
        return 1;
    }
    return 0;
}
