#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "MyDamage.h"
#include "Param.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

static void E003ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E003ActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E003ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void E003ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_STAY] = E003ActStay;
    lpCtrl->func.ActFunc[ENEACT_WALK] = E003ActWalk;
    lpCtrl->func.ActFunc[ENEACT_ATTACK] = E003ActAttack;
}

static void E003ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpEne->Ang[1] =
        Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY,
                       DEG2RAD(((ENEPARAM *)lpEne->lpMdlData->lpPrm)->angStayCorrect / 10.0f));
}

static void E003ActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpEne->Ang[1] =
        Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY,
                       DEG2RAD(((ENEPARAM *)lpEne->lpMdlData->lpPrm)->angMoveCorrect / 10.0f));
}

static void E003ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float CorrectAng = lpEnePrm->Attack[lpEne->AttackNo].angCorrect / 10.0f;

    switch (lpEne->IndexAnim) {
    case 60:
        if (CheckEneClingOut(lpEne, lpCtrl, 123)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpEne, 61, 0.0f);
        }
        break;
    case 61:
        if (CheckEneClingOut(lpEne, lpCtrl, 123)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            int rnd = rand() % 100;
            MY_CTRL *lpMyCtrl = lpCtrl->lpCling->lpCtrlSt;
            int biterate = lpEnePrm->bite_rate;

            if (!biterate) {
                biterate = 50;
            }
            if (rnd < biterate && !lpCtrl->attackOff) {
                ChangeAnimParam(lpEne, 62, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 122);
            }
        }
        break;
    case 62:
        if (CheckEneClingOut(lpEne, lpCtrl, 123)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 62, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 61, 0.0f);
                lpCtrl->attackOff = lpEnePrm->bite_wait_time;
            }
        }
        break;
    case 63:
    default:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpEne->HitOff = 0;
            lpEne->GravOff = 0;
            lpCtrl->lpCling = NULL;
            lpCtrl->attackOff = lpEnePrm->Attack[lpEne->AttackNo].waitTime;
            if (lpEne->Target.lpMdl && lpCtrl->attackOff) {
                SetEneAttackOff(lpEne, lpCtrl);
            } else {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
            }
            lpEne->Target.angY = lpEne->Ang[1];
        }
        break;
    }

    if (lpCtrl->lpCling) {
        SetEneFrontClingPos(lpEne, lpCtrl);
    }

    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(CorrectAng));
}

int SetE003ClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    ENEPARAM *lpTargetPrm = lpEne->Target.lpMdl->lpMdlData->lpPrm;
    MY_CTRL *lpMyCtrl;
    float AngDist;

    if (lpEne->Target.lpMdl->lpMdlData->MdlType) {
        return 0;
    }
    if (!lpTargetPrm->clingTarget) {
        return 0;
    }
    if (GetCamCtrlMode() == 2) {
        return 0;
    }

    lpMyCtrl = lpEne->Target.lpMdl->lpCtrlSt;
    if (lpMyCtrl->ClingedDisable) {
        return 0;
    }
    if (ABS(lpEne->Pos[1] - lpEne->Target.lpMdl->Pos[1]) > 0.2f) {
        return 0;
    }
    if (!CheckMyDamage(lpEne->Target.lpMdl, lpEne)) {
        return 0;
    }

    AngDist = ABS(Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.lpMdl->Ang[1]));
    if (DEG2RAD(150.0f) < AngDist && AngDist < PI) {
        ChangeAnimParam(lpEne, 60, 0.0f);
        lpCtrl->lpCling = lpEne->Target.lpMdl;
        lpCtrl->ClingDmgMyAnim = 124;
        lpEne->HitOff = 1;
        lpEne->GravOff = 1;
        lpEne->MapHitOff = 1;
        SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 120);
        ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
        SetEneFrontClingPos(lpEne, lpCtrl);
        lpCtrl->ClingPos = 0;
        lpCtrl->ClingFree = 0;
    }

    if (!lpEnePrm->breakfollow) {
        lpMyCtrl->BreakFollow = 50;
    } else {
        lpMyCtrl->BreakFollow = lpEnePrm->breakfollow;
    }

    return 1;
}
