#include "P030Act.h"

static void P030ActAppear(struct _mdlmng *, ENECTRL *);
static void P030ActStay(struct _mdlmng *, ENECTRL *);
static void P030ActDamage(struct _mdlmng *, ENECTRL *);
static void P030ActDead(struct _mdlmng *, ENECTRL *);
static int GetP030DamageAnim(void *);


























void P030ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P030ActAppear;
    lpCtrl->func.ActFunc[ENEACT_STAY] = P030ActStay;
    lpCtrl->func.ActFunc[ENEACT_DAMAGE] = P030ActDamage;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = P030ActDead;


    lpCtrl->func.GetDmgAnimFunc = GetP030DamageAnim;

    lpCtrl->bHitOff = 1;

    lpCtrl->noDamage = 65535;
}






static void P030ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    MY_CTRL *lpMyCtrl;

    EneAppearProc(lpEne, lpCtrl);

    if (CheckAnimEndFrame(lpAnimCtrl)) {

        lpEne->Alpha -= 0.04f;
        if (lpEne->Alpha <= 0.0f) {

            lpMyCtrl = MdlMng[MDLMNG_MY].lpCtrlSt;

            lpEne->Alpha = 0.0f;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);

            lpMyCtrl->lpP030 = lpEne;
        }
    }
}






static void P030ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    sceVu0CopyVector(lpEne->Pos, lpMy->Pos);
    sceVu0CopyVector(lpEne->Ang, lpMy->Ang);
}






static void P030ActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;


    if (lpAnimCtrl->NumFrame <= 30.0f) {
        lpEne->Alpha += 0.04f;
        if (lpEne->Alpha > 1.0f) { lpEne->Alpha = 1.0f; }
    }

    if (CheckAnimEndFrame(lpAnimCtrl)) {

        lpEne->Alpha -= 0.04f;
        if (lpEne->Alpha <= 0.0f) {
            lpEne->Alpha = 0.0f;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
        }
    }
}






static void P030ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    MY_CTRL *lpMyCtrl;

    if (lpAnimCtrl->NumFrame <= 30.0f) {
        lpEne->Alpha += 0.04f;
        if (lpEne->Alpha > 1.0f) {

            lpMyCtrl = MdlMng[MDLMNG_MY].lpCtrlSt;

            lpEne->Alpha = 1.0f;
            lpMyCtrl->lpP030 = NULL;
        }
    }


    if (lpAnimCtrl->EndFrame - 50.0f <= lpAnimCtrl->NumFrame) {
        if (lpEne->Alpha >= 0.04f) { lpEne->Alpha -= 0.02f; } else {
            lpEne->Alpha = 0.0f;


            EneDeadProc(lpEne, lpCtrl);
        }
    }
}








static int GetP030DamageAnim(void *lpDamageParam)
{
    return ((DAMAGEPARAM *)lpDamageParam)->lpTarget->Hp > 0 ? 22 : 40;



}
