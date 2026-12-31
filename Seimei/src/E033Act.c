#include "Anim.h"
#include "Ene.h"

static void E033ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetE033Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);



























void E033ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_DEAD] = E033ActDead;


    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetE033Dead;
}






static void E033ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    switch (lpEne->IndexAnim) {
    case 90:

        if (CheckAnimNumFrame(lpAnimCtrl, 130.0f)) {
            lpCtrl->bFree = 1;
            EneDeadProc(lpEne, lpCtrl);
        }
        break;
    }
}







static void SetE033Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, 90, 0.0f);
}
