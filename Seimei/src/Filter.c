/*
 * Filter.c
 *
 * Full screen filters: each one draws the frame over itself. Some are kicked at once, the others
 * join the frame's packets.
 */
#include "Filter.h"
#include "Debug.h"
#include "Draw.h"
#include "Ene.h"
#include "Main.h"
#include "Map.h"
#include "Memory.h"
#include "Model.h"
#include "Packet.h"
#include "Pad.h"
#include "SndVoice.h"
#include "Sprite.h"
#include "Tex.h"
#include "Vmd.h"
#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libvu0.h"
#include "sce/stdlib.h"
#include "sce/string.h"
#define BUF_BP 0x2A00 /* derived name: where the copy of the frame is */
#define PSMCT16 2     /* derived name */
#define PSMT4 20      /* derived name */
#define GS_TEXA 59    /* derived name */
/* Values of GS registers.  Derived names. */
#define FRAME(fbp, fbw, psm, fbmsk)                                                                \
    ((unsigned long)(fbp) | ((unsigned long)(fbw) << 16) | ((unsigned long)(psm) << 24) |          \
     ((unsigned long)(fbmsk) << 32))
#define SCISSOR(x0, x1, y0, y1)                                                                    \
    ((unsigned long)(x0) | ((unsigned long)(x1) << 16) | ((unsigned long)(y0) << 32) |             \
     ((unsigned long)(y1) << 48))
#define GS_SET_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                                 \
    ((unsigned long)(ate) | ((unsigned long)(atst) << 1) | ((unsigned long)(aref) << 4) |          \
     ((unsigned long)(afail) << 12) | ((unsigned long)(date) << 14) |                              \
     ((unsigned long)(datm) << 15) | ((unsigned long)(zte) << 16) | ((unsigned long)(ztst) << 17))
#define GS_SET_TEXA(ta0, aem, ta1)                                                                 \
    ((unsigned long)(ta0) | ((unsigned long)(aem) << 15) | ((unsigned long)(ta1) << 32))
#define GS_SET_CLAMP(wms, wmt, minu, maxu, minv, maxv)                                             \
    ((unsigned long)(wms) | ((unsigned long)(wmt) << 2) | ((unsigned long)(minu) << 4) |           \
     ((unsigned long)(maxu) << 14) | ((unsigned long)(minv) << 24) |                               \
     ((unsigned long)(maxv) << 34))
#define GS_SET_UV(u, v) ((unsigned long)((u) * 16) | ((unsigned long)((v) * 16) << 16))
#define GS_SET_TEX0_CLUT(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                \
    (GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx) | ((unsigned long)(cbp) << 37) |                 \
     ((unsigned long)(cpsm) << 51) | ((unsigned long)(csm) << 55) | ((unsigned long)(csa) << 56) | \
     ((unsigned long)(cld) << 61))
typedef struct {
    unsigned char Use;
    unsigned char MakeTexture;
    unsigned char unused[2];
    struct _mdlmng *lpMdlMng;
    void *lpImage;
} MODEL_BLUR_MNG; /* derived name */
typedef struct {
    unsigned char State;
    unsigned char Alpha;
    unsigned char unused[2];
} DARK_FILTER_MNG; /* derived name */
typedef struct {
    int WaitCounter;
    int AlreadyOn;
} TV_EFFECT_MNG; /* derived name */
typedef struct {
    unsigned char Use;
    unsigned char Mode;
    unsigned char Counter;
    unsigned char Alpha;
    int VoiceHdl;
} TV_NOISE; /* derived name */
typedef struct {
    unsigned char Use;
    unsigned char Alpha;
    unsigned char TexNo;
    unsigned char Counter;
    char ShiftX;
    char ShiftY;
    unsigned char unused[2];
} TV_FLASH; /* derived name */
typedef struct {
    unsigned char Use;
    unsigned char Mode;
    unsigned char Counter;
    unsigned char Alpha;
    int Width;
    int Height;
} TV_SWITCH; /* derived name */
static unsigned char FrameBuffer[2][128 * 112 * 3];
/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
MODEL_BLUR_MNG ModelBlurMng[4];
static DARK_FILTER_MNG DarkFilterMng;
static TV_EFFECT_MNG TVEffectMng;
static unsigned char NoiseImageTex[512];
static unsigned char NoiseImageClut[32];
static TV_SWITCH TVSwitch;
static TV_NOISE TVNoise;
static TV_FLASH TVFlash;
static int FrameID = 0;
static void CopySmallFrameBuffer(void);
static void SwapFadedFrame(void);
static void MakeGrayImage(unsigned char *lpImage, int Num);
static void BlendFrameFilter(void);
static void SetDarkFilterOn(void);
static void SetDarkFilterOff(void);
static void SetCharaPriority(unsigned char Priority);
static void ResetCharaPriority(unsigned char Priority);
static void SetTVSwitch(void);
static void SetTVNoise(void);
static void SetTVFlash(void);
void ClearFadedFilter(void)
{
    memset(FrameBuffer, 0, sizeof(FrameBuffer));
    FrameID = 0;
}






