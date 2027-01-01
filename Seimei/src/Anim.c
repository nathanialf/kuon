#include "Anim.h"
#include "ClothSimulator.h"
#include "Draw.h"
#include "Dss.h"
#include "Ene.h"
#include "KuonMsg.h"
#include "Main.h"
#include "MathUtil.h"
#include "Memory.h"
#include "Mic.h"
#include "Model.h"
#include "My.h"
#include "Vmd.h"
#include "menu/MenuTD.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/string.h"

/* The largest float: a start or an end that is the last frame. */
#define FLT_MAX 3.40282347e+38f

/* The smaller of two, of which one is evaluated twice. */
#define MIN(a, b) (((a) < (b)) ? (a) : (b)) /* derived name */

/* The objects of the model that are morph targets and so have no animation control. */
typedef struct {
    short Num;     /* 0 */
    short List[3]; /* 2 */
} MORPH_TARGET;    /* derived name */

static float HokanLinear(float CurFrame, float FrameNum);
static void GetAnimFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpPos,
                             sceVu0FVECTOR *lpAng, sceVu0FVECTOR *lpScl);
static void MasterMoveCalc(struct _mdlmng *lpMdlMng);
static void SetMorphTarget(VMDHEAD *lpVmdHead);
static struct _animCtrl *GetObjAnimCtrl(struct _animCtrl *lpAnimCtrl, int Index);
static void SetAnimLink(struct _animCtrl *lpAnimCtrl, struct _mi3_object_st *lpMi3Obj,
                        short ObjNum);
#ifdef VERSION_PAL
static void *GetAnimParam(struct _mdlmng *lpMdlMng, int AnimID);
#else
static ANIM_PARAM *GetAnimParam(struct _mdlmng *lpMdlMng, int AnimID);
#endif

static MORPH_TARGET MorphTargetMng;

/* MAKE_MATRIX with the matrix's address taken once, as the image does in PlayNoAnim.  Derived
   name. */
#define MAKE_MATRIX_AT(mat, pos, ang, scl)                                                         \
    {                                                                                              \
        sceVu0FVECTOR *_mat = (mat);                                                               \
        MAKE_MATRIX(_mat, pos, ang, scl);                                                          \
    }




/* The local matrix of an object.  Never emitted: expanded in PlayNoAnim, whose locals in .debug have
   none that keeps the address, which only a function's result gives.  Derived name. */
static sceVu0FVECTOR *GetLocalMat(struct _mdlmng *lpMdlMng, unsigned int Index)
{
    return lpMdlMng->lpLocalMat[Index];
}

void PlayNoAnim(struct _mdlmng *lpMdlMng)
{
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    VMDOBJ *lpVmdObj = lpVmdHead->lpObject;
    unsigned int i;

    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        MAKE_MATRIX_AT(GetLocalMat(lpMdlMng, i), lpVmdObj->Position, lpVmdObj->Angle,
                       lpVmdObj->Scale);

    }
}




















/* A Hermite curve from v0 to v1. */
void AnimCurve(float *ret, float *v0, float *v1, float *v0out, float *v1in, float tt)
{
    float tt2 = tt * tt;
    float tt3 = tt2 * tt;

    ret[0] = tt3 * (2.0f * v0[0] - 2.0f * v1[0] + v0out[0] + v1in[0]) +
             tt2 * (-v0[0] * 3.0f + 3.0f * v1[0] - 2.0f * v0out[0] - v1in[0]) + v0out[0] * tt +
             v0[0];
    ret[1] = tt3 * (2.0f * v0[1] - 2.0f * v1[1] + v0out[1] + v1in[1]) +
             tt2 * (-v0[1] * 3.0f + 3.0f * v1[1] - 2.0f * v0out[1] - v1in[1]) + v0out[1] * tt +
             v0[1];
    ret[2] = tt3 * (2.0f * v0[2] - 2.0f * v1[2] + v0out[2] + v1in[2]) + tt2 * (-v0[2] * 3.0f + 3.0f * v1[2] - 2.0f * v0out[2] - v1in[2]) + v0out[2] * tt +
             v0[2];
    ret[3] = 1.0f;
}






void AnimLinear(float *ret, float *v0, float *v1, float tt)
{
    ret[0] = v0[0] + tt * (v1[0] - v0[0]);
    ret[1] = v0[1] + tt * (v1[1] - v0[1]);
    ret[2] = v0[2] + tt * (v1[2] - v0[2]);
    ret[3] = 1.0f;
}





static float HokanLinear(float CurFrame, float FrameNum)
{
    if (FrameNum <= CurFrame)
        return 1.0f;
    return CurFrame / FrameNum;
}






