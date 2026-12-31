#include "MyAct.h"
#include "Anim.h"
#include "ClothSimulator.h"
#include "Ene.h"
#include "Fade.h"
#include "FrontEnd/FrontEnd_Card.h"
#include "Main.h"
#include "MathUtil.h"
#include "MovePath.h"
#include "MyThk.h"
#include "Param.h"
#include "Sound/SndVoice.h"
#include "Spirit.h"
#include "menu/MenuTD.h"
#include "sce/math.h"
#include "sce/libvu0.h"
#include "sfx/Sfx.h"
#include "sfx/SfxCommon.h"
#include "sfx/SfxPostEffect.h"

/* Dizzy.c's, declared here because Dizzy.h declares a function of FrontEnd_Card.h otherwise. */
void SetGameOver(void);
void SetLightDizzy(int Mode);

/* The actions, by the number in MY_FUNC's actID. */
enum {
    MYACT_STAY,
    MYACT_WALK,
    MYACT_BACK,
    MYACT_ATTACK,
    MYACT_DAMAGE,
    MYACT_DEAD,
    MYACT_DOOR,
    MYACT_CONCENTRATE,
    MYACT_BLAST,
    MYACT_CROUCH,
    MYACT_JUMP,
    MYACT_TOTTER,
    MYACT_FALL,
    MYACT_PULLIN,
}; /* derived names */

/* SetMyDead's AnimIndex when the animation stays as it is. */
#define ANIM_KEEP 0xFFFF /* derived name */

