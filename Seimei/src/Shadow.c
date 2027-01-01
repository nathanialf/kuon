#include "Shadow.h"
#include "Anim.h"
#include "ClothSimulator.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Main.h"
#include "Packet.h"
#include "PointLight.h"
#include "Vu1.h"
#include "fslibhit.h"
#include "fslibvu0.h"
#include "sce/libvu0.h"
#include "sce/math.h"

/* The end of the models that cast a shadow: the riddle's twenty are the last. */
#define MDLMNG_CHAR_END (MDLMNG_DRAMA + 20) /* derived name */

/* The cylinder a shadow is cast through, in the space of the model it falls on. */
typedef struct {
    struct __fshit_cylinder_st Cylinder;
    sceVu0FVECTOR WorldPos;
    float GeomScale;
} INNERSHADOW; /* derived name */

static sceVu0FMATRIX gShadowVSMat;
static sceVu0FMATRIX gShadowLCMat;
static INNERSHADOW InnerShadow;
sceVu0FVECTOR gShadowDir = {1.0f, 1.0f, 1.0f, 0.0f};

static unsigned int *MakePresetShadowPrimListPacket(unsigned int *lpCurDMA,
                                                    struct _vmdprimhead *lpPrimHead);
static unsigned int *MakeAndDrawShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMyMdlMng);
static unsigned int *MakeShadowTexture(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng);
static void UpdateShadowMatrix(struct _mdlmng *lpMdlMng, void *lpAnimCtrlSt,
                               sceVu0FMATRIX ParentMat);
static unsigned int *DrawShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng);
static unsigned int *DrawShadowObject(unsigned int *lpCurDMA, VMDOBJ *lpSmdObj,
                                      u_long128 *lpMatDMA);
static unsigned int *ClearShadowTexture(unsigned int *lpCurDMA);
static unsigned int *MakeBilinerTexture(unsigned int *lpCurDMA);
static unsigned int *DrawDropShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMapMdlMng,
                                         struct _mdlmng *lpMyMdlMng);
static unsigned int *DrawDropShadowObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                          u_long128 *lpMatDMA);
static unsigned int *SetShadowTexMatrixPacket(unsigned int *lpCurDMA, struct _mdlmng *lpMyMdlMng);
static int CheckInnerShadow(VMDBOUNDBOX *lpBoundBox);
static int CheckCylinderInnerSquare(short (*MinMaxVertex)[3], float *Pos, float *Vec);
static int CheckLineInnerCylinder(short (*MinMaxVector)[3], float *Pos, float *Vec, float Radius);
static void UpdateShadowMatrixNoAnim(struct _mdlmng *lpMdlMng, sceVu0FMATRIX ParentMat);
static unsigned int *SetShadowMatrixPacket(unsigned int *lpCurDMA, void *lpSmdHeadSt,
                                           struct _mdlmng *lpMdlMng);









































































void InitShadowMatrix(void)
{
    sceVu0FMATRIX DummyMat;

    DrawSetViewScreenClipMatrix(gShadowVSMat, gShadowLCMat, DummyMat, DEG2RAD(60.0f), 1.0f, 1.0f,
                                2048.0f, 2048.0f, 0.0f, 16776960.0f, 0.05f, 100.0f, 2047.0f,
                                2047.0f);











}






unsigned int *MakePresetShadowObjPacket(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj)
{






    struct _vmdprimhead *lpPrimHead = lpVmdObj->lpPrimHead;


    lpVmdObj->lpObjReserve->lpShadowPacket = lpCurDMA;

    while (lpPrimHead) {

        if (lpPrimHead->lpMaterial && lpPrimHead->lpMaterial->lpMaterialParam &&
            lpPrimHead->lpMaterial->lpMaterialParam->ShadowFlag) {



            lpCurDMA = MakePresetShadowPrimListPacket(lpCurDMA, lpPrimHead);
        }
        lpPrimHead = lpPrimHead->lpNext;
    }

    if (lpCurDMA != lpVmdObj->lpObjReserve->lpShadowPacket) {

        *lpCurDMA++ = DMA_RET(0);
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
        *lpCurDMA++ = 0;
    } else {

        lpVmdObj->lpObjReserve->lpShadowPacket = NULL;
    }

    return lpCurDMA;

}


























































