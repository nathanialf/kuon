#include "P007Act.h"

static void P007ActAppear(struct _mdlmng *, ENECTRL *);
static void P007ActStay(struct _mdlmng *, ENECTRL *);
static void P007ActDead(struct _mdlmng *, ENECTRL *);

























void P007ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P007ActAppear;
    lpCtrl->func.ActFunc[ENEACT_STAY] = P007ActStay;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = P007ActDead;

    lpCtrl->bHitOff = 1;
}






static void P007ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    int SfxHdl;

    if (CheckAnimNumFrame(lpAnimCtrl, 60.0f)) {
        SfxHdl = SFX_Create_OnDir_Attach(441, VW, V0, lpEne, 0, 0, 0);
        lpCtrl->SfxHdl[0] = SfxHdl;
    }


    EneAppearProc(lpEne, lpCtrl);

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
    }
}










static void P007ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}







static void P007ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{



    EneActDead(lpEne, lpCtrl);


    if (lpCtrl->SfxHdl[0] != -1) {
        SFX_Delete(lpCtrl->SfxHdl[0], 0);
        lpCtrl->SfxHdl[0] = -1;
    }
}