static void MyActNone(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActStay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActWalk(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActBack(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActAttack4Utsuki(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActAttack4Sakuya(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActAttack4Seimei(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActDamage(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActDead(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActDoor(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActConcentrate(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActBlast(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActCrouch(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActJump(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActTotter(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActFall(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void MyActPullIn(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void SetMyWalk(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex, float Frame);
static int SetMyDashEnd(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static void SetMyAttackAction(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int btn);
static void SetMySfxItem(struct _mdlmng *lpMy, int SfxId, int HeartRate);
static void SetMySfxSpirit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int SfxId,
                           unsigned char dmypoly_id, int SpiritId, int ObjId);
static void SetMyStairsAnim(struct _mdlmng *lpMy, MY_CTRL *lpCtrl);
static float GetMyJumpCorrectFrame(struct _mdlmng *lpMy);
void MyActInit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    unsigned int i;
    for (i = 0; i < 32; i++) { lpCtrl->func.ActFunc[i] = MyActNone; }

    lpCtrl->func.ActFunc[MYACT_STAY] = MyActStay;
    lpCtrl->func.ActFunc[MYACT_WALK] = MyActWalk;
    lpCtrl->func.ActFunc[MYACT_BACK] = MyActBack;
    lpCtrl->func.ActFunc[MYACT_DAMAGE] = MyActDamage;
    lpCtrl->func.ActFunc[MYACT_DEAD] = MyActDead;
    lpCtrl->func.ActFunc[MYACT_DOOR] = MyActDoor;
    lpCtrl->func.ActFunc[MYACT_CONCENTRATE] = MyActConcentrate;
    lpCtrl->func.ActFunc[MYACT_BLAST] = MyActBlast;
    lpCtrl->func.ActFunc[MYACT_CROUCH] = MyActCrouch;
    lpCtrl->func.ActFunc[MYACT_JUMP] = MyActJump;
    lpCtrl->func.ActFunc[MYACT_TOTTER] = MyActTotter;
    lpCtrl->func.ActFunc[MYACT_FALL] = MyActFall;
    lpCtrl->func.ActFunc[MYACT_PULLIN] = MyActPullIn;

    switch (GameSt.PlayerId) {
    case 0:
        lpCtrl->func.ActFunc[MYACT_ATTACK] = MyActAttack4Utsuki;
        break;
    case 1:
        lpCtrl->func.ActFunc[MYACT_ATTACK] = MyActAttack4Sakuya;
        break;
    case 2:
        lpCtrl->func.ActFunc[MYACT_ATTACK] = MyActAttack4Seimei;
        break;
    }
}







void MyActPlay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[lpCtrl->func.actID](lpMy, lpCtrl);
}










static void MyActNone(struct _mdlmng *lpMy, MY_CTRL *lpCtrl) {}






static void MyActStay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{

    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 5:
        SetMyStay(lpMy, lpCtrl, 0);
        break;
    case 10:
        if (!SetMyDashEnd(lpMy, lpCtrl)) SetMyStay(lpMy, lpCtrl, 0);
        break;
    case 6:
        SetMyStay(lpMy, lpCtrl, 1);
        break;
    case 11:
        if (!SetMyDashEnd(lpMy, lpCtrl)) SetMyStay(lpMy, lpCtrl, 1);
        break;
    case 0:
        if (CheckMyTired(lpMy)) SetMyStay(lpMy, lpCtrl, 1);
        break;
    case 1:
        if (!CheckMyTired(lpMy)) SetMyStay(lpMy, lpCtrl, 0);
        break;
    case 2:
        if (CheckAnimEndFrame(lpAnimCtrl)) SetMyStay(lpMy, lpCtrl, 0);
        break;
    case 61:
    case 60:
        SetMyStay(lpMy, lpCtrl, 0);
        break;
    case 130:
        lpMy->State[0] = 0;

        break;

    case 131:
        lpMy->State[0] = 1;
        if (CheckAnimEndFrame(lpAnimCtrl)) ChangeAnimParam(lpMy, (unsigned short)(lpMy->IndexAnim + 1), 0.0f);
        break;
    case 134:

        lpMy->State[0] = 2;
        if (CheckAnimEndFrame(lpAnimCtrl)) ChangeAnimParam(lpMy, (unsigned short)(lpMy->IndexAnim + 1), 0.0f);
        break;
    case 133:
    case 136:
        if (CheckAnimEndFrame(lpAnimCtrl)) ChangeAnimParam(lpMy, 130, 0.0f);
        break;
    }

    SetHeartRate(lpMy, 1, 2);
}






static void MyActWalk(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;


    SetMyStairsAnim(lpMy, lpCtrl);

    switch (lpMy->IndexAnim) {
    case 0:
    case 1:
        if (lpCtrl->bDash) SetMyWalk(lpMy, lpCtrl, lpMy->IndexAnim + 10, 0.0f);
        else SetMyWalk(lpMy, lpCtrl, lpMy->IndexAnim + 5, 0.0f);
        break;
    case 5:
        if (lpCtrl->bDash) {
            float frame = (int)(8.0f + 0.8f * lpAnimCtrl->NumFrame) % (int)lpAnimCtrl->MaxFrame;
            SetMyWalk(lpMy, lpCtrl, 10, frame);
        }
        else if (CheckMyTired(lpMy)) {
            SetMyWalk(lpMy, lpCtrl, 6, lpAnimCtrl->NumFrame);
        }
        SetHeartRate(lpMy, 1, 2);
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(4));
        break;
    case 6:
        if (lpCtrl->bDash) {
            float frame = (int)(8.0f + 0.8f * lpAnimCtrl->NumFrame) % (int)lpAnimCtrl->MaxFrame;
            SetMyWalk(lpMy, lpCtrl, 11, frame);
        }
        else if (!CheckMyTired(lpMy)) {
            SetMyWalk(lpMy, lpCtrl, 5, lpAnimCtrl->NumFrame);
        }
        SetHeartRate(lpMy, 1, 2);
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(4));
        break;
    case 10:
        if (!lpCtrl->bDash) {
            if (!SetMyDashEnd(lpMy, lpCtrl)) {
                float frame = (int)(12.5f + 1.25f * lpAnimCtrl->NumFrame) % (int)lpAnimCtrl->MaxFrame;
                SetMyWalk(lpMy, lpCtrl, 5, frame);
            }
        }
        else if (CheckMyTired(lpMy)) {
            SetMyWalk(lpMy, lpCtrl, 11, lpAnimCtrl->NumFrame);
        }
        SetHeartRate(lpMy, 1, 1);
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(2.3f));
        break;
    case 11:
        if (!lpCtrl->bDash) {
            if (!SetMyDashEnd(lpMy, lpCtrl)) {
                float frame = (int)(12.5f + 1.25f * lpAnimCtrl->NumFrame) % (int)lpAnimCtrl->MaxFrame;
                SetMyWalk(lpMy, lpCtrl, 6, frame);
            }
        }
        else if (!CheckMyTired(lpMy)) {
            SetMyWalk(lpMy, lpCtrl, 10, lpAnimCtrl->NumFrame);
        }
        SetHeartRate(lpMy, 1, 1);
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(2.3f));
        break;
    case 61:
    case 60:
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(4));
        break;
    }
}






static void MyActBack(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 7:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 8, 0.0f);
        }
        break;
    case 8:
        if (CheckAnimEndFrame(lpAnimCtrl)) {

            if (GameSt.KeyConfType == 1) lpCtrl->bBackDisable = 60;
            SetMyStay(lpMy, lpCtrl, 0);
        }
        lpMy->Pos[0] -= 0.01f * sinf(lpCtrl->backAngle);
        lpMy->Pos[2] -= 0.01f * cosf(lpCtrl->backAngle);
        break;
    default:
        ChangeAnimParam(lpMy, 8, 0.0f);
        break;
    }
}






static void MyActAttack4Utsuki(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    unsigned short NextAnim;
    switch (lpMy->IndexAnim) {
    case 40:
        if (CheckAnimNumFrame(lpAnimCtrl, 28.0f)) {
            ChangeMyWeapon(lpMy, lpCtrl);
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            NextAnim = GetMyAttackAnim(lpMy, lpCtrl, lpCtrl->btnId);
            ChangeAnimParam(lpMy, NextAnim, 0.0f);
        }
        break;

    case 50:
        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }
        /* The same button once more, late in the blow, asks for the second one. */
        if (30.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 40.0f) {
            switch (lpCtrl->btnId) {
            case 255:
                if (lpCtrl->key.lpPad->edge.bit.Rdown) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 0:
                if (lpCtrl->key.lpPad->edge.bit.Rleft) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 1:
                if (lpCtrl->key.lpPad->edge.bit.Rup) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            }
        }


        if (lpCtrl->bDoubleAttack && CheckAnimNumFrame(lpAnimCtrl, 40.0f)) {
            ChangeAnimParam(lpMy, 51, 0.0f);
            break;
        }


        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case 53:

        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case 51:
    default:
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActAttack4Sakuya(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    struct _mdlmng *lpWep = &MdlMng[lpCtrl->WepId + 751];
    unsigned short NextAnim;

    switch (lpMy->IndexAnim) {
    case 40:
        if (CheckAnimNumFrame(lpAnimCtrl, 28.0f)) {
            ChangeMyWeapon(lpMy, lpCtrl);
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            NextAnim = GetMyAttackAnim(lpMy, lpCtrl, lpCtrl->btnId);
            ChangeAnimParam(lpMy, NextAnim, 0.0f);
        }
        break;

    case 50:
        if (CheckAnimNumFrame(lpAnimCtrl, 1.0f)) {
            ChangeAnimParam(lpWep, 1, 0.0f);
        }

        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }

        if (30.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 50.0f) {
            switch (lpCtrl->btnId) {
            case 255:
                if (lpCtrl->key.lpPad->edge.bit.Rdown) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 0:
                if (lpCtrl->key.lpPad->edge.bit.Rleft) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 1:
                if (lpCtrl->key.lpPad->edge.bit.Rup) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            }
        }


        if (lpCtrl->bDoubleAttack && CheckAnimNumFrame(lpAnimCtrl, 50.0f)) {
            ChangeAnimParam(lpMy, 51, 0.0f);
            break;
        }


        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case 53:

        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case 137:
    case 138:
    case 139:

        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 130);
        }
        break;
    case 51:
    default:
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActAttack4Seimei(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 50:

        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }

        if (20.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 30.0f) {
            switch (lpCtrl->btnId) {
            case 255:
                if (lpCtrl->key.lpPad->edge.bit.Rdown) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 0:
                if (lpCtrl->key.lpPad->edge.bit.Rleft) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            case 1:
                if (lpCtrl->key.lpPad->edge.bit.Rup) {
                    lpCtrl->bDoubleAttack = !lpCtrl->bDoubleAttack;
                }
                break;
            }
        }


        if (lpCtrl->bDoubleAttack && CheckAnimNumFrame(lpAnimCtrl, 30.0f)) {
            ChangeAnimParam(lpMy, 51, 0.0f);
            break;
        }


        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    case 53:

        if (lpAnimCtrl->NumFrame <= 30.0f && lpMy->Target.lpMdl) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        }
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;

    case 51:
    default:
        SetMyAttackAction(lpMy, lpCtrl, lpCtrl->btnId);
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActDamage(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 70:
    case 72:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 71, 0.0f);
        }
        break;
    case 76:
    case 78:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 77, 0.0f);
        }
        break;
    case 100:
    case 102:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 101, 0.0f);
        }
        break;
    case 106:
    case 108:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 107, 0.0f);
        }
        break;
    case 120:
    case 122:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 121, 0.0f);
        }
        break;
    case 150:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 151, 0.0f);
        }
        break;
    case 71:
    case 77:
    case 101:
    case 107:
    case 121:
        break;
    case 151:
        if (lpCtrl->BreakFollow == 255) {

            SetMyDead(lpMy, lpCtrl, ANIM_KEEP);
        }
        break;
    case 140:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 130);
        }
    case 141:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 132);
        }
    case 142:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 135);
        }
        break;
    case 143:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 144, 0.0f);
        }
        break;
    case 144:
        if (CheckAnimEndFrame(lpAnimCtrl)) {

            SetMyDead(lpMy, lpCtrl, ANIM_KEEP);
        }
        break;
    case 145:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->bClinged = 0;
            SetMyStay(lpMy, lpCtrl, 130);
        }
        break;
    default:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->bClinged) lpCtrl->ClingedDisable = 300;
            lpCtrl->bClinged = 0;
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActDead(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{

    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;


    if (CheckAnimEndFrame(lpAnimCtrl)) {
        if (CheckFadeEnd()) {
            lpCtrl->bDead = 1;
            SetGameOver();
        }
    }

    switch (lpMy->IndexAnim) {
    case 72:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 76, 0.0f);
        }
        break;
    case 76:
    case 78:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 78, 0.0f);
        }
        break;
    case 102:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 106, 0.0f);
        }
        break;
    case 106:
    case 108:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 108, 0.0f);
        }
        break;
    case 122:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 122, 0.0f);
        }
        break;
    }
}






