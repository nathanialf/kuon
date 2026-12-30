#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "Param.h"
#include "sce/libvu0.h"

static void E042ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E042ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void E042ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_STAY] = E042ActStay;
    lpCtrl->func.ActFunc[ENEACT_ATTACK] = E042ActAttack;

    lpCtrl->noDamage = 65535;
    lpCtrl->bHitOff = 1;
    lpEne->HitOff = 1;
    lpEne->MapHitOff = 1;
    lpEne->GravOff = 1;
}

static void E042ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _mdlmng *lpMy = &MdlMng[160];

    EneSetTarget(lpEne, lpCtrl, lpMy);
    sceVu0CopyVector(lpEne->Pos, lpMy->Pos);
    lpMy->Ang[1] = lpEne->Ang[1];

    SetE042ClingAndPush(lpEne, lpCtrl);
    lpEne->AttackNo = 0;
    lpCtrl->func.actID = ENEACT_ATTACK;
}

static void E042ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float CorrectAng = lpEnePrm->Attack[lpEne->AttackNo].angCorrect / 10.0f;

    EneSetTarget(lpEne, lpCtrl, &MdlMng[160]);

    switch (lpEne->IndexAnim) {
    case 100:
        if (lpCtrl->lpCling->IndexAnim == 153) {
            ChangeAnimParam(lpEne, 103, 0.0f);
        } else {
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                ChangeAnimParam(lpEne, 101, 0.0f);

                lpCtrl->stayTimer = 0;
            }
        }
        SetEneBackClingPos(lpEne, lpCtrl);
        break;
    case 101:
        if (lpCtrl->lpCling->IndexAnim == 153) {
            ChangeAnimParam(lpEne, 103, 0.0f);
        } else {
            if (++lpCtrl->stayTimer == 300) {
                ((MY_CTRL *)lpEne->Target.lpMdl->lpCtrlSt)->BreakFollow = 255;
            }
        }
        SetEneBackClingPos(lpEne, lpCtrl);
        break;
    case 103:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->lpCling = NULL;
            if (lpEne->Alpha >= 0.04f) {
                lpEne->Alpha -= 0.02f;
            } else {
                lpEne->Alpha = 0.0f;
                lpCtrl->bFree = 1;
                EneDeadProc(lpEne, lpCtrl);
            }
        }
        break;
    }

    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(CorrectAng));
}

int SetE042ClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    MY_CTRL *lpMyCtrl;
    float AngDist;

    if (lpEne->Target.lpMdl->lpMdlData->MdlType) {
        return 0;
    }
    lpMyCtrl = lpEne->Target.lpMdl->lpCtrlSt;
    AngDist = ABS(Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.lpMdl->Ang[1]));

    if (lpMyCtrl->bClinged) {
        return 0;
    }
    if (lpMyCtrl->bControlOff) {
        return 0;
    }
    if (lpMyCtrl->func.actID == 6) {
        return 0;
    }

    ChangeAnimParam(lpEne, 100, 0.0f);
    lpCtrl->lpCling = lpEne->Target.lpMdl;

    SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 150);
    ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
    SetEneBackClingPos(lpEne, lpCtrl);

    if (!lpEnePrm->breakfollow) {
        lpMyCtrl->BreakFollow = 50;
    } else {
        lpMyCtrl->BreakFollow = lpEnePrm->breakfollow;
    }

    return 1;
}