void InitAnimCtrl(struct _mdlmng *lpMdlMng)
{

    MI3HEAD *lpMi3Head = (MI3HEAD *)((MI3_INDEX *)lpMdlMng->lpMdlData->lpMi3Index)->Offset;
    struct _mi3_object_st *lpMi3Obj = (struct _mi3_object_st *)(lpMi3Head + 1);
    MIC_HEAD *lpMicHead = lpMdlMng->lpMdlData->lpMicHead;
    unsigned int *lpObjGroup = lpMdlMng->lpMdlData->lpObjGroupID;
    int i;
    struct _animCtrl *lpAnimCtrl;
    sceVu0FMATRIX lm_mat;


    SetMorphTarget(lpMdlMng->lpMdlData->lpVmdHead);
    lpMi3Head->ObjectNum -= MorphTargetMng.Num;


    lpMdlMng->lpAnimCtrl = MemAlloc(lpMi3Head->ObjectNum * sizeof(struct _animCtrl));


    lpMdlMng->IndexAnim = 0;
    lpMdlMng->lpMi3Head = lpMi3Head;
    lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpMi3Obj++, lpAnimCtrl++) {
        memset(lpAnimCtrl, 0, sizeof(struct _animCtrl));

        lpAnimCtrl->NumFrame = 0.0f;
        lpAnimCtrl->StartFrame = 0.0f;
        lpAnimCtrl->EndFrame = lpMi3Head->FrameNum;
        lpAnimCtrl->MaxFrame = lpMi3Head->FrameNum;
        lpAnimCtrl->ObjId = lpMi3Obj->ObjectId;
        lpAnimCtrl->Loop = 0;
        lpAnimCtrl->lpMi3Head = lpMi3Head;
        lpAnimCtrl->lpMi3Obj = lpMi3Obj;
        lpAnimCtrl->lpVector = (ANIM_VECTOR *)lpMicHead->VectorOffset;
        SetAnimFrame(lpAnimCtrl, 0.0f);
        GetAnimFrameData(lpAnimCtrl, &lpAnimCtrl->Pos, &lpAnimCtrl->Ang, &lpAnimCtrl->Scl);

        sceVu0RotMatrixX(lm_mat, MRX1, NORM_ANGLE(lpAnimCtrl->Ang[0]));
        sceVu0RotMatrixZ(lm_mat, lm_mat, NORM_ANGLE(lpAnimCtrl->Ang[2]));
        sceVu0RotMatrixY(lm_mat, lm_mat, NORM_ANGLE(lpAnimCtrl->Ang[1]));
        sceVu0TransMatrix(lpAnimCtrl->LocalMat, lm_mat, lpAnimCtrl->Pos);

        lpAnimCtrl->Scl[0] = 1.0f;
        lpAnimCtrl->Scl[1] = 1.0f;
        lpAnimCtrl->Scl[2] = 1.0f;
        lpAnimCtrl->UserScl[0] = 1.0f;
        lpAnimCtrl->UserScl[1] = 1.0f;
        lpAnimCtrl->UserScl[2] = 1.0f;

        lpAnimCtrl->AnimSpeed = 1.0f;
        lpAnimCtrl->HokanFrame = 0.0f;


        lpAnimCtrl->ObjGroup = lpObjGroup ? lpObjGroup[i] : 1;

        lpAnimCtrl->lpHokanFunc = HokanLinear;













    }



    lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    lpMi3Obj = (struct _mi3_object_st *)(lpMi3Head + 1);
    SetAnimLink(lpAnimCtrl, lpMi3Obj, (int)lpMi3Head->ObjectNum);

}

/* Lists the objects that are morph targets.  Never emitted: expanded in InitAnimCtrl.  Derived
   name. */
static void SetMorphTarget(VMDHEAD *lpVmdHead)
{
    VMDOBJ *lpVmdObj = lpVmdHead->lpObject;
    int i;

    MorphTargetMng.Num = 0;
    for (i = 0; i < lpVmdHead->ObjectNum; i++, lpVmdObj++) {
        if (lpVmdObj->lpObjParam->MorphID % 10) {
            MorphTargetMng.List[MorphTargetMng.Num] = i;
            MorphTargetMng.Num++;
        }
    }
}

/* The control of an object of the file: the morph targets before it have none.  Never emitted:
   expanded in SetAnimLink.  Derived name. */
static struct _animCtrl *GetObjAnimCtrl(struct _animCtrl *lpAnimCtrl, int Index)
{
    int i;
    int Num = 0;

    for (i = 0; i < MorphTargetMng.Num; i++) {
        if (MorphTargetMng.List[i] < Index) {
            Num++;
        }
    }
    return &lpAnimCtrl[Index - Num];
}

/* Links the controls as the objects are linked.  Never emitted: expanded in InitAnimCtrl.  Derived
   name. */
static void SetAnimLink(struct _animCtrl *lpAnimCtrl, struct _mi3_object_st *lpMi3Obj, short ObjNum)
{
    int Num = ObjNum;
    struct _animCtrl *lpCtrl = lpAnimCtrl;
    struct _mi3_object_st *lpObj = lpMi3Obj;
    int Index;
    int i;

    for (i = 0; i < Num; i++, lpCtrl++, lpObj++) {
        Index = lpObj->lpChild - lpMi3Obj;
        if (Index > 0)
            lpCtrl->lpChild = GetObjAnimCtrl(lpAnimCtrl, Index);
        Index = lpObj->lpSibling - lpMi3Obj;
        if (Index > 0)
            lpCtrl->lpSibling = GetObjAnimCtrl(lpAnimCtrl, Index);
    }
}







































