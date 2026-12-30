#include "sce/stdlib.h"
#include "P004Thk.h"

static void P004ThkStay(struct _mdlmng *, ENECTRL *);
static void P004ThkWalk(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP004AttackState(struct _mdlmng *, ENECTRL *);
static void SetHairScale(struct _mdlmng *, float);

void P004ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    float HairScl = 0.5f + 0.1f * (rand() % 11);

    lpCtrl->func.ThkFunc[ENEACT_STAY] = P004ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = P004ThkWalk;

    SetHairScale(lpEne, HairScl);
}

static void P004ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckP004AttackState(lpEne, lpCtrl)) {
        CheckEneStayState(lpEne, lpCtrl);
        lpCtrl->stayTimer++;
    }
}

static void P004ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckP004AttackState(lpEne, lpCtrl)) {
        CheckEneWalkState(lpEne, lpCtrl);
        lpCtrl->walkTimer++;
    }
}

static unsigned int CheckP004AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;
    int start;

    if (!CheckEneAttackEnable(lpEne, lpCtrl)) {
        return 0;
    }
    if (lpCtrl->bWeak) {
        start = 2;
    } else {
        start = 0;
    }
    for (i = start; i < start + 2; i++) {
        if (!EneSearchAttackRange(lpEne, lpCtrl, i)) {
            continue;
        }
        ChangeAnimParam(lpEne, (unsigned short)(i + 50), 0.0f);
        lpEne->AttackNo = i;
        lpCtrl->func.actID = ENEACT_ATTACK;
        return 1;
    }
    return 0;
}

static void SetHairScale(struct _mdlmng *lpEne, float HairScl) /* derived name */
{
    SetAnimUserScale(lpEne, 21, (float[4]){1.0f, HairScl, 1.0f});
    SetAnimUserScale(lpEne, 22, (float[4]){1.0f, HairScl, 1.0f});
    SetAnimUserScale(lpEne, 23, (float[4]){1.0f, HairScl, 1.0f});
    SetAnimUserScale(lpEne, 24, (float[4]){1.0f, HairScl, 1.0f});
    SetAnimUserScale(lpEne, 25, (float[4]){1.0f, HairScl, 1.0f});
    SetAnimUserScale(lpEne, 26, (float[4]){1.0f, HairScl, 1.0f});
}
