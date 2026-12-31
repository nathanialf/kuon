#include "Anim.h"
#include "CharHit.h"
#include "Damage.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "MathUtil.h"
#include "Param.h"
#include "sfx/Sfx.h"
#include "sfx/SfxCommon.h"
#include "sce/libvu0.h"
#include "sce/stdlib.h"
#include "sce/string.h"

#define MDLMNG_ENE_END 219 /* derived name: the end of the enemies in MdlMng */

/* The act of an enemy that wards off attacks from the front. */
#define ENEACT_WARD 9 /* derived name */

int CheckEneDamage(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (!lpEne->bUse) {
        return 0;
    }
    if (lpEne->Hp <= 0 && lpCtrl->func.actID != ENEACT_REBIRTH) {
        return 0;
    }
    if (lpEne->DmgCnt) {
        return 0;
    }
    if (lpCtrl->noDamage) {
        return 0;
    }
    if (lpEne->bEraseByMapDraw) {
        return 0;
    }

    switch (lpEne->IndexAnim) {
    case 63:
    case 69:
    case 103:
    case 109:
        return 0;
    }

    switch (lpCtrl->func.actID) {
    case ENEACT_APPEAR:
    case ENEACT_DEAD:
    case ENEACT_JUMP:
        return 0;
    case ENEACT_FREE:
        if (!lpCtrl->FreeDamage) {
            return 0;
        }
        break;
    }

    if (lpCtrl->PauseTime) {
        return 0;
    }
    return KnMsgMng_CheckMsgNone() != 0;
}

int CheckEneLockOn(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (!lpEne->bUse) {
        return 0;
    }
    if (lpEne->Hp <= 0 && lpCtrl->func.actID != ENEACT_REBIRTH) {
        return 0;
    }
    if (lpEne->bEraseByMapDraw) {
        return 0;
    }

    switch (lpCtrl->func.actID) {
    case ENEACT_APPEAR:
    case ENEACT_DEAD:
    case ENEACT_FREE:
    case ENEACT_JUMP:
        return 0;
    }
    return 1;
}

/* Never emitted: expanded in SetEneDamageProc.  Derived name. */
static int CheckEneWard(struct _mdlmng *lpEne, DAMAGEPARAM *lpDmgPrm)
{
    float Ang;

    if (!CheckAnimParam(lpEne, 85)) {
        return 0;
    }

    Ang = Math_VectorToAngle(lpEne->Pos[0] - lpDmgPrm->DmgPos[0],
                             lpEne->Pos[2] - lpDmgPrm->DmgPos[2]) -
          lpEne->Ang[1];
    Ang = NORMALIZE_ANGLE(Ang);
    if (ABS(Ang) > DEG2RAD(120.0f)) {
        return 0;
    }
    if (rand() % 100 < 50) {
        return 0;
    }
    return 1;
}