void SetAnimFrame(struct _animCtrl *lpAnimCtrl, float Frame)
{
    MI3TOD *lpTod = lpAnimCtrl->lpMi3Obj->lpTodData;
    unsigned int i;

    if (Frame > lpAnimCtrl->MaxFrame) lpAnimCtrl->NumFrame = lpAnimCtrl->MaxFrame;
    else lpAnimCtrl->NumFrame = Frame;
    lpAnimCtrl->PrevFrame = lpAnimCtrl->NumFrame - 1.0f;

    for (i = 0; i < lpAnimCtrl->lpMi3Obj->TodKeyNum - 1; i++, lpTod++) {
        if (Frame <= (lpTod + 1)->KeyFrame)
            break; }
    lpAnimCtrl->lpTod = lpTod;
}






unsigned int AddAnimFrame(struct _animCtrl *lpAnimCtrl, float AddFrame)
{
    MI3TOD *lpTod = lpAnimCtrl->lpMi3Obj->lpTodData;


    lpAnimCtrl->PrevFrame = lpAnimCtrl->NumFrame;
    lpAnimCtrl->NumFrame += AddFrame;

    if (lpAnimCtrl->NumFrame >= lpAnimCtrl->EndFrame) {
        if (lpAnimCtrl->Loop) {
            lpAnimCtrl->NumFrame = lpAnimCtrl->StartFrame + lpAnimCtrl->NumFrame - lpAnimCtrl->EndFrame;
            lpAnimCtrl->lpTod = lpAnimCtrl->lpMi3Obj->lpTodData;
        } else {










            lpAnimCtrl->NumFrame = lpAnimCtrl->EndFrame;
        }

    }






    if (lpAnimCtrl->NumFrame >= lpAnimCtrl->MaxFrame) {
        lpAnimCtrl->NumFrame = lpAnimCtrl->MaxFrame;
        return 0;
    }

    while (lpAnimCtrl->NumFrame >= (lpTod + 1)->KeyFrame)
        lpTod++;
    lpAnimCtrl->lpTod = lpTod;

    return 1;
}






static void GetAnimFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpPos,
                             sceVu0FVECTOR *lpAng, sceVu0FVECTOR *lpScl)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum;

    AnimCurve(*lpPos, lpAnimCtrl->lpVector[lpTod0->PositionIndex],
              lpAnimCtrl->lpVector[lpTod1->PositionIndex],
              lpAnimCtrl->lpVector[lpTod0->PosOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->PosInTanIndex], tt);


    AnimCurve(*lpAng, lpAnimCtrl->lpVector[lpTod0->AngleIndex],
              lpAnimCtrl->lpVector[lpTod1->AngleIndex],
              lpAnimCtrl->lpVector[lpTod0->AngOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->AngInTanIndex], tt);


    AnimLinear(*lpScl, lpAnimCtrl->lpVector[lpTod0->ScaleIndex],
               lpAnimCtrl->lpVector[lpTod1->ScaleIndex], tt);

}





static void GetAnimPosFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpPos, float AnimSpeed,
                                float Rate)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum;
    sceVu0FVECTOR WkVec;
    if (lpAnimCtrl->HokanFrame < AnimSpeed) {
        AnimCurve(*lpPos, lpAnimCtrl->lpVector[lpTod0->PositionIndex],
                  lpAnimCtrl->lpVector[lpTod1->PositionIndex],
                  lpAnimCtrl->lpVector[lpTod0->PosOutTanIndex],
                  lpAnimCtrl->lpVector[lpTod1->PosInTanIndex], tt);

    } else {



        AnimCurve(WkVec, lpAnimCtrl->lpVector[lpTod0->PositionIndex],
                  lpAnimCtrl->lpVector[lpTod1->PositionIndex],
                  lpAnimCtrl->lpVector[lpTod0->PosOutTanIndex],
                  lpAnimCtrl->lpVector[lpTod1->PosInTanIndex], tt);


        AnimLinear((float *)lpPos, (float *)lpPos, WkVec, Rate);
    }
}