void DrawFadedFilter(void)
{
    while ((*D1_CHCR & 0x100) || (*D2_CHCR & 0x100)) {}





    SwapFadedFrame();

    BlendFrameFilter();
}






/* The frame, drawn at a quarter of its size where the filters keep their copy. */
static void CopySmallFrameBuffer(void)
{
    static unsigned int DMABuf[120];
    unsigned int *lpCurDMA = DMABuf;
    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 1) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;

    *lpCurDMA++ = DMA_CNT(21);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(21);


    *lpCurDMA++ = GIF_EOP(11);
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = FRAME(BUF_BP / 32, 2, PSMCT24, 0xFF000000);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET((2048 - 64) * 16, (2048 - 56) * 16);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = SCISSOR(0, 127, 0, 111);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = 96;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(lpDrawEnv->frame1.FBP * 32, lpDrawEnv->frame1.FBW, lpDrawEnv->frame1.PSM, 9, 9, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 0, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEXA(128, 0, 128);
    *((unsigned long *)lpCurDMA)++ = GS_TEXA;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 65) * 16, (2048 - 57) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 64) * 16, (2048 + 56) * 16, 0xFFFFFFFF);


    *lpCurDMA++ = GIF_EOP(5);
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







void MakeFadedFilter(void)
{
    MakeGrayImage(FrameBuffer[1 - FrameID], 128 * 112);

}

/* Makes an image of 24-bit pixels gray. Derived name: expanded where it is called. */
static void MakeGrayImage(unsigned char *lpImage, int Num)
{
    unsigned char *lpPixel = lpImage;
    int Gray;

    while (Num--) {
        Gray = (lpPixel[0] * 299 + lpPixel[1] * 587 + lpPixel[2] * 114) / 1000;
        *lpPixel++ = Gray;
        *lpPixel++ = Gray;
        *lpPixel++ = Gray;
    }
}

/* Reads the small frame back and sends the one read the time before. Derived name. */
static void SwapFadedFrame(void)
{
    sceGsStoreImage gs_simage;
    sceGsLoadImage gs_limage;

    CopySmallFrameBuffer();

    sceGsSetDefStoreImage(&gs_simage, BUF_BP, 2, PSMCT24, 0, 0, 128, 112);
    FlushCache(0);
    sceGsExecStoreImage(&gs_simage, FrameBuffer[FrameID]);
    sceGsSyncPath(0, 0);

    FrameID = 1 - FrameID;

    sceGsSetDefLoadImage(&gs_limage, BUF_BP, 2, PSMCT24, 0, 0, 128, 112);
    FlushCache(0);
    sceGsExecLoadImage(&gs_limage, FrameBuffer[FrameID]);
    sceGsSyncPath(0, 0);
}







































































































































































static void BlendFrameFilter(void)
{
    static unsigned int DMABuf[48];
    unsigned int *lpCurDMA = DMABuf;

    *lpCurDMA++ = DMA_CNT(9);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(9);

    *lpCurDMA++ = 5;
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 3);
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;

    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, 64);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(BUF_BP, 2, PSMCT24, 7, 7, 0, 0);



    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);

    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(128, 112);



    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);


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



















void InitPcrtc(void) {}


















void SetPcrtc(void) {}







































































void SetBlurFilter(int Mode)
{
    lpDrawMng->BlurMode = Mode;

}






void DrawBlurFilter(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    sceGsDrawEnv *lpDrawEnv;
    unsigned char Rate; /* derived name */



























    if (lpDrawMng->BlurRate == 0)
        lpDrawMng->BlurRate = 32;
    Rate = lpDrawMng->BlurRate;

    switch (lpDrawMng->BlurMode) {
    case 1:
        if (lpDrawMng->BlurRate < 112)
            lpDrawMng->BlurRate++;
        break;
    case 2:
        if (lpDrawMng->BlurRate < 96)
            lpDrawMng->BlurRate++;
        if (lpDrawMng->BlurRate > 96)
            lpDrawMng->BlurRate--;
        break;
    default:
        if (lpDrawMng->BlurRate > 32)
            lpDrawMng->BlurRate--;
        break;
    }


    lpDrawEnv = lpDrawMng->dbBufID ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;

    *lpCurDMA++ = DMA_CNT(10);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(10);


    *lpCurDMA++ = 6;
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, Rate);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ =
        GS_SET_TEX0(lpDrawEnv->frame1.FBP * 2048 / 64, 8, PSMCT24, 9, 9, 1, 0);

    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 32;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 225) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);

    lpMdlPacketMem = lpCurDMA;
}

