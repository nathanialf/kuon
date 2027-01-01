#include "Draw.h"
#include "Anim.h"
#include "Camera.h"
#include "Debug.h"
#include "Drama.h"
#include "Hmd.h"
#include "Main.h"
#include "MathUtil.h"
#include "Memory.h"
#include "My.h"
#include "Packet.h"
#include "PointLight.h"
#include "Riddle.h"
#include "Shadow.h"
#include "TexEffect.h"
#include "Vram.h"
#include "Vu1.h"
#include "fslibvu0.h"
#include "sfx/SfxModel.h"
#include "sce/eekernel.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/string.h"
#define SCREEN_W 512 /* derived name */
#define SCREEN_H 448 /* derived name */
/* The planes of the view and the depths they give, of a 24 bit and of a 16 bit buffer. */
#define VIEW_NEAR 0.05f       /* derived name */
#define VIEW_FAR 100.0f       /* derived name */
#define VIEW_ZMAX 16776960.0f /* derived name */
#define VIEW_ZMAX16 65535.0f  /* derived name */
/* The depth of a distance is VIEW_Z_ADD / distance - VIEW_Z_MUL. Derived names. */
#define VIEW_Z_MUL(zmax) ((-(zmax) * VIEW_NEAR) / (-VIEW_NEAR + VIEW_FAR))
#define VIEW_Z_ADD(zmax) ((VIEW_FAR * VIEW_NEAR * (zmax)) / (-VIEW_NEAR + VIEW_FAR))
#define FOG_MAX 4080.0f /* derived name */
/* A quadword as a record, so that a vector is copied by one assignment. */
typedef struct {
    u_long128 q;
} QUADWORD; /* derived name */
#define SET_VECTOR(dst, x, y, z, w) /* derived name */                                             \
    *(QUADWORD *)(dst) = *(QUADWORD *)(sceVu0FVECTOR)                                              \
    {                                                                                              \
        x, y, z, w                                                                                 \
    }
#define GS_SET_CLAMP(wms, wmt) ((wms) | ((wmt) << 2)) /* derived name */

/* TexScroll of an object: from 200 on it scrolls an environment map; 100 is the scroll of an
   effect. */
#define TEXSCROLL_ENV 200 /* derived name */
#define TEXSCROLL_SFX 100 /* derived name */
DRAWMNG DrawMngSt;
/* The link removed RegsData and RegsNum: their names, their types and that RegsNum had an initialiser are
   .debug's, its value is in no image (docs/FINISHING.md, F19). */
struct {
    unsigned long data;
    unsigned int regs;
} RegsData[16];
DRAWMNG *lpDrawMng = &DrawMngSt;
static unsigned int RegsNum = 0;
sceVu0FMATRIX sgLightMat;
sceVu0FMATRIX sgColorMat;
static float SinTable[64];
static void DrawVmdModel(struct _mdlmng *lpMdlMng);
static unsigned int *DrawVmdObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                   struct _mdlmng *lpMdlMng, u_long128 *lpMatDMA);
static unsigned int *DrawVmdMorphObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                        struct _mdlmng *lpMdlMng, u_long128 *lpMatDMA);
static unsigned int *SetPointLightPacket(unsigned int *lpCurDMA, VMDHEAD *lpVmdHead,
                                         sceVu0FMATRIX *lpObjMat);
static unsigned int *SetTexScrollPacket(unsigned int *lpCurDMA, unsigned char TexScrollID,
                                        float GeomScale);
static unsigned int *SetTexScrollSfxPacket(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng);
static float GetScreenDist(float fov);


void DrawInit(void)
{ int i;
    memset(lpDrawMng, 0, sizeof(DRAWMNG));


    sceGsResetPath();
#ifdef VERSION_PAL
    sceGsResetGraph(0, 1, 3, 0);
#else
    sceGsResetGraph(0, 1, 2, 0);
#endif


    InitVramMng(SCREEN_W, SCREEN_H, PSMCT24, PSMZ24);


    lpDrawMng->DMATag = 0x70000000;
    lpDrawMng->sprBuf[0] = (unsigned int *)0x70001C00;
    lpDrawMng->sprBuf[1] = (unsigned int *)0x70002E00;


    lpDrawMng->ProjectionType = 0;
    lpDrawMng->fov = 45.0f * 0.01745f;
    DrawSetViewScreenClipMatrix(lpDrawMng->vsMat, lpDrawMng->lcMat, lpDrawMng->csMat,
                                lpDrawMng->fov, 0.8f, 1.0f, 2048.0f, 2048.0f, 0.0f, VIEW_ZMAX,
                                VIEW_NEAR, VIEW_FAR, 2047.0f, 2047.0f);













    lpDrawMng->dbBufID = 0;
    lpDrawMng->sprBufID = 0;
    lpDrawMng->ctxt = 0;
    lpDrawMng->TotalPolyNum = 0;


    SyncDCache(lpDrawMng, lpDrawMng + 1);
    SyncDCache(MdlMng, &MdlMng[MDLMNG_MAX]);



    SetFog(10.0f, 30.0f, (int[4]){0, 0, 0, 0});


    InitShadowMatrix();





    for (i = 0; i < 32; i++) {
        SinTable[i] = sinf(PI * i / 32.0f);
        SinTable[i + 32] = -SinTable[i];
    }

}






void ResetDraw(void)
{
    InitVramMng(SCREEN_W, SCREEN_H, PSMCT24, PSMZ24);
}






void DrawSetViewScreenClipMatrix(sceVu0FMATRIX m, sceVu0FMATRIX mc, sceVu0FMATRIX mcs, float fov,
                                 float ax, float ay, float cx, float cy, float zmin, float zmax,
                                 float nearz, float farz, float clipx, float clipy)
{
    sceVu0FMATRIX mt;
    float az, cz, gsx, gsy;
    float dist = GetScreenDist(fov);
    gsx = nearz * clipx / dist;
    gsy = nearz * clipy / dist;

    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

    if (lpDrawMng->ProjectionType == 0) {




        sceVu0UnitMatrix(m);
        m[0][0] = dist;
        m[1][1] = dist;
        m[2][2] = 0.0f;
        m[3][3] = 0.0f;
        m[3][2] = 1.0f;
        m[2][3] = 1.0f;





        sceVu0UnitMatrix(mt);
        mt[0][0] = ax;
        mt[1][1] = ay;
        mt[2][2] = az;
        mt[3][0] = cx;
        mt[3][1] = cy;
        mt[3][2] = cz;
        sceVu0MulMatrix(m, mt, m);
    }

    else {
        sceVu0UnitMatrix(m);
        m[0][0] = ax;
        m[1][1] = -ay;
        m[2][2] = (zmax - zmin) / (farz - nearz);
        m[3][3] = -1.0f;
        m[3][0] = -cx;
        m[3][1] = -cy;
        m[3][2] = cz;
    }





    sceVu0UnitMatrix(mc);
    mc[0][0] = 2.0f * nearz / (gsx + gsx);
    mc[1][1] = 2.0f * nearz / (gsy + gsy);
    mc[2][2] = (farz + nearz) / (farz - nearz);
    mc[3][2] = -2.0f * (farz * nearz) / (farz - nearz);
    mc[2][3] = 1.0f;
    mc[3][3] = 0.0f;





    sceVu0UnitMatrix(mcs);
    mcs[0][0] = gsx * (dist * ax) / nearz;
    mcs[1][1] = gsy * (dist * ay) / nearz;
    mcs[2][2] = (-zmax + zmin) / 2.0f;
    mcs[3][2] = (zmax + zmin) / 2.0f;
    mcs[3][0] = cx;
    mcs[3][1] = cy;
    mcs[3][3] = 1.0f;
}






