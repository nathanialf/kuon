#include "Object.h"
#include "Anim.h"
#include "Blast.h"
#include "Camera.h"
#include "Draw.h"
#include "Dss.h"
#include "Ene.h"
#include "Game.h"
#include "Hmd.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "MovePath.h"
#include "MyAct.h"
#include "Param.h"
#include "PointLight.h"
#include "Script.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdlib.h"
#include "menu/MenuTD.h"
#include "sfx/Sfx.h"
#include "sfx/SfxPLight.h"

/* Derived names: who moves an object, in CtrlMode. */
#define OBJ_CTRL_PATH 1
#define OBJ_CTRL_TALK 2
#define OBJ_CTRL_FOLLOW 3
#define OBJ_CTRL_APPEAR 4

static ENEPARAM DmyObjPrm;
static void (*ObjPrmInitFunc[50])();
static void (*ObjPrmProcFunc[50])();

static void ObjPlay(struct _mdlmng *lpObj);
static void SetDoorProc(struct _mdlmng *lpDoor, unsigned int AnimID, struct _mdlmng *lpChar);
static int CheckDoorSeal(void *lpEventData);
static void ObjPrmInitFunc_SaveBoat(struct _mdlmng *lpObj);
static void ObjPrmProcFunc_SaveBoat(struct _mdlmng *lpObj);
static void ObjPrmInitFunc_BigMonkey(struct _mdlmng *lpObj);
static void ObjPrmProcFunc_BigMonkey(struct _mdlmng *lpObj);
static void ObjPrmInitFunc_CaveFace(struct _mdlmng *lpObj);
static void ObjPrmProcFunc_CaveFace(struct _mdlmng *lpObj);
static void ObjMovePathProc(struct _mdlmng *lpObj);
static void ObjTalkProc(struct _mdlmng *lpObj);
static void ObjFollowTargetProc(struct _mdlmng *lpObj);
static void ObjDoorProc(struct _mdlmng *lpObj);
static struct _EVT_DATA_ST *GetDoorEvent(struct _mdlmng *lpObj);
static void ObjAppearProc(struct _mdlmng *lpObj);

void SetObjFunc(void)
{
    int i;





























    for (i = 0; i < 50; i++) {
        ObjPrmInitFunc[i] = NULL;
        ObjPrmProcFunc[i] = NULL;
    }

    ObjPrmInitFunc[11] = ObjPrmInitFunc_SaveBoat;
    ObjPrmProcFunc[11] = ObjPrmProcFunc_SaveBoat;
    ObjPrmInitFunc[22] = ObjPrmInitFunc_BigMonkey;
    ObjPrmProcFunc[22] = ObjPrmProcFunc_BigMonkey;
    ObjPrmInitFunc[24] = ObjPrmInitFunc_CaveFace;
    ObjPrmProcFunc[24] = ObjPrmProcFunc_CaveFace;
}






void InitObjFunc(void)
{
    struct _mdlmng *lpObj;
    ENEPARAM *lpPrm;

    for (lpObj = &MdlMng[MDLMNG_OBJ]; lpObj != &MdlMng[MDLMNG_ITEM]; lpObj++) {
        if (!lpObj->bUse) continue;
        lpPrm = lpObj->lpMdlData->lpPrm;
        if (lpPrm) {
            if (ObjPrmInitFunc[lpPrm->no])
                ObjPrmInitFunc[lpPrm->no](lpObj);
        }
    }
}