/* The link removed this function.  The debug information's order of the file's variables has a use of
   ModelBlurMng here, and it has an array char[13] without an owner: the __FUNCTION__ of a name of 12
   letters, which MemAlloc takes.  Name and the form of the statement are derived; the rest of its text
   is not known. */
void SetModelBlur(void) /* derived name */
{
    ModelBlurMng[0].lpImage = MemAlloc(sizeof(FrameBuffer[0]));
}

/* The link removed this function.  The debug information has two more arrays without an owner: char[21],
   the __FUNCTION__ of a name of 20 letters, and unsigned int[64], a packet like the DMABuf of the
   functions here.  Names, place and the form of the statements are derived; the rest of its text is
   not known. */
void MakeModelBlurTexture(void) /* derived name */
{
    static unsigned int DMABuf[64];

    DMABuf[0] = 0;
    MemAlloc(sizeof(FrameBuffer[0]));
}

/* Darkens everything but the characters. Derived name. */
static void SetDarkFilterOn(void)
{
    DarkFilterMng.State = 2;
    DarkFilterMng.Alpha = 0;
    SetCharaPriority(5);
}

static void SetDarkFilterOff(void) /* derived name */
{
    DarkFilterMng.State = 0;
    ResetCharaPriority(1);
}



















































































































































































































































































































































































































































































































































unsigned char CheckDarkFilter(void)
{
    return DarkFilterMng.State >= 2;


}






void DrawDarkFilter(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    struct _mdlmng *lpMdlMng;
    sceVu0FVECTOR Color;




    if (MdlMng[MDLMNG_MY].IndexAnim == 47) {
        if (DarkFilterMng.State == 1)
            SetDarkFilterOn();
        else if (DarkFilterMng.State == 0)
            DarkFilterMng.State = 1;
    }
    else {
        if (DarkFilterMng.State == 2) {
            DarkFilterMng.State = 3; }
        else if (DarkFilterMng.State == 1) {
            DarkFilterMng.State = 0;
        }
    }

    if (DarkFilterMng.State >= 2) {


        GetAmbientColor(&Color);
        Color[0] += (1.0f - Color[0]) * DarkFilterMng.Alpha / 100.0f;
        Color[1] += (1.0f - Color[1]) * DarkFilterMng.Alpha / 100.0f;
        Color[2] += (1.0f - Color[2]) * DarkFilterMng.Alpha / 100.0f;

        for (lpMdlMng = &MdlMng[MDLMNG_ITEM]; lpMdlMng < &MdlMng[MDLMNG_DRAMA]; lpMdlMng++) {



            if (lpMdlMng->bUse && lpMdlMng->Priority == 5)

                sceVu0CopyVector(lpMdlMng->AmbientCol, Color);
        }

        for (lpMdlMng = &MdlMng[MDLMNG_OBJ]; lpMdlMng < &MdlMng[MDLMNG_ITEM]; lpMdlMng++) {
            if (lpMdlMng->bUse && lpMdlMng->Priority == 5)

                sceVu0CopyVector(lpMdlMng->AmbientCol, Color);
        }


        if (DarkFilterMng.State == 2) {
            if (DarkFilterMng.Alpha > 98)
                DarkFilterMng.Alpha = 100;
            else
                DarkFilterMng.Alpha += 2;
        }
        else if (DarkFilterMng.State == 3) {
            if (DarkFilterMng.Alpha > 2)
                DarkFilterMng.Alpha -= 2;

            else {
                SetDarkFilterOff();
                return;
            }
        }



        *lpCurDMA++ = DMA_CNT(9);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECTHL(9);

        *lpCurDMA++ = GIF_EOP(4);
        *lpCurDMA++ = GIF_PRIM(1, 0x46);
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
        *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
        *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, DarkFilterMng.Alpha);
        *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
        *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
        *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;
        *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
        *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

        *lpCurDMA++ = GIF_EOP(2);
        *lpCurDMA++ = GIF_REGLIST(1);
        *lpCurDMA++ = 4;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 257) * 16, (2048 - 225) * 16, 0);
        *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0);

        *lpCurDMA++ = GIF_EOP(1);
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawMng->dbBuf.draw0.zbuf1;
        *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

        lpMdlPacketMem = lpCurDMA;
    } }





