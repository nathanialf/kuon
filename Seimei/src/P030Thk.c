#include "P030Thk.h"

static void P030ThkStay(struct _mdlmng *, ENECTRL *);


























void P030ThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[ENEACT_STAY] = P030ThkStay;
}









static void P030ThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}