static void MyActDoor(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    float Dist = 1.0f; /* derived name */

    if (CheckAnimNumFrame(lpAnimCtrl, 90.0f)) {
        SetFadeMng(8, (int[4]){0, 0, 0, 0}, 80, 0, 0, 30, 50);
    }

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        if (lpCtrl->DoorType == 1) {

            SetMyCrouch(lpMy);

        }

        else {
            SetMyStay(lpMy, lpCtrl, 0);
        }


        lpMy->MapHitOff = 0;
        lpMy->GravOff = 0;
        lpMy->CharHitOutOff = 0;


        lpMy->Pos[0] -= Dist * sinf(lpMy->Ang[1]);
        lpMy->Pos[2] -= Dist * cosf(lpMy->Ang[1]);


        SND_Play2D(1031, 100, 0);
    }
}






static void MyActConcentrate(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{

    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;


    switch (lpMy->IndexAnim) {
    case 46:
        if (CheckAnimNumFrame(lpAnimCtrl, 10.0f)) {

            Menu_TD_CallOrder(120076, 924, 1);

        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 47, 0.0f);

            EneEraseAllFriend();
            lpCtrl->ConcentLoop = 0;

            FECard_SetFade(1, 0);

            switch (GameSt.PlayerId) {
            case 0:
                lpCtrl->sndConcentrateHdl = SND_Play3DPoint(3089, 100, 0, lpMy->Pos, 25.0f);
                break;
            case 1:
                lpCtrl->sndConcentrateHdl = SND_Play3DPoint(3193, 100, 0, lpMy->Pos, 25.0f);
                break;
            case 2:
                lpCtrl->sndConcentrateHdl = SND_Play3DPoint(3290, 100, 0, lpMy->Pos, 25.0f);
                break;
            }
        }
        break;
    case 47:
        if (!lpCtrl->key.lpPad->button.bit.R1 ||
            (lpMy->Hp >= lpCtrl->HpRecMax && lpCtrl->HeartBeat <= 0)) {
            ChangeAnimParam(lpMy, 48, 0.0f);

            SND_Stop(lpCtrl->sndConcentrateHdl);
            lpCtrl->sndConcentrateHdl = -1;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->ConcentLoop != 1) lpCtrl->ConcentLoop++;
        }
        if (lpCtrl->ConcentLoop == 1) {
            SetHeartRate(lpMy, 1, 7);
        }
        break;
    case 48:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);

            FECard_SetFade(1, 1);
        }
        break;
    default:
        ChangeAnimParam(lpMy, 46, 0.0f);
        break;
    }
}