/* Moves the characters to a drawing priority, lit by the current ambient colour. */
static void SetCharaPriority(unsigned char Priority)
{
    struct _mdlmng *lpMdlMng;
    VMDHEADPARAM *lpVmdHeadParam;


    for (lpMdlMng = &MdlMng[MDLMNG_ITEM]; lpMdlMng < &MdlMng[MDLMNG_DRAMA]; lpMdlMng++) {



        if (!lpMdlMng->bUse) {
            continue;
        }
        lpVmdHeadParam = ((VMDHEAD *)lpMdlMng->lpMdlData->lpVmdHead)->lpHeadParam;
        if (lpVmdHeadParam && lpVmdHeadParam->AmbientID) {
            continue; }

        if (lpMdlMng->lpMdlData->MdlType == MDLTYPE_ENE && CheckEneDead(lpMdlMng)) {
            continue;
        }
        lpMdlMng->Priority = Priority;

        lpMdlMng->bUseMdlAmbient = 1;
        GetAmbientColor(&lpMdlMng->AmbientCol);




    }


    for (lpMdlMng = &MdlMng[MDLMNG_OBJ]; lpMdlMng < &MdlMng[MDLMNG_ITEM]; lpMdlMng++) {
        if (!lpMdlMng->bUse) {
            continue;
        }

        if (!(lpMdlMng->Flags & 6)) {
            continue;
        }
        if (lpMdlMng->Priority == 0) {
            continue;
        }
        lpVmdHeadParam = ((VMDHEAD *)lpMdlMng->lpMdlData->lpVmdHead)->lpHeadParam;
        if (lpVmdHeadParam && lpVmdHeadParam->AmbientID) {
            continue;
        }
        lpMdlMng->Priority = Priority;

        if (!(lpMdlMng->Flags & 4)) {
            lpMdlMng->bUseMdlAmbient = 1;
            GetAmbientColor(&lpMdlMng->AmbientCol);
        }




    }

}

static void ResetCharaPriority(unsigned char Priority)
{
    struct _mdlmng *lpMdlMng;







    for (lpMdlMng = &MdlMng[MDLMNG_ITEM]; lpMdlMng < &MdlMng[MDLMNG_DRAMA]; lpMdlMng++) {



        if (!lpMdlMng->bUse) {
            continue;
        }
        if (lpMdlMng->Priority != 5) {
            continue;
        }
        lpMdlMng->Priority = Priority;
        lpMdlMng->bUseMdlAmbient = 0;
    }


    for (lpMdlMng = &MdlMng[MDLMNG_OBJ]; lpMdlMng < &MdlMng[MDLMNG_ITEM]; lpMdlMng++) {
        if (!lpMdlMng->bUse) {
            continue;
        }
        if (lpMdlMng->Priority != 5) {
            continue;
        }
        lpMdlMng->Priority = Priority;
        lpMdlMng->bUseMdlAmbient = 0;
    }

}