void ObjAppear(int ObjDataIndex, struct _mdlmng *lpObj, float *Pos, float *Ang, float *Scl)
{
    ENEPARAM *lpPrm;


    if (SetMdlMng(lpObj, &MdlData[ObjDataIndex + MDLDATA_OBJ])) {

        sceVu0CopyVector(lpObj->Pos, Pos);
        lpObj->Pos[3] = 1.0f;
        sceVu0CopyVector(lpObj->PosB, lpObj->Pos);
        sceVu0CopyVector(lpObj->Ang, Ang);
        sceVu0CopyVector(lpObj->AngB, lpObj->Ang);
        sceVu0CopyVector(lpObj->Scl, Scl);
        lpObj->hSfxPLight = 0xffff;


        lpObj->lpParts = GetMapPartsInfo(PARTS_OBJ, lpObj - &MdlMng[MDLMNG_OBJ]);


        lpPrm = lpObj->lpMdlData->lpPrm;
        if (lpPrm == NULL) {
            lpPrm = &DmyObjPrm;
            lpPrm->hitR = 90;
            lpPrm->hitH = 160;
            lpPrm->scale = 100;
            lpPrm->shadowSize = 100;
            lpPrm->shadowHigh = 0;
        }
        lpObj->lpMdlData->lpPrm = lpPrm;


        sceVu0ScaleVectorXYZ(lpObj->Scl, lpObj->Scl, lpPrm->scale / 100.0f);

        lpObj->HitSize = lpPrm->hitR / 100.0f * lpObj->Scl[0];
        lpObj->HitHigh = lpPrm->hitH / 100.0f * lpObj->Scl[1];
        lpObj->ShadowSize = lpPrm->shadowSize / 100.0f * lpObj->Scl[0];
        lpObj->ShadowHigh = lpPrm->shadowHigh / 100.0f * lpObj->Scl[0];


        PlayMi3(lpObj);
        if (lpObj->lpMdlData->lpDss) DssPlay4Init(lpObj);

        if (lpObj->lpMdlData->lpAniHead) {
            ReCalcMi3Matrix(lpObj);
            UpdateWorldMatrixInAnim(lpObj);
        }


        if (GameSt.sceneNo == 10) {

            switch (((struct _OBJ_DATA_ST *)((MAP_PARTS_INFO *)lpObj->lpParts)->MapObjData)->CtrlId) {
            case 32:
                lpObj->bUseMdlLight = 2;
                lpObj->LightDir[0] = -1.0f;
                lpObj->LightDir[1] = 0.0f;
                lpObj->LightDir[2] = 0.0f;
                break;
            case 26:
                if (lpObj->lpMdlData->DropShadow)
                    lpObj->lpMdlData->DropShadow = 2;
                break;
            }
        }

        if (GameSt.sceneNo == 51) {

            switch (((struct _OBJ_DATA_ST *)((MAP_PARTS_INFO *)lpObj->lpParts)->MapObjData)->CtrlId) {
            case 4:
            case 9:
            case 43:
                lpObj->bUseMdlLight = 2;
                lpObj->LightDir[0] = 0.0f;
                lpObj->LightDir[1] = 0.0f;
                lpObj->LightDir[2] = -1.0f;
                break;
            case 55:
                if (lpObj->lpMdlData->DropShadow)
                    lpObj->lpMdlData->DropShadow = 2;
                break;
            }
        }

        if (GameSt.sceneNo == 53) {

            switch (((struct _OBJ_DATA_ST *)((MAP_PARTS_INFO *)lpObj->lpParts)->MapObjData)->CtrlId) {
            case 36:
                lpObj->Flags |= 4;
                break; }
        }
    }
}






void ObjPlayAll(void)
{
    struct _mdlmng *lpObj;


    if (GameSt.Pause)
        return;
    if (Menu_TD_IsPlay())
        return;

    for (lpObj = &MdlMng[MDLMNG_OBJ]; lpObj != &MdlMng[MDLMNG_ITEM]; lpObj++) {
        if (lpObj->bUse)
            ObjPlay(lpObj);
    }


    for (lpObj = &MdlMng[MDLMNG_ITEM]; lpObj != &MdlMng[MDLMNG_MY]; lpObj++) {
        if (lpObj->bUse)
            ObjPlay(lpObj);
    }
}






static void ObjPlay(struct _mdlmng *lpObj)
{


    ENEPARAM *lpObjPrm = lpObj->lpMdlData->lpPrm;

















    sceVu0CopyVector(lpObj->PosB, lpObj->Pos);
    sceVu0CopyVector(lpObj->AngB, lpObj->Ang);


    SetModelEraseByMapDraw(lpObj);


    ObjDoorProc(lpObj);


    if (lpObjPrm && ObjPrmProcFunc[lpObjPrm->no]) ObjPrmProcFunc[lpObjPrm->no](lpObj);


    UpdateObjectPointLight(lpObj);


    if (lpObj->hSfxPLight != 0xffff)
        SfxPLight_SetPos(lpObj->hSfxPLight, lpObj->Pos);



    MdlFadeProc(lpObj);


    ObjTalkProc(lpObj);


    ObjMovePathProc(lpObj);


    ObjFollowTargetProc(lpObj);


    ObjAppearProc(lpObj);


    MasterMove(lpObj);

    switch (lpObj->CtrlMode) {
    case OBJ_CTRL_PATH:
    case OBJ_CTRL_FOLLOW:

        if (lpObj->GravOff == 0) lpObj->Pos[1] += 0.1f;

        if (lpObj->MapHitOff == 0) lpObj->HitFlag = CheckHitMapGetMdlMng(lpObj, lpObj->lpHitMap);




















        break;
    }
}






