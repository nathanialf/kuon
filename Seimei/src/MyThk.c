#include "MyThk.h"
#include "Anim.h"
#include "Camera.h"
#include "DrawMng.h"
#include "Ene.h"
#include "Fade.h"
#include "Main.h"
#include "MathUtil.h"
#include "MyAct.h"
#include "Param.h"
#include "Script.h"
#include "Spirit.h"
#include "sce/libvu0.h"

/* Derived names: the stick's tilt, squared, that counts as a push, and the smaller of two. */
#define PAD_PUSH 7200.0f
#define MIN(a, b) (((a) > (b)) ? (b) : (a))

static void MyThkNone(struct _mdlmng *, MY_CTRL *);
static void MyThkPad(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyThkPadMukade(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyThkPadTotter(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static unsigned int CheckMyAttackState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static unsigned int CheckMyStairsState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static unsigned int CheckMyCrouchState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static struct _mdlmng *GetMyTargetEnemy(struct _mdlmng *lpMy, float MinDist);
static void SetMyMoveParam(MY_CTRL *lpCtrl, float moveRange, float moveAngle);
static int CheckMyTurnBack(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static int CheckMyTurnAnim(struct _mdlmng *lpMy);
static int CheckMyChangeWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void SetMyTargetEnemy(struct _mdlmng *lpMy, float MinDist);
static int CheckMyFinishAttack(struct _mdlmng *lpMy);


























void MyThkInit(struct _mdlmng *, MY_CTRL *)
{
    SetMyPadMode(0);
}







void MyThkPlay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[lpCtrl->func.actID](lpMy, lpCtrl);
}










static void MyThkNone(struct _mdlmng *, MY_CTRL *) {}






static void MyThkPad(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    float moveRange;
    float moveAngle;

    if (GameSt.ControlMode == 1)
        return;
    if (lpCtrl->bControlOff)
        return;
    if (lpMy->Hp <= 0)
        return;
    if (GetCamCtrlMode() == 2)
        return;


















#ifdef VERSION_JPN
    if (CheckNowFade(10))
        return;
#endif
    if (CheckMyAttackState(lpMy, lpCtrl))
        return;


    moveRange = lpCtrl->key.L3H * lpCtrl->key.L3H + lpCtrl->key.L3V * lpCtrl->key.L3V;
#ifndef VERSION_JPN
    if (CheckNowFade(10)) moveRange = 0.0f;
#endif


    if (GameSt.KeyConfType == 0) {
        if (!CheckCamDirLock(lpCtrl->key.L3V, lpCtrl->key.L3H)) {
            float PadAng = Math_VectorToAngle(-lpCtrl->key.L3H, lpCtrl->key.L3V);
            moveAngle = NORMALIZE_ANGLE(PadAng + lpDrawMng->camAng[1]);
        } else
            moveAngle = lpCtrl->moveAngle[0];

        lpCtrl->bBackDisable = 0;
    }
    else if (GameSt.KeyConfType == 1) {
        float PadAng = Math_VectorToAngle(-lpCtrl->key.L3H, lpCtrl->key.L3V);
        if (ABS(PadAng) > DEG2RAD(150)) moveAngle = lpMy->Ang[1];
        else if (ABS(PadAng) < DEG2RAD(20)) {
            if (lpCtrl->func.actID == MYACT_BACK) moveAngle = lpCtrl->backAngle;
            else moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + PI);
            if (lpCtrl->bBackDisable) moveRange = 0.0f;
        }
        else if (PadAng > DEG2RAD(110)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(1.5f));
        else if (PadAng > DEG2RAD(70)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(2));
        else if (PadAng > DEG2RAD(20)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(2.5f));
        else if (PadAng < DEG2RAD(-110)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(1.5f));
        else if (PadAng < DEG2RAD(-70)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(2));
        else if (PadAng < DEG2RAD(-20)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(2.5f));

        if (lpCtrl->bBackDisable) {
            lpCtrl->bBackDisable--;
            if (ABS(PadAng) >= DEG2RAD(20)) lpCtrl->bBackDisable = 0;
        }
    }


    SetMyMoveParam(lpCtrl, moveRange, moveAngle);


    if (CheckMyTurnBack(lpMy, lpCtrl)) {
        lpCtrl->func.actID = MYACT_BACK;
        lpCtrl->backAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + PI);
    }


    if (lpMy->HitFlag & 0x4000) {
        if (lpCtrl->key.lpPad->edge.bit.Rright && CheckMyCrouchState(lpMy, lpCtrl)) {
            if (GameSt.sceneNo == 75 && CheckEventFlag(346)) SetScriptDirect(66);
            else if (GameSt.sceneNo == 76 && !CheckEventFlag(366)) SetScriptDirect(100);
            else SetMyCrouch(lpMy);
        }
    } else
        lpCtrl->bCrouch = 0;


    if (lpCtrl->key.lpPad->button.bit.Rdown && !lpCtrl->bDashDisable && lpCtrl->moveRange[0] > PAD_PUSH)
        lpCtrl->bDash = 1;
    else lpCtrl->bDash = 0;


    if (CheckMyStairsState(lpMy, lpCtrl)) lpCtrl->bDash = 0;

    switch (lpCtrl->func.actID) {
    case MYACT_STAY:
        if (lpCtrl->moveRange[0] > PAD_PUSH && !CheckMyTurnAnim(lpMy)) {
            if (lpAnimCtrl->NumFrame >= 0.0f)
                lpCtrl->func.actID = MYACT_WALK; }
        else {
            lpCtrl->moveAngle[5] = lpCtrl->moveAngle[4] = lpCtrl->moveAngle[3] =
                lpCtrl->moveAngle[2] = lpCtrl->moveAngle[1] = lpCtrl->moveAngle[0] = lpMy->Ang[1];
            if (CheckMyChangeWeapon(lpMy, lpCtrl)) {
                lpCtrl->func.actID = MYACT_CONCENTRATE;
            }
        }
        break;
    case MYACT_WALK:
        if (lpCtrl->moveRange[0] <= PAD_PUSH) {
            if (lpAnimCtrl->NumFrame >= 0.0f)
                lpCtrl->func.actID = MYACT_STAY; }

        else {
            if (CheckMyChangeWeapon(lpMy, lpCtrl)) {
                lpCtrl->func.actID = MYACT_CONCENTRATE;
            }
        }
        break;
    case MYACT_BACK:
        if (lpCtrl->moveRange[0] <= PAD_PUSH ||
            ABS(Math_GetAngleDist(lpCtrl->backAngle, lpCtrl->moveAngle[0])) > DEG2RAD(135)) {
            lpCtrl->moveRange[5] = lpCtrl->moveRange[4] = lpCtrl->moveRange[3] = lpCtrl->moveRange[2] = lpCtrl->moveRange[1] = lpCtrl->moveRange[0] = 0.0f;
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case MYACT_DAMAGE:
        CheckMyStruggleStick(lpMy, lpCtrl);
        switch (lpMy->IndexAnim) {
        case 71:
        case 77:
        case 101:
        case 107:
        case 121:
        case 151:

            if (lpCtrl->BreakFollow != 255 && lpCtrl->BreakFollow < lpCtrl->key.LStruggle) {
                SetMyDamage(lpMy, lpCtrl, lpMy->IndexAnim + 2);
            }
            break;
        }
        break;
    case MYACT_PULLIN:
        if (lpMy->IndexAnim == 121) {
            CheckMyStruggleStick(lpMy, lpCtrl);
            if (lpCtrl->key.LStruggle != lpCtrl->key.LStruggleB && lpMy->Pos[1] < 0.8f) {
                lpMy->Pos[1] -= 0.003f;
                if (lpMy->Pos[1] < 0.2f && !lpCtrl->bDead) {

                    ChangeAnimParam(lpMy, 74, 0.0f);
                }
            }
        }
        break;
    }
}






static void MyThkPadMukade(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    float moveRange;
    float PadAng;
    if (GameSt.ControlMode == 1) return;
    if (lpCtrl->bControlOff) return;
    if (lpMy->Hp <= 0)
        return;


    moveRange = lpCtrl->key.L3H * lpCtrl->key.L3H + lpCtrl->key.L3V * lpCtrl->key.L3V;


    PadAng = Math_VectorToAngle(-lpCtrl->key.L3H, lpCtrl->key.L3V);
    PadAng = NORMALIZE_ANGLE(PadAng + lpDrawMng->camAng[1]);


    SetMyMoveParam(lpCtrl, moveRange, PadAng);

    switch (lpMy->IndexAnim) {
    case 130:
        if (lpCtrl->moveRange[0] > PAD_PUSH) {
            if (lpCtrl->key.L3H > 100) ChangeAnimParam(lpMy, 134, 0.0f);
            else if (lpCtrl->key.L3H < -100) ChangeAnimParam(lpMy, 131, 0.0f);
        }
        else if (lpCtrl->key.lpPad->button.bit.Rup || lpCtrl->key.lpPad->button.bit.Rleft) {
            ChangeAnimParam(lpMy, 137, 0.0f);
            lpCtrl->func.actID = MYACT_ATTACK;
            lpMy->AttackNo = 3;
        }
        break;
    case 131:
        if (lpCtrl->moveRange[0] <= PAD_PUSH) {
            ChangeAnimParam(lpMy, 133, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        else if (lpCtrl->key.L3H > 100) {
            ChangeAnimParam(lpMy, 133, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        break;
    case 134:
        if (lpCtrl->moveRange[0] <= PAD_PUSH) {
            ChangeAnimParam(lpMy, 136, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        else if (lpCtrl->key.L3H < -100) {
            ChangeAnimParam(lpMy, 136, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        break;
    case 133:
        if (lpCtrl->moveRange[0] > PAD_PUSH && lpCtrl->key.L3H < -100) {
            ChangeAnimParam(lpMy, 131, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        else if (lpCtrl->key.L3H < -100) {
            ChangeAnimParam(lpMy, 131, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        break;
    case 136:
        if (lpCtrl->moveRange[0] > PAD_PUSH && lpCtrl->key.L3H > 100) {
            ChangeAnimParam(lpMy, 134, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        else if (lpCtrl->key.L3H > 100) {
            ChangeAnimParam(lpMy, 134, lpAnimCtrl->MaxFrame - lpAnimCtrl->NumFrame);
        }
        break;
    case 132:
    case 135:
        if (lpCtrl->key.L3H >= -100 && lpCtrl->key.L3H <= 100) {
            ChangeAnimParam(lpMy, (unsigned short)(lpMy->IndexAnim + 1), 0.0f);
        }
        break;
    case 144:
        CheckMyStruggleStick(lpMy, lpCtrl);


        if (lpAnimCtrl->NumFrame < lpAnimCtrl->MaxFrame - 10.0f) {

            if (lpCtrl->BreakFollow != 255 && lpCtrl->BreakFollow < lpCtrl->key.LStruggle) {
                SetMyDamage(lpMy, lpCtrl, 145);
            }
        }
        break;
    }
}






static void MyThkPadTotter(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    float moveRange;
    float moveAngle;


    if (GameSt.ControlMode == 1)
        return;
    if (lpCtrl->bControlOff)
        return;
    if (lpMy->Hp <= 0)
        return;

    moveRange = lpCtrl->key.L3H * lpCtrl->key.L3H + lpCtrl->key.L3V * lpCtrl->key.L3V;


    if (GameSt.KeyConfType == 0) {
        if (!CheckCamDirLock(lpCtrl->key.L3V, lpCtrl->key.L3H)) {
            float PadAng = Math_VectorToAngle(-lpCtrl->key.L3H, lpCtrl->key.L3V);
            moveAngle = NORMALIZE_ANGLE(PadAng + lpDrawMng->camAng[1]);
        } else
            moveAngle = lpCtrl->moveAngle[0];
    }
    else if (GameSt.KeyConfType == 1) {
        float PadAng = Math_VectorToAngle(-lpCtrl->key.L3H, lpCtrl->key.L3V);
        if (ABS(PadAng) > DEG2RAD(150)) moveAngle = lpMy->Ang[1];
        else if (ABS(PadAng) < DEG2RAD(20)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + PI);
        else if (PadAng > DEG2RAD(110)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(1));
        else if (PadAng > DEG2RAD(70)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(1.5f));
        else if (PadAng > DEG2RAD(20)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] - DEG2RAD(2));
        else if (PadAng < DEG2RAD(-110)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(1));
        else if (PadAng < DEG2RAD(-70)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(1.5f));
        else if (PadAng < DEG2RAD(-20)) moveAngle = NORMALIZE_ANGLE(lpMy->Ang[1] + DEG2RAD(2));
    }


    SetMyMoveParam(lpCtrl, moveRange, moveAngle);
}




/* Shifts the record of what the stick asked for.
   Derived name: the image has no copy of this function. */
static void SetMyMoveParam(MY_CTRL *lpCtrl, float moveRange, float moveAngle)
{
    int i;

    for (i = 5; i > 0; i--) {
        lpCtrl->moveRange[i] = lpCtrl->moveRange[i - 1];
        lpCtrl->moveAngle[i] = lpCtrl->moveAngle[i - 1];
    }
    lpCtrl->moveRange[0] = moveRange;
    lpCtrl->moveAngle[0] = moveAngle;
}





/* Derived name: the image has no copy of this function. */
static int CheckMyTurnBack(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    int i;

    switch (lpCtrl->func.actID) {
    case MYACT_BACK:
    case MYACT_ATTACK:
    case MYACT_DAMAGE:
    case MYACT_DEAD:
    case MYACT_DOOR:
    case MYACT_CONCENTRATE:
    case MYACT_BLAST:
    case MYACT_CROUCH:
    case MYACT_JUMP:
    case MYACT_FALL:
    case MYACT_PULLIN:
        return 0;
    }
    if (lpCtrl->bBackDisable)
        return 0;
    for (i = 1; i < 6; i++) {
        if (lpCtrl->moveRange[i] >= PAD_PUSH &&
            ABS(Math_GetAngleDist(lpMy->Ang[1], lpCtrl->moveAngle[i])) > DEG2RAD(135)) {
            return 1;
        }
    }
    return 0;
}





/* Derived name: the image has no copy of this function. */
static int CheckMyTurnAnim(struct _mdlmng *lpMy)
{
    switch (lpMy->IndexAnim) {
    case 2:
        return 1;
    }
    return 0;
}





/* Derived name: the image has no copy of this function. */
static int CheckMyChangeWeapon(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    if (!lpCtrl->key.lpPad->edge.bit.R1)
        return 0;
    if (!CheckAnimParam(lpMy, 46))
        return 0;
    return 1;
}





















static unsigned int CheckMyAttackState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    unsigned short AnimID;
    struct _mdlmng *lpFriend;
    if (CheckNowFade(6)) return 0;
#ifndef VERSION_JPN
    if (CheckNowFade(10)) return 0;
#endif

    switch (lpCtrl->func.actID) {
    case MYACT_STAY:
    case MYACT_WALK:
    case MYACT_BACK:
        if (lpCtrl->key.lpPad->button.bit.R2) {


            if (lpCtrl->key.lpPad->edge.bit.Rleft) lpFriend = &MdlMng[MDLMNG_EQUIP];
            else if (lpCtrl->key.lpPad->edge.bit.Rup) lpFriend = &MdlMng[MDLMNG_EQUIP + 1];


            else
                lpFriend = NULL;

            if (lpFriend && lpFriend->bUse && lpFriend->IndexAnim != 7) {
                EneEraseFriend(lpFriend);
            }
            break; }

        lpCtrl->bDoubleAttack = 0;

        if (lpCtrl->key.lpPad->edge.bit.Rleft && lpCtrl->UseWait[0] == 0) {
            AnimID = GetMyAttackAnim(lpMy, lpCtrl, 0);
            if (AnimID != lpMy->IndexAnim) {
                lpCtrl->func.actID = MYACT_ATTACK;
                ChangeAnimParam(lpMy, AnimID, 0.0f);
                lpCtrl->btnId = 0;
                sceVu0CopyVector(lpCtrl->SummonPos, lpMy->Pos);
                return 1;
            }
        }
        else if (lpCtrl->key.lpPad->edge.bit.Rup && lpCtrl->UseWait[1] == 0) {
            AnimID = GetMyAttackAnim(lpMy, lpCtrl, 1);
            if (AnimID != lpMy->IndexAnim) {
                lpCtrl->func.actID = MYACT_ATTACK;
                ChangeAnimParam(lpMy, AnimID, 0.0f);
                lpCtrl->btnId = 1;
                sceVu0CopyVector(lpCtrl->SummonPos, lpMy->Pos);
                return 1;
            }
        }













        break;
    }
    return 0;
}






static unsigned int CheckMyStairsState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    if (lpCtrl->StairsState == 0) {
        if (lpCtrl->WallHit & 0x400000) {
            lpCtrl->StairsState = 1;
        }
        else if (lpCtrl->WallHit & 0x200000) {
            lpCtrl->StairsState = 2;
        }
    }
    else if (lpCtrl->StairsState == 2) {
        if (lpMy->Pos[1] < lpCtrl->LastPreAnimPos[1]) lpCtrl->StairsState = 1;
        if ((lpCtrl->WallHit & 0x400000) || !(lpMy->HitFlag & 0x8000))

            lpCtrl->StairsState = 0;
    }
    else if (lpCtrl->StairsState == 1) {
        if (lpMy->Pos[1] > lpCtrl->LastPreAnimPos[1]) lpCtrl->StairsState = 2;
        if ((lpCtrl->WallHit & 0x200000) || !(lpMy->HitFlag & 0x8000))
            lpCtrl->StairsState = 0;

    }
    return lpCtrl->StairsState;
}






















static unsigned int CheckMyCrouchState(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{

    sceVu0FVECTOR DirPos = {0.0f, 0.0f, 0.0f, 1.0f};
    float angY;

    if (lpCtrl->bCrouchDisable) return 0;

    switch (lpCtrl->func.actID) {
    case MYACT_ATTACK:
    case MYACT_DAMAGE:
    case MYACT_DEAD:
    case MYACT_DOOR:
    case MYACT_CONCENTRATE:
    case MYACT_BLAST:
    case MYACT_CROUCH:
        return 0;
    }

    switch (GameSt.sceneNo) {
    case 6:
        DirPos[0] = 35.0f;
        DirPos[2] = 4.5f;
        break;
    case 73:
        DirPos[0] = 28.0f;
        DirPos[2] = 7.0f;
        break;
    case 75:
    case 76:
        DirPos[0] = -11.5f;
        DirPos[2] = -13.5f;
        break;
    default:
        return 0;
    }



    angY = Math_VectorToAngle(-(DirPos[0] - lpMy->Pos[0]), -(DirPos[2] - lpMy->Pos[2]));
    angY = ABS(Math_GetAngleDist(lpMy->Ang[1], angY));
    if (angY > PI / 4.0f) return 0;

    return 1;
}






unsigned short GetMyAttackAnim(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int btn)
{

    MY_EQUIP *lpEquip = GetMyEquip(lpMy, btn);
    ENEPARAM *lpEnePrm;

    if (CheckMyDizzyState(lpMy, lpCtrl)) {
        if (!CheckMyWeapon(lpMy, lpCtrl)) return 40;
        lpMy->AttackNo = lpCtrl->WepId;
        SetMyTargetEnemy(lpMy, 3.0f);

        if (CheckMyFinishAttack(lpMy)) {
            lpMy->AttackNo = 0;
            return 53;
        }
        return 50;
    }


    if (lpMy->IndexAnim == 40) {
        if (CheckMyWeapon(lpMy, lpCtrl)) return 50;
    }


    switch (lpEquip->type) {
    case 0:
        if (!CheckMyWeapon(lpMy, lpCtrl)) return 40;
        lpMy->AttackNo = lpCtrl->WepId;
        SetMyTargetEnemy(lpMy, 3.0f);

        if (CheckMyFinishAttack(lpMy)) {
            lpMy->AttackNo = 0;
            return 53;
        }
        return 50;
    case 1:
        lpEnePrm = GetEneParam(lpEquip->id, lpMy->TeamNo);
        if (lpEnePrm) {

            if (lpMy->Hp < lpEnePrm->useHeart) return lpMy->IndexAnim;


            if (lpEnePrm->sfxId == 0) {
                if (MdlMng[btn + MDLMNG_EQUIP].bUse) return lpMy->IndexAnim;
            }

            if (GetSpiritNum(lpEnePrm->no) == 0) return lpMy->IndexAnim;

            if (CheckMyWeapon(lpMy, lpCtrl) == 1) return 40;

            switch (lpEnePrm->summonAnimType) {
            case 0:
                return 43;
            case 1:
                return 41;
            case 2:
                return 42;
            }
        }
        break;
    }

    return lpMy->IndexAnim;
}







void SetMyPadMode(int Mode)
{
    int i;
    MY_CTRL *lpCtrl = MdlMng[MDLMNG_MY].lpCtrlSt;


    for (i = 0; i < 32; i++) lpCtrl->func.ThkFunc[i] = MyThkNone;

    switch (Mode) {
    case 0:
        for (i = 0; i < 32; i++) lpCtrl->func.ThkFunc[i] = MyThkPad;
        break;
    case 1:
        for (i = 0; i < 32; i++) lpCtrl->func.ThkFunc[i] = MyThkPadMukade;
        break;
    case 2:
        for (i = 0; i < 32; i++) lpCtrl->func.ThkFunc[i] = MyThkPadTotter;
        break;
    }
}




/* Turns the player's aim to the nearest enemy.
   Derived name: the image has no copy of this function. */
static void SetMyTargetEnemy(struct _mdlmng *lpMy, float MinDist)
{
    struct _mdlmng *lpTarget = GetMyTargetEnemy(lpMy, MinDist);
    float dist;

    if (lpTarget) {
        SetModelTargetToModel(lpMy, lpTarget);
        dist = ABS(Math_GetAngleDist(lpMy->Ang[1], lpMy->Target.angY));
        lpMy->Target.angStep = MIN(dist, DEG2RAD(90)) / 30.0f;
    } else {
        lpMy->Target.lpMdl = NULL;
    }
}





/* Derived name: the image has no copy of this function. */
static int CheckMyFinishAttack(struct _mdlmng *lpMy)
{
    struct _mdlmng *lpEne = lpMy->Target.lpMdl;

    if (lpEne == NULL)
        return 0;
    if (lpMy->Target.distXZ > 1.5f * lpEne->HitSize)
        return 0;
    if (!CheckAnimParam(lpMy, 53))
        return 0;
    if (!CheckEneFlick(lpEne))
        return 0;
    return 1;
}











































static struct _mdlmng *GetMyTargetEnemy(struct _mdlmng *lpMy, float MinDist)
{
    struct _mdlmng *lpEne;
    struct _mdlmng *lpTarget = NULL; ENECTRL *lpEneCtrl;
    float dist;
    float ang;
    float MinAngDist = PI;

    for (lpEne = &MdlMng[MDLMNG_ENE]; lpEne != &MdlMng[MDLMNG_EQUIP]; lpEne++) {
        if (lpEne->bUse) {
            lpEneCtrl = lpEne->lpCtrlSt;
            if (lpEne->Hp > 0 || lpEneCtrl->func.actID == ENEACT_REBIRTH) {

                dist = Math_GetDist(lpMy->Pos, lpEne->Pos);
                if (MinDist >= dist) {



                    ang = Math_VectorToAngle(-(lpEne->Pos[0] - lpMy->Pos[0]), -(lpEne->Pos[2] - lpMy->Pos[2]));
                    dist = ABS(Math_GetAngleDist(lpMy->Ang[1], ang));
                    if (dist < MinAngDist) {
                        MinAngDist = dist;
                        lpTarget = lpEne; } } }
        }
    }
    return lpTarget;
}
