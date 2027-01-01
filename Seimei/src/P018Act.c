#include "P018Act.h"

static void P018ActAppear(struct _mdlmng *, ENECTRL *);
static void P018ActStay(struct _mdlmng *, ENECTRL *);
static void P018ActDead(struct _mdlmng *, ENECTRL *);
static int CalcP018Damage(void *);
static void SetP018Dead(struct _mdlmng *, ENECTRL *, unsigned short);
static void P018DramaStart(struct _mdlmng *, ENECTRL *);
static void P018DramaEnd(struct _mdlmng *, ENECTRL *);


























void P018ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P018ActAppear;
    lpCtrl->func.ActFunc[ENEACT_STAY] = P018ActStay;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = P018ActDead;


    lpCtrl->func.CalcDmgFunc = CalcP018Damage;


    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetP018Dead;


    lpCtrl->func.DramaStartFunc = P018DramaStart;
    lpCtrl->func.DramaEndFunc = P018DramaEnd;


    lpCtrl->AppearTypeAlpha = 1;
}






static void P018ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (lpCtrl->stayTimer == 60) {
        lpEne->Alpha = 1.0f;

        SFX_Create_OnAng_Attach(439, VW, V0, lpEne, 0, 0, 0);

        lpCtrl->SeHdl[0] = SND_Play3D(2171, 60, 0, &lpEne->Pos, 30.0f);
    }
    else if (lpCtrl->stayTimer == 120) {
        lpEne->HitOff = 0;
        lpCtrl->func.actID = ENEACT_STAY;
        lpCtrl->stayTimer = 0;

        lpCtrl->SfxHdl[0] = SFX_Create_OnAng_Attach(428, VW, V0, lpEne, 0, 0, 0);

        lpCtrl->SeHdl[1] = SND_Play3D(2170, 100, 0, &lpEne->Pos, 30.0f);
        return;
    }
    lpCtrl->stayTimer++;
}










static void P018ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}






static void P018ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (++lpCtrl->stayTimer == 60) {
        EneDeadProc(lpEne, lpCtrl);
    }
}






static void SetP018Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    lpCtrl->func.actID = ENEACT_DEAD;

    SFX_Delete(lpCtrl->SfxHdl[0], 1);

    if (lpCtrl->SeHdl[0] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[0]);
        lpCtrl->SeHdl[0] = SND_NO_VOICE;
    }

    if (lpCtrl->SeHdl[1] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[1]);
        lpCtrl->SeHdl[1] = SND_NO_VOICE;
    }
    if (AnimIndex != 7) {

        SFX_Create_OnAng_Attach(438, VW, V0, lpEne, 0, lpEnePrm->no, lpEne->AttackNo);
    }
    lpCtrl->stayTimer = 0;
    lpEne->Hp = 0;
}








static int CalcP018Damage(void *lpDamageParam)
{
    return ((DAMAGEPARAM *)lpDamageParam)->lpTarget->Hp;
}






static void P018DramaStart(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    if (lpCtrl->SeHdl[0] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[0]);
        lpCtrl->SeHdl[0] = SND_NO_VOICE;

        lpEne->State[0] = 1;
    }

    if (lpCtrl->SeHdl[1] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[1]);
        lpCtrl->SeHdl[1] = SND_NO_VOICE;

        lpEne->State[1] = 1;
    }
}






static void P018DramaEnd(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    if (lpEne->State[0] == 1) {
        lpCtrl->SeHdl[0] = SND_Play3D(2171, 60, 0, &lpEne->Pos, 30.0f);
    }

    if (lpEne->State[1] == 1) {
        lpCtrl->SeHdl[1] = SND_Play3D(2170, 60, 0, &lpEne->Pos, 30.0f);
    }
}