void DrawSetViewRange(void)
{
    DrawSetViewScreenClipMatrix(lpDrawMng->vsMat, lpDrawMng->lcMat, lpDrawMng->csMat,
                                lpDrawMng->fov, 0.8f, 1.0f, 2048.0f, 2048.0f, 0.0f, VIEW_ZMAX,
                                VIEW_NEAR, VIEW_FAR, 2047.0f, 2047.0f);











}






void DrawSetViewRange16(void)
{
    DrawSetViewScreenClipMatrix(lpDrawMng->vsMat, lpDrawMng->lcMat, lpDrawMng->csMat,
                                lpDrawMng->fov, 0.4f, 0.5f, 2048.0f, 2048.0f, 0.0f, VIEW_ZMAX16,
                                VIEW_NEAR, VIEW_FAR, 2047.0f, 2047.0f);











}

/* The scale of the screen for an angle of view; the image calls atanf, not tanf.  Never emitted:
   expanded in DrawSetViewScreenClipMatrix.  Derived name. */
static float GetScreenDist(float fov)
{
    return 320.0f / atanf(fov / 2.0f);
}










void InitLightMat(void)
{
    if (GameSt.GameMode == GAME_MODE_MINIGAME) {
        sceVu0CopyVector(sgLightMat[0], (sceVu0FVECTOR){0.1f, -0.2f, -0.1f, 1.0f});
        sceVu0CopyVector(sgLightMat[1], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 0.0f});
        sceVu0CopyVector(sgLightMat[2], (sceVu0FVECTOR){1.0f, 2.0f, 1.0f, 1.0f});
        sceVu0CopyVector(sgLightMat[3], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
        sceVu0CopyVector(sgColorMat[0], (sceVu0FVECTOR){0.3f, 0.3f, 0.3f, 1.0f});
        sceVu0CopyVector(sgColorMat[1], (sceVu0FVECTOR){0.3f, 0.3f, 0.3f, 1.0f});
        sceVu0CopyVector(sgColorMat[2], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
        sceVu0CopyVector(sgColorMat[3], (sceVu0FVECTOR){0.3f, 0.3f, 0.3f, 1.0f});
    }
    else {
        sceVu0CopyVector(sgLightMat[0], (sceVu0FVECTOR){0.5f, -0.5f, -1.5f, 0.0f});
        sceVu0CopyVector(sgLightMat[1], (sceVu0FVECTOR){1.5f, -0.5f, 0.5f, 0.0f});
        sceVu0CopyVector(sgLightMat[2], (sceVu0FVECTOR){-1.5f, -0.5f, 0.5f, 0.0f});
        sceVu0CopyVector(sgLightMat[3], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});






        sceVu0CopyVector(sgColorMat[0], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
        sceVu0CopyVector(sgColorMat[1], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
        sceVu0CopyVector(sgColorMat[2], (sceVu0FVECTOR){0.0f, 0.0f, 0.0f, 1.0f});
        sceVu0CopyVector(sgColorMat[3], (sceVu0FVECTOR){0.2f, 0.2f, 0.25f, 1.0f});
    }

}

/* The fog of a view, for a 24 bit and for a 16 bit buffer. Derived names. */
#define SET_FOG_PARAM(param, zmax, fnear, ffar)                                                    \
    (param)[0] = FOG_MAX / (VIEW_Z_MUL(zmax) * ((fnear) - (ffar)));                                \
    (param)[1] = VIEW_Z_ADD(zmax) + VIEW_Z_MUL(zmax) * (ffar);                                     \
    (param)[2] = 0.0f;                                                                             \
    (param)[3] = FOG_MAX;
#define SET_FOG(fnear, ffar)                                                                       \
    {SET_FOG_PARAM(lpDrawMng->FogParam, VIEW_ZMAX, fnear, ffar)                                    \
         SET_FOG_PARAM(lpDrawMng->FogParam16, VIEW_ZMAX16, fnear, ffar)}






















void SetFog(float FogNear, float FogFar, int *FogColor)
{
    SET_FOG(FogNear, FogFar);
    DrawSetClearColor(FogColor);
}






void DrawCalcView(void)
{
    sceVu0FVECTOR wkfv;
    sceVu0FMATRIX wkfm;

    sceVu0UnitMatrix(wkfm);

    sceVu0CopyVector(lpDrawMng->camPosB, lpDrawMng->camPos);
    sceVu0CopyVector(lpDrawMng->camAngB, lpDrawMng->camAng);


    sceVu0RotMatrixY(wkfm, wkfm, -NORM_ANGLE(lpDrawMng->camAng[1]));
    sceVu0RotMatrixZ(wkfm, wkfm, -NORM_ANGLE(lpDrawMng->camAng[2]));
    sceVu0RotMatrixX(wkfm, wkfm, -NORM_ANGLE(lpDrawMng->camAng[0]));


    wkfv[0] = -lpDrawMng->camPos[0];
    wkfv[1] = -lpDrawMng->camPos[1];
    wkfv[2] = -lpDrawMng->camPos[2];
    wkfv[3] = lpDrawMng->camPos[3];
    sceVu0ApplyMatrix(wkfv, wkfm, wkfv);
    sceVu0TransMatrix(lpDrawMng->wvMat, wkfm, wkfv);


    sceVu0MulMatrix(lpDrawMng->wsMat, lpDrawMng->vsMat, lpDrawMng->wvMat);
    sceVu0MulMatrix(lpDrawMng->wcMat, lpDrawMng->lcMat, lpDrawMng->wvMat);
}







void DrawClearImage(void)
{
    sceGsLoadImage li;
    short tbp_1, tbp_2;
    unsigned int *white, *black, *wkp;
    int cnt;

    white = MemAlloc(8192);
    black = MemAlloc(8192);

    cnt = 2048;
    wkp = white;
    while (cnt--) *wkp++ = 0;

    cnt = 2048;
    wkp = black;
    while (cnt--) *wkp++ = 0;

    tbp_1 = 0;
    tbp_2 = 32;
    cnt = 256;
    while (cnt--) {
        sceGsSetDefLoadImage(&li, tbp_1, 1, PSMCT32, 0, 0, 64, 32);
        FlushCache(0);
        sceGsExecLoadImage(&li, white);
        tbp_1 += 64;
        sceGsSetDefLoadImage(&li, tbp_2, 1, PSMCT32, 0, 0, 64, 32);
        FlushCache(0);
        sceGsExecLoadImage(&li, black);
        tbp_2 += 64;
    }

    MemFree(white);
    MemFree(black);
}






void DrawSynch(void)
{


    lpDrawMng->oddeven = sceGsSyncV(0);

















    FlushCache(0);



    sceGsSwapDBuff(&lpDrawMng->dbBuf, lpDrawMng->dbBufID);





    lpDrawMng->dbBufID = !lpDrawMng->dbBufID;
}






void DrawSetClearColor(int *col)
{
    lpDrawMng->dbBuf.clear0.rgbaq.R = col[0];
    lpDrawMng->dbBuf.clear0.rgbaq.G = col[1];
    lpDrawMng->dbBuf.clear0.rgbaq.B = col[2];
    lpDrawMng->dbBuf.clear0.rgbaq.A = col[3];

    lpDrawMng->dbBuf.clear1.rgbaq.R = col[0];
    lpDrawMng->dbBuf.clear1.rgbaq.G = col[1];
    lpDrawMng->dbBuf.clear1.rgbaq.B = col[2];
    lpDrawMng->dbBuf.clear1.rgbaq.A = col[3];
}



































































void UpdateWorldMatrixNoAnim(struct _mdlmng *lpMdlMng, sceVu0FMATRIX ParentMat)
{
    unsigned int i;
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj = lpVmdHead->lpObject;

    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        if (lpVmdObj->ParentObjectId >= 0) {
            sceVu0MulMatrix(lpMdlMng->lpObjMat[i], lpMdlMng->lpObjMat[lpVmdObj->ParentObjectId],
                            lpMdlMng->lpLocalMat[i]);
        }
        else {
            sceVu0MulMatrix(lpMdlMng->lpObjMat[i], ParentMat, lpMdlMng->lpLocalMat[i]);
        }
    }
}





void UpdateWorldMatrixWithAnim(struct _mdlmng *lpMdlMng, void *lpAnimCtrlSt,
                               sceVu0FMATRIX ParentMat)
{
    struct _animCtrl *lpAnimCtrl = lpAnimCtrlSt;



    if (lpAnimCtrl->ClothJoint == 2)
        return;

    if (!(lpAnimCtrl->Flag & ANIM_FLAG_NO_WORLD))
        sceVu0MulMatrix(lpMdlMng->lpObjMat[lpAnimCtrl->ObjId], ParentMat, lpAnimCtrl->LocalMat);


    if (lpAnimCtrl->lpChild) {
        UpdateWorldMatrixWithAnim(lpMdlMng, lpAnimCtrl->lpChild,
                                  lpMdlMng->lpObjMat[lpAnimCtrl->ObjId]);
    }
    if (lpAnimCtrl->lpSibling) {
        UpdateWorldMatrixWithAnim(lpMdlMng, lpAnimCtrl->lpSibling, ParentMat);
    }
}






void DrawModel(struct _mdlmng *lpMdlMng)
{










    if (lpDrawMng->DrawHitModel && lpMdlMng->lpMdlData->lpHmdHead) {
        DrawHmdModel(lpMdlMng, lpDrawMng->DrawHitModel);
    }































    else {
        DrawVmdModel(lpMdlMng);
    }






















}






static void DrawVmdModel(struct _mdlmng *lpMdlMng)
{

    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj;
    unsigned int *lpCurDMA;
    u_long128 *lpMatDMA;
    sceVu0FVECTOR BkCol;



    if (!lpMdlMng->bUse) return;
    if ((lpDrawMng->DrawFlag & DRAWFLAG_MIRROR) && !lpVmdHead->lpHeadParam->Mirror) return;
    if ((lpDrawMng->DrawFlag & DRAWFLAG_MIRROR) && lpMdlMng->flags.inhibit_mirror_sfx == 1) return;

    lpCurDMA = lpMdlPacketMem;



    lpCurDMA = SetCameraPacket(lpCurDMA);



    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 0);
    if (!(lpDrawMng->DrawFlag & DRAWFLAG_16))
        sceVu0CopyVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpDrawMng->FogParam);
    else
        sceVu0CopyVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpDrawMng->FogParam16);


    *lpCurDMA++ = DMA_CNT(2);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(2);


    *lpCurDMA++ = GIF_EOP(1);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;
    *((unsigned long *)lpCurDMA)++ = (unsigned long)lpDrawMng->dbBuf.clear0.rgbaq.R |
                                     ((unsigned long)lpDrawMng->dbBuf.clear0.rgbaq.G << 8) |
                                     ((unsigned long)lpDrawMng->dbBuf.clear0.rgbaq.B << 16);
    *((unsigned long *)lpCurDMA)++ = GS_FOGCOL;














    if (lpMdlMng->lpMdlData->TexInVmd) {




        if (lpMdlMng->lpShiftTexPacket) {

            *lpCurDMA++ = DMA_CALL(0);
            *lpCurDMA++ = (unsigned int)lpMdlMng->lpShiftTexPacket;
            *lpCurDMA++ = 0;
            *lpCurDMA++ = 0;
        }

        else {
            *lpCurDMA++ = DMA_CALL(0);
            *lpCurDMA++ = (unsigned int)lpMdlMng->lpMdlData->lpTexPacket;
            *lpCurDMA++ = 0;
            *lpCurDMA++ = 0;

            if (CheckCrackWall(lpMdlMng)) {
                lpCurDMA = MakeCrackWall(lpCurDMA);
            }
        }
    }



    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)lpMdlMng->lpMdlData->lpPacket;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    if (!(lpDrawMng->DrawFlag & DRAWFLAG_16)) {


        *lpCurDMA++ = DMA_CNT(3);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECT(3);


        *lpCurDMA++ = GIF_EOP(2);
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = lpMdlMng->DrawRegs.TEST;
        *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
        *lpCurDMA++ = *(unsigned int *)&lpDrawMng->dbBuf.draw0.zbuf1;
        *lpCurDMA++ = lpMdlMng->DrawRegs.ZMSK;
        *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    }


    else {
        *lpCurDMA++ = DMA_CNT(2);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECT(2);


        *lpCurDMA++ = GIF_EOP(1);
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = lpMdlMng->DrawRegs.TEST;
        *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    }





    lpMatDMA = (u_long128 *)(lpCurDMA + 4);
    lpCurDMA = SetMatrixPacket(lpCurDMA, lpVmdHead, lpMdlMng);




    if (!lpVmdHead->lpHeadParam->PointLight) {
        if (!lpMdlMng->bUseMdlLight) {
            POINTLIGHTMNG **lpPointLightMng;
            float Rate;
            struct _mdlmng *lpLightTarget = lpMdlMng;


            if (lpMdlMng->lpMdlData->MdlType == MDLTYPE_WEP) lpLightTarget = &MdlMng[MDLMNG_MY];

            CheckPointLightValid(lpLightTarget, NULL, 0);
            lpPointLightMng = GetPointLightMng();

            sgLightMat[2][0] = lpPointLightMng[0]->Pos[0] - lpLightTarget->Pos[0];
            sgLightMat[2][1] = lpPointLightMng[0]->Pos[1] -
                               (lpLightTarget->Pos[1] - 0.5f * lpLightTarget->HitHigh);
            sgLightMat[2][2] = lpPointLightMng[0]->Pos[2] - lpLightTarget->Pos[2];










            Rate = lpPointLightMng[0]->Radius * lpPointLightMng[0]->Radius /
                   (sgLightMat[2][0] * sgLightMat[2][0] + sgLightMat[2][1] * sgLightMat[2][1] +
                    sgLightMat[2][2] * sgLightMat[2][2]);

            Rate = Rate * Rate;
            if (Rate > 1.0f) Rate = 1.0f;

            sgColorMat[2][0] = lpPointLightMng[0]->Col[0] * Rate;
            sgColorMat[2][1] = lpPointLightMng[0]->Col[1] * Rate;
            sgColorMat[2][2] = lpPointLightMng[0]->Col[2] * Rate;

        }
        else {
            sceVu0CopyVector(sgLightMat[2], lpMdlMng->LightDir);
            sceVu0CopyVector(sgColorMat[2], lpMdlMng->LightCol);
        }
    }



    if (lpMdlMng->bUseMdlAmbient) {
        sceVu0CopyVector(BkCol, sgColorMat[3]);
        sceVu0CopyVector(sgColorMat[3], lpMdlMng->AmbientCol);
    }


    if (lpVmdHead->lpHeadParam->ParallelLight) {
        lpCurDMA =
            SetDirLightPacket(lpCurDMA, lpMdlMng->Scl[0], lpMdlMng->Alpha, lpVmdHead->lpHeadParam);
    }
    else {
        lpCurDMA = SetAmbientLightPacket(lpCurDMA, lpMdlMng->Alpha, lpVmdHead->lpHeadParam);
    }


    if (lpMdlMng->bUseMdlAmbient) {
        sceVu0CopyVector(sgColorMat[3], BkCol);
    }

























    lpVmdObj = lpVmdHead->lpObject;
    while (lpVmdObj) {
        if (lpVmdObj->GeomObjectId != -1)
            if (!(lpDrawMng->DrawFlag & DRAWFLAG_MIRROR) || lpVmdObj->lpObjParam->Mirror)

                if (CheckDrawMyWrist(lpMdlMng, lpVmdObj->ObjectId))


                    if (lpVmdObj->lpObjParam->MorphID)
                        lpCurDMA = DrawVmdMorphObject(lpCurDMA, lpVmdObj, lpMdlMng, lpMatDMA);

                    else
                        lpCurDMA = DrawVmdObject(lpCurDMA, lpVmdObj, lpMdlMng, lpMatDMA);
        lpVmdObj = (VMDOBJ *)lpVmdObj->lpObjReserve->lpObjSort; }














    if (!(lpDrawMng->DrawFlag & DRAWFLAG_16)) {


        *lpCurDMA++ = DMA_CNT(2);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_DIRECT(2);


        *lpCurDMA++ = GIF_EOP(1);
        *lpCurDMA++ = 0x10000000;
        *lpCurDMA++ = 14;
        *lpCurDMA++ = 0;

        *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawMng->dbBuf.draw0.zbuf1;
        *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    }

    lpMdlPacketMem = lpCurDMA;
}