static unsigned int *MakePresetShadowPrimListPacket(unsigned int *lpCurDMA,
                                                    struct _vmdprimhead *lpPrimHead)
{
    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 14);


    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)lpPrimHead;













    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, VIF_TOP | 15);

















    *lpCurDMA++ = GIF_EOP(lpPrimHead->PrimNum);
    *lpCurDMA++ = GIF_PRIM(3, 0x5C);
    *lpCurDMA++ = 0x412;
    *lpCurDMA++ = 0;












    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(1, 4);





    *lpCurDMA++ = DMA_REF(QWC(lpPrimHead->PrimNum * sizeof(VMDVERTEX)));
    *lpCurDMA++ = (unsigned int)lpPrimHead->lpVertex;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_16, lpPrimHead->PrimNum, VIF_TOP | 16);







































    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_STCYCL(4, 4);



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCNT;

    return lpCurDMA;
}







void DrawShadow(void)
{
    struct _mdlmng *lpMdlMng;
    unsigned int *lpCurDMA = lpMdlPacketMem;





    if (!GameSt.ShadowTest) {
        return;
    }
    if (GameSt.GameModePrev == 2) {
        return;
    }
    CsMngSetBufType(1);





    for (lpMdlMng = &MdlMng[MDLMNG_OBJ]; lpMdlMng < &MdlMng[MDLMNG_CHAR_END]; lpMdlMng++) {
        if (lpMdlMng->bUse && lpMdlMng->lpMdlData->lpSmdHead) {
            if (CheckDrawModel(lpMdlMng)) {
                lpCurDMA = MakeAndDrawShadowModel(lpCurDMA, lpMdlMng);
            }
        }






    }






    CsMngSetBufType(0);










    lpMdlPacketMem = lpCurDMA;
}






void MGDrawShadow(struct _mdlmng *lpMdlMng)
{
    unsigned int *lpCurDMA = lpMdlPacketMem;

    if (!lpMdlMng->bUse || lpMdlMng->bErase || !lpMdlMng->lpMdlData->lpSmdHead) { return; }








    lpCurDMA = MakeAndDrawShadowModel(lpCurDMA, lpMdlMng);








    lpMdlPacketMem = lpCurDMA;
}









































































































































































static unsigned int *MakeAndDrawShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMyMdlMng)
{

    sceGsDrawEnv *lpDrawEnv =
        lpDrawMng->dbBufID == 0 ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1;
    struct _mdlmng *lpMapMdlMng;
    unsigned int *lpCurDMATop = lpCurDMA;
    lpCurDMA = MakeShadowTexture(lpCurDMA, lpMyMdlMng);
    if (lpCurDMA == lpCurDMATop) { return lpCurDMA; }


    if (GameSt.GameMode != GAME_MODE_MINIGAME) {
        if (lpMyMdlMng->bUseMdlLight != 2) {
            for (lpMapMdlMng = &MdlMng[MDLMNG_MAP]; lpMapMdlMng < &MdlMng[MDLMNG_ITEM]; lpMapMdlMng++) {
                if (lpMapMdlMng->bUse)
                    if (lpMapMdlMng->lpMdlData->DropShadow == 1)
                        if (CheckDrawModel(lpMapMdlMng))
                            if (lpMapMdlMng != lpMyMdlMng)

                                lpCurDMA = DrawDropShadowModel(lpCurDMA, lpMapMdlMng, lpMyMdlMng);
            }
        } else {

            for (lpMapMdlMng = &MdlMng[MDLMNG_OBJ]; lpMapMdlMng < &MdlMng[MDLMNG_ITEM]; lpMapMdlMng++) {
                if (lpMapMdlMng->bUse)
                    if (lpMapMdlMng->lpMdlData->DropShadow == 2)
                        if (CheckDrawModel(lpMapMdlMng))
                            if (lpMapMdlMng != lpMyMdlMng)

                                lpCurDMA = DrawDropShadowModel(lpCurDMA, lpMapMdlMng, lpMyMdlMng);
            }
        }
    } else {


        lpCurDMA = DrawDropShadowModel(lpCurDMA, &MdlMng[MDLMNG_OBJ], lpMyMdlMng);
    }



    *lpCurDMA++ = DMA_CNT(3);
    *lpCurDMA++ = 0;


    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(3);


    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->zbuf1;
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;

    return lpCurDMA;
}






