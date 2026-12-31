#include "P027Act.h"

static void P027ActStay(struct _mdlmng *, ENECTRL *);

























void P027ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_STAY] = P027ActStay;
}






static void P027ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;



    switch (lpEne->IndexAnim) {
    case 14:
    case 1:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
        break;
    case 90:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 91);
        }
        break;
    case 92:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 93);
        }
        break;
    case 3:
        if (CheckAnimEndFrame(lpAnimCtrl))
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
        break;
    }


}