static unsigned int *DrawVmdObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                   struct _mdlmng *lpMdlMng, u_long128 *lpMatDMA)
{
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    unsigned int j;
    unsigned int MatID;
    unsigned int bCalcPLightMdl = 0;


    if (lpVmdObj->lpObjParam->Scissor) {

        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCScissor;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCScissorTriangle;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;


        *lpCurDMA++ = DMA_CNT(0);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = VIF_BASE(304);
        *lpCurDMA++ = VIF_OFFSET(292);


        *lpCurDMA++ = DMA_CNT(4);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 904);
        sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, lpDrawMng->csMat);
    }



    if (lpVmdHead->lpHeadParam->PointLight) {
        bCalcPLightMdl = CheckPointLightValid(lpMdlMng, lpVmdObj, 0);


        if (bCalcPLightMdl) {




            lpCurDMA = SetPointLightPacket(lpCurDMA, lpVmdHead,
                                           (sceVu0FMATRIX *)&lpMatDMA[lpVmdObj->lpMatrixId[0] * 4]);

            if (lpVmdHead->lpHeadParam->PointLight == 2) {

                *lpCurDMA++ = DMA_CALL(0);
                *lpCurDMA++ = (unsigned int)Vu1ProgMCClipJointAmbiPLight;
                *lpCurDMA++ = 0;
                *lpCurDMA++ = 0;
            }
        }
    }



    if (lpVmdObj->lpObjParam->TexScroll) {
        unsigned int MicroCode = 0;

        if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCClipAmbi)) {
            if (bCalcPLightMdl) {

                if (lpVmdObj->lpObjParam->TexScroll >= TEXSCROLL_ENV)
                    MicroCode = (unsigned int)Vu1ProgMCEnvClipAmbiPLight;

                else
                    MicroCode = (unsigned int)Vu1ProgMCScrollClipAmbiPLight;
            }

            else {
                if (lpVmdObj->lpObjParam->TexScroll >= TEXSCROLL_ENV)
                    MicroCode = (unsigned int)Vu1ProgMCEnvClipAmbi;

                else
                    MicroCode = (unsigned int)Vu1ProgMCScrollClipAmbi;
            }
        }
        else if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCJointLight)) {
            MicroCode = (unsigned int)Vu1ProgMCScrollJointLight;
        }
        else if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCClipJointLight)) {
            MicroCode = (unsigned int)Vu1ProgMCScrollClipJointLight;
        }

        if (MicroCode) {

            *lpCurDMA++ = DMA_CALL(0);
            *lpCurDMA++ = MicroCode;
            *lpCurDMA++ = 0;
            *lpCurDMA++ = 0;

            if (lpVmdObj->lpObjParam->TexScroll != TEXSCROLL_SFX)
                lpCurDMA = SetTexScrollPacket(lpCurDMA, lpVmdObj->lpObjParam->TexScroll, lpVmdHead->GeomScale);
            else
                lpCurDMA = SetTexScrollSfxPacket(lpCurDMA, lpMdlMng);

            if (lpVmdObj->lpObjParam->TexScroll == 5) {

                *lpCurDMA++ = DMA_CNT(2);
                *lpCurDMA++ = 0;
                *lpCurDMA++ = 0;
                *lpCurDMA++ = VIF_DIRECT(2);


                *lpCurDMA++ = GIF_EOP(1);
                *lpCurDMA++ = 0x10000000;
                *lpCurDMA++ = 14;
                *lpCurDMA++ = 0;

                *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(0, 1);
                *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;
            }
        }
    }






    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 28);


    *lpCurDMA++ = lpVmdObj->MatrixNum;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    for (j = 0; j < lpVmdObj->MatrixNum; j++) {
        MatID = lpVmdObj->lpMatrixId[j];


        *lpCurDMA++ = DMA_REF(4);



        *lpCurDMA++ = (unsigned int)&lpMatDMA[MatID * 4];


        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 32 + j * 4);

    }









































    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    if (lpDrawMng->ProjectionType == 0) {










        if (bCalcPLightMdl && !lpVmdObj->lpObjParam->Scissor) {

            if (lpVmdHead->lpHeadParam->PointLight == 1)
                *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCClipAmbiPLight));

            else
                *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCClipJointAmbiPLight));

        }
        else {
            *lpCurDMA++ = VIF_MSCALF(lpVmdObj->lpObjReserve->MicroCodeAddr);
        }

    }

    else {
        *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCJointLight));
    }




    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)lpVmdObj->lpObjReserve->lpModelPacket;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;




    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(0);











    if (lpVmdObj->lpObjParam->Scissor) {

        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCBase;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCMulti;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;



        *lpCurDMA++ = DMA_CNT(0);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = VIF_BASE(304);
        *lpCurDMA++ = VIF_OFFSET(360);
    }


    if (lpVmdObj->lpObjParam->TexScroll) {
        unsigned int MicroCode = 0;

        if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCClipAmbi)) {
            if (bCalcPLightMdl) MicroCode = (unsigned int)Vu1ProgMCClipAmbiPLight;
            else MicroCode = (unsigned int)Vu1ProgMCClipAmbi;
        }
        else if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCJointLight)) {
            MicroCode = (unsigned int)Vu1ProgMCJointLight;
        }
        else if (lpVmdObj->lpObjReserve->MicroCodeAddr == GetMicroCodeMPG(Vu1ProgMCClipJointLight)) {
            MicroCode = (unsigned int)Vu1ProgMCClipJointLight;
        }

        if (MicroCode) {

            *lpCurDMA++ = DMA_CALL(0);
            *lpCurDMA++ = MicroCode;
            *lpCurDMA++ = 0;
            *lpCurDMA++ = 0;

            if (lpVmdObj->lpObjParam->TexScroll == 5) {

                *lpCurDMA++ = DMA_CNT(2);
                *lpCurDMA++ = 0;
                *lpCurDMA++ = 0;
                *lpCurDMA++ = VIF_DIRECT(2);


                *lpCurDMA++ = GIF_EOP(1);
                *lpCurDMA++ = 0x10000000;
                *lpCurDMA++ = 14;
                *lpCurDMA++ = 0;

                *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(0, 0);
                *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;
            }
        }
    }

    if (bCalcPLightMdl && lpVmdHead->lpHeadParam->PointLight == 2) {

        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCShadowMake;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = DMA_CALL(0);
        *lpCurDMA++ = (unsigned int)Vu1ProgMCShadowDraw;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }

    return lpCurDMA;
}