static unsigned int *MakeShadowTexture(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng)
{
    sceGsDrawEnv *lpDrawEnv = lpDrawMng->dbBufID == 0 ? &lpDrawMng->dbBuf.draw0 : &lpDrawMng->dbBuf.draw1; sceVu0FMATRIX lw_mat;
    float AngX;
    float AngY;
    float ShadowScale = 0.00128f / lpMdlMng->ShadowSize;
    unsigned int ShadowRate;

    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;

    if (GameSt.GameMode != GAME_MODE_MINIGAME) {

        if (!lpMdlMng->bUseMdlLight) { POINTLIGHTMNG **lpPointLightMng; float Rate;
            if (!CheckPointLightValid(lpMdlMng, NULL, 1)) { return lpCurDMA; }

            lpPointLightMng = GetPointLightMng();


            gShadowDir[0] = lpMdlMng->Pos[0] - lpPointLightMng[0]->Pos[0];
            gShadowDir[1] = lpMdlMng->Pos[1] - 0.25f * lpMdlMng->HitHigh - lpPointLightMng[0]->Pos[1];
            gShadowDir[2] = lpMdlMng->Pos[2] - lpPointLightMng[0]->Pos[2];

            if (gShadowDir[1] < 0.01f) { gShadowDir[1] = 0.01f; }

            Rate = (gShadowDir[0] * gShadowDir[0] + gShadowDir[1] * gShadowDir[1] + gShadowDir[2] * gShadowDir[2]) / (lpPointLightMng[0]->Radius * lpPointLightMng[0]->Radius);
            Rate = sqrtf(Rate) / 1.5f;

            if (Rate > 1.0f) { Rate = 1.0f; }

            ShadowRate = 32.0f * (1.0f - Rate);
            if (ShadowRate == 0) { return lpCurDMA; }

        } else {


            gShadowDir[0] = -lpMdlMng->LightDir[0];
            gShadowDir[1] = -lpMdlMng->LightDir[1];
            gShadowDir[2] = -lpMdlMng->LightDir[2];
            ShadowRate = 16;
        }
    } else {


        gShadowDir[0] = -7.3f;
        gShadowDir[1] = 10.0f;
        gShadowDir[2] = 11.6f;
        ShadowRate = 16;
    }



    *lpCurDMA++ = DMA_CNT(7);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(7);


    *lpCurDMA++ = GIF_EOP(6);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;


    *((unsigned long *)lpCurDMA)++ = GS_SET_FRAME(0x150, 4, PSMCT16S, 0);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET(30720, 30720);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_SCISSOR(0, 255, 0, 255);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(0, 1, 0, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;


    lpCurDMA = ClearShadowTexture(lpCurDMA);


    AngX = atan2f(gShadowDir[1], sqrtf(gShadowDir[0] * gShadowDir[0] + gShadowDir[2] * gShadowDir[2]));
    AngY = atan2f(-gShadowDir[0], gShadowDir[2]);
    sceVu0UnitMatrix(lw_mat);
    sceVu0RotMatrixX(lw_mat, lw_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[0]));
    sceVu0RotMatrixZ(lw_mat, lw_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[2]));
    sceVu0RotMatrixY(lw_mat, lw_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[1]));

    lw_mat[3][1] = lpMdlMng->ShadowHigh * ShadowScale;

    sceVu0RotMatrixY(lw_mat, lw_mat, NORMALIZE_ANGLE(AngY));
    sceVu0RotMatrixX(lw_mat, lw_mat, NORMALIZE_ANGLE(AngX));
    sceVu0ScaleVector(lw_mat[0], lw_mat[0], lpMdlMng->Scl[0] * ShadowScale);
    sceVu0ScaleVector(lw_mat[1], lw_mat[1], lpMdlMng->Scl[1] * ShadowScale);
    sceVu0ScaleVector(lw_mat[2], lw_mat[2], lpMdlMng->Scl[2] * ShadowScale);
    lw_mat[3][2] = 0.01f;

    if (lpMdlMng->lpMi3Head == NULL) {
        PlayNoAnim(lpMdlMng);
        UpdateShadowMatrixNoAnim(lpMdlMng, lw_mat);
    } else {









        UpdateShadowMatrix(lpMdlMng, lpMdlMng->lpAnimCtrl, lw_mat);
    }



    if (lpVmdHead->lpHeadParam->ClothDataID) {
        sceVu0FMATRIX cs_mat;
        sceVu0UnitMatrix(cs_mat);
        sceVu0RotMatrixX(cs_mat, cs_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[0]));
        sceVu0RotMatrixZ(cs_mat, cs_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[2]));
        sceVu0RotMatrixY(cs_mat, cs_mat, NORMALIZE_ANGLE(lpMdlMng->Ang[1]));
        sceVu0TransMatrix(cs_mat, cs_mat, lpMdlMng->Pos);
        fsvu0_ScaleVector(cs_mat[0], cs_mat[0], lpMdlMng->Scl[0]);
        fsvu0_ScaleVector(cs_mat[1], cs_mat[1], lpMdlMng->Scl[1]);
        fsvu0_ScaleVector(cs_mat[2], cs_mat[2], lpMdlMng->Scl[2]);
        sceVu0InversMatrix(cs_mat, cs_mat);
        fsvu0_MulMatrix(cs_mat, lw_mat, cs_mat);
        CsMngRtaSetMat((unsigned int)lpMdlMng, cs_mat, 0);
    }


    lpCurDMA = DrawShadowModel(lpCurDMA, lpMdlMng);















    lpCurDMA = MakeBilinerTexture(lpCurDMA);




    *lpCurDMA++ = DMA_CNT(11);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECT(11);


    *lpCurDMA++ = GIF_EOP(10);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;


    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;










    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->frame1;
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;

    *lpCurDMA++ = *(unsigned int *)&lpDrawEnv->zbuf1;
    *lpCurDMA++ = 1; /* no write to the Z buffer */
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->xyoffset1;
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = *(unsigned long *)&lpDrawEnv->scissor1;
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;


    *((unsigned long *)lpCurDMA)++ = 0x50000;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;






    *((unsigned long *)lpCurDMA)++ = GS_ALPHA(2, 0, 2, 1, ShadowRate);


    *((unsigned long *)lpCurDMA)++ = GS_ALPHA_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    *((unsigned long *)lpCurDMA)++ = GS_CLAMP_1;
    *((unsigned long *)lpCurDMA)++ = 0x60;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;

    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(0x2C00, 1, PSMCT16S, 6, 6, 1, 0);



    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;

    return lpCurDMA;
}




