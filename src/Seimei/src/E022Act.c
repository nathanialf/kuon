#include "Anim.h"
#include "Damage.h"
#include "Draw.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "Param.h"
#include "sfx/Sfx.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

static void E022ActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void E022ActJump(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetE022Jump(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static int CalcE022Damage(void *lpDamageParam);
static int GetE022DamageAnim(void *lpDamageParam);

float E022JumpDst[2][4] = {
    {-123.6f, -9.352f, 2.6f, 1.0f},
    {-119.5f, -8.0f, 1.8f, 1.0f},
};

void E022ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_DAMAGE] = E022ActDamage;
    lpCtrl->func.ActFunc[ENEACT_JUMP] = E022ActJump;

    lpCtrl->func.GetDmgAnimFunc = GetE022DamageAnim;
    lpCtrl->func.CalcDmgFunc = CalcE022Damage;

    lpCtrl->func.SetActFunc[ENEACT_JUMP] = (void *)SetE022Jump;
}

static void E022ActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpCtrl->PauseTime) {
        if (CheckAnimNumFrame(lpAnimCtrl, 23.0f)) {
            lpEne->AnimState = 2;
            lpCtrl->PauseTime--;
        }
    } else {
        lpEne->AnimState = 0;
    }

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        switch (lpEne->IndexAnim) {
        case 30:
        case 32:
            lpCtrl->func.SetActFunc[ENEACT_DAMAGE](lpEne, lpCtrl,
                                                   (unsigned short)(lpEne->IndexAnim + 1));
            break;
        default:
            if (lpEne->State[1] == 2) {
                lpCtrl->func.SetActFunc[ENEACT_JUMP](lpEne, lpCtrl, 89);
            } else if (lpEne->Target.lpMdl) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
            } else {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
            }
            break;
        }
    }
}

static void E022ActJump(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    switch (lpEne->IndexAnim) {
    case 87:
        if (lpAnimCtrl->NumFrame < 30.0f) {
            SetModelTargetToPos(lpEne, E022JumpDst[0]);
            lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(1.5f));
        } else if (35.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame < 70.0f) {
            Math_GotoVectorXZ(lpEne->Pos, E022JumpDst[0], lpEne->Acc[0]);
            lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], PI / 2.0f, DEG2RAD(1.5f));
        } else if (lpAnimCtrl->NumFrame > 70.0f) {
            Math_GotoVector(lpEne->Pos, E022JumpDst[0], 0.01f);
        }

        if (CheckAnimEndFrame(lpAnimCtrl)) {
            sceVu0CopyVector(lpEne->Pos, E022JumpDst[0]);
            lpAnimCtrl->Flag &= ~0x10;
            ChangeAnimParam(lpEne, 88, 0.0f);
        }
        break;
    case 88:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpAnimCtrl->Flag &= ~0x20;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 90);
        }
        break;
    case 89:
        lpEne->HitOff = 0;

        if (30.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 40.0f) {
            SetModelTargetToPos(lpEne, E022JumpDst[1]);
            Math_GotoVectorXZ(lpEne->Pos, E022JumpDst[1], 0.15f);
            lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(0.5f));
        } else if (40.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 50.0f) {
            if (lpEne->Target.lpMdl &&
                Math_GetDistXZ(E022JumpDst[1], lpEne->Target.lpMdl->Pos) < 2.5f) {
                float move = lpEne->Target.distXZ / (50.0f - lpAnimCtrl->NumFrame);
                if (move > 0.2f) {
                    move = 0.2f;
                }
                Math_GotoVectorXZ(lpEne->Pos, lpEne->Target.lpMdl->Pos, move);
                lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(0.5f));
            } else {
                SetModelTargetToPos(lpEne, E022JumpDst[1]);
                Math_GotoVectorXZ(lpEne->Pos, E022JumpDst[1], 0.3f);
                lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(0.5f));
            }
        }
        if (CheckAnimNumFrame(lpAnimCtrl, 40.0f)) {
            lpEne->MapHitOff = 0;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpEne->GravOff = 0;
            lpEne->MapHitOff = 0;

            lpAnimCtrl->Flag &= ~0x10;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);

            lpEne->State[1] = 0;
        }
        break;
    }
}