static void MyActBlast(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 63:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 64, 0.0f);
        }
        break;
    case 64:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActCrouch(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    ENEPARAM *lpMyPrm = lpMy->lpMdlData->lpPrm;

    switch (lpMy->IndexAnim) {
    case 85:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 87, 0.0f);
        }
        break;
    case 86:
        if (!lpCtrl->bCrouch) {
            ChangeAnimParam(lpMy, 89, 0.0f);
        }
        else if (lpCtrl->moveRange[0] <= 7200.0f) {
            ChangeAnimParam(lpMy, 87, 0.0f);
        }
        else if (ABS(Math_GetAngleDist(lpMy->Ang[1], lpCtrl->moveAngle[0])) >= PI / 2.0f) {
            ChangeAnimParam(lpMy, 88, 0.0f);
        }
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->moveAngle[0], DEG2RAD(1));
        break;
    case 87:
        if (!lpCtrl->bCrouch) {
            ChangeAnimParam(lpMy, 89, 0.0f);
        }
        else if (lpCtrl->moveRange[0] > 7200.0f) {
            if (ABS(Math_GetAngleDist(lpMy->Ang[1], lpCtrl->moveAngle[0])) < PI / 2.0f) {
                ChangeAnimParam(lpMy, 86, 0.0f);
            }
            else {
                ChangeAnimParam(lpMy, 88, 0.0f);
            }
        }
        break;
    case 88:
        if (!lpCtrl->bCrouch) {
            ChangeAnimParam(lpMy, 89, 0.0f);
        }
        else if (lpCtrl->moveRange[0] <= 7200.0f) {
            ChangeAnimParam(lpMy, 87, 0.0f);
        }
        else if (ABS(Math_GetAngleDist(lpMy->Ang[1], lpCtrl->moveAngle[0])) < PI / 2.0f) {
            ChangeAnimParam(lpMy, 86, 0.0f);
        }
        lpMy->Ang[1] =
            Math_GotoAngle(lpMy->Ang[1], NORMALIZE_ANGLE(lpCtrl->moveAngle[0] + PI), DEG2RAD(1));
        break;
    case 89:
        if (CheckAnimEndFrame(lpAnimCtrl)) {

            lpMy->HitHigh = lpMyPrm->hitH / 100.0f * lpMy->Scl[1];

            FECard_SetFade(2, 1);
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}