/* Fades the frame into its negative. */
void DrawNegaPosiFilter(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    unsigned char Rate = GameSt.NegaPosi;        /* derived name */
    unsigned char RateB = 128 - GameSt.NegaPosi; /* derived name */
    *lpCurDMA++ = DMA_CNT(27);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(27);

    *lpCurDMA++ = 5;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_BITBLTBUF(lpDrawEnv->frame1.FBP * 32, 8, PSMCT24, BUF_BP, 8, PSMCT24);
    *((unsigned long *)lpCurDMA)++ = GS_BITBLTBUF;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TRXPOS;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TRXREG(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_TRXREG;
    *((unsigned long *)lpCurDMA)++ = 2;
    *((unsigned long *)lpCurDMA)++ = GS_TRXDIR;

    *lpCurDMA++ = 3;
    *lpCurDMA++ = GIF_PRIM(1, 0x6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(Rate, Rate, Rate, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(1);
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);

    *lpCurDMA++ = 5;
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(BUF_BP, 8, PSMCT24, 9, 9, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(1, 0, 2, 2, Rate);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, RateB);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);

    lpMdlPacketMem = lpCurDMA;
}
















void InitGlareFilter(void)
{

    GameSt.GlareId = GetMapGlareID();
}






void SetGlareFilter(int Mode)
{
    GameSt.GlareId = Mode;
}





/* What is brighter than a threshold, blurred eight times and added to the frame. */
void DrawGlareFilter(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    sceGsDrawEnv *lpDrawEnv = (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    GLARE_INFO *lpGlareInfo = &lpDebugParam->GlareInfo[GameSt.GlareId];
    int i;
    unsigned int Fbp;
    unsigned int Tbp;
    static float Shift[8][2] = {
        {0.02f, 0.0f},
        {-0.02f, 0.0f},
        {0.0f, 0.02f},
        {0.0f, -0.02f},
        {0.0115470054f, 0.0115470054f},
        {-0.0115470054f, -0.0115470054f},
        {0.0115470054f, -0.0115470054f},
        {-0.0115470054f, 0.0115470054f},
    };




    if (GameSt.GlareId == 0) {
        return;
    }

    *lpCurDMA++ = DMA_CNT(90);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(90);


    *lpCurDMA++ = GIF_EOP(7);
    *lpCurDMA++ = GIF_PRIM(1, 0x6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = FRAME(BUF_BP / 32, 2, PSMCT24, 0xFF000000);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET((2048 - 64) * 16, (2048 - 56) * 16);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = SCISSOR(0, 127, 0, 111);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(lpGlareInfo->Threshold[0], lpGlareInfo->Threshold[1], lpGlareInfo->Threshold[2], 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(1);
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 65) * 16, (2048 - 57) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 64) * 16, (2048 + 56) * 16, 0xFFFFFFFF);



    *lpCurDMA++ = GIF_EOP(5);
    *lpCurDMA++ = GIF_PRIM(1, 0x56);




    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 96;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(lpDrawEnv->frame1.FBP * 32, lpDrawEnv->frame1.FBW, lpDrawEnv->frame1.PSM, 9, 9, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 2, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(2, 2, 0, 511, 0, 447);
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;


    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(2);

    *lpCurDMA++ = 0x42;



    *lpCurDMA++ = 0;


    *((float *)lpCurDMA)++ = -0.04f;
    *((float *)lpCurDMA)++ = -0.04f;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 65) * 16, (2048 - 57) * 16, 0xFFFFFFFF);
    *((float *)lpCurDMA)++ = 1.04f;
    *((float *)lpCurDMA)++ = 0.915f;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 64) * 16, (2048 + 56) * 16, 0xFFFFFFFF);








    *lpCurDMA++ = GIF_EOP(1);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;


    for (i = 0; i < 8; i++) {

        if (!(i & 1)) {
            Fbp = BUF_BP / 32 + 8;
            Tbp = BUF_BP;
        }
        else {
            Fbp = BUF_BP / 32;
            Tbp = BUF_BP + 256;
        }

        *lpCurDMA++ = GIF_EOP(3);
        *lpCurDMA++ = GIF_PRIM(1, 0x16);
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
        *((unsigned long *)lpCurDMA)++ = FRAME(Fbp, 2, PSMCT24, 0xFF000000);
        *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
        *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(Tbp, 2, PSMCT24, 7, 7, 0, 0);
        *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;

        *lpCurDMA++ = GIF_EOP(2);
        *lpCurDMA++ = GIF_REGLIST(2);
        *lpCurDMA++ = 0x42;
        *lpCurDMA++ = 0;

        *((float *)lpCurDMA)++ = Shift[i][0];
        *((float *)lpCurDMA)++ = Shift[i][1];
        *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 65) * 16, (2048 - 57) * 16, 0xFFFFFFFF);
        *((float *)lpCurDMA)++ = 1.0f + Shift[i][0];
        *((float *)lpCurDMA)++ = 0.875f + Shift[i][1];
        *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 64) * 16, (2048 + 56) * 16, 0xFFFFFFFF);
    }


    *lpCurDMA++ = GIF_EOP(5);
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


    *lpCurDMA++ = GIF_EOP(3);
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(BUF_BP, 2, PSMCT24, 7, 7, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 2, 2, 1, lpGlareInfo->Rate);

    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;


    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 257) * 16, (2048 - 225) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(128, 111);


    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 225) * 16, 0xFFFFFFFF);

    lpMdlPacketMem = lpCurDMA;
}






void DrawBilinerFilter(void)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;
    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;


    *lpCurDMA++ = DMA_CNT(28);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(28);


    *lpCurDMA++ = GIF_EOP(6);
    *lpCurDMA++ = GIF_PRIM(1, 0x6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = FRAME(BUF_BP / 32, 8, PSMCT24, 0xFF000000);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET((2048 - 256) * 16, (2048 - 224) * 16);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = SCISSOR(0, 511, 0, 447);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;


    *lpCurDMA++ = GIF_EOP(4);
    *lpCurDMA++ = GIF_PRIM(1, 0x116);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 96;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(lpDrawEnv->frame1.FBP * 32, lpDrawEnv->frame1.FBW, lpDrawEnv->frame1.PSM, 9, 9, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 257) * 16, (2048 - 225) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);


    *lpCurDMA++ = GIF_EOP(5);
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


    *lpCurDMA++ = GIF_EOP(3);
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(BUF_BP, 8, PSMCT24, 9, 9, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, 128);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;

    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 257) * 16, (2048 - 225) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 447);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 225) * 16, 0xFFFFFFFF);

    lpMdlPacketMem = lpCurDMA;
}