/* The shadow matrices of a model nothing animates. */
static void UpdateShadowMatrixNoAnim(struct _mdlmng *lpMdlMng,
                                     sceVu0FMATRIX ParentMat) /* derived name */
{
    unsigned int i;
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj;

    lpVmdObj = lpVmdHead->lpObject;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        if (lpVmdObj->ParentObjectId >= 0) {
            sceVu0MulMatrix(lpMdlMng->lpShadowMat[i],
                            lpMdlMng->lpShadowMat[lpVmdObj->ParentObjectId],
                            lpMdlMng->lpLocalMat[i]);
        } else {
            sceVu0MulMatrix(lpMdlMng->lpShadowMat[i], ParentMat, lpMdlMng->lpLocalMat[i]);
        }
    }
}



static void UpdateShadowMatrix(struct _mdlmng *lpMdlMng, void *lpAnimCtrlSt,
                               sceVu0FMATRIX ParentMat)
{
    struct _animCtrl *lpAnimCtrl = lpAnimCtrlSt;
    if (!(lpAnimCtrl->Flag & ANIM_FLAG_NO_WORLD)) {
        sceVu0MulMatrix(lpMdlMng->lpShadowMat[lpAnimCtrl->ObjId], ParentMat, lpAnimCtrl->LocalMat);
    }

    if (lpAnimCtrl->lpChild) {
        UpdateShadowMatrix(lpMdlMng, lpAnimCtrl->lpChild, lpMdlMng->lpShadowMat[lpAnimCtrl->ObjId]);
    }
    if (lpAnimCtrl->lpSibling) {
        UpdateShadowMatrix(lpMdlMng, lpAnimCtrl->lpSibling, ParentMat);
    }
}






static unsigned int *DrawShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMdlMng)
{
    unsigned int i;

    VMDHEAD *lpSmdHead = lpMdlMng->lpMdlData->lpSmdHead;
    VMDOBJ *lpSmdObj;
    u_long128 *lpMatDMA;



    sceVu0FVECTOR GeomScale = {0.0f};







    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 8);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, gShadowLCMat);


    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 4);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, gShadowVSMat);



    lpCurDMA = SetAmbientLightPacket(lpCurDMA, lpMdlMng->Alpha, NULL);


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 29);

    GeomScale[0] = 1.0f / lpSmdHead->GeomScale;
    GeomScale[1] = 1.0f / 127.0f;
    GeomScale[3] = 255.0f;
    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)GeomScale;



    lpMatDMA = (u_long128 *)(lpCurDMA + 4);


    lpCurDMA = SetShadowMatrixPacket(lpCurDMA, lpSmdHead, lpMdlMng);



    lpSmdObj = lpSmdHead->lpObject;
    for (i = 0; i < lpSmdHead->ObjectNum; i++, lpSmdObj++) {
        if (lpSmdObj->GeomObjectId != -1) {



            lpCurDMA = DrawShadowObject(lpCurDMA, lpSmdObj, lpMatDMA);
        }
    }

    return lpCurDMA;
}




/* The matrices of the shadow model, carried in the chain, which jumps over them. */
static unsigned int *SetShadowMatrixPacket(unsigned int *lpCurDMA, void *lpSmdHeadSt,
                                           struct _mdlmng *lpMdlMng) /* derived name */
{
    VMDHEAD *lpSmdHead = lpSmdHeadSt;
    unsigned int NextAddr = (unsigned int)(lpCurDMA + lpSmdHead->MatrixNum * 16 + 4);
    unsigned int i;