void CheckDoorOpen(void *lpEventData, int AnimID)
{
    struct _EVT_DATA_ST *lpEvent = lpEventData;
    int DoorObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEvent->FollowId);
    struct _mdlmng *lpDoor = &MdlMng[DoorObjIndex + MDLMNG_OBJ];
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];




    if (KnMsgMng_CheckMsgNone())
        if (lpDoor->IndexAnim != AnimID) {
            if (CheckDoorSeal(lpEvent))
                return;

            ChangeAnimParam(lpDoor, (unsigned short)AnimID, 0.0f);
            SetDoorProc(lpDoor, AnimID, lpMy);

            lpDoor->Target.lpMdl = NULL;

            if (lpEvent->EventData3 > 0) {
                int BloodObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEvent->EventData3);
                struct _mdlmng *lpBlood = &MdlMng[BloodObjIndex + MDLMNG_OBJ];
                if (lpBlood->bUse) {
                    ChangeAnimParam(lpBlood, (unsigned short)AnimID, 0.0f);

                    lpDoor->Target.lpMdl = lpBlood; }
            }
        }
}






static void SetDoorProc(struct _mdlmng *lpDoor, unsigned int AnimID, struct _mdlmng *lpChar)
{
    ENEPARAM *lpDoorPrm = lpDoor->lpMdlData->lpPrm;
    sceVu0FVECTOR Pos, Ang;
    float AngY;
    float Dist = 0.35f;
    unsigned short MyAnimID;
    unsigned char DoorType = 0;
    float CamHigh, CamAngX;

    SetCamCtrlMode(CAM_CTRL_EVENT);

    if (lpDoorPrm && lpDoorPrm->no == 20) {

        if (AnimID == 1) {
            AngY = lpDoor->Ang[1];
            MyAnimID = 92;
        }
        else {
            AngY = lpDoor->Ang[1] + PI;
            MyAnimID = 91;
        }
    }
    else if (lpDoorPrm && lpDoorPrm->no == 19) {

        if (AnimID == 1 || AnimID == 10) {
            AngY = lpDoor->Ang[1];
            MyAnimID = 90;
            if (GameSt.PlayerId == 1) Dist = 0.45f;

            DoorType = 1;
        }
        else {
            AngY = lpDoor->Ang[1] + PI;
            MyAnimID = 94;
            Dist = 0.55f;
        }
    }

    else {
        switch (GameSt.PlayerId) {
        case 0:
            if (AnimID == 1) AngY = lpDoor->Ang[1];
            else AngY = lpDoor->Ang[1] + PI;
            break;
        case 1:
            if (AnimID == 10) AngY = lpDoor->Ang[1];
            else AngY = lpDoor->Ang[1] + PI;
            Dist = 0.45f;
            break;
        case 2:
            if (AnimID == 20) AngY = lpDoor->Ang[1];
            else AngY = lpDoor->Ang[1] + PI;
            Dist = 0.45f;
            break;
        }
        MyAnimID = 90;
    }




























    if (lpDoorPrm && lpDoorPrm->no == 19) {

        CamHigh = 0.7f;
        CamAngX = 2.0f;
    }
    else {
        CamHigh = 2.2f;
        CamAngX = -14.0f;
    }


    Pos[0] = lpDoor->Pos[0] - 3.0f * sinf(AngY);
    Pos[2] = lpDoor->Pos[2] - 3.0f * cosf(AngY);
    Pos[1] = lpDoor->Pos[1] - CamHigh;
    Pos[3] = 1.0f;
    Ang[0] = DEG2RAD(CamAngX);
    Ang[1] = AngY;
    Ang[2] = 0.0f;
    Ang[3] = 0.0f;



    SetCameraPos(Pos);
    SetCameraAng(Ang);


    SetCameraFov(DEG2RAD(47.0f));

    DrawCalcView();

    Pos[0] = lpDoor->Pos[0] - Dist * sinf(AngY);
    Pos[2] = lpDoor->Pos[2] - Dist * cosf(AngY);
    Pos[1] = lpChar->Pos[1];
    CamAngX = Ang[1] += PI;


    SetMyDoor(lpChar, &Pos, CamAngX, MyAnimID, DoorType);
}






