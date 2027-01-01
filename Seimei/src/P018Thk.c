#include "P018Thk.h"

static void P018ThkStay(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP018AttackState(struct _mdlmng *, ENECTRL *);























void P018ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P018ThkStay;
}






static void P018ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckP018AttackState(lpEne, lpCtrl)) {
        lpCtrl->stayTimer++;
    } }

static unsigned int CheckP018AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl) /* derived name */
{
    if (!CheckEneAttackEnable(lpEne, lpCtrl)) {
        return 0;
    }
    if (EneSearchAttackRange(lpEne, lpCtrl, 0)) {
        lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 40);
        return 1;
    }
    return 0;
}