static unsigned int *DrawVmdMorphObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                        struct _mdlmng *lpMdlMng, u_long128 *lpMatDMA)
{
    unsigned int j;
    unsigned int MatID;

    float *MorphRate = lpMdlMng->lpMdlData->aMorphRate;


    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)Vu1ProgMCMorphClipJointLight;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;


    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = VIF_BASE(240);
    *lpCurDMA++ = VIF_OFFSET(392);


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 1022);

    *((float *)lpCurDMA)++ = MorphRate[0];
    *((float *)lpCurDMA)++ = MorphRate[1];
    *((float *)lpCurDMA)++ = MorphRate[2];
    *lpCurDMA++ = 0;


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 28);


    *lpCurDMA++ = lpVmdObj->MatrixNum;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    for (j = 0; j < lpVmdObj->MatrixNum; j++) {
        MatID = lpVmdObj->lpMatrixId[j];


        *lpCurDMA++ = DMA_REF(4);



        *lpCurDMA++ = (unsigned int)&lpMatDMA[MatID * 4];


        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 32 + j * 4);

    }



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCMorphClipJointLight));




    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)lpVmdObj->lpObjReserve->lpMorphPacket;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(0);


    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)Vu1ProgMCClipJointLight;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = VIF_BASE(304);
    *lpCurDMA++ = VIF_OFFSET(360);

    return lpCurDMA;
}

























































































