#include "sce/stdlib.h"
#include "P027Thk.h"

static void P027ThkStay(struct _mdlmng *, ENECTRL *);
static unsigned int CheckP027StayState(struct _mdlmng *, ENECTRL *);























void P027ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P027ThkStay;
}






static void P027ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckEneAttackState(lpEne, lpCtrl)) {
        CheckP027StayState(lpEne, lpCtrl);

        lpCtrl->stayTimer++; }
}






static unsigned int CheckP027StayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpEne->Target.lpMdl) {
        if (CheckEneRollState(lpEne, lpCtrl)) return 1;
        if (lpEne->Target.lpMdl->TeamNo != lpEne->TeamNo) {
            switch (lpEne->IndexAnim) {
            case 14:
            case 1:
            case 90:
            case 92:
                break;
            case 91:
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 94);
                break;
            case 93:
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 95);
                break;
            case 94:
            case 95:
                if (CheckAnimEndFrame(lpAnimCtrl)) {

                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 1);
                }
                break;
            case 0:

                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 1);
                return 1;
            case 2:
                if (!lpCtrl->attackOff) {

                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
                } else {


                    if (CheckAnimEndFrame(lpAnimCtrl)) {
                        SetEneAttackOff(lpEne, lpCtrl);
                    }
                }
                return 1;

            default:
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                return 1;
            }
        } else {



            if (lpEne->Target.distXZ >
                lpEne->HitSize + lpEne->Target.lpMdl->HitSize + 0.3f + 0.3f) {
                switch (lpEne->IndexAnim) {
                case 90:
                case 92:
                    break;
                case 91:
                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 94);
                    break;
                case 93:
                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 95);
                    break;
                case 94:
                case 95:
                    if (CheckAnimEndFrame(lpAnimCtrl)) {

                        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
                    }
                    break;
                case 0:
                case 2:
                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                    break;
                }
                return 1;
            }

            switch (lpEne->IndexAnim) {
            case 0:
                if (CheckAnimEndFrame(lpAnimCtrl)) {

                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 90);
                }
                break;
            case 91:
                if (CheckAnimEndFrame(lpAnimCtrl)) {
                    if (rand() % 100 < 20) {

                        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 92);
                    }
                }
                break;
#ifndef VERSION_JPN
            case 94:
            case 95:
                if (CheckAnimEndFrame(lpAnimCtrl)) {
                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
                }

                break;
#endif
            }
        }
    } else {

        switch (lpEne->IndexAnim) {
        case 90:
        case 92:
        case 91:
            break;
        case 93:

            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 95);
            break;
        case 95:
            if (CheckAnimEndFrame(lpAnimCtrl)) {

                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 90);
            }
            break;
        default:

            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 90);
            break;
        }
    }
    return 0;
}