    *lpCurDMA++ = DMA_NEXT(0);
    *lpCurDMA++ = NextAddr;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    for (i = 0; i < lpSmdHead->ObjectNum; i++) {
        sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, lpMdlMng->lpShadowMat[i]);
    }

    return lpCurDMA;
}










static unsigned int *DrawShadowObject(unsigned int *lpCurDMA, VMDOBJ *lpSmdObj, u_long128 *lpMatDMA)
{
    unsigned int j;
    int MatID;



    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 30);

    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;


    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 28);


    *lpCurDMA++ = lpSmdObj->MatrixNum;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    for (j = 0; j < lpSmdObj->MatrixNum; j++) {
        MatID = lpSmdObj->lpMatrixId[j];


        *lpCurDMA++ = DMA_REF(4);



        *lpCurDMA++ = (unsigned int)(lpMatDMA + MatID * 4);


        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 32 + j * 4);

    }



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCShadowMake));



    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)lpSmdObj->lpObjParam;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(0);

    return lpCurDMA;
}







static unsigned int *ClearShadowTexture(unsigned int *lpCurDMA)
{
    *lpCurDMA++ = DMA_CNT(8);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(8);

    *lpCurDMA++ = 2;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(0, 0, 0, 0, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;


    *lpCurDMA++ = 2;
    *lpCurDMA++ = GIF_PRIM(1, 6);
    *lpCurDMA++ = 5;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 30720;
    *lpCurDMA++ = 30720;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 34816;
    *lpCurDMA++ = 34816;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;


    *lpCurDMA++ = GIF_EOP(1);
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(255, 255, 255, 255, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;

    return lpCurDMA;
}

static unsigned int *MakeBilinerTexture(unsigned int *lpCurDMA)
{
    static int Flag;














































































































    *lpCurDMA++ = DMA_CNT(10);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(10);


    *lpCurDMA++ = 9;
    *lpCurDMA++ = 0x10000000;
    *lpCurDMA++ = 14;
    *lpCurDMA++ = 0;

    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEXFLUSH;
    *((unsigned long *)lpCurDMA)++ = GS_SET_FRAME(0x160, 1, PSMCT16S, 0xFF000000);
    *((unsigned long *)lpCurDMA)++ = GS_FRAME_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_ZBUF(0, 0, 1);
    *((unsigned long *)lpCurDMA)++ = GS_ZBUF_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_XYOFFSET(32256, 32256);
    *((unsigned long *)lpCurDMA)++ = GS_XYOFFSET_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_SCISSOR(0, 63, 0, 63);
    *((unsigned long *)lpCurDMA)++ = GS_SCISSOR_1;
    if (!Flag)
        *((unsigned long *)lpCurDMA)++ = 0x60;
    else
        *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEX1_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_TEX0(0x2A00, 4, PSMCT16S, 8, 8, 1, 0);
    *((unsigned long *)lpCurDMA)++ = GS_TEX0_1;
    *((unsigned long *)lpCurDMA)++ = 0;
    *((unsigned long *)lpCurDMA)++ = GS_TEST_1;
    *((unsigned long *)lpCurDMA)++ = GS_SET_RGBAQ(128, 128, 128, 128, 0x3F800000);
    *((unsigned long *)lpCurDMA)++ = GS_RGBAQ;


    *lpCurDMA++ = DMA_CNT(5);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_DIRECTHL(5);



    *lpCurDMA++ = GIF_EOP(2);
    *lpCurDMA++ = GIF_PRIM(2, 0x116);
    *lpCurDMA++ = 0x53;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 32256;
    *lpCurDMA++ = 32256;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 4096;
    *lpCurDMA++ = 4096;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 33280;
    *lpCurDMA++ = 33280;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;

    return lpCurDMA;
}




















































































static unsigned int *DrawDropShadowModel(unsigned int *lpCurDMA, struct _mdlmng *lpMapMdlMng,
                                         struct _mdlmng *lpMyMdlMng)
{
    unsigned int i;

    VMDHEAD *lpVmdHead = lpMapMdlMng->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj;
    u_long128 *lpMatDMA;



    sceVu0FVECTOR GeomScale = {0.0f};

    int VertexColor[4] = {128, 128, 128, 128};
    sceVu0FMATRIX InverseMat;





    sceVu0CopyVector(InnerShadow.WorldPos, lpMyMdlMng->Pos);

    InnerShadow.WorldPos[1] -= lpMyMdlMng->ShadowHigh;

    InnerShadow.WorldPos[3] = 1.0f;
    InnerShadow.GeomScale = lpVmdHead->GeomScale;
    InnerShadow.Cylinder.R = lpMyMdlMng->ShadowSize * InnerShadow.GeomScale;
    InnerShadow.Cylinder.H = 2.0f * lpMyMdlMng->ShadowSize * InnerShadow.GeomScale;







    sceVu0InversMatrix(InverseMat, *lpMapMdlMng->lpObjMat);
    sceVu0ApplyMatrix(InnerShadow.Cylinder.P, InverseMat, InnerShadow.WorldPos);
    sceVu0ScaleVectorXYZ(InnerShadow.Cylinder.P, InnerShadow.Cylinder.P, InnerShadow.GeomScale);

    sceVu0ApplyMatrix(InnerShadow.Cylinder.N, InverseMat, gShadowDir);
    sceVu0Normalize(InnerShadow.Cylinder.N, InnerShadow.Cylinder.N);


    if (!CheckInnerShadow(lpVmdHead->lpBoundBox))
        return lpCurDMA;






    lpCurDMA = SetCameraPacket(lpCurDMA);



    lpCurDMA = SetShadowTexMatrixPacket(lpCurDMA, lpMyMdlMng);



    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 1);

    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)VertexColor;



    *lpCurDMA++ = DMA_CNT(1);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 1, 29);

    GeomScale[0] = 1.0f / lpVmdHead->GeomScale;
    GeomScale[1] = 1.0f / 127.0f;
    GeomScale[3] = 255.0f;
    *((u_long128 *)lpCurDMA)++ = *(u_long128 *)GeomScale;



    lpMatDMA = (u_long128 *)(lpCurDMA + 4);


    lpCurDMA = SetMatrixPacket(lpCurDMA, lpVmdHead, lpMapMdlMng);



    lpVmdObj = lpVmdHead->lpObject;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        if (lpVmdObj->GeomObjectId != -1) {

            if (lpVmdObj->lpObjReserve->lpShadowPacket)


                if (!lpVmdObj->lpObjParam->ShadowLevel || !(lpMyMdlMng->HitFlag & 0x2000))




                    lpCurDMA = DrawDropShadowObject(lpCurDMA, lpVmdObj, lpMatDMA);
        }
    }

    return lpCurDMA;
}








