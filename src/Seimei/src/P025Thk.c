#include "P025Thk.h"

static void P025ThkStay(struct _mdlmng *, ENECTRL *);
static void P025ThkWalk(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP025AttackState(struct _mdlmng *, ENECTRL *);

void P025ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P025ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = P025ThkWalk;
}

static void P025ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckP025AttackState(lpEne, lpCtrl)) {
        if (!lpCtrl->bWeak) {
            CheckEneStayState(lpEne, lpCtrl);
        }
        lpCtrl->stayTimer++;
    }
}

static void P025ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckP025AttackState(lpEne, lpCtrl)) {
        if (!lpCtrl->bWeak) {
            CheckEneWalkState(lpEne, lpCtrl);
        }
        lpCtrl->walkTimer++;
    }
}

static unsigned int CheckP025AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int AttackNo;
    struct _mdlmng *lpTarget;

    if (!CheckEneAttackEnable(lpEne, lpCtrl)) {
        return 0;
    }

    AttackNo = lpCtrl->bWeak != 0;
    if (!EneSearchAttackRange(lpEne, lpCtrl, AttackNo)) {
        return 0;
    }
    if (lpCtrl->bWeak) {
        lpTarget = lpEne->Target.lpMdl;
        lpEne->AttackNo = AttackNo;
        lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 51);

        if (CheckAnimParam(lpTarget, 45)) {
            ((ENECTRL *)lpTarget->lpCtrlSt)->captureLock = 2;
            SFX_Create_OnAng(442, lpTarget->Pos, V0);
        } else {
            SFX_Create_OnAng(443, lpTarget->Pos, V0);
        }
    } else {
        ChangeAnimParam(lpEne, 50, 0.0f);
        lpEne->AttackNo = AttackNo;
        lpCtrl->func.actID = ENEACT_ATTACK;
    }
    return 1;
}