unsigned int *SetCameraPacket(unsigned int *lpCurDMA)
{

    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 8);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, lpDrawMng->wcMat);












    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 4);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, lpDrawMng->wsMat);

    return lpCurDMA;
}







































unsigned int *SetDirLightPacket(unsigned int *lpCurDMA, float ModelScale, float ModelAlpha,
                                void *lpParam)
{
    sceVu0FMATRIX LightMat;
    float LightScale = 1.0f / ModelScale;
    sceVu0FVECTOR SpecHalfVec;
    sceVu0FVECTOR ViewVec = {0.0f, 0.0f, -1.0f, 0.0f};
    sceVu0FMATRIX wkfm;
    VMDHEADPARAM *lpVmdHeadParam = lpParam;

    sceVu0Normalize(LightMat[0], sgLightMat[0]);
    sceVu0Normalize(LightMat[1], sgLightMat[1]);
    sceVu0Normalize(LightMat[2], sgLightMat[2]);


    if (lpVmdHeadParam && lpVmdHeadParam->Specular) {
        sceVu0UnitMatrix(wkfm);
        sceVu0RotMatrixY(wkfm, wkfm, lpDrawMng->camAng[1]);
        sceVu0RotMatrixZ(wkfm, wkfm, lpDrawMng->camAng[2]);
        sceVu0RotMatrixX(wkfm, wkfm, lpDrawMng->camAng[0]);
        sceVu0ApplyMatrix(ViewVec, wkfm, ViewVec);
        sceVu0InterVector(SpecHalfVec, ViewVec, LightMat[0], 0.5f);
        sceVu0Normalize(LightMat[3], SpecHalfVec);
    }


    fsvu0_ScaleVector(LightMat[0], LightMat[0], LightScale);
    fsvu0_ScaleVector(LightMat[1], LightMat[1], LightScale);
    fsvu0_ScaleVector(LightMat[2], LightMat[2], LightScale);
    fsvu0_ScaleVector(LightMat[3], LightMat[3], LightScale);

    sceVu0TransposeMatrix(LightMat, LightMat);

    sgColorMat[3][3] = ModelAlpha;


    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 16);

    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, sgColorMat);


    if (lpVmdHeadParam && lpVmdHeadParam->AmbientID) {

        sceVu0CopyVectorXYZ((float *)(lpCurDMA - 4),
                            lpDebugParam->AmbientColor[lpVmdHeadParam->AmbientID]);
    }

    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 12);

    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, LightMat);

    return lpCurDMA;
}