static void GetAnimAngFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpAng, float AnimSpeed,
                                float Rate)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum;
    sceVu0FVECTOR WkVec;
    if (lpAnimCtrl->HokanFrame < AnimSpeed) {
        AnimCurve(*lpAng, lpAnimCtrl->lpVector[lpTod0->AngleIndex],
                  lpAnimCtrl->lpVector[lpTod1->AngleIndex],
                  lpAnimCtrl->lpVector[lpTod0->AngOutTanIndex],
                  lpAnimCtrl->lpVector[lpTod1->AngInTanIndex], tt);

    } else {



        AnimCurve(WkVec, lpAnimCtrl->lpVector[lpTod0->AngleIndex],
                  lpAnimCtrl->lpVector[lpTod1->AngleIndex],
                  lpAnimCtrl->lpVector[lpTod0->AngOutTanIndex],
                  lpAnimCtrl->lpVector[lpTod1->AngInTanIndex], tt);

        WkVec[0] = NORM_ANGLE(WkVec[0]);
        WkVec[1] = NORM_ANGLE(WkVec[1]);
        WkVec[2] = NORM_ANGLE(WkVec[2]);

        AnimLinear((float *)lpAng, (float *)lpAng, WkVec, Rate);
    }

    (*lpAng)[0] = NORM_ANGLE((*lpAng)[0]);
    (*lpAng)[1] = NORM_ANGLE((*lpAng)[1]);
    (*lpAng)[2] = NORM_ANGLE((*lpAng)[2]);
}





static void GetAnimSclFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpScl, float AnimSpeed,
                                float Rate)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum;
    float WkVec[4];
    if (lpAnimCtrl->HokanFrame < AnimSpeed) {
        AnimLinear(*lpScl, lpAnimCtrl->lpVector[lpTod0->ScaleIndex],
                   lpAnimCtrl->lpVector[lpTod1->ScaleIndex], tt);

        (*lpScl)[0] *= lpAnimCtrl->UserScl[0];
        (*lpScl)[1] *= lpAnimCtrl->UserScl[1];
        (*lpScl)[2] *= lpAnimCtrl->UserScl[2];
    } else {



        AnimLinear(WkVec, lpAnimCtrl->lpVector[lpTod0->ScaleIndex],
                   lpAnimCtrl->lpVector[lpTod1->ScaleIndex], tt);

        WkVec[0] *= lpAnimCtrl->UserScl[0];
        WkVec[1] *= lpAnimCtrl->UserScl[1];
        WkVec[2] *= lpAnimCtrl->UserScl[2];

        AnimLinear(*lpScl, *lpScl, WkVec, Rate);
    }
}





/* The master object moves by what the curve advances in the frame. */
static void GetMasterAnimPosFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpPos,
                                      float AnimSpeed, float Rate)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt1 = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum; /* derived name */
    float tt2 = (AnimSpeed + (lpAnimCtrl->NumFrame - lpTod0->KeyFrame)) /
                lpTod0->FrameNum; /* derived name */
    sceVu0FVECTOR Pos1, Pos2;








    AnimCurve(Pos1, lpAnimCtrl->lpVector[lpTod0->PositionIndex],
              lpAnimCtrl->lpVector[lpTod1->PositionIndex],
              lpAnimCtrl->lpVector[lpTod0->PosOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->PosInTanIndex], tt1);

    AnimCurve(Pos2, lpAnimCtrl->lpVector[lpTod0->PositionIndex],
              lpAnimCtrl->lpVector[lpTod1->PositionIndex],
              lpAnimCtrl->lpVector[lpTod0->PosOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->PosInTanIndex], tt2);



    Pos2[0] -= Pos1[0];
    Pos2[1] -= Pos1[1];
    Pos2[2] -= Pos1[2];
    if (lpAnimCtrl->HokanFrame < AnimSpeed || (lpAnimCtrl->Flag & ANIM_FLAG_DIRECT)) {
        memcpy(*lpPos, Pos2, sizeof(float[3]));
    } else {

        AnimLinear(*lpPos, *lpPos, Pos2, Rate);
    }
}






static void GetMasterAnimAngFrameData(struct _animCtrl *lpAnimCtrl, sceVu0FVECTOR *lpAng,
                                      float AnimSpeed, float Rate)
{
    MI3TOD *lpTod0 = lpAnimCtrl->lpTod;
    MI3TOD *lpTod1 = lpTod0 + 1;
    float tt1 = (lpAnimCtrl->NumFrame - lpTod0->KeyFrame) / lpTod0->FrameNum; /* derived name */
    float tt2 = (AnimSpeed + (lpAnimCtrl->NumFrame - lpTod0->KeyFrame)) /
                lpTod0->FrameNum; /* derived name */
    sceVu0FVECTOR Ang1, Ang2;
    AnimCurve(Ang1, lpAnimCtrl->lpVector[lpTod0->AngleIndex],
              lpAnimCtrl->lpVector[lpTod1->AngleIndex],
              lpAnimCtrl->lpVector[lpTod0->AngOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->AngInTanIndex], tt1);


    AnimCurve(Ang2, lpAnimCtrl->lpVector[lpTod0->AngleIndex],
              lpAnimCtrl->lpVector[lpTod1->AngleIndex],
              lpAnimCtrl->lpVector[lpTod0->AngOutTanIndex],
              lpAnimCtrl->lpVector[lpTod1->AngInTanIndex], tt2);



    Ang2[0] -= Ang1[0];
    Ang2[1] -= Ang1[1];
    Ang2[2] -= Ang1[2];
    Ang2[0] = NORM_ANGLE(Ang2[0]);
    Ang2[1] = NORM_ANGLE(Ang2[1]);
    Ang2[2] = NORM_ANGLE(Ang2[2]);
    if (lpAnimCtrl->HokanFrame < AnimSpeed || (lpAnimCtrl->Flag & ANIM_FLAG_DIRECT)) {
        memcpy(*lpAng, Ang2, sizeof(float[3]));
    } else {

        AnimLinear(*lpAng, *lpAng, Ang2, Rate);
        (*lpAng)[0] = NORM_ANGLE((*lpAng)[0]);
        (*lpAng)[1] = NORM_ANGLE((*lpAng)[1]);
        (*lpAng)[2] = NORM_ANGLE((*lpAng)[2]);
    }
}