static void MyActJump(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    float correctFrame = GetMyJumpCorrectFrame(lpMy);

    if (lpAnimCtrl->NumFrame < correctFrame) {

        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
        Math_GotoVectorXZ(lpMy->Pos, lpMy->Acc, lpMy->Target.distXZ / correctFrame);
    }
    if (CheckAnimNumFrame(lpAnimCtrl, correctFrame)) {

        sceVu0CopyVector(lpMy->Pos, lpMy->Acc);

        lpAnimCtrl->Flag &= ~0x10;
    }

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        SetMyStay(lpMy, lpCtrl, 0);
        lpMy->GravOff = 0;
        lpMy->MapHitOff = 0;
        lpMy->CharHitOutOff = 0;
    }
}







static void MyActTotter(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    float Ang = lpMy->Target.angY;
    PATH_MNG *lpPathMng = lpMy->lpPathMng;
    float AngDist, Dist;

    UpdateMovePathTotter(lpMy);


    if (!lpMy->lpPathMng) {
        SetMyNormalMode();
        SetMyControlOff();
        SetGoToEndingFade();
        return;
    }

    if (lpMy->timer % 120 < 60) {
        AngDist = Math_GetAngleDist(lpCtrl->moveAngle[0], Ang);
        Dist = Math_GetDistXZ(lpPathMng->lpNowPath->Pos, lpMy->Pos);

        if (Dist < 2.0f * lpMy->HitSize) {

            lpCtrl->totterAngle = lpMy->Target.angY;
        }
        else if (ABS(AngDist) < DEG2RAD(20)) {

            lpCtrl->totterAngle = Ang + lpCtrl->moveAngle[0];
        }
        else if (AngDist >= DEG2RAD(20)) {
            lpCtrl->totterAngle = DEG2RAD(20) + Ang;
        }
        else {
            lpCtrl->totterAngle = Ang - DEG2RAD(20);
        }
        lpCtrl->totterAngle = NORMALIZE_ANGLE(lpCtrl->totterAngle);

        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpCtrl->totterAngle, DEG2RAD(1));
    }

    else {
        lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], Ang, DEG2RAD(2));
    }
}






static void MyActFall(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;


    switch (lpMy->IndexAnim) {
    case 55:
        if (lpAnimCtrl->NumFrame < 30.0f) {
            lpMy->Ang[1] = Math_GotoAngle(lpMy->Ang[1], lpMy->Target.angY, lpMy->Target.angStep);
            Math_GotoVectorXZ(lpMy->Pos, lpMy->Acc, lpMy->Target.distXZ / 30.0f);
        }
        if (CheckAnimNumFrame(lpAnimCtrl, 30.0f)) {

            sceVu0CopyVector(lpMy->Pos, lpMy->Acc);

            lpAnimCtrl->Flag &= ~0x10;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 56, 0.0f);

            SfxPostEffect_SetEnable(0, 0);
            SetLightDizzy(0);
        }
        break;
    case 56:
        if (lpCtrl->key.lpPad->button.bit.Rright) {
            ChangeAnimParam(lpMy, 57, 0.0f);
        }
        break;
    case 57:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetMyStay(lpMy, lpCtrl, 0);
            lpMy->GravOff = 0;
            lpMy->MapHitOff = 0;
            lpMy->CharHitOutOff = 0;
        }
        break;
    }
}






static void MyActPullIn(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;

    switch (lpMy->IndexAnim) {
    case 120:
        lpMy->Pos[1] += 0.4f / lpAnimCtrl->EndFrame;
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpMy, 121, 0.0f);
        }
        break;
    case 121:
        if (lpMy->Pos[1] >= 1.2f) {

            if (CheckFadeEnd() && !lpCtrl->bDead) {
                lpCtrl->bDead = 1;
                SetGameOver();
            }
        }
        else if (lpMy->Pos[1] >= 0.8f) {

            lpMy->Pos[1] += 0.004f;
        }

        else {
            lpMy->Pos[1] += 0.001f;
        }
        break;
    case 74:
        lpMy->Pos[1] -= 0.2f / lpAnimCtrl->EndFrame;
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpMy->Pos[1] = 0.0f;
            lpCtrl->ClingedDisable = 300;
            SetMyStay(lpMy, lpCtrl, 0);
            lpMy->GravOff = 0;
            lpMy->MapHitOff = 0;
        }
        break;
    }
}






