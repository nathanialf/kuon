#include "Anim.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sfx/Sfx.h"
#include "sce/libvu0.h"

static void E032ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetE032Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);

static void SetE032SpiritDead(void); /* derived name */

void E032ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_ATTACK] = E032ActAttack;

    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetE032Dead;
}

static void E032ActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float CorrectAng = lpEnePrm->Attack[lpEne->AttackNo].angCorrect / 10.0f;

    if (lpEne->AttackNo == 0) {
        if (CheckAnimNumFrame(lpAnimCtrl, 35.0f) || CheckAnimNumFrame(lpAnimCtrl, 90.0f)) {
            sceVu0FVECTOR pos = {
#include "E032Act/E032ActAttack.pos.inc"
            };
            sceVu0FVECTOR ang;
            sceVu0FMATRIX mEne;

            sceVu0CopyVector(ang, lpEne->Ang);
            ang[1] += PI;
            MakeMatrixFromAngPos(mEne, ang, lpEne->Pos);
            sceVu0ApplyMatrix(pos, mEne, pos);
            SFX_Create_OnDir_Dmg(470, pos, mEne[2], lpEnePrm ? lpEnePrm->no : 0, lpEne->AttackNo);
        }
    }

    if (lpEne->AttackNo == 2) {
        if (CheckAnimNumFrame(lpAnimCtrl, 72.0f)) {
            sceVu0FVECTOR pos = {
#include "E032Act/E032ActAttack.pos.inc"
            };
            sceVu0FVECTOR ang;
            sceVu0FMATRIX mEne;

            sceVu0CopyVector(ang, lpEne->Ang);
            ang[1] += PI;
            MakeMatrixFromAngPos(mEne, ang, lpEne->Pos);
            sceVu0ApplyMatrix(pos, mEne, pos);
            SFX_Create_OnDir_Dmg(471, pos, mEne[2], lpEnePrm ? lpEnePrm->no : 0, lpEne->AttackNo);
        }
    }

    if (lpEne->AttackNo == 1) {
        if (CheckAnimNumFrame(lpAnimCtrl, 90.0f)) {
            struct _mdlmng *lpSpirit = CheckE032UseSpirit(lpEne, lpCtrl);

            if (lpSpirit) {
                ENECTRL *lpSpiritCtrl;

                EneAppear(39, 1, lpSpirit, lpEne->Pos, lpEne->Ang[1], V1, 1, 6, 0, NULL, NULL);
                lpSpiritCtrl = lpSpirit->lpCtrlSt;
                lpSpiritCtrl->bFree = 1;
                lpSpiritCtrl->NoSave = 1;
            }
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

static void SetE032Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);

    SetE032SpiritDead();
}

/* Never emitted: expanded in SetE032Dead. */
static void SetE032SpiritDead(void)
{
    struct _mdlmng *lpSpirit = &MdlMng[166];
    int i;

    for (i = 0; i < 1; i++, lpSpirit++) {
        if (lpSpirit->bUse) {
            ENECTRL *lpSpiritCtrl = lpSpirit->lpCtrlSt;

            if (lpSpiritCtrl->func.actID != ENEACT_DEAD) {
                lpSpirit->Hp = 0;
                lpSpiritCtrl->func.SetActFunc[ENEACT_DEAD](lpSpirit, lpSpiritCtrl, 40);
            }
        }
    }
}