static void SetE022Jump(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_JUMP;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
}

static int CalcE022Damage(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    float RandScl, Damage;

    RandScl = (rand() % 10 < 5) ? (rand() % 30) / 100.0f : -((rand() % 30) / 100.0f);

    if (lpAttack->fire) {
        Damage = 3.0f * lpAttack->power * lpDmgPrm->PowerScl;
    } else {
        Damage = lpAttack->power * lpDmgPrm->PowerScl;
    }
    return Damage * (1.0f + RandScl);
}

static int GetE022DamageAnim(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    float Ang;
    ENECTRL *lpEneCtrl;
    int i;
    int animID;

    Ang = Math_VectorToAngle(lpDmgPrm->lpTarget->Pos[0] - lpDmgPrm->DmgPos[0],
                             lpDmgPrm->lpTarget->Pos[2] - lpDmgPrm->DmgPos[2]);
    Ang = NORMALIZE_ANGLE(Ang - lpDmgPrm->lpTarget->Ang[1]);
    lpEneCtrl = lpDmgPrm->lpTarget->lpCtrlSt;

    if (!lpEneCtrl->bWeak && lpAttack->fire && lpDmgPrm->lpTarget->Hp < lpEneCtrl->MaxHp / 3) {
        lpEneCtrl->bWeak = 1;
        for (i = 0; i < lpEneCtrl->UseSfxHdlNum; i++) {
            SFX_Delete(lpEneCtrl->SfxHdl[i], 1);
            lpEneCtrl->SfxHdl[i] = -1;
        }
        lpEneCtrl->UseSfxHdlNum = 0;
    }

    if (lpDmgPrm->lpTarget->Hp <= 0) {
        if (lpDmgPrm->lpTarget->State[1] == 2 && lpDmgPrm->lpTarget->IndexAnim == 90) {
            return 97;
        }
    }

    if (lpAttack->fire) {
        VMDHEAD *lpVmdHead = lpDmgPrm->lpTarget->lpMdlData->lpVmdHead;
        int FireObjId = rand() % lpVmdHead->ObjectNum;

        if (lpDmgPrm->lpTarget->Hp > 0) {
            unsigned short SfxId, MaxSfxNum;

            if (lpEneCtrl->bWeak) {
                SfxId = 481;
                animID = 95;
                MaxSfxNum = 4;
            } else {
                SfxId = 480;
                animID = 94;
                MaxSfxNum = 4;
            }

            if (lpEneCtrl->UseSfxHdlNum < MaxSfxNum) {
                lpEneCtrl->SfxHdl[lpEneCtrl->UseSfxHdlNum++] =
                    SFX_Create_OnAng_Attach(SfxId, VW, V0, lpDmgPrm->lpTarget, FireObjId, 0, 0);
            }
        } else {
            animID = 96;
        }
    } else {
        if (lpAttack->blowAt) {
            if (ABS(Ang) < DEG2RAD(90.0f)) {
                animID = 30;
            } else {
                animID = 32;
            }
        } else {
            if (lpDmgPrm->lpTarget->Hp > 0) {
                if (ABS(Ang) < DEG2RAD(45.0f)) {
                    animID = 22;
                } else if (ABS(Ang) > DEG2RAD(135.0f)) {
                    animID = 23;
                } else if (Ang < 0.0f) {
                    animID = 21;
                } else if (Ang > 0.0f) {
                    animID = 20;
                }
            } else {
                if (ABS(Ang) < DEG2RAD(90.0f)) {
                    animID = 40;
                } else {
                    animID = 41;
                }
            }
        }
    }

    if (CheckAnimParam(lpDmgPrm->lpTarget, (unsigned short)animID)) {
        return animID;
    }
    if (lpDmgPrm->lpTarget->Hp > 0) {
        return 22;
    }
    return 40;
}
