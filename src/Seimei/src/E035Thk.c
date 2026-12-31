#include "Anim.h"
#include "Ene.h"

static void E035ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E035ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE035AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

























void E035ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = E035ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = E035ThkWalk;
}






static void E035ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE035AttackState(lpEne, lpCtrl)) {
        CheckEneStayState(lpEne, lpCtrl);

        lpCtrl->stayTimer++;


        SetMyCrouchDisable(1);
    } }






static void E035ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE035AttackState(lpEne, lpCtrl)) {
        CheckEneWalkState(lpEne, lpCtrl);

        lpCtrl->walkTimer++;


        SetMyCrouchDisable(1);
    } }

/* Never emitted: expanded in both callers. The name follows CheckE032AttackState (E032Thk.c). */
static unsigned int CheckE035AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl) /* derived name */
{
    int i;

    if (!CheckEneAttackEnable(lpEne, lpCtrl)) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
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