void InitFadeObj(int ObjId, int Flag)
{
    int ObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, ObjId);
    struct _mdlmng *lpObj = &MdlMng[ObjIndex + MDLMNG_OBJ];

    if (CheckEventFlag(Flag)) {

        lpObj->Alpha = 0.0f;
        lpObj->State[0] = 1;
    }
}









static int CheckDoorSeal(void *lpEventData)
{
    struct _EVT_DATA_ST *lpEvent = lpEventData;
    int SealObjIndex;
    struct _mdlmng *lpSeal;
    sceVu0FVECTOR pos;




    if (lpEvent->EventData1 == 0) return 0;

    SealObjIndex = GetMdlMngIndexByCtrlId(PARTS_OBJ, lpEvent->EventData2);
    lpSeal = &MdlMng[SealObjIndex + MDLMNG_OBJ];


    if (lpSeal->State[0]) return 0;

    if (ItemMng_GetItemNum_Direct(lpEvent->EventData1 + 12000)) {
        KnMsgMng_SendMsg(lpEvent->EventData1 + 110);

        SetMdlFade(lpSeal, 2, 0.02f);
        lpSeal->State[0] = 1;


        sceVu0AddVector(pos, lpSeal->Pos, (sceVu0FVECTOR){0.0f, -1.3f, 0.0f, 0.0f});
        SFX_Create_OnAng(53, pos, lpSeal->Ang);

        if (lpEvent->EventSaveFlag) SetEventFlag(lpEvent->EventSaveFlag);
        if (lpEvent->EventSaveFlag2) ResetEventFlag(lpEvent->EventSaveFlag2);
        return 1;
    }
    else {
        KnMsgMng_SendMsg(lpEvent->EventData1 + 100);
        return 1;
    }

}




/* Gives the camera back once the door has swung.
   Derived name: the image has no copy of this function. */
static void ObjDoorProc(struct _mdlmng *lpObj)
{
    struct _EVT_DATA_ST *lpEvent = GetDoorEvent(lpObj);
    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;

    if (lpEvent) {
        switch (lpObj->IndexAnim) {
        case 1:
        case 2:
        case 10:
        case 11:
        case 20:
        case 21:
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                SetCamCtrlMode(CAM_CTRL_PATH);
                ChangeAnimParam(lpObj, 0, 0.0f);
                if (lpObj->Target.lpMdl) {
                    ChangeAnimParam(lpObj->Target.lpMdl, 0, 0.0f);
                    lpObj->Target.lpMdl = NULL;
                }
            }
            break;
        }
    }
}




/* The door event an object carries.
   Derived name: the image has no copy of this function. */
static struct _EVT_DATA_ST *GetDoorEvent(struct _mdlmng *lpObj)
{
    if (lpObj->lpEventData && ((struct _EVT_DATA_ST *)lpObj->lpEventData)->EventKind == 3)
        return lpObj->lpEventData;
    return NULL;
}


















static void ObjPrmInitFunc_SaveBoat(struct _mdlmng *lpObj)
{
    lpObj->State[1] = 0;
}






static void ObjPrmProcFunc_SaveBoat(struct _mdlmng *lpObj)
{
    switch (lpObj->State[1]) {
    case 1:
        if (lpObj->lpPathMng == NULL) {
            SetMdlFade(lpObj, 2, 0.02f);
            lpObj->State[1] = 0;
        }
        break;
    }
}

/* The big monkey's way through its scene. */
sceVu0FVECTOR BigMonkeyPath[5] = {
#include "Object/BigMonkeyPath.inc"
};













static void ObjPrmInitFunc_BigMonkey(struct _mdlmng *lpObj)
{
    lpObj->State[1] = 0;
    lpObj->State[2] = 0;
    lpObj->State[3] = 0;
    lpObj->State[4] = 0;
    sceVu0CopyVector(lpObj->Pos, BigMonkeyPath[0]);
    ChangeAnimParam(lpObj, 0, 0.0f);
}






