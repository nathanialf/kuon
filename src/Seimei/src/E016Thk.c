#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

static void E016ThkAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ThkDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ThkDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE016WalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void E016ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_APPEAR] = E016ThkAppear;
    lpCtrl->func.ThkFunc[ENEACT_STAY] = E016ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = E016ThkWalk;
    lpCtrl->func.ThkFunc[ENEACT_DAMAGE] = E016ThkDamage;
    lpCtrl->func.ThkFunc[ENEACT_DEAD] = E016ThkDead;
}

static void E016ThkAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static void E016ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    CheckE016WalkState(lpEne, lpCtrl);
    lpCtrl->stayTimer++;
}

static void E016ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    CheckE016WalkState(lpEne, lpCtrl);
    lpCtrl->walkTimer++;
}

static void E016ThkDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static void E016ThkDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static unsigned int CheckE016WalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int rnd;

    if (lpEne->Target.lpMdl) {
        switch (lpCtrl->func.actID) {
        case ENEACT_STAY:
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
            return 1;
        case ENEACT_WALK:
            if (lpCtrl->walkTimer % (rand() % 20 + 50) == 0) {
                if (!lpCtrl->bDash) {
                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
                }
                if (lpCtrl->bDash == 1) {
                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
                }
                lpCtrl->walkTimer = 0;
                lpEne->Pos[1] = -1.35f;
            }
            break;
        }
    } else {
        switch (lpCtrl->func.actID) {
        case ENEACT_STAY:
            if (lpCtrl->stayTimer > 120 && rand() % 100 < 10) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
                lpEne->Pos[1] = -1.35f;
            }
            break;
        case ENEACT_WALK:
            if (lpCtrl->walkTimer % (rand() % 20 + 50) == 0) {
                rnd = rand() % 100;
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
                lpEne->Pos[1] = -1.35f;
                if (rnd < 10) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(180.0f));
                } else if (rnd < 20) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(180.0f));
                } else if (rnd < 50) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(20.0f));
                } else if (rnd < 80) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(20.0f));
                }
            }
            break;
        }
    }
    return 0;
}
