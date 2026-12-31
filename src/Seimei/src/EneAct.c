#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "MyAct.h"
#include "MyDamage.h"
#include "Param.h"
#include "sfx/Sfx.h"
#include "sce/libvu0.h"

#include "sce/stdlib.h"

static void EneActNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneActGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetEneNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex);
static void SetEneGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short GuardFrame);

void EneActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    unsigned int i;

    for (i = 0; i < 32; i++) {
        lpCtrl->func.ActFunc[i] = EneActNone;
        lpCtrl->func.SetActFunc[i] = (void *)SetEneNone;
    }

    lpCtrl->func.ActFunc[ENEACT_APPEAR] = EneActAppear;
    lpCtrl->func.ActFunc[ENEACT_FREE] = EneActFree;
    lpCtrl->func.ActFunc[ENEACT_STAY] = EneActStay;
    lpCtrl->func.ActFunc[ENEACT_WALK] = EneActWalk;
    lpCtrl->func.ActFunc[ENEACT_ATTACK] = EneActAttack;
    lpCtrl->func.ActFunc[ENEACT_DAMAGE] = EneActDamage;
    lpCtrl->func.ActFunc[ENEACT_DEAD] = EneActDead;
    lpCtrl->func.ActFunc[ENEACT_REBIRTH] = EneActRebirth;
    lpCtrl->func.ActFunc[ENEACT_GUARD] = EneActGuard;

    lpCtrl->func.GetDmgAnimFunc = GetEneDamageAnim;
    lpCtrl->func.CalcDmgFunc = CalcEneDamage;

    lpCtrl->func.SetActFunc[ENEACT_STAY] = (void *)SetEneStay;
    lpCtrl->func.SetActFunc[ENEACT_WALK] = (void *)SetEneWalk;
    lpCtrl->func.SetActFunc[ENEACT_FREE] = (void *)SetEneFree;
    lpCtrl->func.SetActFunc[ENEACT_DAMAGE] = (void *)SetEneDamage;
    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetEneDead;
    lpCtrl->func.SetActFunc[ENEACT_REBIRTH] = (void *)SetEneRebirth;
    lpCtrl->func.SetActFunc[ENEACT_GUARD] = (void *)SetEneGuard;
}

void EneActPlay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[lpCtrl->func.actID](lpEne, lpCtrl);
}

static void EneActNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}

static void EneActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    EneAppearProc(lpEne, lpCtrl);

    if (CheckAnimEndFrame(lpAnimCtrl)) {
        if (lpEne->Target.lpMdl && lpEne->TeamNo != lpEne->Target.lpMdl->TeamNo) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        } else {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
        }
    }
}

static void EneActFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpCtrl->func.freeEnd && CheckAnimEndFrame(lpAnimCtrl)) {
        lpCtrl->func.freeEnd = 0;
        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
    }
}

static void EneActStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    switch (lpEne->IndexAnim) {
    case 14:
    case 1:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
        break;
    case 3:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
        }
        break;
    }
}

static void EneActWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    float CorrectAng = ((ENEPARAM *)lpEne->lpMdlData->lpPrm)->angMoveCorrect / 10.0f;

    switch (lpEne->IndexAnim) {
    case 16:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 17);
        }
        break;
    case 17:
        lpCtrl->approachTimer++;
        break;
    case 5:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 10);
        }
        break;
    case 18:
    case 19:
    case 28:
    case 29:
        lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, lpCtrl->rollAng);
        return;
    }

    EneCorrectWalkAngle(lpEne, lpCtrl);

    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(CorrectAng));
}

