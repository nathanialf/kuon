#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sce/libvu0.h"
#include "sce/stdlib.h"

static void E016ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E016ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void E016ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = E016ActAppear;
    lpCtrl->func.ActFunc[ENEACT_STAY] = E016ActStay;
    lpCtrl->func.ActFunc[ENEACT_WALK] = E016ActWalk;
    lpCtrl->func.ActFunc[ENEACT_DAMAGE] = E016ActDamage;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = E016ActDead;

    lpEne->HitOff = 1;
    lpEne->GravOff = 1;
    lpEne->MapHitOff = 1;
}

static void E016ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (CheckAnimEndFrame(lpEne->lpAnimCtrl)) {
        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
    }
}

static void E016ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpEne->Ang[1] =
        Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY,
                       DEG2RAD(((ENEPARAM *)lpEne->lpMdlData->lpPrm)->angStayCorrect / 10.0f));
}

static void E016ActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    float CorrectAng = ((ENEPARAM *)lpEne->lpMdlData->lpPrm)->angMoveCorrect / 10.0f;
    float angY;
    struct _mdlmng *lpMy;
    unsigned int gomy;

    lpMy = &MdlMng[160];
    gomy = 0;

    lpCtrl->bDash = 0;

    if (lpEne->Target.lpMdl) {
        if (lpEne->Target.distXZ < (rand() % 400) * 0.01f + 1.0f) {
            angY = NORMALIZE_ANGLE(lpEne->Target.angY + PI);
            if (rand() % 5) {
                lpCtrl->bDash = 1;
            }
            if (lpEne->Target.distXZ < 1.0f) {
                lpCtrl->bDash = 1;
            }
        } else {
            angY = NORMALIZE_ANGLE(lpEne->Target.angY);
            if (rand() % 10) {
                lpCtrl->bDash = 1;
            }
            gomy = 1;
        }

        if (lpEne->Target.distXZ < 0.1f) {
            if (!gomy) {
                lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 40);
            }
        }
    } else {
        angY = Math_GetPosToAngle(lpEne->Pos, lpMy->Pos) - PI;
    }

    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], angY, DEG2RAD(CorrectAng));
}

static void E016ActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static void E016ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}