void SetMyStay(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animId = AnimIndex;

    switch (AnimIndex) {
    case 0:
    case 1:
        if (CheckMyTired(lpMy)) animId = 1;
        else animId = 0;
        break;
    }
    lpCtrl->func.actID = MYACT_STAY;

    ChangeAnimParam(lpMy, animId, 0.0f);
}

/* Derived name: expanded where it is called, so the image keeps no name for it. */
static void SetMyWalk(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex, float Frame)
{
    lpCtrl->func.actID = MYACT_WALK;
    ChangeAnimParam(lpMy, AnimIndex, Frame);
}

/* A character whose heart beats fast ends a run out of breath, if it has the animation.
   Derived name: expanded where it is called. */
static int SetMyDashEnd(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    if (lpCtrl->HeartBeat > 20 && CheckAnimParam(lpMy, 2)) {
        lpCtrl->bDashDisable = 1;
        SetMyStay(lpMy, lpCtrl, 2);
        return 1;
    }
    return 0;
}
void SetMyDamage(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex)
{

    if (lpCtrl->func.actID == MYACT_CONCENTRATE) {

        FECard_SetFade(1, 1);
    }

    lpCtrl->func.actID = MYACT_DAMAGE;
    ChangeAnimParam(lpMy, AnimIndex, 0.0f);

    switch (AnimIndex) {
    case 70:
    case 100:
    case 120:
    case 143:
        lpCtrl->bClinged = 1;
        break;
    }
}






void SetMyDead(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, unsigned short AnimIndex)
{

    if (lpCtrl->func.actID == MYACT_CONCENTRATE) {

        FECard_SetFade(1, 1);
    }


    SND_Play3DPoint(GameSt.PlayerId * 100 + 3054, 100, 0, lpMy->Pos, 25.0f);

    lpCtrl->func.actID = MYACT_DEAD;
    if (AnimIndex != ANIM_KEEP) {
        ChangeAnimParam(lpMy, AnimIndex, 0.0f);
    }
}





void SetMyDoor(struct _mdlmng *lpMy, sceVu0FVECTOR *Pos, float AngY, unsigned short AnimIndex,
               unsigned char DoorType)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    lpCtrl->func.actID = MYACT_DOOR;
    ChangeAnimParam(lpMy, AnimIndex, 0.0f);
    SetHokanFrame(lpMy, 0.0f);

    sceVu0CopyVector(lpMy->Pos, *Pos);
    lpMy->Ang[1] = AngY;

    ReCalcMi3Matrix(lpMy);
    UpdateWorldMatrixInAnim(lpMy);
    CsMngStabilize((unsigned int)lpMy, 30);

    lpCtrl->DoorType = DoorType;

    lpMy->MapHitOff = 1;
    lpMy->GravOff = 1;
    lpMy->CharHitOutOff = 1;


    if (lpCtrl->bCrouch) {
        ENEPARAM *lpMyPrm = lpMy->lpMdlData->lpPrm;

        lpMy->HitHigh = lpMyPrm->hitH / 100.0f * lpMy->Scl[1];

        FECard_SetFade(2, 1);
        lpCtrl->bCrouch = 0;
    }
}






void SetMyBlast(struct _mdlmng *lpMy, unsigned short AnimIndex)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    lpCtrl->func.actID = MYACT_BLAST;
    ChangeAnimParam(lpMy, AnimIndex, 0.0f);

    FECard_SetFade(1, 1);
}






void SetMyCrouch(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;

    lpCtrl->func.actID = MYACT_CROUCH;
    ChangeAnimParam(lpMy, 85, 0.0f);
    lpCtrl->bCrouch = 1;


    lpMy->HitHigh *= 0.5f;

    FECard_SetFade(2, 0);
}






void SetMyJump(struct _mdlmng *lpMy, unsigned short AnimIndex, float DistAng, float *OneStepPos)
{

    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    float AngDist, correctFrame;
    lpCtrl->func.actID = MYACT_JUMP;
    ChangeAnimParam(lpMy, AnimIndex, 0.0f);
    lpMy->GravOff = 1;
    lpMy->MapHitOff = 1;
    lpMy->CharHitOutOff = 1;

    lpMy->Target.angY = DistAng;
    AngDist = ABS(Math_GetAngleDist(lpMy->Ang[1], lpMy->Target.angY)); /* derived name */
    correctFrame = GetMyJumpCorrectFrame(lpMy);
    lpMy->Target.angStep = AngDist / correctFrame;

    sceVu0CopyVector(lpMy->Acc, OneStepPos);
    lpMy->Acc[3] = 1.0f;

    lpMy->Target.distXZ = Math_GetDist(lpMy->Pos, OneStepPos);

    lpAnimCtrl->Flag |= 0x10;
}






