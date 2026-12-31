#include "P036Act.h"

static void P036ActAppear(struct _mdlmng *, ENECTRL *);
static void P036ActDead(struct _mdlmng *, ENECTRL *);

























void P036ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P036ActAppear;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = P036ActDead;
}






static void P036ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    int SfxHdl;

    if (CheckAnimNumFrame(lpAnimCtrl, 1.0f)) {
        SfxHdl = SFX_Create_OnDir_Attach(498, VW, V0, lpEne, 0, 0, 0);
        lpCtrl->SfxHdl[0] = SfxHdl;
    }


    EneAppearProc(lpEne, lpCtrl);


    if (CheckAnimEndFrame(lpAnimCtrl)) {
        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
    }
}






static void P036ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    EneActDead(lpEne, lpCtrl);


    if (lpCtrl->SfxHdl[0] != -1) {
        SFX_Delete(lpCtrl->SfxHdl[0], 0);
        lpCtrl->SfxHdl[0] = -1;
    }
}