static unsigned int *DrawDropShadowObject(unsigned int *lpCurDMA, VMDOBJ *lpVmdObj,
                                          u_long128 *lpMatDMA)
{
    unsigned int j;
    int MatID;
    sceVu0FMATRIX InverseMat;









    sceVu0InversMatrix(InverseMat, *(sceVu0FMATRIX *)(lpMatDMA + lpVmdObj->lpMatrixId[0] * 4));

    sceVu0ApplyMatrix(InnerShadow.Cylinder.P, InverseMat, InnerShadow.WorldPos);
    sceVu0ScaleVectorXYZ(InnerShadow.Cylinder.P, InnerShadow.Cylinder.P, InnerShadow.GeomScale);

    sceVu0ApplyMatrix(InnerShadow.Cylinder.N, InverseMat, gShadowDir);
    sceVu0Normalize(InnerShadow.Cylinder.N, InnerShadow.Cylinder.N);



    if (!CheckInnerShadow(lpVmdObj->lpBoundBox)) {
        return lpCurDMA;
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



        *lpCurDMA++ = (unsigned int)(lpMatDMA + MatID * 4);


        *lpCurDMA++ = 0;
        *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 32 + j * 4);

    }



    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(GetMicroCodeMPG(Vu1ProgMCShadowDraw));








    *lpCurDMA++ = DMA_CALL(0);
    *lpCurDMA++ = (unsigned int)lpVmdObj->lpObjReserve->lpShadowPacket;
    *lpCurDMA++ = 0;
    *lpCurDMA++ = 0;




    *lpCurDMA++ = DMA_CNT(0);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_MSCALF(0);

    return lpCurDMA;
}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists lpDrawMng as used between the variables of SetShadowTexMatrixPacket and those
 * of DrawDropShadowObject, where lines 1663 to 1749 are free, and has two int[4] more than there
 * are variables of that type; that they were this function's is inference. Each of these has the
 * one use that lists it; the form of the uses and the name are derived, and what the function did
 * is not known.
 */
void DrawShadowSprite(int i) /* derived name */
{
    int Pos[4] = {0};
    int Color[4] = {0};

    lpDrawMng->sprBufID = Pos[i] + Color[i];
}






































