unsigned int *SetAmbientLightPacket(unsigned int *lpCurDMA, float ModelAlpha, void *lpParam)
{
    VMDHEADPARAM *lpVmdHeadParam = lpParam;

    sgColorMat[3][3] = ModelAlpha;


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 19);

    sceVu0CopyVector(*((sceVu0FVECTOR *)lpCurDMA)++, sgColorMat[3]);



    if (lpVmdHeadParam && lpVmdHeadParam->AmbientID) {

        sceVu0CopyVectorXYZ((float *)(lpCurDMA - 4), lpDebugParam->AmbientColor[lpVmdHeadParam->AmbientID]);
    }

    {
        sceVu0FVECTOR *lpAmbientDMA = (sceVu0FVECTOR *)(lpCurDMA - 4);


        (*lpAmbientDMA)[0] *= 1.5f;
        (*lpAmbientDMA)[1] *= 1.5f;
        (*lpAmbientDMA)[2] *= 1.5f;
        if ((*lpAmbientDMA)[0] > 2.0f) (*lpAmbientDMA)[0] = 2.0f;
        if ((*lpAmbientDMA)[1] > 2.0f) (*lpAmbientDMA)[1] = 2.0f;
        if ((*lpAmbientDMA)[2] > 2.0f) (*lpAmbientDMA)[2] = 2.0f;
    }

    {
        sceVu0FVECTOR *lpAmbientDMA = (sceVu0FVECTOR *)(lpCurDMA - 4);

        (*lpAmbientDMA)[0] *= GameSt.AmbRate;
        (*lpAmbientDMA)[1] *= GameSt.AmbRate;
        (*lpAmbientDMA)[2] *= GameSt.AmbRate;
    }
    return lpCurDMA;
}





static unsigned int *SetPointLightPacket(unsigned int *lpCurDMA, VMDHEAD *lpVmdHead,
                                         sceVu0FMATRIX *lpObjMat)
{
    sceVu0FMATRIX InvObjMat;
    sceVu0FMATRIX LightMat;


    POINTLIGHTMNG **lpPointLightMng = GetPointLightMng();

    if (lpVmdHead->lpHeadParam->PointLight == 1) {
        sceVu0InversMatrix(InvObjMat, *lpObjMat);
        sceVu0ApplyMatrix(LightMat[0], InvObjMat, lpPointLightMng[0]->Pos);
        sceVu0ApplyMatrix(LightMat[1], InvObjMat, lpPointLightMng[1]->Pos);
        sceVu0ApplyMatrix(LightMat[2], InvObjMat, lpPointLightMng[2]->Pos);
        sceVu0ApplyMatrix(LightMat[3], InvObjMat, lpPointLightMng[3]->Pos);
        LightMat[0][3] = lpPointLightMng[0]->Radius;
        LightMat[1][3] = lpPointLightMng[1]->Radius;
        LightMat[2][3] = lpPointLightMng[2]->Radius;
        LightMat[3][3] = lpPointLightMng[3]->Radius;
        sceVu0ScaleVector(LightMat[0], LightMat[0], lpVmdHead->GeomScale);
        sceVu0ScaleVector(LightMat[1], LightMat[1], lpVmdHead->GeomScale);
        sceVu0ScaleVector(LightMat[2], LightMat[2], lpVmdHead->GeomScale);
        sceVu0ScaleVector(LightMat[3], LightMat[3], lpVmdHead->GeomScale);
    }
    else {
        sceVu0CopyVector(LightMat[0], lpPointLightMng[0]->Pos);



        LightMat[0][3] = lpPointLightMng[0]->Radius;



    }


    sceVu0TransposeMatrix(LightMat, LightMat);


    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 20);

    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, LightMat);

    if (lpVmdHead->lpHeadParam->PointLight == 1) {

        *lpCurDMA++ = DMA_CNT(4);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 24);

        sceVu0ScaleVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpPointLightMng[0]->Col, 4.0f);
        sceVu0ScaleVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpPointLightMng[1]->Col, 4.0f);
        sceVu0ScaleVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpPointLightMng[2]->Col, 4.0f);
        sceVu0ScaleVector(*((sceVu0FVECTOR *)lpCurDMA)++, lpPointLightMng[3]->Col, 4.0f);
    }

    else {
        *lpCurDMA++ = DMA_CNT(1);
        *lpCurDMA++ = 0;

        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 24);

        sceVu0CopyMatrix((sceVu0FVECTOR *)*((sceVu0FVECTOR *)lpCurDMA)++,
                         (sceVu0FVECTOR *)lpPointLightMng[0]->Col);
    }



    return lpCurDMA;
}