static void EneActAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float CorrectAng = lpEnePrm->Attack[lpEne->AttackNo].angCorrect / 10.0f;

    switch (lpEne->IndexAnim) {
    case 60:
        if (CheckEneClingOut(lpEne, lpCtrl, 73)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpEne, 61, 0.0f);
        }
        break;
    case 61:
        if (CheckEneClingOut(lpEne, lpCtrl, 73)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            int rnd = rand() % 100;
            MY_CTRL *lpMyCtrl = lpCtrl->lpCling->lpCtrlSt;
            ENEPARAM *lpMyPrm = lpCtrl->lpCling->lpMdlData->lpPrm;
            int biterate = lpEnePrm->bite_rate;
            int pushrate;

            if (!biterate) {
                biterate = 50;
            }
            pushrate = biterate + 20;
            if (pushrate > 100) {
                pushrate = 100;
            }

            if (rnd < biterate && !lpCtrl->attackOff) {
                ChangeAnimParam(lpEne, 62, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 72);
            } else if (rnd < pushrate && lpEnePrm->Attack[lpEne->AttackNo].pushAt &&
                       lpMyPrm->pushTarget) {
                ChangeAnimParam(lpEne, 66, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 76);
                ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
                lpCtrl->ClingDmgMyAnim = 80;
            }
        }
        break;
    case 62:
        if (CheckEneClingOut(lpEne, lpCtrl, 73)) {
            SetEneClingOut(lpEne, lpCtrl, 63);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 66, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 61, 0.0f);
                lpCtrl->attackOff = lpEnePrm->bite_wait_time;
            }
        }
        break;
    case 66:
        if (CheckEneClingOut(lpEne, lpCtrl, 79)) {
            SetEneClingOut(lpEne, lpCtrl, 69);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 68, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 67, 0.0f);
            }
        }
        break;
    case 67:
        if (CheckEneClingOut(lpEne, lpCtrl, 79)) {
            SetEneClingOut(lpEne, lpCtrl, 69);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            int rnd = rand() % 100;
            MY_CTRL *lpMyCtrl = lpCtrl->lpCling->lpCtrlSt;
            int biterate = lpEnePrm->bite_rate;

            if (!biterate) {
                biterate = 50;
            }
            if (rnd < biterate && !lpCtrl->attackOff) {
                ChangeAnimParam(lpEne, 68, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 78);
            }
        }
        break;
    case 68:
        if (CheckEneClingOut(lpEne, lpCtrl, 79)) {
            SetEneClingOut(lpEne, lpCtrl, 69);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 68, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 67, 0.0f);
                lpCtrl->attackOff = lpEnePrm->bite_wait_time;
            }
        }
        break;
    case 100:
        if (CheckEneClingOut(lpEne, lpCtrl, 103)) {
            SetEneClingOut(lpEne, lpCtrl, 103);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpEne, 101, 0.0f);
        }
        break;
    case 101:
        if (CheckEneClingOut(lpEne, lpCtrl, 103)) {
            SetEneClingOut(lpEne, lpCtrl, 103);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            int rnd = rand() % 100;
            MY_CTRL *lpMyCtrl = lpCtrl->lpCling->lpCtrlSt;
            ENEPARAM *lpMyPrm = lpCtrl->lpCling->lpMdlData->lpPrm;
            int biterate = lpEnePrm->bite_rate;
            int pushrate;

            if (!biterate) {
                biterate = 50;
            }
            pushrate = biterate + 20;
            if (pushrate > 100) {
                pushrate = 100;
            }

            if (rnd < biterate && !lpCtrl->attackOff) {
                ChangeAnimParam(lpEne, 102, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 102);
            } else if (rnd < pushrate && lpEnePrm->Attack[lpEne->AttackNo].pushAt &&
                       lpMyPrm->pushTarget) {
                ChangeAnimParam(lpEne, 106, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 106);
                ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
                lpCtrl->ClingDmgMyAnim = 110;
            }
        }
        break;
    case 102:
        if (CheckEneClingOut(lpEne, lpCtrl, 103)) {
            SetEneClingOut(lpEne, lpCtrl, 103);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 106, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 101, 0.0f);
                lpCtrl->attackOff = lpEnePrm->bite_wait_time;
            }
        }
        break;
    case 106:
        if (CheckEneClingOut(lpEne, lpCtrl, 109)) {
            SetEneClingOut(lpEne, lpCtrl, 109);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 108, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 107, 0.0f);
            }
        }
        break;
    case 107:
        if (CheckEneClingOut(lpEne, lpCtrl, 109)) {
            SetEneClingOut(lpEne, lpCtrl, 109);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            int rnd = rand() % 100;
            MY_CTRL *lpMyCtrl = lpCtrl->lpCling->lpCtrlSt;
            int biterate = lpEnePrm->bite_rate;

            if (!biterate) {
                biterate = 50;
            }
            if (rnd < biterate && !lpCtrl->attackOff) {
                ChangeAnimParam(lpEne, 108, 0.0f);
                SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 108);
            }
        }
        break;
    case 108:
        if (CheckEneClingOut(lpEne, lpCtrl, 109)) {
            SetEneClingOut(lpEne, lpCtrl, 109);
            break;
        }
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            if (lpCtrl->lpCling->Hp <= 0) {
                ChangeAnimParam(lpEne, 108, 0.0f);
            } else {
                ChangeAnimParam(lpEne, 107, 0.0f);
                lpCtrl->attackOff = lpEnePrm->bite_wait_time;
            }
        }
        break;
    case 63:
    case 69:
    case 103:
    case 109:
    default:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpEne->HitOff = 0;
            lpEne->GravOff = 0;
            lpCtrl->lpCling = NULL;
            lpCtrl->attackOff = lpEnePrm->Attack[lpEne->AttackNo].waitTime;
            if (lpEne->Target.lpMdl && lpCtrl->attackOff) {
                SetEneAttackOff(lpEne, lpCtrl);
            } else {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
            }
            lpEne->Target.angY = lpEne->Ang[1];
        }
        break;
    }

    if (lpCtrl->lpCling) {
        if (!lpCtrl->ClingPos) {
            SetEneFrontClingPos(lpEne, lpCtrl);
        } else {
            SetEneBackClingPos(lpEne, lpCtrl);
        }
    }

    lpEne->Ang[1] = Math_GotoAngle(lpEne->Ang[1], lpEne->Target.angY, DEG2RAD(CorrectAng));
}