static void ObjPrmProcFunc_BigMonkey(struct _mdlmng *lpObj)
{

    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;
    float CorrectAng = ((ENEPARAM *)lpObj->lpMdlData->lpPrm)->angMoveCorrect / 10.0f;

    if (!CheckEventFlag(213))
        return;
    switch (lpObj->State[1]) {
    case 0:
        if (lpObj->State[2]++ > 600) {
            lpObj->State[1] = 1;
            lpObj->State[2] = 0;
            lpObj->State[3] = 1;
            ChangeAnimParam(lpObj, 1, 0.0f);
        }
        else {
            if (lpObj->State[2] % 120 == 0) {
                int rnd = rand() % 100;
                if (rnd < 10) {
                    lpObj->State[4] = lpObj->State[1];
                    lpObj->State[1] = 4;
                    ChangeAnimParam(lpObj, 4, 0.0f);
                }
                else if (rnd < 20) {
                    lpObj->State[4] = lpObj->State[1];
                    lpObj->State[1] = 5;
                    ChangeAnimParam(lpObj, 2, 0.0f);
                }
            }
        }
        break;
    case 1:
        SetModelTargetToPos(lpObj, BigMonkeyPath[lpObj->State[3]]);
        lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, DEG2RAD(CorrectAng));
        if (lpObj->Target.distXZ < 0.2f) {
            if (++lpObj->State[3] == 5) {
                lpObj->State[1] = 2;
                ChangeAnimParam(lpObj, 0, 0.0f);
            }
            else if (lpObj->State[3] == 3 && rand() % 100 < 40) {

                lpObj->State[1] = 6;
                ChangeAnimParam(lpObj, 3, 0.0f);
            }
        }
        break;
    case 2:
        if (lpObj->State[2]++ > 600) {
            lpObj->State[1] = 3;
            lpObj->State[2] = 0;
            lpObj->State[3] = 3;
            ChangeAnimParam(lpObj, 1, 0.0f);
        }
        else {
            if (lpObj->State[2] % 120 == 0) {
                int rnd = rand() % 100;
                if (rnd < 10) {
                    lpObj->State[4] = lpObj->State[1];
                    lpObj->State[1] = 4;
                    ChangeAnimParam(lpObj, 4, 0.0f);
                }
                else if (rnd < 20) {
                    lpObj->State[4] = lpObj->State[1];
                    lpObj->State[1] = 5;
                    ChangeAnimParam(lpObj, 2, 0.0f);
                }
            }
        }
        break;
    case 3:
        SetModelTargetToPos(lpObj, BigMonkeyPath[lpObj->State[3]]);
        lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, DEG2RAD(CorrectAng));
        if (lpObj->Target.distXZ < 0.2f) {
            if (--lpObj->State[3] == -1) {
                lpObj->State[1] = 0;
                ChangeAnimParam(lpObj, 0, 0.0f);
            }
        }
        break;
    case 4:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpObj->State[1] = lpObj->State[4];
            ChangeAnimParam(lpObj, 0, 0.0f);
        }
        break;
    case 5:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpObj->State[1] = lpObj->State[4];
            ChangeAnimParam(lpObj, 0, 0.0f);
        }
        break;
    case 6:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpObj->State[1] = 1;
            ChangeAnimParam(lpObj, 1, 0.0f);
        }
        break;
    }
}






static void ObjPrmInitFunc_CaveFace(struct _mdlmng *lpObj)
{
    lpObj->State[1] = 0;
    lpObj->Alpha = 0.0f;
    lpObj->Scl[2] = 0.0f;
    lpObj->bPresetMatrix = 0;
    lpObj->State[4] = rand() % 4;
    lpObj->State[5] = rand() % 4;
    if (lpObj->State[4] == lpObj->State[5])
        lpObj->State[5] = (lpObj->State[5] + 1) % 4;
}






static void ObjPrmProcFunc_CaveFace(struct _mdlmng *lpObj)
{
    float Rate;

    switch (lpObj->State[1]) {
    case 0:
        return;
    case 1:
        lpObj->Alpha += lpObj->Acc[3];
        if (lpObj->Alpha >= 1.0f) {
            lpObj->Alpha = 1.0f;
            lpObj->State[1] = 4;
            lpObj->State[2] = rand() % 1500;
        }
        break;
    case 2:
        lpObj->Alpha -= lpObj->Acc[3];
        if (lpObj->Alpha <= 0.0f) {
            lpObj->Alpha = 0.0f;
            lpObj->State[1] = 3;
            lpObj->State[2] = rand() % 300;
        }
        break;
    case 3:
    case 4:
        if (lpObj->State[2]-- == 0) {
            lpObj->State[1] -= 2;
        }
        break;
    }
    lpObj->Scl[2] = lpObj->Alpha;



    lpObj->lpMdlData->aMorphRate[0] = 0.0f;
    lpObj->lpMdlData->aMorphRate[1] = 0.0f;
    lpObj->lpMdlData->aMorphRate[2] = 0.0f;
    Rate = lpObj->State[3] / 60.0f;
    if (lpObj->State[4])
        lpObj->lpMdlData->aMorphRate[lpObj->State[4]] = 1.0f - Rate;
    if (lpObj->State[5])
        lpObj->lpMdlData->aMorphRate[lpObj->State[5]] = Rate;
    if (++lpObj->State[3] >= 60) {
        lpObj->State[3] = 0;
        lpObj->State[4] = lpObj->State[5];
        lpObj->State[5] = rand() % 4;
        if (lpObj->State[4] == lpObj->State[5])
            lpObj->State[5] = (lpObj->State[5] + 1) % 4;
    }
}






