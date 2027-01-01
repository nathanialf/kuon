#include "P019Act.h"

static void P019ActAppear(struct _mdlmng *, ENECTRL *);
static void P019ActStay(struct _mdlmng *, ENECTRL *);
static void P019ActDead(struct _mdlmng *, ENECTRL *);
static void SetP019Dead(struct _mdlmng *, ENECTRL *, unsigned short);
static void P019DramaStart(struct _mdlmng *, ENECTRL *);
static void P019DramaEnd(struct _mdlmng *, ENECTRL *);


























void P019ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P019ActAppear;
    lpCtrl->func.ActFunc[ENEACT_STAY] = P019ActStay;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = P019ActDead;


    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetP019Dead;


    lpCtrl->func.DramaStartFunc = P019DramaStart;
    lpCtrl->func.DramaEndFunc = P019DramaEnd;

    lpCtrl->bHitOff = 1;

    lpEne->NoSearched = -1;

    lpCtrl->noDamage = 65535;

    lpCtrl->AppearTypeAlpha = 1;
}






static void P019ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;


    if (60.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 115.0f) {
        lpEne->Alpha += 0.018f;
        if (lpEne->Alpha > 1.0f) lpEne->Alpha = 1.0f;
    }


    if (CheckAnimNumFrame(lpAnimCtrl, 116.0f)) {
        if (!lpCtrl->bHitOff) { lpEne->HitOff = 0; }
    }


    if (CheckAnimEndFrame(lpAnimCtrl)) {
        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);

        lpCtrl->SfxHdl[0] = SFX_Create_OnAng_Attach(433, VW, V0, lpEne, 0, 0, 0);

        lpCtrl->SeHdl[0] = SND_Play3D(2190, 60, 0, &lpEne->Pos, 30.0f);
    }
}










static void P019ActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}






static void P019ActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{


    if (CheckAnimEndFrame(lpEne->lpAnimCtrl)) {
        EneDeadProc(lpEne, lpCtrl);
    }
}






static void SetP019Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{

    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);


    if (lpCtrl->SfxHdl[0] != -1) { SFX_Delete(lpCtrl->SfxHdl[0], 1); }

    if (lpCtrl->SfxHdl[1] != -1) { SFX_Delete(lpCtrl->SfxHdl[1], 1); }

    if (lpCtrl->SeHdl[0] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[0]);
        lpCtrl->SeHdl[0] = SND_NO_VOICE;
    }

    if (lpCtrl->SeHdl[1] != SND_NO_VOICE) {
        SND_FadeStop(lpCtrl->SeHdl[1]);
        lpCtrl->SeHdl[1] = SND_NO_VOICE;
    }

    lpCtrl->stayTimer = 0;
}






static void P019DramaStart(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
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






static void P019DramaEnd(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    if (lpEne->State[0] == 1) {
        lpCtrl->SeHdl[0] = SND_Play3D(2190, 60, 0, &lpEne->Pos, 30.0f);
    }

    if (lpEne->State[1] == 1) {
        lpCtrl->SeHdl[1] = SND_Play3D(2190, 100, 300, &lpEne->Pos, 30.0f);
    }
}
