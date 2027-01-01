#include "Anim.h"
#include "Ene.h"
#include "Model.h"

static void E032ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E032ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static unsigned int CheckE032AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl);























void E032ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = E032ThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = E032ThkWalk;
}






static void E032ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE032AttackState(lpEne, lpCtrl)) {
        CheckEneStayState(lpEne, lpCtrl);

        lpCtrl->stayTimer++; }
}






static void E032ThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckE032AttackState(lpEne, lpCtrl)) {
        CheckEneWalkState(lpEne, lpCtrl);

        lpCtrl->walkTimer++; }
}






static unsigned int CheckE032AttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;




    if (!CheckEneAttackEnable(lpEne, lpCtrl)) { return 0; }

    for (i = 0; i < 5; i++) {

        if (!EneSearchAttackRange(lpEne, lpCtrl, i))
            continue;
        if (i == 1 && !CheckE032UseSpirit(lpEne, lpCtrl))
            continue;
        ChangeAnimParam(lpEne, (unsigned short)(i + 50), 0.0f);
        lpEne->AttackNo = i;
        lpCtrl->func.actID = ENEACT_ATTACK;
        return 1;
    }

    return 0;
}








struct _mdlmng *CheckE032UseSpirit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;
    struct _mdlmng *lpSpirit = &MdlMng[MDLMNG_ENE + 5];

    for (i = 0; i < 1; i++, lpSpirit++)
        if (!lpSpirit->bUse) {
            return lpSpirit;
        }
    return NULL;
}
