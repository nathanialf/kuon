#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Param.h"
#include "sfx/Sfx.h"
#include "sfx/SfxMatrix.h"
#include "sce/libvu0.h"

static void E034ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);





















void E034ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_ATTACK] = E034ActAttack;
}






static void E034ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float CorrectAng = lpEnePrm->Attack[lpEne->AttackNo].angCorrect / 10.0f;


    if (lpEne->AttackNo == 2) {
        if (CheckAnimNumFrame(lpAnimCtrl, 53.0f)) {
            sceVu0FVECTOR pos = {0.0f, -0.5f, 0.0f, 1.0f};
            sceVu0FVECTOR ang;
            sceVu0FMATRIX mEne;
            sceVu0CopyVector(ang, lpEne->Ang);
            ang[1] += PI;
            MakeMatrixFromAngPos(mEne, ang, lpEne->Pos);
            sceVu0ApplyMatrix(pos, mEne, pos);
            SFX_Create_OnDir_Dmg(455, pos, mEne[2], lpEnePrm->no, lpEne->AttackNo);
        }
    }

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        lpCtrl->attackOff = lpEnePrm->Attack[lpEne->AttackNo].waitTime;
        if (lpEne->Target.lpMdl && lpCtrl->attackOff) {
            SetEneAttackOff(lpEne, lpCtrl);
        } else {


            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
        lpEne->Target.angY = lpEne->Ang[1];
    }


    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(CorrectAng));
}