static unsigned int *SetTexScrollPacket(unsigned int *lpCurDMA, unsigned char TexScrollID,
                                        float GeomScale)
{
    TEX_SCROLL_MNG *lpTexScrollMng;
    int EnvTex = 0;
    int i;


    if (TexScrollID >= TEXSCROLL_ENV) {
        TexScrollID -= TEXSCROLL_ENV;
        EnvTex = 1;
    }


    lpTexScrollMng = GetTextureScroll(TexScrollID);

    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 1);


    if (EnvTex) {
        *((float *)lpCurDMA)++ = 1.0f / GeomScale / lpTexScrollMng->SinWavelength[1];
        *((float *)lpCurDMA)++ = 1.0f / GeomScale / lpTexScrollMng->SinWavelength[0];
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }


    else {
        *((float *)lpCurDMA)++ = lpTexScrollMng->st[0];
        *((float *)lpCurDMA)++ = lpTexScrollMng->st[1];
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }

    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 2);

    *((float *)lpCurDMA)++ = 64.0f / GeomScale * lpTexScrollMng->SinWavelength[0];
    *((float *)lpCurDMA)++ = 64.0f * lpTexScrollMng->SinPhase[0];
    *((float *)lpCurDMA)++ = 64.0f / GeomScale * lpTexScrollMng->SinWavelength[1];
    *((float *)lpCurDMA)++ = 64.0f * lpTexScrollMng->SinPhase[1];

    *lpCurDMA++ = DMA_CNT(64);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 64, 240);

    for (i = 0; i < 64; i++) {
        *((float *)lpCurDMA)++ = lpTexScrollMng->SinAmplitude[1] * SinTable[i];
        *((float *)lpCurDMA)++ = lpTexScrollMng->SinAmplitude[0] * SinTable[i];
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }

    return lpCurDMA;
}






static unsigned int *SetTexScrollSfxPacket(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng)
{
    int i;
    float s, t;

    SfxMdl_GetTexScroll_ByPtr(lpMdlMng, &s, &t);

    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 1);

    *((float *)lpCurDMA)++ = s;
    *((float *)lpCurDMA)++ = t;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 2);

    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = DMA_CNT(64);
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 64, 240);

    for (i = 0; i < 64; i++) {
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    }

    return lpCurDMA;
}






unsigned int *SetMatrixPacket(unsigned int *lpCurDMA, void *lpVmdHeadSt, struct _mdlmng *lpMdlMng)
{
    VMDHEAD *lpVmdHead = lpVmdHeadSt;
    unsigned int NextAddr = (unsigned int)(lpCurDMA + lpVmdHead->MatrixNum * 16 + 4);
    unsigned int i;


    *lpCurDMA++ = DMA_NEXT(0);
    *lpCurDMA++ = NextAddr;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    for (i = 0; i < lpVmdHead->ObjectNum; i++) {
        sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, lpMdlMng->lpObjMat[i]);
    }


    for (i = lpVmdHead->ObjectNum; i < lpVmdHead->MatrixNum; i++) {




        VMDMATRIX *lpVmdMat = &lpVmdHead->lpMatrix[i];

        if (!lpVmdMat->BlendInverse) {
            VMDOBJ *lpBlendObj = &lpVmdHead->lpObject[lpVmdMat->BlendMatrixId];
            sceVu0FMATRIX *lpWorldMat = &lpMdlMng->lpObjMat[lpVmdMat->MatrixId];
            struct _animCtrl *lpBlendCtrl = &((struct _animCtrl *)lpMdlMng->lpAnimCtrl)[lpVmdMat->BlendMatrixId]; sceVu0FMATRIX BlendLocalMat, BlendWorldMat;
            sceVu0FMATRIX OriginBlendLocalMat, OriginBlendWorldMat, OriginBlendWorldMatI;
            sceVu0FMATRIX BlendMat;
            sceVu0FVECTOR BlendPos = {0.0f, 0.0f, 0.0f, 1.0f};

            sceVu0RotMatrixX(BlendLocalMat, MRX1,
                             lpVmdMat->BlendWeight * NORM_ANGLE(lpBlendCtrl->Ang[0]));
            sceVu0RotMatrixZ(BlendLocalMat, BlendLocalMat,
                             lpVmdMat->BlendWeight * NORM_ANGLE(lpBlendCtrl->Ang[2]));
            sceVu0RotMatrixY(BlendLocalMat, BlendLocalMat,
                             lpVmdMat->BlendWeight * NORM_ANGLE(lpBlendCtrl->Ang[1]));
            BlendPos[0] = lpBlendObj->Position[0] + lpBlendCtrl->Pos[0] -
                          lpBlendObj->Position[0] * lpVmdMat->BlendWeight;
            BlendPos[1] = lpBlendObj->Position[1] + lpBlendCtrl->Pos[1] -
                          lpBlendObj->Position[1] * lpVmdMat->BlendWeight;
            BlendPos[2] = lpBlendObj->Position[2] + lpBlendCtrl->Pos[2] -
                          lpBlendObj->Position[2] * lpVmdMat->BlendWeight;
            sceVu0TransMatrix(BlendLocalMat, BlendLocalMat, BlendPos);

            sceVu0MulMatrix(BlendWorldMat, BlendLocalMat, *lpWorldMat);

            sceVu0TransMatrix(OriginBlendLocalMat, MRX1, lpBlendObj->Position);
            sceVu0TransMatrix(OriginBlendWorldMat, OriginBlendLocalMat, (*lpWorldMat)[0]);
            sceVu0InversMatrix(OriginBlendWorldMatI, OriginBlendWorldMat);

            sceVu0MulMatrix(BlendMat, *lpWorldMat, OriginBlendWorldMatI);
            sceVu0MulMatrix(BlendMat, BlendMat, BlendWorldMat);

            sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, BlendMat);
        }
        else {
            struct _animCtrl *lpAnimCtrl = &((struct _animCtrl *)lpMdlMng->lpAnimCtrl)[lpVmdMat->MatrixId];
            sceVu0FMATRIX *lpBlendMat = &lpMdlMng->lpObjMat[lpVmdMat->BlendMatrixId];
            sceVu0FMATRIX BlendLocalMat, BlendMat;
            sceVu0FVECTOR BlendPos = {0.0f, 0.0f, 0.0f, 1.0f};


            VMDOBJ *lpVmdObj = &lpVmdHead->lpObject[lpVmdMat->MatrixId];

            sceVu0RotMatrixX(BlendLocalMat, MRX1,
                             (1.0f - lpVmdMat->BlendWeight) * NORM_ANGLE(lpAnimCtrl->Ang[0]));
            sceVu0RotMatrixZ(BlendLocalMat, BlendLocalMat,
                             (1.0f - lpVmdMat->BlendWeight) * NORM_ANGLE(lpAnimCtrl->Ang[2]));
            sceVu0RotMatrixY(BlendLocalMat, BlendLocalMat,
                             (1.0f - lpVmdMat->BlendWeight) * NORM_ANGLE(lpAnimCtrl->Ang[1]));
            BlendPos[0] = lpVmdObj->Position[0] + lpAnimCtrl->Pos[0] -
                          lpVmdObj->Position[0] * lpVmdMat->BlendWeight;
            BlendPos[1] = lpVmdObj->Position[1] + lpAnimCtrl->Pos[1] -
                          lpVmdObj->Position[1] * lpVmdMat->BlendWeight;
            BlendPos[2] = lpVmdObj->Position[2] + lpAnimCtrl->Pos[2] -
                          lpVmdObj->Position[2] * lpVmdMat->BlendWeight;
            sceVu0TransMatrix(BlendLocalMat, BlendLocalMat, BlendPos);

            sceVu0MulMatrix(BlendMat, BlendLocalMat, *lpBlendMat);

            sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, BlendMat);
        }

    }

    return lpCurDMA;
}