void SetObjCaveFaceStart(struct _mdlmng *lpObj)
{


    if (((ENEPARAM *)lpObj->lpMdlData->lpPrm)->no == 24) {
        lpObj->State[1] = 1;
        lpObj->Alpha = 0.0f;
        lpObj->Acc[3] = 0.005f + 0.005f * (rand() % 10001 / 10000.0f);
    }
}





void SetObjMovePath(struct _mdlmng *lpObj, int PathIndex, unsigned short AnimId,
                    unsigned short EndAnimId)
{
    PATH_MNG *lpPathMng;

    if (lpObj->bUse) {

        lpPathMng = GetMovePath(PARTS_PATH, PathIndex);

        lpPathMng->EndAnimId = EndAnimId;
        lpPathMng->MoveAnimId = AnimId;
        lpPathMng->AngCorrect = 1.0f;
        lpObj->lpPathMng = lpPathMng;
        ChangeAnimParam(lpObj, AnimId, 0.0f);
        lpObj->CtrlModeB = lpObj->CtrlMode;
        lpObj->CtrlMode = OBJ_CTRL_PATH;
    } }






void FreeObjMovePath(struct _mdlmng *lpObj)
{
    PATH_MNG *lpPathMng = lpObj->lpPathMng;

    if (!lpObj->bUse) return;
    if (!lpPathMng) return;
    if (lpObj->CtrlMode != OBJ_CTRL_PATH)
        return;
    ChangeAnimParam(lpObj, lpPathMng->EndAnimId, 0.0f);

    lpObj->lpPathMng = NULL;

    lpObj->CtrlMode = lpObj->CtrlModeB;
}






static void ObjMovePathProc(struct _mdlmng *lpObj)
{
    PATH_MNG *lpPathMng = lpObj->lpPathMng;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    float xx, zz, angY;
    float dist;
    if (lpObj->lpPathMng == NULL)
        return;

    if (lpObj->CtrlMode != OBJ_CTRL_PATH)
        return;
    xx = lpMy->Pos[0] - lpObj->Pos[0];
    zz = lpMy->Pos[2] - lpObj->Pos[2];

    angY = Math_VectorToAngle(-xx, -zz);
    dist = sqrtf(xx * xx + zz * zz);
    angY = ABS(Math_GetAngleDist(lpObj->Ang[1], angY));


    if (dist <= lpObj->HitSize + lpMy->HitSize && angY <= DEG2RAD(90)) {
        if (lpObj->IndexAnim == lpPathMng->MoveAnimId) {
            ChangeAnimParam(lpObj, 0, 0.0f);
        }
        return;
    }

    if (lpObj->IndexAnim != lpPathMng->MoveAnimId) {
        ChangeAnimParam(lpObj, lpPathMng->MoveAnimId, 0.0f);

    }

    UpdateMovePath(lpObj);

    lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, DEG2RAD(lpPathMng->AngCorrect));
}