void DrawFrameFilter(void)
{




    unsigned int *lpCurDMA = lpMdlPacketMem;
    SPRITE SpriteData;
    SPRITE *lpSp = &SpriteData;
    int i;
    sceVu0IVECTOR col = {128, 128, 128, 255};


    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;






    memset(lpSp, 0, sizeof(SPRITE));

    lpSp->ver[0][0] = (2048 - 256) * 16;
    lpSp->ver[0][1] = (2048 - 224) * 16;
    lpSp->ver[0][2] = -1;
    lpSp->ver[1][0] = (2048 + 256) * 16;
    lpSp->ver[1][1] = (2048 + 224) * 16;
    lpSp->ver[1][2] = -1;

    lpSp->ver[0][0] -= 8;
    lpSp->ver[0][1] -= 4;
    lpSp->ver[1][0] -= 8;
    lpSp->ver[1][1] -= 4;

    memcpy(lpSp->col[0], col, sizeof(col));
    memcpy(lpSp->col[1], col, sizeof(col));

    lpSp->uv[0][0] = 0;
    lpSp->uv[0][1] = 0;
    lpSp->uv[1][0] = 512 * 16;
    lpSp->uv[1][1] = 448 * 16;


    *lpCurDMA++ = DMA_CNT(18);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(18);

    *lpCurDMA++ = 7;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(lpDrawEnv->zbuf1.ZBP, lpDrawEnv->zbuf1.PSM, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEST(1, 0, 0, 3, 0, 0, 1, 1);
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, 64);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = 32;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ =
        GS_SET_TEX0(lpDrawEnv->frame1.FBP * 2048 / 64, 8, PSMCT24, 9, 9, 1, 0);

    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;



    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_PRIM(3, 0x116);
    *lpCurDMA++ = 0x413;
    *lpCurDMA++ = 0;

    for (i = 0; i < 2; i++) {
        *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpSp->uv[i];
        *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpSp->col[i];
        *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpSp->ver[i];
    }


    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;



















    lpMdlPacketMem = lpCurDMA;

}







/* Adds the frame to itself, or takes it away, by the option's brightness. */
void DrawBrightnessFilter(void)
{





    unsigned int *lpCurDMA = lpMdlPacketMem;
    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 0) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    int i;






    if (GameSt.Brightness) {



        *lpCurDMA++ = DMA_CNT(49);
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECTHL(49);



































        *lpCurDMA++ = 6;
        *lpCurDMA++ = GIF_PRIM(1, 0x156);
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TEST_1;



        *((unsigned long *)lpCurDMA)++ =
            GS_SET_TEX0(lpDrawEnv->frame1.FBP * 32, 8, PSMCT24, 9, 9, 1, 0);
        *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
        *((unsigned long *)lpCurDMA)++ = 0;
        *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
        if (GameSt.Brightness > 0)
            *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 2, 2, 1, GameSt.Brightness);
        else
            *((unsigned long *)lpCurDMA)++ = GS_ALPHA(2, 0, 2, 1, (GameSt.Brightness < 0) ? -GameSt.Brightness : GameSt.Brightness);
        *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
        *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
        *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;



        for (i = 0; i < 8; i++) {
            *lpCurDMA++ = 1;
            *lpCurDMA++ = 0x10000000;
            *lpCurDMA++ = 14;
            *lpCurDMA++ = 0;

            *((unsigned long *)lpCurDMA)++ = SCISSOR(i * 64, i * 64 + 63, 0, 447);
            *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;

            *lpCurDMA++ = 2;
            *lpCurDMA++ = GIF_REGLIST(2);
            *lpCurDMA++ = 0x43;
            *lpCurDMA++ = 0;

            *((unsigned long *)lpCurDMA)++ = 0;
            *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
            *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 449);
            *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);
        }


        *lpCurDMA++ = 1;
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->scissor1;
        *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;






























































        lpMdlPacketMem = lpCurDMA;
    }
}