static void EneActDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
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
            if (lpEne->Target.lpMdl) {
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
            } else {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
            }
            break;
        }
    }
}

void EneActDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    if (lpEne->TeamNo == 1 && EneAuraSfx[lpEnePrm->no][0] != -1) {
        if (lpCtrl->SfxHdl[EneAuraSfx[lpEnePrm->no][0]] != -1) {
            SFX_Delete(lpCtrl->SfxHdl[EneAuraSfx[lpEnePrm->no][0]], 0);
            lpCtrl->SfxHdl[EneAuraSfx[lpEnePrm->no][0]] = -1;
        }
    }

    if (lpCtrl->PauseTime) {
        if (CheckAnimNumFrame(lpAnimCtrl, 23.0f)) {
            lpEne->AnimState = 2;
            lpCtrl->PauseTime--;
        }
    } else {
        lpEne->AnimState = 0;
    }

    switch (lpEne->IndexAnim) {
    case 30:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 42);
        }
        break;
    case 32:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 43);
        }
        break;
    default:
        if (lpAnimCtrl) {
            if (lpEne->TeamNo == 0 || lpCtrl->bFree) {
                if (lpAnimCtrl->EndFrame - 50.0f <= lpAnimCtrl->NumFrame) {
                    if (lpEne->Alpha >= 0.04f) {
                        lpEne->Alpha -= 0.02f;
                    } else {
                        lpEne->Alpha = 0.0f;
                    }
                }
            }
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                if (lpEne->TeamNo == 0 || lpCtrl->bFree) {
                    EneDeadProc(lpEne, lpCtrl);
                    return;
                }
                EneDeadProc(lpEne, lpCtrl);
            }
        } else {
            EneDeadProc(lpEne, lpCtrl);
        }
        break;
    }
}

static void EneActRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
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

    switch (lpEne->IndexAnim) {
    case 31:
    case 33:
    case 36:
    case 35:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpEne->Hp = 0.25f * lpCtrl->MaxHp;
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
        break;
    case 45:
    case 46:
    case 48:
    case 47:
        lpEne->HitOff = 1;
        lpEne->GravOff = 1;
        lpEne->MapHitOff = 1;
        break;
    default:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpEne->HitOff = 1;
            lpEne->GravOff = 1;
            lpEne->MapHitOff = 1;
        }
        break;
    }
}

static void EneActGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    switch (lpEne->IndexAnim) {
    case 85:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            ChangeAnimParam(lpEne, 86, 0.0f);
        }
        break;
    case 86:
        if (--lpCtrl->GuardFrame <= 0) {
            lpCtrl->GuardFrame = 0;
            ChangeAnimParam(lpEne, 87, 0.0f);
        }
        break;
    case 87:
        if (CheckAnimEndFrame(lpAnimCtrl)) {
            lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
        }
        break;
    }
}

static void SetEneNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex) {}

static void SetEneStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;

    lpCtrl->func.actID = ENEACT_STAY;
    if (AnimIndex == 14 && !CheckAnimParam(lpEne, AnimIndex)) {
        animID = 0;
    }
    if (AnimIndex == 1 && !CheckAnimParam(lpEne, AnimIndex)) {
        animID = 2;
    }
    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->stayTimer = 0;
}

static void SetEneWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;

    lpCtrl->func.actID = ENEACT_WALK;
    if (animID == 5 && !CheckAnimParam(lpEne, animID)) {
        animID = 10;
    }
    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->walkTimer = 0;
}

static void SetEneFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_FREE;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
    lpCtrl->func.freeEnd = 0;
}

static void SetEneDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DAMAGE;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
}

static void SetEneDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
}