void SetObjTalkStart(struct _mdlmng *lpObj, int MsgId, int ReStart, int MsgNum)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;
    unsigned short MsgFlag;
    int j;
    float ang;
    if (lpObj->CtrlMode == OBJ_CTRL_TALK)
        return;

    lpObj->State[9] = 1;
    lpObj->State[8] = MsgId;
    lpObj->State[7] = lpObj->IndexAnim;
    lpObj->State[6] = MsgNum;
    lpObj->AttackNo = ReStart;
    lpObj->CtrlModeB = lpObj->CtrlMode;
    lpObj->CtrlMode = OBJ_CTRL_TALK;


    SetModelTargetToPos(lpObj, lpMy->Pos);
    ang = ABS(Math_GetAngleDist(lpObj->Ang[1], lpObj->Target.angY));


    if (ang > DEG2RAD(10) && CheckAnimParam(lpObj, 31)) {
        if (ABS(Math_GetAngleDist(NORMALIZE_ANGLE(lpObj->Ang[1] + PI / 2.0f), lpObj->Target.angY)) < PI / 2.0f) {
            ChangeAnimParam(lpObj, 31, 0.0f);
        }
        else {
            ChangeAnimParam(lpObj, 30, 0.0f);
        }

        lpObj->Target.angStep = ang / lpAnimCtrl->MaxFrame;
    }

    else {
        lpObj->State[9] = 2;
        ChangeAnimParam(lpObj, 10, 0.0f);

        MsgFlag = 16;
        if (lpObj->AttackNo == 0) MsgFlag |= 1;
        KnMsgMng_SendMsgEx(lpObj->State[8], 1, MsgFlag);
        if (lpObj->State[6] > 0) {


            for (j = 0; j < lpObj->State[6]; j++) {
                KnMsgMng_SendMsgEx(lpObj->State[8] + j + 1, 1, MsgFlag);
            }
        }
    }
}






void SetObjTalkEnd(struct _mdlmng *lpObj)
{
    if (lpObj->CtrlMode == OBJ_CTRL_TALK) {

        ChangeAnimParam(lpObj, (unsigned short)lpObj->State[7], 0.0f);
        lpObj->State[9] = 0;
        lpObj->State[8] = 0;
        lpObj->State[7] = 0;

        lpObj->CtrlMode = lpObj->CtrlModeB;
    } }






static void ObjTalkProc(struct _mdlmng *lpObj)
{
    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    unsigned short MsgFlag;
    int j;
    if (lpObj->CtrlMode != OBJ_CTRL_TALK)
        return;
    switch (lpObj->State[9]) {
    case 1:
        SetModelTargetToPos(lpObj, lpMy->Pos);
        lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, lpObj->Target.angStep);
        if (CheckAnimEndFrame(lpAnimCtrl)) {

            lpObj->State[9] = 2;
            ChangeAnimParam(lpObj, 10, 0.0f);

            MsgFlag = 16;
            if (lpObj->AttackNo == 0) MsgFlag |= 1;
            KnMsgMng_SendMsgEx(lpObj->State[8], 1, MsgFlag);
            if (lpObj->State[6] > 0) {


                for (j = 0; j < lpObj->State[6]; j++) {
                    KnMsgMng_SendMsgEx(lpObj->State[8] + j + 1, 1, MsgFlag);
                }
            }
        }
        break;
    case 2:
        if (rand() % 100 < 30 && CheckAnimEndFrame(lpAnimCtrl)) {
            if (CheckAnimParam(lpObj, 11)) {
                ChangeAnimParam(lpObj, 11, 0.0f);
            }
        }
        break;
    }
}





void SetObjFollowTarget(struct _mdlmng *lpObj, unsigned short WalkAnimId, unsigned short StayAnimId,
                        struct _mdlmng *lpTarget)
{
    if (lpObj->bUse) {
        lpObj->CtrlModeB = lpObj->CtrlMode;
        lpObj->CtrlMode = OBJ_CTRL_FOLLOW;
        lpObj->Target.lpMdl = lpTarget;
        lpObj->Target.walkAnim = WalkAnimId;
        lpObj->Target.stayAnim = StayAnimId;
        lpObj->Target.prevAnim = lpObj->IndexAnim;
        ChangeAnimParam(lpObj, WalkAnimId, 0.0f);
    } }






void FreeObjFollowTarget(struct _mdlmng *lpObj)
{
    if (!lpObj->bUse) return;
    if (lpObj->CtrlMode != OBJ_CTRL_FOLLOW)
        return;
    ChangeAnimParam(lpObj, lpObj->Target.prevAnim, 0.0f);

    lpObj->CtrlMode = lpObj->CtrlModeB;
}






