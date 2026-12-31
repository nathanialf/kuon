#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

static void E011ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E011ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE011StayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE011WalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE011AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE011RollState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);






















void E011ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = E011ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = E011ThkWalk;
}






static void E011ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE011AttackState(lpEne, lpCtrl)) {
        CheckE011StayState(lpEne, lpCtrl);

        lpCtrl->stayTimer++; }
}






static void E011ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE011AttackState(lpEne, lpCtrl)) {
        CheckE011WalkState(lpEne, lpCtrl);

        lpCtrl->walkTimer++; }
}






static unsigned int CheckE011StayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpEne->Target.lpMdl) {
        if (lpCtrl->attackOff) {

            if (CheckE011RollState(lpEne, lpCtrl)) { return 1; }
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
                return 1;
            }
        }

        else {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
            return 1;
        }
    }

    else {
        if (lpCtrl->stayTimer > 120 && rand() % 100 < 5) {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
            return 1;
        }
    }
    return 0;
}






static unsigned int CheckE011WalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    int rnd;
    if (lpEne->Target.lpMdl) {
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->attackOff) {

                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
            }

            else {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
            }
            return 1;
        }
    }

    else {
        if (lpCtrl->walkTimer % 60 == 0) {
            rnd = rand() % 100;
            if (rnd < 10) {
                lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(180.0f));
            }
            else if (rnd < 20) {
                lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(180.0f));
            }
            else if (rnd < 50) {
                lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(20.0f));
            }
            else if (rnd < 80) {
                lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(20.0f));
            }
        }
    }
    return 0;
}






static unsigned int CheckE011AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;



    if (!CheckEneAttackEnable(lpEne, lpCtrl)) { return 0; }

    for (i = 0; i < 5; i++) {

        if (!EneSearchAttackRange(lpEne, lpCtrl, i))
            continue;
        if (lpEnePrm->Attack[i].clingAt) {
            if (!SetE011ClingAndPush(lpEne, lpCtrl)) continue;
        }

        else {
            ChangeAnimParam(lpEne, (unsigned short)(i + 50), 0.0f);
        }
        lpEne->AttackNo = i;
        lpCtrl->func.actID = ENEACT_ATTACK;
        return 1;
    }

    return 0;
}






static unsigned int CheckE011RollState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    if (!lpEne->Target.lpMdl) { return 0; }

    if (lpEne->IndexAnim == 18 || lpEne->IndexAnim == 19) { return 0; }


    if (ABS(Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.angY)) < PI / 2.0f) { return 0; }

    if (ABS(Math_GetAngleDist(NORMALIZE_ANGLE(lpEne->Ang[1] + PI / 2.0f), lpEne->Target.angY)) < PI / 2.0f) {
        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 19);
    }
    else {
        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 18);
    }
    return 1;
}
