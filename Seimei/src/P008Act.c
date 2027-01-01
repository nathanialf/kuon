#include "P008Act.h"

static void P008ActAppear(struct _mdlmng *, ENECTRL *);

/* The player's model. */
static struct _mdlmng *GetPcMdl(void) /* derived name */
{
    return &MdlMng[MDLMNG_MY];
}

















void P008ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P008ActAppear;


    lpCtrl->bHitOff = 1;
    lpEne->GravOff = 1;

    lpCtrl->noDamage = 65535;

    lpCtrl->AppearTypeAlpha = 1;
}






static void P008ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;


    if (CheckAnimNumFrame(lpAnimCtrl, 1.0f)) {
        struct _mdlmng *pTgt;
        sceVu0FVECTOR dir;
        sceVu0FVECTOR head_pos;



        NM_GetPcHeadPos(head_pos);
        SfxCalc_PY_To_Dir(0.0f, MdlMng[MDLMNG_MY].Ang[1] + PI, &dir);
        pTgt = SfxUtil_FindChar_Corn(1, head_pos, dir, 5.0f, PI, 1);

        if (pTgt) {

            sceVu0CopyVector(lpEne->Pos, pTgt->Pos);
        } else {


            sceVu0FVECTOR offset = {0.0f, 0.0f, -1.0f, 1.0f};
            sceVu0FMATRIX mPC;
            MakeMatrixFromAngPos(mPC, GetPcMdl()->Ang, GetPcMdl()->Pos);
            sceVu0ApplyMatrix(lpEne->Pos, mPC, offset);
        }
    }


    if (1.0f < lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame < 60.0f && lpEne->Target.lpMdl) {
        if (&MdlMng[MDLMNG_MY] != lpEne->Target.lpMdl) {
            sceVu0CopyVector(lpEne->Pos, lpEne->Target.lpMdl->Pos);
        }
    }


    if (0.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame < 60.0f) {
        lpEne->Alpha += 0.017f;
        if (lpEne->Alpha > 1.0f) lpEne->Alpha = 1.0f;
    }


    if (CheckAnimEndFrame(lpAnimCtrl)) {
        if (lpEne->Alpha >= 0.04f) { lpEne->Alpha -= 0.02f; } else {
            lpEne->Alpha = 0.0f;

            EneDeadProc(lpEne, lpCtrl);
        }
    }
}