static void UpdateAnimLocalMatrix(struct _animCtrl *lpAnimCtrl)
{
    if (!(lpAnimCtrl->Flag & ANIM_FLAG_LOCAL)) {

        MAKE_MATRIX(lpAnimCtrl->LocalMat, lpAnimCtrl->Pos, lpAnimCtrl->Ang, lpAnimCtrl->Scl);
    }
}











































































































void PlayMi3(struct _mdlmng *lpMdlMng)
{ struct _animCtrl *lpAnimCtrl;
    if (!lpMdlMng->bUse)
        return;

    switch (lpMdlMng->lpMdlData->MdlType) {
    case MDLTYPE_OBJ:
    case MDLTYPE_ITEM:
        if (!CheckDrawModel(lpMdlMng) || lpMdlMng->bErase) return;
        break;
    case MDLTYPE_ENE:
    case MDLTYPE_EQUIP:
        if (GameSt.GameMode != GAME_MODE_MINIGAME) {
            if (CheckEneStop(lpMdlMng))
                return;
            if (!KnMsgMng_CheckMsgNone())
                return;
        }
        break;


    case MDLTYPE_SFX:
        break;
    }


    if (!lpMdlMng->lpMi3Head) {
        if (!lpMdlMng->bPresetMatrix) {
            PlayNoAnim(lpMdlMng);
        }
    } else {
        lpAnimCtrl = lpMdlMng->lpAnimCtrl;



        if (GameSt.Pause)
            return;
        if (Menu_TD_IsPlay())
            return;













        if (lpAnimCtrl && lpAnimCtrl->PrevFrame == lpAnimCtrl->EndFrame && lpAnimCtrl->NumFrame == lpAnimCtrl->PrevFrame)
            return;

        CalcMasterMoveMi3Matrix(lpMdlMng);
    }



    UpdateWorldMatrixInAnim(lpMdlMng);


    if (GameSt.Pause || Menu_TD_IsPlay()) {

        CsMngRtaSetMat((unsigned int)lpMdlMng, MRX1, 0);
    } else {


        if (((VMDHEAD *)lpMdlMng->lpMdlData->lpVmdHead)->lpHeadParam->ClothDataID) {
            if (!lpMdlMng->bErase) CsMngRtaUpdate((unsigned int)lpMdlMng);
        }
    }


    if (lpMdlMng->lpMdlData->lpDss) DssPlay(lpMdlMng);
}

/* The parameters of an animation, or NULL.  Derived name: expanded where it is called. */
#ifdef VERSION_PAL
static void *GetAnimParam(struct _mdlmng *lpMdlMng, int AnimID)
#else
static ANIM_PARAM *GetAnimParam(struct _mdlmng *lpMdlMng, int AnimID)
#endif
{
    int High, Low, Mid;
    ANIM_PARAM *lpAnimParam = lpMdlMng->lpMdlData->lpAnimParam;

    High = MIN(lpMdlMng->lpMdlData->MaxAnimParam - 1, AnimID);
    if (High < 0)
        return NULL;
    if (lpAnimParam[High].ID == AnimID)
        return &lpAnimParam[High];

    Low = 0;
    while (Low < High) {
        Mid = (Low + High) / 2;
        if (lpAnimParam[Mid].ID < AnimID)
            Low = Mid + 1;
        else
            High = Mid;
    }
    return (lpAnimParam[Low].ID == AnimID) ? &lpAnimParam[Low] : NULL;
}





























static void CalcMi3ObjectMatrix(struct _animCtrl *lpAnimCtrl, float AnimSpeed, float HokanRate)
{


    if (!lpAnimCtrl->ClothJoint) {


        GetAnimPosFrameData(lpAnimCtrl, &lpAnimCtrl->Pos, AnimSpeed, HokanRate);
        GetAnimAngFrameData(lpAnimCtrl, &lpAnimCtrl->Ang, AnimSpeed, HokanRate);
        GetAnimSclFrameData(lpAnimCtrl, &lpAnimCtrl->Scl, AnimSpeed, HokanRate);

        UpdateAnimLocalMatrix(lpAnimCtrl); }
}