static void ObjFollowTargetProc(struct _mdlmng *lpObj)
{
    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;
    float HitTotal;
    float ang;
    if (lpObj->CtrlMode != OBJ_CTRL_FOLLOW)
        return;

    SetModelTargetToModel(lpObj, lpObj->Target.lpMdl);

    HitTotal = lpObj->HitSize + lpObj->Target.lpMdl->HitSize;

    if (lpObj->IndexAnim == lpObj->Target.walkAnim) {
        if (lpObj->Target.distXZ < HitTotal + 0.1f) {
            ChangeAnimParam(lpObj, lpObj->Target.stayAnim, 0.0f);
        }
        lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, DEG2RAD(1.0f));
    }
    else if (lpObj->IndexAnim == lpObj->Target.stayAnim) {
        if (lpObj->Target.distXZ > HitTotal + 1.0f) {
            ChangeAnimParam(lpObj, lpObj->Target.walkAnim, 0.0f);
        }
        else {
            ang = ABS(Math_GetAngleDist(lpObj->Ang[1], lpObj->Target.angY));

            if (ang > DEG2RAD(70) && CheckAnimParam(lpObj, 31)) {
                if (ABS(Math_GetAngleDist(NORMALIZE_ANGLE(lpObj->Ang[1] + PI / 2.0f), lpObj->Target.angY)) < PI / 2.0f) {
                    ChangeAnimParam(lpObj, 31, 0.0f);
                }
                else {
                    ChangeAnimParam(lpObj, 30, 0.0f);
                }

                lpObj->Target.angStep = ang / lpAnimCtrl->MaxFrame;
            }
        }
    }
    else if (lpObj->IndexAnim == 31 || lpObj->IndexAnim == 30) {

        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpObj, lpObj->Target.stayAnim, 0.0f);
        }
        lpObj->Ang[1] = Math_GotoAngle(lpObj->Ang[1], lpObj->Target.angY, lpObj->Target.angStep);
    }
}





/* Derived name: the image has no copy of this function. */
static void ObjAppearProc(struct _mdlmng *lpObj)
{
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];
    struct _animCtrl *lpAnimCtrl = lpObj->lpAnimCtrl;

    if (lpObj->CtrlMode == OBJ_CTRL_APPEAR && CheckAnimEndFrame(lpAnimCtrl)) {
        ChangeAnimParam(lpObj, (unsigned short)(lpObj->IndexAnim + 1), 0.0f);
        lpObj->CtrlMode = 0;
        SetE044RandomAppear(lpMy->Pos, lpObj->State[8], lpObj->State[8], 2.0f);
        SetBlast(0.03f, 120.0f, lpObj->Pos, lpMy->Pos, 40);
    }
}















void ItemAppear(int ItemDataIndex, struct _mdlmng *lpItem, float *Pos, float *Ang, float *Scl)
{
    ENEPARAM *lpPrm;


    if (SetMdlMng(lpItem, &MdlData[ItemDataIndex + MDLDATA_ITEM])) {









        sceVu0CopyVector(lpItem->Pos, Pos);
        lpItem->Pos[3] = 1.0f;
        sceVu0CopyVector(lpItem->PosB, lpItem->Pos);
        sceVu0CopyVector(lpItem->Ang, Ang);
        sceVu0CopyVector(lpItem->AngB, lpItem->Ang);
        sceVu0CopyVector(lpItem->Scl, Scl);
        lpItem->hSfxPLight = 0xffff;


        lpItem->lpParts = GetMapPartsInfo(PARTS_ITEM, lpItem - &MdlMng[MDLMNG_ITEM]);


        lpPrm = lpItem->lpMdlData->lpPrm;
        if (lpPrm == NULL) {
            lpPrm = &DmyObjPrm;
            lpPrm->hitR = 90;
            lpPrm->hitH = 160;
            lpPrm->scale = 100;
            lpPrm->shadowSize = 100;
            lpPrm->shadowHigh = 0;
        }
        lpItem->lpMdlData->lpPrm = lpPrm;


        sceVu0ScaleVectorXYZ(lpItem->Scl, lpItem->Scl, lpPrm->scale / 100.0f);

        lpItem->HitSize = lpPrm->hitR / 100.0f * lpItem->Scl[0];
        lpItem->HitHigh = lpPrm->hitH / 100.0f * lpItem->Scl[1];
        lpItem->ShadowSize = lpPrm->shadowSize / 100.0f * lpItem->Scl[0];
        lpItem->ShadowHigh = lpPrm->shadowHigh / 100.0f * lpItem->Scl[0];


        PlayMi3(lpItem);
        if (lpItem->lpMdlData->lpDss) DssPlay4Init(lpItem); }
}































void InitFadeItem(int ItemId, int Flag)
{
    int ItemIndex = GetMdlMngIndexByCtrlId(PARTS_ITEM, ItemId);
    struct _mdlmng *lpItem = &MdlMng[ItemIndex + MDLMNG_ITEM];

    if (CheckEventFlag(Flag)) {

        lpItem->Alpha = 0.0f;
    }
}