static void CopyFrameBuffer(void)
{
    static unsigned int DMABuf[32];

    unsigned int *lpCurDMA = DMABuf;



    sceGsDrawEnv *lpDrawEnv =
        (lpDrawMng->dbBufID == 1) ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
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
    *((unsigned long *)lpCurDMA)++ = GS_SET_BITBLTBUF(lpDrawEnv->frame1.FBP * 32, 8, PSMCT24, BUF_BP, 8, PSMCT24);
    *((unsigned long *)lpCurDMA)++ = GS_BITBLTBUF;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TRXPOS;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TRXREG(512, 448);
    *((unsigned long *)lpCurDMA)++ = GS_TRXREG;
    *((unsigned long *)lpCurDMA)++ = 2;
    *((unsigned long *)lpCurDMA)++ = GS_TRXDIR;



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






static void ClearFrameBuffer(void)
{
    static unsigned int DMABuf[32];
    unsigned int *lpCurDMA = DMABuf;





    *lpCurDMA++ = DMA_CNT(5);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(5);

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_PRIM(1, 0x6);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(0, 0, 0, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(1);
    *lpCurDMA++ = 4;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);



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





/* The copy of the frame, drawn over the frame at another size. */
static void ScaleFrameBuffer(int Width, int Height, int Offset, unsigned char Alpha)
{
    static unsigned int DMABuf[48];
    unsigned int *lpCurDMA = DMABuf;





    *lpCurDMA++ = DMA_CNT(10);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(10);

    *lpCurDMA++ = 6;
    *lpCurDMA++ = GIF_PRIM(1, 0x156);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(BUF_BP, 8, PSMCT24, 9, 9, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, Alpha);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x43;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - Width / 2) * 16, (Offset + 2048 - Height / 2) * 16, 0xFFFFFFFF);
    *((unsigned long *)lpCurDMA)++ = GS_SET_UV(512, 449);
    *((unsigned long *)lpCurDMA)++ =
        GS_SET_XYZ((2048 + Width / 2) * 16, (Offset + 2048 + Height / 2) * 16, 0xFFFFFFFF);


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

/* Two random 4-bit pixels a byte. Derived name. */
static void MakeNoiseImage(void)
{
    unsigned char *lpImage = NoiseImageTex;
    int i;

    for (i = 0; i < 512; i++) {
        *lpImage++ = ((rand() & 0xF) << 4) | (rand() & 0xF);
    }
}

/* The noise, and sixteen grays to draw it with. Derived name. */
static void InitNoiseImage(void)
{
    unsigned char *lpImage = NoiseImageTex;
    unsigned short *lpClut = (unsigned short *)NoiseImageClut;
    int i;

    for (i = 0; i < 512; i++) {
        *lpImage++ = ((rand() & 0xF) << 4) | (rand() & 0xF);
    }

    for (i = 0; i < 16; i++) {
        *lpClut++ = (i << 10) | (i << 5) | i;
    }
}






























static void DrawNoiseEffect(unsigned char Alpha)
{
    static unsigned int DMABuf[128];
    unsigned int *lpCurDMA = DMABuf;





    lpCurDMA = LoadImage(BUF_BP, 1, PSMT4, 0, 0, 32, 32, NoiseImageTex, 512, lpCurDMA);
    lpCurDMA = LoadImage(BUF_BP + 2, 1, PSMCT16, 0, 0, 8, 2, NoiseImageClut, 32, lpCurDMA);

    *lpCurDMA++ = DMA_CNT(10);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(10);

    *lpCurDMA++ = 6;
    *lpCurDMA++ = GIF_PRIM(1, 0x56);
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0_CLUT(BUF_BP, 1, PSMT4, 5, 5, 1, 0, BUF_BP + 2, PSMCT16, 0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 2, 1, Alpha);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_REGLIST(2);
    *lpCurDMA++ = 0x42;
    *lpCurDMA++ = 0;

    *((float *)lpCurDMA)++ = 0.0f;
    *((float *)lpCurDMA)++ = 0.0f;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 - 256) * 16, (2048 - 224) * 16, 0xFFFFFFFF);
    *((float *)lpCurDMA)++ = 10.0f;
    *((float *)lpCurDMA)++ = 7.0f;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYZ((2048 + 256) * 16, (2048 + 224) * 16, 0xFFFFFFFF);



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






















































void InitTVEffect(void)
{






    TVEffectMng.WaitCounter = 0;
    TVEffectMng.AlreadyOn = 0;

    TVSwitch.Use = 0;
    TVNoise.Use = 0;
    TVFlash.Use = 0;
    InitNoiseImage();
}





/* Once the player has left the game paused for three minutes, one of the three effects starts. */
void CheckTVEffect(void)
{














    if (TVEffectMng.AlreadyOn == 0) {


        if (GameSt.Pause == 1 || GameSt.GameMode == GAME_MODE_MENU) {
            TVEffectMng.WaitCounter++;
        }
        else {
            if (TVEffectMng.WaitCounter >= 10800 && rand() % 10 == 0) {
                switch (rand() % 3) {
                case 0: SetTVSwitch(); break;
                case 1: SetTVNoise(); break;
                case 2: SetTVFlash();
                    break; }
                TVEffectMng.AlreadyOn = 1;
            }
            TVEffectMng.WaitCounter = 0; }
    }

}

/* The picture shrinks to nothing and comes back, as when a set is switched off. Derived name. */
static void SetTVSwitch(void)
{
    TVSwitch.Use = 1;
    TVSwitch.Mode = 0;
    TVSwitch.Width = 512;
    TVSwitch.Height = 448;
    TVSwitch.Alpha = 128;
    SND_Play2D(27, 100, 0);
}

