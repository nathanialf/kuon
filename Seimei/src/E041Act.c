#include "Anim.h"
#include "Ene.h"

static void E041ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetE041Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
























void E041ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_DEAD] = E041ActDead;


    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetE041Dead;
}






static void E041ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    switch (lpEne->IndexAnim) {
    case 91:

        if (CheckAnimNumFrame(lpAnimCtrl, 130.0f)) {
            lpCtrl->bFree = 1;
            EneDeadProc(lpEne, lpCtrl);
        }
        break;
    }
}







static void SetE041Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, 91, 0.0f);
}