void SetMyFall(struct _mdlmng *lpMy, float DistAng, float *FallPos)
{

    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;
    float AngDist;
    struct SFXPOSTEFFECT_FLICKER_ST_ SfxPrm;
    lpCtrl->func.actID = MYACT_FALL;
    ChangeAnimParam(lpMy, 55, 0.0f);
    lpMy->GravOff = 1;
    lpMy->MapHitOff = 1;
    lpMy->CharHitOutOff = 1;

    lpMy->Target.angY = DistAng;
    AngDist = ABS(Math_GetAngleDist(lpMy->Ang[1], lpMy->Target.angY)); /* derived name */
    lpMy->Target.angStep = AngDist / 30.0f;

    sceVu0CopyVector(lpMy->Acc, FallPos);
    lpMy->Acc[3] = 1.0f;

    lpMy->Target.distXZ = Math_GetDist(lpMy->Pos, FallPos);

    lpAnimCtrl->Flag |= 0x10;




    SfxPrm.amplitude = 1.2f;
    SfxPrm.speed = 1.2f;
    SfxPrm.transparency = 0.5f;
    SfxPostEffect_SetFlickerParam(&SfxPrm);
    SfxPostEffect_SetEnable(0, 1);
    SetLightDizzy(1);

}






void SetMyPullIn(struct _mdlmng *lpMy)
{
    MY_CTRL *lpCtrl = lpMy->lpCtrlSt;


    lpCtrl->func.actID = MYACT_PULLIN;
    ChangeAnimParam(lpMy, 120, 0.0f);
    lpMy->GravOff = 1;
    lpMy->MapHitOff = 1;
    ClearMyStruggleStick(lpMy, lpCtrl);
}




















/* What the item or the spirit on a button does in the course of the attack. */
static void SetMyAttackAction(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int btn)
{

    MY_EQUIP *lpEquip = GetMyEquip(lpMy, btn);
    ENEPARAM *lpEnePrm;
    struct _animCtrl *lpAnimCtrl = lpMy->lpAnimCtrl;
    float ActFrame;
    int ObjId;

    unsigned short Button[3] = {1, 0, 2};
    unsigned char dmypoly_id;
    struct _mdlmng *lpFriend;


    if (CheckMyDizzyState(lpMy, lpCtrl)) {

        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetHeartRate(lpMy, 10, 5);
        }
        return;
    }

    switch (lpEquip->type) {
    case 0:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            SetHeartRate(lpMy, 10, 5);
        }
        break;
    case 1:
        lpEnePrm = GetEneParam(lpEquip->id, lpMy->TeamNo);
        if (lpEnePrm) {
            if (lpEnePrm->sfxId) {


                switch (GameSt.PlayerId) {
                case 0:
                    ActFrame = 33.0f;
                    ObjId = 30;
                    dmypoly_id = 1;
                    break;
                case 2:
                    ActFrame = 20.0f;
                    ObjId = 30;
                    dmypoly_id = 2;
                    break;
                case 1:



                    ActFrame = 50.0f;

                    ObjId = 20;
                    dmypoly_id = 2;
                    break;
                }

                if (CheckAnimNumFrame(lpAnimCtrl, ActFrame)) {
                    if (lpEnePrm->Attack[0].recover) {

                        SetMySfxItem(lpMy, lpEnePrm->sfxId, lpEnePrm->Attack[0].power);
                    }

                    else {
                        SetMySfxSpirit(lpMy, lpCtrl, lpEnePrm->sfxId, dmypoly_id, lpEnePrm->no, ObjId);
                    }
                    SetHeartRate(lpMy, lpEnePrm->useHeart, 4);
                    AddSpiritNum(lpEquip->id, -1, 1);


                    lpCtrl->UseWait[btn] = lpEnePrm->use_wait;


                    if (GetSpiritNum(lpEnePrm->no) == 0) {
                        SetMyEquip(lpMy, btn, 0, 0, 0);

                    }

                    FECard_StartVanish(Button[lpCtrl->btnId]);

                    if (CheckSpiritType(lpEnePrm->no) == 0) {
                        Menu_TD_CallOrder(120062, 920, 1);
                    }
                    if (CheckSpiritType(lpEnePrm->no) == 1) {
                        Menu_TD_CallOrder(120058, 921, 1);
                    }
                }
            }

            else {
                if (CheckAnimNumFrame(lpAnimCtrl, 1.0f)) {
                    lpFriend = &MdlMng[btn + 211];

                    if (!lpFriend->bUse) {
                        EneAppear(lpEquip->id, lpEquip->dataIndex, lpFriend, lpCtrl->SummonPos,
                                  lpMy->Ang[1], V1, 0, 6, 0, 0, 0);

                        SetHeartRate(lpMy, lpEnePrm->useHeart, 3);
                        AddSpiritNum(lpEquip->id, -1, 1);

                        FECard_StartVanish(Button[lpCtrl->btnId]);

                        lpCtrl->UseWait[btn] = lpEnePrm->use_wait;

                        if (CheckSpiritType(lpEnePrm->no) == 0) {
                            Menu_TD_CallOrder(120062, 920, 1);
                        }
                        if (CheckSpiritType(lpEnePrm->no) == 1) {
                            Menu_TD_CallOrder(120058, 921, 1);
                        }
                    }
                }
            }
        }
        break;
    }
}