static void SetTVNoise(void) /* derived name */
{
    TVNoise.Use = 1;
    TVNoise.Mode = 0;
    TVNoise.Alpha = 0;
    TVNoise.VoiceHdl = SND_Play2D(29, 100, 0);
}

static void SetTVFlash(void) /* derived name */
{
    TVFlash.Use = 1;
    TVFlash.Alpha = 120;
    TVFlash.TexNo = 5;
    TVFlash.Counter = rand() % 5;
    TVFlash.ShiftX = rand() % 10;
    TVFlash.ShiftY = rand() % 10;
    SND_Play2D(28, 100, 0);
    PadSetVib(0, 10.0f, 100.0f, 0, 1, 0);
}




















void DrawTVEffect(void)
{



    if (TVFlash.Use) {
        TEX_MNG *lpTexMng;
        SPRITE SpriteData;



        lpTexMng = GetTexMngByName(NULL, "fe_no.tm2");

        if (lpTexMng) {

            sceVu0IVECTOR col = {128, 128, 128, 96};

            col[3] = TVFlash.Alpha;

            SetSprite(&SpriteData, -256 - TVFlash.ShiftX, -224 - TVFlash.ShiftY, 522, 458, col, lpTexMng->id, 1);
            SpriteData.st[2][1] = 0.875f;
            MakeAndKickSpritePacket(&SpriteData);
        }

        if (TVFlash.Counter)
            TVFlash.Counter--;
        else {
            TVFlash.Counter = rand() % 5;
            TVFlash.ShiftX = rand() % 10;
            TVFlash.ShiftY = rand() % 10;
        }

        if (TVFlash.Alpha > 2)
            TVFlash.Alpha -= 2;
        else
            TVFlash.Use = 0;
    }

    if (TVNoise.Use) {


        switch (TVNoise.Mode) {
        case 0:
            if (TVNoise.Alpha < 100)
                TVNoise.Alpha += 10;
            else {
                TVNoise.Mode++;
                TVNoise.Counter = rand() % 30;
            }
            break;
        case 1:
            if (TVNoise.Counter)
                TVNoise.Counter--;
            else
                TVNoise.Mode++;
            break;
        case 2:
            if (TVNoise.Alpha > 10)
                TVNoise.Alpha -= 10;
            else {
                TVNoise.Use = 0;
                SND_Stop(TVNoise.VoiceHdl);
            }
            break;
        }

        if (TVNoise.Use) {
            MakeNoiseImage();
            DrawNoiseEffect(TVNoise.Alpha);
        }
    }

    if (TVSwitch.Use) {
        switch (TVSwitch.Mode) {
        case 0:
            if (TVSwitch.Height > 40)
                TVSwitch.Height -= 40;
            else if (TVSwitch.Width > 40)
                TVSwitch.Width -= 40;
            else {
                TVSwitch.Counter = rand() % 60;
                TVSwitch.Mode++;
            }
            break;
        case 1:
            TVSwitch.Height = 0;
            TVSwitch.Width = 0;
            if (TVSwitch.Counter)
                TVSwitch.Counter--;

            else {
                TVSwitch.Width = 412;
                TVSwitch.Height = 348;
                TVSwitch.Alpha = 0;
                TVSwitch.Mode++;
            }
            break;
        case 2:
            if (TVSwitch.Width < 508)
                TVSwitch.Width += 4;
            else
                TVSwitch.Width = 512;
            if (TVSwitch.Height < 444)
                TVSwitch.Height += 4;
            else
                TVSwitch.Height = 448;
            if (TVSwitch.Alpha < 124)
                TVSwitch.Alpha += 4;
            else {
                TVSwitch.Mode++;
                TVSwitch.Counter = 8;
            }
            break;
        case 3:
            if (TVSwitch.Counter)
                TVSwitch.Counter--;
            else
                TVSwitch.Use = 0;
            break;
        }

        if (TVSwitch.Use) {
            CopyFrameBuffer();
            ClearFrameBuffer();
            if (TVSwitch.Mode != 3)
                ScaleFrameBuffer(TVSwitch.Width, TVSwitch.Height, 0, TVSwitch.Alpha);
            else
                ScaleFrameBuffer(TVSwitch.Width, TVSwitch.Height, -10, TVSwitch.Alpha);
            if (TVSwitch.Mode >= 2) {
                ScaleFrameBuffer(TVSwitch.Width, TVSwitch.Height / 2, 100, TVSwitch.Alpha / 2);
                ScaleFrameBuffer(TVSwitch.Width, TVSwitch.Height / 4, -50, TVSwitch.Alpha / 4);
            }
        }
    }
}