void SetEneDamageProc(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm;
    ENEPARAM *lpMasterPrm;
    ENEATTACKPARAM *lpAttack;
    ENECTRL *lpEneCtrl;
    ENEPARAM *lpEnePrm;
    int AnimID;
    float azim;
    float dir[4];
    int RebirthRate;
    ENECTRL *lpP019Ctrl;
    int NoDamage;
    struct _mdlmng *lpEne;

    lpDmgPrm = lpDamageParam;
    lpMasterPrm = lpDmgPrm->lpMasterPrm;
    lpAttack = &lpMasterPrm->Attack[lpDmgPrm->AttackNo];
    lpEne = lpDmgPrm->lpTarget;
    lpEneCtrl = lpEne->lpCtrlSt;
    lpEnePrm = lpEne->lpMdlData->lpPrm;

    if (lpEneCtrl->func.actID == ENEACT_WARD) {
        if (lpEnePrm->no == 34) {
            sceVu0SubVector(dir, lpEne->Pos, lpDmgPrm->DmgPos);
            sceVu0Normalize(dir, dir);
            SfxCalc_Vec2Ang(dir, NULL, &azim);
            SFX_Create_OnAng(45, lpEne->Pos, (float[4]){0.0f, azim, 0.0f, 0.0f});

            lpEneCtrl->noDamage = 20;
        }
        return;
    }

    if (CheckEneWard(lpEne, lpDmgPrm)) {
        lpEneCtrl->func.SetActFunc[ENEACT_WARD](lpEne, lpEneCtrl, 120);

        lpEneCtrl->noDamage = 20;
        return;
    }

    if (!lpEnePrm->noDamageFlag) {
        lpEne->Hp -= lpEneCtrl->func.CalcDmgFunc(lpDmgPrm);
        if (lpEne->Hp < 0) {
            lpEne->Hp = 0;
        }
        if (GameSt.PenanceMode == 2) {
            lpEne->Hp = 0;
        }
    }

    lpEneCtrl->bFired = lpAttack->fire;
    if (lpEneCtrl->bFired) {
        SFX_BurnModel(lpEne);
    }

    AnimID = lpEneCtrl->func.GetDmgAnimFunc(lpDmgPrm);
    if (lpDmgPrm->bFinish && AnimID != 34) {
        switch (lpEne->IndexAnim) {
        case 48:
            AnimID = 49;
            break;
        default:
            AnimID = lpEne->IndexAnim - 3;
            break;
        }
    }

    if (lpEne->Hp > 0) {
        lpEneCtrl->func.SetActFunc[ENEACT_DAMAGE](lpEne, lpEneCtrl, (unsigned short)AnimID);
    } else {
        RebirthRate = lpMasterPrm->revival_rate;
        if (RebirthRate == 0) {
            RebirthRate = 40;
        }
        if (GameSt.PenanceMode == 2) {
            RebirthRate = 0;
        }

        if (lpEneCtrl->Rebirth && !lpAttack->pullAt && rand() % 100 < RebirthRate) {
            lpEneCtrl->func.SetActFunc[ENEACT_REBIRTH](lpEne, lpEneCtrl, (unsigned short)AnimID);
        } else {
            lpEneCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpEneCtrl, (unsigned short)AnimID);
            if (lpEneCtrl->bFired) {
                lpEne->bUseMdlAmbient = 1;
                sceVu0CopyVector(lpEne->AmbientCol, (sceVu0FVECTOR){0.05f, 0.05f, 0.05f, 1.0f});
            }
        }
    }

    NoDamage = lpEnePrm->no_damage_time;
    if (NoDamage == 0) {
        NoDamage = 45;
    }
    lpEne->DmgCnt = NoDamage - lpAttack->disnodamage;
    if (lpEne->DmgCnt < 0) {
        lpEne->DmgCnt = 0;
    }

    if (lpAttack->pauseAt) {
        lpEneCtrl->PauseTime = lpDmgPrm->PauseTime;
    }

    if (lpEneCtrl->lpP019) {
        lpP019Ctrl = lpEneCtrl->lpP019->lpCtrlSt;
        lpEneCtrl->lpP019->Hp = 0;
        lpP019Ctrl->func.SetActFunc[ENEACT_DEAD](lpEneCtrl->lpP019, lpP019Ctrl, 40);
    }
}

