#include "P007Thk.h"

static void P007ThkStay(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP007AttackState(struct _mdlmng *, ENECTRL *);

























void P007ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P007ThkStay;
}






static void P007ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (CheckP007AttackState(lpEne, lpCtrl))
        return; }

static unsigned int CheckP007AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl) /* derived name */
{
    if (!CheckEneAttackEnable(lpEne, lpCtrl)) {
        return 0;
    }
    if (EneSearchAttackRange(lpEne, lpCtrl, 0)) {
        if (CheckAnimParam(lpEne->Target.lpMdl, 34)) {
            lpEne->AttackNo = 0;
        } else {
            lpEne->AttackNo = 1;
        }
        ChangeAnimParam(lpEne, (unsigned short)(lpEne->AttackNo + 50), 0.0f);
        lpCtrl->func.actID = ENEACT_DEAD;
        lpEne->Hp = 0;
        return 1;
    }
    return 0;
}
