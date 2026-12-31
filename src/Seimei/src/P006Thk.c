#include "sce/stdlib.h"
#include "P006Thk.h"

static void P006ThkStay(struct _mdlmng *, ENECTRL *);




















void P006ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P006ThkStay;
}






static void P006ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (lpCtrl->stayTimer % 60 == 0 && rand() % 100 < 30) {
        switch (lpEne->IndexAnim) {
        case 0:
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 90);
            break;
        default:
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
            break;
        }
    }

    lpCtrl->stayTimer++;
}