static void SetEneRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short RebithFrame = ((ENEPARAM *)lpEne->lpMdlData->lpPrm)->revival_time;

    lpCtrl->func.actID = ENEACT_REBIRTH;
    ChangeAnimParam(lpEne, AnimIndex, 0.0f);
    if (RebithFrame == 0) {
        RebithFrame = 1800;
    }
    lpCtrl->RebirthTimer = RebithFrame + rand() % RebithFrame;
    lpCtrl->Rebirth--;
}

static void SetEneGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short GuardFrame)
{
    lpEne->AnimState = 0;
    lpCtrl->func.actID = ENEACT_GUARD;
    ChangeAnimParam(lpEne, 85, 0.0f);
    lpCtrl->GuardFrame = GuardFrame;
}

int SetEneClingAndPush(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    MY_CTRL *lpMyCtrl;
    ENEPARAM *lpTargetPrm = lpEne->Target.lpMdl->lpMdlData->lpPrm;
    float DirAng;

    if (lpEne->Target.lpMdl->lpMdlData->MdlType) {
        return 0;
    }
    if (!lpTargetPrm->clingTarget) {
        return 0;
    }
    if (GetCamCtrlMode() == 2) {
        return 0;
    }

    lpMyCtrl = lpEne->Target.lpMdl->lpCtrlSt;
    if (lpMyCtrl->ClingedDisable) {
        return 0;
    }
    if (ABS(lpEne->Pos[1] - lpEne->Target.lpMdl->Pos[1]) > 0.2f) {
        return 0;
    }
    if (!CheckMyDamage(lpEne->Target.lpMdl, lpEne)) {
        return 0;
    }

    DirAng = Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.lpMdl->Ang[1]);
    if (ABS(DirAng) > PI / 2.0f) {
        ChangeAnimParam(lpEne, 60, 0.0f);
        lpCtrl->lpCling = lpEne->Target.lpMdl;
        lpCtrl->ClingDmgMyAnim = 74;
        lpEne->HitOff = 1;
        lpEne->GravOff = 1;
        lpEne->MapHitOff = 1;
        SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 70);
        ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
        SetEneFrontClingPos(lpEne, lpCtrl);
        lpCtrl->ClingPos = 0;
        lpCtrl->ClingFree = 0;
    } else if (CheckAnimParam(lpEne, 100)) {
        ChangeAnimParam(lpEne, 100, 0.0f);
        lpCtrl->lpCling = lpEne->Target.lpMdl;
        lpCtrl->ClingDmgMyAnim = 104;
        lpEne->HitOff = 1;
        lpEne->GravOff = 1;
        lpEne->MapHitOff = 1;
        SetMyDamage(lpCtrl->lpCling, lpMyCtrl, 100);
        ClearMyStruggleStick(lpCtrl->lpCling, lpMyCtrl);
        SetEneBackClingPos(lpEne, lpCtrl);
        lpCtrl->ClingPos = 1;
        lpCtrl->ClingFree = 0;
    }

    if (!lpEnePrm->breakfollow) {
        lpMyCtrl->BreakFollow = 50;
    } else {
        lpMyCtrl->BreakFollow = lpEnePrm->breakfollow;
    }

    return 1;
}

/* Draws the clinging enemy to the one it holds and turns the two face to face. */
void SetEneFrontClingPos(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!lpCtrl->ClingFree) {
        Math_GotoVector2(lpEne->Pos, lpCtrl->lpCling->Pos, 0.2f, 0.01f, 0.05f);
    }
    lpEne->Target.angY = NORMALIZE_ANGLE(lpCtrl->lpCling->Ang[1] + PI);
    lpCtrl->lpCling->Ang[1] =
        Math_GotoAngle(lpCtrl->lpCling->Ang[1], lpEne->Target.angY + PI, DEG2RAD(0.5f));
}

/* The same from behind, both facing one way. */
void SetEneBackClingPos(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!lpCtrl->ClingFree) {
        Math_GotoVector2(lpEne->Pos, lpCtrl->lpCling->Pos, 0.2f, 0.01f, 0.05f);
    }
    lpEne->Target.angY = lpCtrl->lpCling->Ang[1];
    lpCtrl->lpCling->Ang[1] =
        Math_GotoAngle(lpCtrl->lpCling->Ang[1], lpEne->Target.angY, DEG2RAD(0.5f));
}

void SetEneClingOut(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimId)
{
    ChangeAnimParam(lpEne, AnimId, 0.0f);
    lpCtrl->ClingFree = 1;
    lpEne->MapHitOff = 0;
}

int CheckEneClingOut(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short TargetAnimId)
{
    if (lpCtrl->lpCling->IndexAnim == TargetAnimId) {
        return 1;
    }
    if (((MY_CTRL *)lpCtrl->lpCling->lpCtrlSt)->func.actID == 8) {
        return 1;
    }
    return 0;
}