static unsigned int *SetShadowTexMatrixPacket(unsigned int *lpCurDMA, struct _mdlmng *lpMyMdlMng)
{
    sceVu0FMATRIX sh_mat;
    float AngX;
    float AngY;
    float ShadowScale;
    static sceVu0FMATRIX TexCoordMatrix = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, -100.0f, 0.0f},
        {0.5f, 0.5f, 0.0f, 1.0f}, };
    AngX = atan2f(gShadowDir[1], sqrtf(gShadowDir[0] * gShadowDir[0] + gShadowDir[2] * gShadowDir[2]));
    AngY = atan2f(-gShadowDir[0], gShadowDir[2]);
    ShadowScale = 255.0f * (0.00128f / lpMyMdlMng->ShadowSize);





    sceVu0UnitMatrix(sh_mat);
    sh_mat[3][0] = -lpMyMdlMng->Pos[0] * ShadowScale;

    sh_mat[3][1] = ShadowScale * -(lpMyMdlMng->Pos[1] - lpMyMdlMng->ShadowHigh);



    sh_mat[3][2] = -lpMyMdlMng->Pos[2] * ShadowScale;
    sceVu0ScaleVector(sh_mat[0], sh_mat[0], ShadowScale);
    sceVu0ScaleVector(sh_mat[1], sh_mat[1], ShadowScale);
    sceVu0ScaleVector(sh_mat[2], sh_mat[2], ShadowScale);
    sceVu0RotMatrixY(sh_mat, sh_mat, NORMALIZE_ANGLE(AngY));
    sceVu0RotMatrixX(sh_mat, sh_mat, NORMALIZE_ANGLE(AngX));
    sceVu0MulMatrix(sh_mat, TexCoordMatrix, sh_mat);


    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 12);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, sh_mat);

    sceVu0UnitMatrix(sh_mat);
    sceVu0Normalize(sh_mat[0], gShadowDir);
    sceVu0TransposeMatrix(sh_mat, sh_mat);


    *lpCurDMA++ = DMA_CNT(4);
    *lpCurDMA++ = 0;

    *lpCurDMA++ = 0;
    *lpCurDMA++ = VIF_UNPACK(V4_32, 4, 16);
    sceVu0CopyMatrix(*((sceVu0FMATRIX *)lpCurDMA)++, sh_mat);

    return lpCurDMA;
}





/* Whether the cylinder of the shadow meets a bounding box. */
static int CheckInnerShadow(VMDBOUNDBOX *lpBoundBox)
{
    int i;
    sceVu0FVECTOR Vec;





    if (GameSt.GameMode == GAME_MODE_MINIGAME)
        return 1;

    sceVu0ScaleVector(Vec, InnerShadow.Cylinder.N, InnerShadow.Cylinder.H);


    if (lpBoundBox->MinMaxVertex[0][0] < InnerShadow.Cylinder.P[0] && lpBoundBox->MinMaxVertex[1][0] > InnerShadow.Cylinder.P[0] && lpBoundBox->MinMaxVertex[0][1] < InnerShadow.Cylinder.P[1] && lpBoundBox->MinMaxVertex[1][1] > InnerShadow.Cylinder.P[1] &&
        lpBoundBox->MinMaxVertex[0][2] < InnerShadow.Cylinder.P[2] &&
        lpBoundBox->MinMaxVertex[1][2] > InnerShadow.Cylinder.P[2]) {
        sceVu0AddVector(Vec, Vec, InnerShadow.Cylinder.P);
        if (lpBoundBox->MinMaxVertex[0][0] < Vec[0] && lpBoundBox->MinMaxVertex[1][0] > Vec[0] &&
            lpBoundBox->MinMaxVertex[0][1] < Vec[1] && lpBoundBox->MinMaxVertex[1][1] > Vec[1] &&
            lpBoundBox->MinMaxVertex[0][2] < Vec[2] && lpBoundBox->MinMaxVertex[1][2] > Vec[2])
            return 1;
        sceVu0ScaleVector(Vec, InnerShadow.Cylinder.N, InnerShadow.Cylinder.H);
    }


    if (CheckCylinderInnerSquare(lpBoundBox->MinMaxVertex, InnerShadow.Cylinder.P, Vec) == 1) {
        return 1;
    }

    if (CheckLineInnerCylinder(lpBoundBox->MinMaxVertex, InnerShadow.Cylinder.P, Vec, InnerShadow.Cylinder.R) == 1) {
        return 1;
    }

    sceVu0AddVector(Vec, Vec, InnerShadow.Cylinder.P);
    for (i = 0; i < 2; i++) {
        if (lpBoundBox->MinMaxVertex[0][0] < Vec[0] && lpBoundBox->MinMaxVertex[1][0] > Vec[0] &&
            lpBoundBox->MinMaxVertex[0][2] < Vec[2] && lpBoundBox->MinMaxVertex[1][2] > Vec[2]) {
            if (ABS(lpBoundBox->MinMaxVertex[0][1] - Vec[1]) < InnerShadow.Cylinder.R ||
                ABS(lpBoundBox->MinMaxVertex[1][1] - Vec[1]) < InnerShadow.Cylinder.R)
                return 1;
        }
        if (lpBoundBox->MinMaxVertex[0][0] < Vec[0] && lpBoundBox->MinMaxVertex[1][0] > Vec[0] &&
            lpBoundBox->MinMaxVertex[0][1] < Vec[1] && lpBoundBox->MinMaxVertex[1][1] > Vec[1]) {
            if (ABS(lpBoundBox->MinMaxVertex[0][2] - Vec[2]) < InnerShadow.Cylinder.R ||
                ABS(lpBoundBox->MinMaxVertex[1][2] - Vec[2]) < InnerShadow.Cylinder.R)
                return 1;
        }
        if (lpBoundBox->MinMaxVertex[0][1] < Vec[1] && lpBoundBox->MinMaxVertex[1][1] > Vec[1] &&
            lpBoundBox->MinMaxVertex[0][2] < Vec[2] && lpBoundBox->MinMaxVertex[1][2] > Vec[2]) {
            if (ABS(lpBoundBox->MinMaxVertex[0][0] - Vec[0]) < InnerShadow.Cylinder.R ||
                ABS(lpBoundBox->MinMaxVertex[1][0] - Vec[0]) < InnerShadow.Cylinder.R)
                return 1;
        }
        sceVu0CopyVector(Vec, InnerShadow.Cylinder.P);
    }

























    return 0;
}