void CalcMasterMoveMi3Matrix(struct _mdlmng *lpMdlMng)
{
    unsigned int i;
    MI3HEAD *lpMi3Head = lpMdlMng->lpMi3Head;
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    float AnimSpeed = lpMdlMng->AnimSpeed;
    float HokanRate;

    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++) {
        if (lpAnimCtrl->Flag & ANIM_FLAG_OFF)
            continue;

        HokanRate = lpAnimCtrl->lpHokanFunc(AnimSpeed, lpAnimCtrl->HokanFrame);

        /* MasterMove has done the position and the angle of the master object. */
        if (i == 0) {

            GetAnimSclFrameData(lpAnimCtrl, &lpAnimCtrl->Scl, AnimSpeed, HokanRate);
            UpdateAnimLocalMatrix(lpAnimCtrl);
        } else {

            CalcMi3ObjectMatrix(lpAnimCtrl, AnimSpeed, HokanRate);
        }


        lpAnimCtrl->HokanFrame -= AnimSpeed;
        if (lpAnimCtrl->HokanFrame < 0.0f) lpAnimCtrl->HokanFrame = 0.0f;






        lpAnimCtrl->State = lpMdlMng->AnimState;



        switch (lpAnimCtrl->State) {
        case 0:
            AddAnimFrame(lpAnimCtrl, AnimSpeed);
            break;

        case 1:
            break;
        }
    }
}






void MasterMove(struct _mdlmng *lpMdlMng)
{


    if (!lpMdlMng->bUse || !lpMdlMng->lpMi3Head) return;




    if (lpMdlMng->AnimState != 2)

        MasterMoveCalc(lpMdlMng);
}






static void MasterMoveCalc(struct _mdlmng *lpMdlMng)
{
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    float AnimSpeed = lpMdlMng->AnimSpeed;


    float HokanRate = lpAnimCtrl->lpHokanFunc(AnimSpeed, lpAnimCtrl->HokanFrame);

    GetMasterAnimPosFrameData(lpAnimCtrl, &lpAnimCtrl->Pos, AnimSpeed, HokanRate);
    GetMasterAnimAngFrameData(lpAnimCtrl, &lpAnimCtrl->Ang, AnimSpeed, HokanRate);

    lpMdlMng->Ang[0] += lpAnimCtrl->Ang[0];
    lpMdlMng->Ang[1] += lpAnimCtrl->Ang[1];
    lpMdlMng->Ang[2] += lpAnimCtrl->Ang[2];
    lpMdlMng->Ang[0] = NORM_ANGLE(lpMdlMng->Ang[0]);
    lpMdlMng->Ang[1] = NORM_ANGLE(lpMdlMng->Ang[1]);
    lpMdlMng->Ang[2] = NORM_ANGLE(lpMdlMng->Ang[2]);
    switch (lpMdlMng->lpMdlData->MdlType) {
    case MDLTYPE_DRAMA:

        if (!(lpAnimCtrl->Flag & ANIM_FLAG_NO_MOVE)) {
            lpMdlMng->Pos[0] += lpAnimCtrl->Pos[0];
            lpMdlMng->Pos[2] += lpAnimCtrl->Pos[2];
        }
        lpMdlMng->Pos[1] += lpAnimCtrl->Pos[1];
        break;
    default:

        if (!(lpAnimCtrl->Flag & ANIM_FLAG_NO_MOVE)) {
            lpMdlMng->Pos[0] += lpMdlMng->Scl[0] * (lpAnimCtrl->Pos[0] * cosf(lpMdlMng->Ang[1]) +
                                                    lpAnimCtrl->Pos[2] * sinf(lpMdlMng->Ang[1]));
            lpMdlMng->Pos[2] += lpMdlMng->Scl[2] * (-lpAnimCtrl->Pos[0] * sinf(lpMdlMng->Ang[1]) +
                                                    lpAnimCtrl->Pos[2] * cosf(lpMdlMng->Ang[1]));
        }
        lpMdlMng->Pos[1] += lpAnimCtrl->Pos[1] * lpMdlMng->Scl[1];
        break;
    }
}

/* The frame of a start or an end: FLT_MAX is the last one of the file.  Derived name. */
#define PARAM_FRAME(Param, Num)                                                                    \
    (((Param).FrmType == 0) ? (((Param).Value == FLT_MAX) ? (Num) : (Param).Value) : 0.0f)