/* A spirit that is thrown: at the enemy in front, or straight ahead. */
static void SetMySfxSpirit(struct _mdlmng *lpMy, MY_CTRL *lpCtrl, int SfxId,
                           unsigned char dmypoly_id, int SpiritId, int ObjId)
{
    struct _mdlmng *lpEne;
    sceVu0FVECTOR SfxPos, SfxAng, Dir;
    DMY_POLY *lpDmyPoly;






    lpDmyPoly = GetDummyPolyData(lpMy->lpMdlData, 0, dmypoly_id);
    sceVu0ApplyMatrix(SfxPos, lpMy->lpObjMat[lpDmyPoly->ObjectId], lpDmyPoly->Pos);


    sceVu0CopyVector(SfxAng, lpMy->Ang);
    SfxAng[1] = NORMALIZE_ANGLE(SfxAng[1] + PI);


    SfxCalc_Ang2Vec(Dir, SfxAng[0], SfxAng[1]);



    lpEne = SfxUtil_FindChar_Fan(1, SfxPos, Dir, 10.0f, DEG2RAD(60), 1);



    if (lpEne) {
        sceVu0FVECTOR vAim;


        lpDmyPoly = GetDummyPolyData(lpEne->lpMdlData, 0, 5);
        if (lpDmyPoly) {

            sceVu0ApplyMatrix(vAim, lpEne->lpObjMat[lpDmyPoly->ObjectId], lpDmyPoly->Pos);
        }

        else {
            float High = lpEne->Pos[1] - 0.5f * lpEne->HitHigh;
            sceVu0CopyVector(vAim, (float[4]){lpEne->Pos[0], High, lpEne->Pos[2], 1.0f});
        }


        sceVu0SubVector(Dir, vAim, SfxPos);
        sceVu0Normalize(Dir, Dir);
    }


    SFX_Create_OnDir_Dmg(SfxId, SfxPos, Dir, SpiritId, 0);
}

/* Derived name: expanded where it is called, so the image keeps no name for it. */
static void SetMySfxItem(struct _mdlmng *lpMy, int SfxId, int HeartRate)
{
    SFX_Create_OnAng(SfxId, lpMy->Pos, V0);
    SetHeartRate(lpMy, HeartRate, 9);
}

/* The walk up or down stairs, while the character is on them.
   Derived name: expanded where it is called. */
static void SetMyStairsAnim(struct _mdlmng *lpMy, MY_CTRL *lpCtrl)
{
    switch (lpCtrl->StairsState) {
    case 1:
        if (lpMy->IndexAnim != 61) {
            ChangeAnimParam(lpMy, 61, 0.0f);
        }
        break;
    case 2:
        if (lpMy->IndexAnim != 60) {
            ChangeAnimParam(lpMy, 60, 0.0f);
        }
        break;
    case 0:
        if (lpMy->IndexAnim == 61 || lpMy->IndexAnim == 60) {
            SetMyStay(lpMy, lpCtrl, 0);
        }
        break;
    }
}













/* The frames a jump takes to reach its end. */
static float GetMyJumpCorrectFrame(struct _mdlmng *lpMy)
{
    float correctFrame = 0.0f;

    switch (lpMy->IndexAnim) {
    case 95:
        correctFrame = 30.0f;
        break;
    case 96:
        correctFrame = 45.0f;
        break;
    case 66:
        if (GameSt.PlayerId == 0) correctFrame = 30.0f;
        else if (GameSt.PlayerId == 1) correctFrame = 40.0f;
        break;
    case 67:
        if (GameSt.PlayerId == 0) correctFrame = 30.0f;
        else if (GameSt.PlayerId == 1) correctFrame = 40.0f;
        break;
    case 68:
        if (GameSt.PlayerId == 0) correctFrame = 30.0f;
        else if (GameSt.PlayerId == 1) correctFrame = 30.0f;
        break;
    case 69:
        if (GameSt.PlayerId == 0) correctFrame = 50.0f;
        else if (GameSt.PlayerId == 1) correctFrame = 60.0f;
        break;
    }
    return correctFrame;
}