static int CheckCylinderInnerSquare(short (*MinMaxVertex)[3], float *Pos, float *Vec)
{
    int Base, d1, d2, i, j;
    float t;
    float p1;
    float p2;
    float last_t;
    int flag = 1;

    for (i = 0; i < 3; i++) {
        switch (i) { case 0:
            Base = 1; d1 = 0; d2 = 2; break;
        case 1: Base = 0; d1 = 1; d2 = 2; break;
        case 2: Base = 2; d1 = 0; d2 = 1;
            break; }

        for (j = 0; j < 2; j++) {
            if (Vec[Base] == 0.0f) {
                flag = 0;
                continue;
            }

            t = (MinMaxVertex[j][Base] - Pos[Base]) / Vec[Base];
            if (t < 0.0f || t > 1.0f) {
                switch (flag) {
                case 1:

                    flag = 2; last_t = t;
                    break;
                case 2:
                    if (last_t * t < 0.0f) flag = 1;
                    else
                        flag = 0;
                    break; }
                continue;
            }

            p1 = Pos[d1] + t * Vec[d1];
            p2 = Pos[d2] + t * Vec[d2];

            if (p1 < MinMaxVertex[0][d1] || p1 > MinMaxVertex[1][d1] || p2 < MinMaxVertex[0][d2] ||
                p2 > MinMaxVertex[1][d2]) {
                flag = 0;
                continue;
            }

            return 1;
        }
    }


    return flag != 0;


}






static int CheckLineInnerCylinder(short (*MinMaxVector)[3], float *Pos, float *Vec, float Radius)
{
    int Base;
    int d1;
    int d2;
    int i;
    int j;
    int k;
    float s;
    float t;
    float p1;
    float p2;
    float p3;














    for (i = 0; i < 3; i++) {
        switch (i) { case 0:
            Base = 0; d1 = 1; d2 = 2; break;
        case 1: Base = 2; d1 = 0; d2 = 1; break;
        case 2: Base = 1; d1 = 0; d2 = 2;
            break; }

        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                if (Vec[d1] != 0.0f || Vec[d2] != 0.0f) {
                    t = (Vec[d1] * (MinMaxVector[j][d1] - Pos[d1]) + Vec[d2] * (MinMaxVector[k][d2] - Pos[d2])) / (Vec[d1] * Vec[d1] + Vec[d2] * Vec[d2]);
                    s = (Pos[Base] + t * Vec[Base] - MinMaxVector[0][Base]) / (MinMaxVector[1][Base] - MinMaxVector[0][Base]);
                    if (t < 0.0f) t = 0.0f;
                    else if (t > 1.0f) t = 1.0f;
                    if (s < 0.0f) s = 0.0f;
                    else if (s > 1.0f) s = 1.0f;

                    p1 = Pos[d1] + t * Vec[d1] - MinMaxVector[j][d1];
                    p2 = Pos[d2] + t * Vec[d2] - MinMaxVector[k][d2];
                    p3 = Pos[Base] + t * Vec[Base] - (MinMaxVector[0][Base] +
                                                      s * (MinMaxVector[1][Base] - MinMaxVector[0][Base]));
                    if (p1 * p1 + p2 * p2 + p3 * p3 < Radius * Radius)
                        return 1;
                } else {

                    p1 = Pos[d1] - MinMaxVector[j][d1];
                    p2 = Pos[d2] - MinMaxVector[k][d2];

                    if (p1 * p1 + p2 * p2 < Radius * Radius)
                        return 1;
                }
            }
        }
    }

    return 0;
}