unsigned int CheckDrawModel(struct _mdlmng *lpMdlMng)
{
    if (lpMdlMng->bErase) return 0;
    if (lpMdlMng->Alpha == 0.0f) return 0;

    if (GameSt.GameMode == GAME_MODE_MINIGAME) return 1;

    switch (lpMdlMng->lpMdlData->MdlType) {
    case MDLTYPE_MY:
    case MDLTYPE_DRAMA:
    case MDLTYPE_8:
    case MDLTYPE_MENU:
        break;
    case MDLTYPE_ENE:
        if (CheckBackOfCamera(lpMdlMng->Pos)) return 0;
        if (lpMdlMng->bEraseByMapDraw) return 0;
        break;

    case MDLTYPE_EQUIP:
        if (CheckBackOfCamera(lpMdlMng->Pos)) return 0;
        if (lpMdlMng->sceneNo != GameSt.sceneNo) return 0;
        if (lpMdlMng->bEraseByMapDraw) return 0;
        break;
    case MDLTYPE_MAP:
        if (!CheckDrawMapByCamParam(lpMdlMng - MdlMng)) return 0;
        break;
    case MDLTYPE_SFX:
        if ((lpDrawMng->DrawFlag & DRAWFLAG_MIRROR) && lpMdlMng->flags.inhibit_mirror_sfx) return 0;
        break;
    case MDLTYPE_OBJ:
    case MDLTYPE_ITEM:
        if (lpMdlMng->bEraseByMapDraw) return 0;
        break;
    case MDLTYPE_WEP:


        if (MdlMng[MDLMNG_MY].bErase) return 0;
        break;
    }

    return 1;
}

/*
 * The link stripped this function: nothing calls it and the image has no code of it. The debug
 * information of the file has two arrays of eight vectors and a vector of integers that no function
 * left in it declares; the order of its variables says that lpMdlPacketMem had a user between
 * CheckDrawModel and SetAmbientColor, where 218 lines are free. That one function had all of these
 * is inference and the name is a guess. Each has the one use that puts it in the debug information;
 * the form of the statements is derived.
 */
void DrawBoundBox(void) /* derived name */
{
    sceVu0FVECTOR BoundVert[8];
    sceVu0FVECTOR WorldVert[8];
    sceVu0IVECTOR ScrVert;

    memset(BoundVert, 0, sizeof(BoundVert));
    memset(WorldVert, 0, sizeof(WorldVert));
    memset(ScrVert, 0, sizeof(ScrVert));
    *lpMdlPacketMem = 0;
}




































































































































































































void SetAmbientColor(float *Amb)
{
    sceVu0CopyVector(sgColorMat[3], Amb);
}






void GetAmbientColor(sceVu0FVECTOR *Amb)
{
    sceVu0CopyVector(*Amb, sgColorMat[3]); }
/*
 * The link stripped this function: nothing calls it and the image has no code of it. The order of
 * the variables in the debug information says that MdlMng had a user after GetAmbientColor; none is
 * left, and 25 lines are free here. The name and the form of the statement are derived.
 */ struct _mdlmng *GetDrawMdlMng(void) /* derived name */
{
    return MdlMng;
}
int CheckPointInBoundBox(float *Pos, struct _mdlmng *lpMdlMng) {
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDBOUNDBOX *lpBox = lpVmdHead->lpBoundBox;
    float GeomScale = 1.0f / lpVmdHead->GeomScale;
    sceVu0FVECTOR BoundMin, BoundMax;
    sceVu0FVECTOR WorldMin, WorldMax;

    SET_VECTOR(BoundMin, lpBox->MinMaxVertex[0][0] * GeomScale,
               lpBox->MinMaxVertex[0][1] * GeomScale, lpBox->MinMaxVertex[0][2] * GeomScale, 1.0f);

    SET_VECTOR(BoundMax, lpBox->MinMaxVertex[1][0] * GeomScale,
               lpBox->MinMaxVertex[1][1] * GeomScale, lpBox->MinMaxVertex[1][2] * GeomScale, 1.0f);



    sceVu0ApplyMatrix(WorldMin, lpMdlMng->lpObjMat[0], BoundMin);
    sceVu0ApplyMatrix(WorldMax, lpMdlMng->lpObjMat[0], BoundMax);


    WorldMin[0] -= 0.01f;
    WorldMin[1] -= 0.01f;
    WorldMin[2] -= 0.01f;
    WorldMax[0] += 0.01f;
    WorldMax[1] += 0.01f;
    WorldMax[2] += 0.01f;

    if (WorldMin[0] < Pos[0] && Pos[0] < WorldMax[0] && WorldMin[1] < Pos[1] &&
        Pos[1] < WorldMax[1] && WorldMin[2] < Pos[2] && Pos[2] < WorldMax[2])
        return 1;
    return 0;











}
























void MakePresetMdlMatrix(struct _mdlmng *lpMdlMng)
{
    sceVu0FMATRIX lw_mat;


    if (!lpMdlMng->lpMi3Head) {


        MAKE_MATRIX(lw_mat, lpMdlMng->Pos, lpMdlMng->Ang, lpMdlMng->Scl);
        UpdateWorldMatrixNoAnim(lpMdlMng, lw_mat);

        if (lpMdlMng->lpMdlData->MdlType != MDLTYPE_WEP)


            lpMdlMng->bPresetMatrix = 1; }
}






int CheckDramaDrawModel(struct _mdlmng *lpMdlMng)
{
    if (GetDramaFreeFlag()) return 0;

    switch (lpMdlMng->lpMdlData->MdlType) {
    case MDLTYPE_MAP:
    case MDLTYPE_OBJ:
    case MDLTYPE_DRAMA:
    case MDLTYPE_SFX:
    case MDLTYPE_8:
    case MDLTYPE_ITEM:
        return 1;
    }
    return 0;
}






int CheckRiddleDrawModel(struct _mdlmng *lpMdlMng)
{
    if (GetRiddleFreeState()) return 0;

    switch (lpMdlMng->lpMdlData->MdlType) {
    case MDLTYPE_DRAMA:
    case MDLTYPE_8:
        return 1;
    }
    return 0;
}