int CalcEneDamage(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;
    float Power;
    float Rnd;

    Power = (float)((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo].power *
            lpDmgPrm->PowerScl;

    Rnd = (rand() % 10 < 5) ? (float)(rand() % 30) / 100.0f : -((float)(rand() % 30) / 100.0f);
    return Power * (1.0f + Rnd);
}

int GetEneDamageAnim(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    struct _mdlmng *lpEne = lpDmgPrm->lpTarget;
    ENECTRL *lpEneCtrl = lpEne->lpCtrlSt;
    float Ang;
    int animID;

    Ang = Math_VectorToAngle(lpEne->Pos[0] - lpDmgPrm->DmgPos[0],
                             lpEne->Pos[2] - lpDmgPrm->DmgPos[2]);
    Ang = NORMALIZE_ANGLE(Ang - lpEne->Ang[1]);

    switch (lpEne->IndexAnim) {
    case 60:
    case 61:
    case 62:
        lpEne->MapHitOff = 0;
        lpEne->HitOff = 0;
        lpEne->GravOff = 0;
        if (lpEne->Hp > 0) {
            ChangeAnimParam(lpEneCtrl->lpCling, lpEneCtrl->ClingDmgMyAnim, 0.0f);
            lpEneCtrl->lpCling = NULL;
            return 64;
        } else {
            ChangeAnimParam(lpEneCtrl->lpCling, (unsigned short)(lpEneCtrl->ClingDmgMyAnim + 1),
                            0.0f);
            lpEneCtrl->lpCling = NULL;
            return 65;
        }
    case 66:
    case 67:
    case 68:
        lpEne->MapHitOff = 0;
        lpEne->HitOff = 0;
        lpEne->GravOff = 0;
        if (lpEne->Hp > 0) {
            ChangeAnimParam(lpEneCtrl->lpCling, lpEneCtrl->ClingDmgMyAnim, 0.0f);
            lpEneCtrl->lpCling = NULL;
            return 70;
        } else {
            ChangeAnimParam(lpEneCtrl->lpCling, (unsigned short)(lpEneCtrl->ClingDmgMyAnim + 1),
                            0.0f);
            lpEneCtrl->lpCling = NULL;
            return 71;
        }
    case 100:
    case 101:
    case 102:
        lpEne->MapHitOff = 0;
        lpEne->HitOff = 0;
        lpEne->GravOff = 0;
        if (lpEne->Hp > 0) {
            ChangeAnimParam(lpEneCtrl->lpCling, lpEneCtrl->ClingDmgMyAnim, 0.0f);
            lpEneCtrl->lpCling = NULL;
            return 104;
        } else {
            ChangeAnimParam(lpEneCtrl->lpCling, (unsigned short)(lpEneCtrl->ClingDmgMyAnim + 1),
                            0.0f);
            lpEneCtrl->lpCling = NULL;
            return 105;
        }
    case 106:
    case 107:
    case 108:
        lpEne->MapHitOff = 0;
        lpEne->HitOff = 0;
        lpEne->GravOff = 0;
        if (lpEne->Hp > 0) {
            ChangeAnimParam(lpEneCtrl->lpCling, lpEneCtrl->ClingDmgMyAnim, 0.0f);
            lpEneCtrl->lpCling = NULL;
            return 110;
        } else {
            ChangeAnimParam(lpEneCtrl->lpCling, (unsigned short)(lpEneCtrl->ClingDmgMyAnim + 1),
                            0.0f);
            lpEneCtrl->lpCling = NULL;
            return 111;
        }
    }

    if (lpAttack->blowAt) {
        if (ABS(Ang) < DEG2RAD(90.0f)) {
            animID = 30;
        } else {
            animID = 32;
        }
    } else if (lpEne->Hp > 0) {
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

    if (lpAttack->pullAt) {
        if (CheckAnimParam(lpEne, 34)) {
            lpEne->HitOff = 1;
            animID = 34;
            lpEneCtrl->bFree = 1;
            sceVu0CopyVector(lpEne->Pos, lpDmgPrm->DmgPos);
        }
    }

    if (CheckAnimParam(lpEne, (unsigned short)animID))
        return animID;
    else if (lpEne->Hp > 0)
        return 22;
    return 40;
}

/* The life of a summoned one runs out by itself. */
void EneLifeCutProc(struct _mdlmng *lpEne)
{
    static ENEPARAM dmyParam;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;
    unsigned short LifeCutScl = 1;
    DAMAGEPARAM DmgPrm;
    int AnimID;

    if (lpEne->Hp <= 0) {
        return;
    }
    if (!lpEnePrm->lifecut) {
        return;
    }

    switch (lpEne->IndexAnim) {
    case 63:
    case 69:
    case 103:
    case 109:
        return;
    }

    switch (lpCtrl->func.actID) {
    case ENEACT_DAMAGE:
    case ENEACT_DEAD:
    case ENEACT_APPEAR:
    case ENEACT_FREE:
    case ENEACT_REBIRTH:
    case ENEACT_JUMP:
        return;
    }

    if (lpCtrl->lifecutscl != 0) {
        LifeCutScl = (short)lpCtrl->lifecutscl;
    }
    lpCtrl->lifecut += LifeCutScl;
    if (lpCtrl->lifecut >= lpEnePrm->lifecut) {
        lpCtrl->lifecut = 0;
        lpEne->Hp--;
    }

    if (lpEne->Hp <= 0) {
        /* Dead without an attack: the damage has no master. */
        memset(&DmgPrm, 0, sizeof(DmgPrm));
        DmgPrm.lpTarget = lpEne;
        sceVu0CopyVector(DmgPrm.DmgPos, lpEne->Pos);
        memset(&dmyParam, 0, sizeof(dmyParam));
        DmgPrm.lpMasterPrm = &dmyParam;

        AnimID = lpCtrl->func.GetDmgAnimFunc(&DmgPrm);
        if (lpEne->TeamNo == 0) {
            if (CheckAnimParam(lpEne, 7))
                AnimID = 7;
        }

        lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, (unsigned short)AnimID);
    }
}

/* The enemies lpEne runs into fall with it. */
void SetChainDamage(struct _mdlmng *lpEne)
{
    struct _mdlmng *lpTarget;
    ENECTRL *lpTargetCtrl;
    float angY;
    float angDist;

    for (lpTarget = &MdlMng[MDLMNG_ENE]; lpTarget != &MdlMng[MDLMNG_ENE_END]; lpTarget++) {
        if (!lpTarget->bUse) {
            continue;
        }
        if (lpTarget->Hp <= 0) {
            continue;
        }
        if (lpTarget == lpEne) {
            continue;
        }

        lpTargetCtrl = lpTarget->lpCtrlSt;
        switch (lpTargetCtrl->func.actID) {
        case ENEACT_DAMAGE:
        case ENEACT_DEAD:
        case ENEACT_APPEAR:
        case ENEACT_FREE:
        case ENEACT_REBIRTH:
        case ENEACT_JUMP:
            continue;
        }
        if (lpTargetCtrl->PauseTime) {
            continue;
        }
        if (!CheckHitTargetMdl(lpEne, lpTarget, 0)) {
            continue;
        }

        angY = Math_VectorToAngle(-(lpTarget->Pos[0] - lpEne->Pos[0]),
                                  -(lpTarget->Pos[2] - lpEne->Pos[2]));
        angDist = Math_GetAngleDist(lpEne->Ang[1], angY);
        if (ABS(angDist) > PI / 2.0f) {
            if (CheckAnimParam(lpTarget, 30)) {
                lpTargetCtrl->func.SetActFunc[ENEACT_DAMAGE](lpTarget, lpTargetCtrl, 30);
            } else if (CheckAnimParam(lpTarget, 22)) {
                lpTargetCtrl->func.SetActFunc[ENEACT_DAMAGE](lpTarget, lpTargetCtrl, 22);
            }
        } else {
            if (CheckAnimParam(lpTarget, 32)) {
                lpTargetCtrl->func.SetActFunc[ENEACT_DAMAGE](lpTarget, lpTargetCtrl, 32);
            } else if (CheckAnimParam(lpTarget, 23)) {
                lpTargetCtrl->func.SetActFunc[ENEACT_DAMAGE](lpTarget, lpTargetCtrl, 23);
            } else if (CheckAnimParam(lpTarget, 22)) {
                lpTargetCtrl->func.SetActFunc[ENEACT_DAMAGE](lpTarget, lpTargetCtrl, 22);
            }
        }
    }
}