unsigned int ChangeAnimParam(struct _mdlmng *lpMdlMng, int AnimDataID, float Start)
{
    MIC_HEAD *lpMicHead = lpMdlMng->lpMdlData->lpMicHead;
    MI3_INDEX *lpMi3Index = lpMdlMng->lpMdlData->lpMi3Index;
    MI3HEAD *lpMi3Head;
    struct _mi3_object_st *lpMi3Obj;
#ifdef VERSION_PAL
    ANIM_PARAM *lpAnimParam;
    struct _animCtrl *lpAnimCtrl;
    int i;
    float StartFrame, EndFrame;
    float CurFrame;
#else
    struct _animCtrl *lpAnimCtrl;
    int i;
    float CurFrame;
    float StartFrame, EndFrame;
    ANIM_PARAM *lpAnimParam;
#endif

    if (!lpMdlMng->lpMdlData->lpAniHead) return 0;

    lpAnimParam = GetAnimParam(lpMdlMng, AnimDataID);
    if (!lpAnimParam)




        return 0;










    lpMi3Head = (MI3HEAD *)lpMi3Index[lpAnimParam->DataId].Offset;
    lpMi3Obj = (struct _mi3_object_st *)(lpMi3Head + 1);













#ifdef VERSION_PAL
    if (lpAnimParam->StartFrame.FrmType == 0)
        StartFrame = (lpAnimParam->StartFrame.Value == FLT_MAX) ? lpMi3Head->FrameNum
                                                                : lpAnimParam->StartFrame.Value;
    else
        StartFrame = 0.0f;
    if (lpAnimParam->EndFrame.FrmType == 0)
        EndFrame = (lpAnimParam->EndFrame.Value == FLT_MAX) ? lpMi3Head->FrameNum
                                                                : lpAnimParam->EndFrame.Value;
    else
        EndFrame = 0.0f;
#else
    StartFrame = PARAM_FRAME(lpAnimParam->StartFrame, lpMi3Head->FrameNum);
    EndFrame = PARAM_FRAME(lpAnimParam->EndFrame, lpMi3Head->FrameNum);
#endif

    lpMdlMng->IndexAnim = AnimDataID;
    lpMdlMng->lpMi3Head = lpMi3Head;
    lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++, lpMi3Obj++) {

        if (!(lpAnimCtrl->ObjGroup & lpAnimParam->AnimGroup))
            continue;
        else if (lpAnimCtrl->Flag & ANIM_FLAG_OFF) continue;
        else if (lpAnimCtrl->Flag & ANIM_FLAG_KEEP)
            continue;

        CurFrame = lpAnimCtrl->NumFrame;


        lpAnimCtrl->StartFrame = StartFrame;
        lpAnimCtrl->EndFrame = EndFrame;
        lpAnimCtrl->MaxFrame = lpMi3Head->FrameNum;
        lpAnimCtrl->Loop = lpAnimParam->bLoop;
        lpAnimCtrl->lpMi3Head = lpMi3Head;
        lpAnimCtrl->lpMi3Obj = lpMi3Obj;
        lpAnimCtrl->lpVector = (ANIM_VECTOR *)lpMicHead->VectorOffset;

        /* A negative start goes on from the frame of now. */
        if (Start < 0.0f) SetAnimFrame(lpAnimCtrl, CurFrame);
        else SetAnimFrame(lpAnimCtrl, Start);



        lpAnimCtrl->HokanFrame = lpAnimParam->HokanFrame;



        lpAnimCtrl->AnimSpeed = 1.0f;





    }
    return 1;
}






unsigned int CheckAnimParam(struct _mdlmng *lpMdlMng, int AnimID)
{
    return GetAnimParam(lpMdlMng, AnimID) != NULL;








}






unsigned int CheckAnimEndFrame(struct _animCtrl *lpAnimCtrl)
{
    if (lpAnimCtrl->Loop) {

        if (lpAnimCtrl->NumFrame >= lpAnimCtrl->EndFrame - 1.0f) return 1;
    } else {

        if (lpAnimCtrl->NumFrame >= lpAnimCtrl->EndFrame) return 1;
    }
    return 0;
}






unsigned int CheckAnimNumFrame(struct _animCtrl *lpAnimCtrl, float frame)
{
    if (lpAnimCtrl->PrevFrame < frame && frame <= lpAnimCtrl->NumFrame) return 1;
    return 0;
}



























void SetMasterInitial(struct _mdlmng *lpMdlMng)
{
    struct _mi3_object_st *lpMi3Obj;
    ANIM_VECTOR *lpVector;

    if (!lpMdlMng->lpMi3Head)
        return;

    lpMi3Obj = (struct _mi3_object_st *)((MI3HEAD *)lpMdlMng->lpMi3Head + 1);

    lpVector = (ANIM_VECTOR *)((MIC_HEAD *)lpMdlMng->lpMdlData->lpMicHead)->VectorOffset;


    memcpy(lpMdlMng->Pos, lpVector[lpMi3Obj->InitPositionIndex], sizeof(float[3]));
    memcpy(lpMdlMng->Ang, lpVector[lpMi3Obj->InitAngleIndex], sizeof(float[3]));




}






void SetHokanFrame(struct _mdlmng *lpMdlMng, float HokanFrame)
{
    MI3HEAD *lpMi3Head = lpMdlMng->lpMi3Head;
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    int i;

    if (!lpAnimCtrl)
        return;
    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++) {
        lpAnimCtrl->HokanFrame = HokanFrame;
    }
}





