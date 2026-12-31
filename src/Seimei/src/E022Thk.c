#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

float E022JumpDst[2][4] = {
    {-123.6f, -9.352f, 2.6f, 1.0f},
    {-119.5f, -8.0f, 1.8f, 1.0f},
};

static void E022ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E022ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E022ThkJump(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE022StayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE022JumpState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void E022ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = E022ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = E022ThkWalk;
    lpCtrl->func.ThkFunc[ENEACT_JUMP] = E022ThkJump;
}

static void E022ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (CheckE022JumpState(lpEne, lpCtrl))
        return;
    if (!lpEne->State[1]) {
        if (CheckEneAttackState(lpEne, lpCtrl))
            return;
    }
    CheckE022StayState(lpEne, lpCtrl);

    lpCtrl->stayTimer++;
}

static void E022ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (CheckE022JumpState(lpEne, lpCtrl)) {
        return;
    }
    if (lpEne->IndexAnim != 18 && lpEne->IndexAnim != 19) {
        if (CheckEneAttackState(lpEne, lpCtrl)) {
            return;
        }
        CheckEneWalkState(lpEne, lpCtrl);
    } else {
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
    }
    lpCtrl->walkTimer++;
}

static void E022ThkJump(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static unsigned int CheckE022StayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpEne->State[1] == 2) {
        if (lpEne->Target.lpMdl) {
            lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(0.05f));
        }
        if (lpEne->State[0]++ > 180) {
            lpCtrl->func.SetActFunc[ENEACT_JUMP](lpEne, lpCtrl, 89);
            lpAnimCtrl->Flag |= 0x10;
            return 1;
        }
        return 0;
    }

    if (lpEne->Target.lpMdl) {
        if (CheckEneRollState(lpEne, lpCtrl)) {
            return 1;
        }
        switch (lpEne->IndexAnim) {
        case 14:
        case 1:
            break;
        case 0:
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 1);
            return 1;
        case 2:
            if (!lpCtrl->attackOff) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
            } else {
                if (CheckAnimEndFrame(lpAnimCtrl)) {
                    SetEneAttackOff(lpEne, lpCtrl);
                }
            }
            return 1;
        default:
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
            return 1;
        }
    } else {
        if (lpEne->IndexAnim == 0) {
            if (lpCtrl->stayTimer > 120 && rand() % 100 < 5) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                return 1;
            }
        } else if (lpEne->IndexAnim == 2) {
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                return 1;
            }
        }
    }
    return 0;
}

static unsigned int CheckE022JumpState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    float dist, angY, AngDist;

    if (lpEne->State[1] == 2) {
        return 0;
    }
    if (lpEne->Pos[2] < 1.6f || lpEne->Pos[2] > 6.0f) {
        return 0;
    }
    dist = Math_GetDistXZ(lpEne->Pos, E022JumpDst[0]);
    if (dist < 3.0f || dist > 6.0f) {
        return 0;
    }
    if ((lpEne->IndexAnim == 18 || lpEne->IndexAnim == 19) && lpEne->State[1] == 1) {
        SetModelTargetToPos(lpEne, E022JumpDst[0]);
        return 0;
    }

    if (!lpEne->State[1]) {
        if (lpEne->timer % 120 == 0 && rand() % 100 > 20) {
            lpEne->State[1] = 1;
        } else {
            return 0;
        }
    }

    angY = Math_VectorToAngle(-(E022JumpDst[0][0] - lpEne->Pos[0]),
                              -(E022JumpDst[0][2] - lpEne->Pos[2]));
    AngDist = ABS(Math_GetAngleDist(lpEne->Ang[1], angY));

    if (AngDist > DEG2RAD(90.0f)) {
        if (ABS(Math_GetAngleDist(NORMALIZE_ANGLE(lpEne->Ang[1] + PI / 2.0f), angY)) < PI / 2.0f) {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 19);
        } else {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 18);
        }
        lpCtrl->rollAng = AngDist / lpAnimCtrl->MaxFrame;
        return 0;
    }

    lpCtrl->func.SetActFunc[ENEACT_JUMP](lpEne, lpCtrl, 87);
    lpEne->GravOff = 1;
    lpEne->MapHitOff = 1;
    lpEne->HitOff = 1;

    lpEne->State[0] = 0;

    lpEne->State[1] = 2;

    lpEne->Acc[0] = dist / 35.0f;

    lpAnimCtrl->Flag |= 0x10;

    lpAnimCtrl->Flag |= 0x20;
    return 1;
}