/* Marks the objects the cloth simulation moves. */
void SetClothJointFlag(struct _mdlmng *lpMdlMng)
{
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    VMDHEAD *lpVmdHead = lpMdlMng->lpMdlData->lpVmdHead;
    int i;

    if (lpAnimCtrl && lpVmdHead->lpHeadParam->ClothDataID) {
        for (i = 0; i < lpVmdHead->ObjectNum; i++, lpAnimCtrl++) {
            lpAnimCtrl->ClothJoint = CsMngCheckClothJoint((unsigned int)lpMdlMng, lpAnimCtrl->ObjId);
        }
    }
}






void SetAnimUserScale(struct _mdlmng *lpMdlMng, int ObjId, float *Scale)
{
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;

    lpAnimCtrl += ObjId;
    sceVu0CopyVector(lpAnimCtrl->UserScl, Scale);
}






void SetAnimInitData(struct _mdlmng *lpMdlMng)
{
    MI3HEAD *lpMi3Head = lpMdlMng->lpMi3Head;
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    struct _mi3_object_st *lpMi3Obj;
    ANIM_VECTOR *lpVector;
    int i;

    if (!lpAnimCtrl)
        return;
    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++) {
        lpVector = lpAnimCtrl->lpVector;
        lpMi3Obj = lpAnimCtrl->lpMi3Obj;

        memcpy(lpAnimCtrl->Pos, lpVector[lpMi3Obj->InitPositionIndex], sizeof(float[3]));
        memcpy(lpAnimCtrl->Ang, lpVector[lpMi3Obj->InitAngleIndex], sizeof(float[3]));



    }
}






void SetAnimLastFrame(struct _mdlmng *lpMdlMng)
{
    MI3HEAD *lpMi3Head = lpMdlMng->lpMi3Head;
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    int i;

    if (!lpAnimCtrl)
        return;
    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++) {
        lpAnimCtrl->HokanFrame = 0.0f;
        SetAnimFrame(lpAnimCtrl, lpAnimCtrl->EndFrame);
    }
}






void UpdateWorldMatrixInAnim(struct _mdlmng *lpMdlMng)
{
    sceVu0FMATRIX lw_mat;

    if (lpMdlMng->bPresetMatrix)
        return;
    if (lpMdlMng->bUseWorldMat) {
        sceVu0CopyMatrix(lw_mat, lpMdlMng->WorldMat);
    } else {

        MAKE_MATRIX(lw_mat, lpMdlMng->Pos, lpMdlMng->Ang, lpMdlMng->Scl);
    }
    /* A weapon hangs on the player's wrist. */
    if (!lpMdlMng->lpMi3Head) {
        if (lpMdlMng->lpMdlData->MdlType == MDLTYPE_WEP) {
            struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];


            UpdateWorldMatrixNoAnim(lpMdlMng, lpMy->lpObjMat[((MY_CTRL *)lpMy->lpCtrlSt)->WristObjId]);
        } else {

            UpdateWorldMatrixNoAnim(lpMdlMng, lw_mat);
        }
    } else {









        if (lpMdlMng->lpMdlData->MdlType == MDLTYPE_WEP) {
            struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];


            UpdateWorldMatrixWithAnim(lpMdlMng, lpMdlMng->lpAnimCtrl,
                                      lpMy->lpObjMat[((MY_CTRL *)lpMy->lpCtrlSt)->WristObjId]);
        } else {

            UpdateWorldMatrixWithAnim(lpMdlMng, lpMdlMng->lpAnimCtrl, lw_mat);
        }
    }


}





/* Puts the model on the frame it is at. */
void ReCalcMi3Matrix(struct _mdlmng *lpMdlMng)
{
    unsigned int i;
    MI3HEAD *lpMi3Head = lpMdlMng->lpMi3Head;
    struct _animCtrl *lpAnimCtrl = lpMdlMng->lpAnimCtrl;
    float AnimSpeed = lpMdlMng->AnimSpeed;
    float NumFrames = lpAnimCtrl->NumFrame;
    float HokanRate;

    for (i = 0; i < lpMi3Head->ObjectNum; i++, lpAnimCtrl++) {

        SetAnimFrame(lpAnimCtrl, NumFrames);

        lpAnimCtrl->HokanFrame = 0.0f;

        HokanRate = lpAnimCtrl->lpHokanFunc(AnimSpeed, lpAnimCtrl->HokanFrame);


        if (i == 0) {
            GetMasterAnimPosFrameData(lpAnimCtrl, &lpAnimCtrl->Pos, AnimSpeed, HokanRate);
            GetMasterAnimAngFrameData(lpAnimCtrl, &lpAnimCtrl->Ang, AnimSpeed, HokanRate);
            GetAnimSclFrameData(lpAnimCtrl, &lpAnimCtrl->Scl, AnimSpeed, HokanRate);
            UpdateAnimLocalMatrix(lpAnimCtrl);
        } else {

            CalcMi3ObjectMatrix(lpAnimCtrl, AnimSpeed, HokanRate);
        }
    }
}
