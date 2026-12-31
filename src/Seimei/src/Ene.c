#include "Anim.h"
#include "CharHit.h"
#include "Camera.h"
#include "Dss.h"
#include "Ene.h"
#include "Fade.h"
#include "Hmd.h"
#include "ItemMng.h"
#include "KuonMsg.h"
#include "Main.h"
#include "Map.h"
#include "MathUtil.h"
#include "Model.h"
#include "MovePath.h"
#include "My.h"
#include "P004Act.h"
#include "P004Thk.h"
#include "P006Thk.h"
#include "P007Act.h"
#include "P007Thk.h"
#include "P008Act.h"
#include "P018Act.h"
#include "P018Thk.h"
#include "P019Act.h"
#include "P019Thk.h"
#include "P020Act.h"
#include "P025Act.h"
#include "P025Thk.h"
#include "P027Act.h"
#include "P027Thk.h"
#include "P030Act.h"
#include "P030Thk.h"
#include "P036Act.h"
#include "Pad.h"
#include "Param.h"
#include "Spirit.h"
#include "menu/MenuTD.h"
#include "sfx/Sfx.h"
#include "sfx/SfxCommon.h"
#include "sce/libvu0.h"

#include "sce/math.h"
#include "sce/stdlib.h"
#include "sce/string.h"

static struct _mdlmng *EneSearchTarget(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetEneDrawByMap(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void ApplyEneSave(struct _mdlmng *lpEne, ENESAVE *lpEneSave);
static void EneCaptureProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneSetItemId(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void SetEneNoFloorDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

/* The think and act table builders of each enemy, and from 50 on of each summoned friend. */
static void (*EneInitFunc[101][2])() = {
    {NULL, NULL},               /* E000 */
    {NULL, NULL},               /* E001 */
    {NULL, NULL},               /* E002 */
    {E003ThkInit, E003ActInit}, /* E003 */
    {NULL, NULL},               /* E004 */
    {NULL, NULL},               /* E005 */
    {NULL, NULL},               /* E006 */
    {NULL, NULL},               /* E007 */
    {NULL, NULL},               /* E008 */
    {NULL, NULL},               /* E009 */
    {NULL, NULL},               /* E010 */
    {E011ThkInit, E011ActInit}, /* E011 */
    {NULL, NULL},               /* E012 */
    {NULL, NULL},               /* E013 */
    {NULL, NULL},               /* E014 */
    {NULL, NULL},               /* E015 */
    {E016ThkInit, E016ActInit}, /* E016 */
    {NULL, NULL},               /* E017 */
    {NULL, NULL},               /* E018 */
    {NULL, NULL},               /* E019 */
    {NULL, NULL},               /* E020 */
    {NULL, NULL},               /* E021 */
    {E022ThkInit, E022ActInit}, /* E022 */
    {NULL, E023ActInit},        /* E023 */
    {NULL, NULL},               /* E024 */
    {NULL, NULL},               /* E025 */
    {NULL, NULL},               /* E026 */
    {NULL, NULL},               /* E027 */
    {NULL, E028ActInit},        /* E028 */
    {NULL, NULL},               /* E029 */
    {NULL, NULL},               /* E030 */
    {NULL, E031ActInit},        /* E031 */
    {E032ThkInit, E032ActInit}, /* E032 */
    {NULL, E033ActInit},        /* E033 */
    {E034ThkInit, E034ActInit}, /* E034 */
    {E035ThkInit, E035ActInit}, /* E035 */
    {NULL, E036ActInit},        /* E036 */
    {NULL, E037ActInit},        /* E037 */
    {NULL, NULL},               /* E038 */
    {NULL, NULL},               /* E039 */
    {NULL, NULL},               /* E040 */
    {NULL, E041ActInit},        /* E041 */
    {NULL, E042ActInit},        /* E042 */
    {NULL, NULL},               /* E043 */
    {NULL, E044ActInit},        /* E044 */
    {NULL, NULL},               /* E045 */
    {NULL, NULL},               /* E046 */
    {NULL, NULL},               /* E047 */
    {NULL, NULL},               /* E048 */
    {NULL, NULL},               /* E049 */
    {NULL, NULL},               /* P000 */
    {NULL, NULL},               /* P001 */
    {NULL, NULL},               /* P002 */
    {NULL, NULL},               /* P003 */
    {P004ThkInit, P004ActInit}, /* P004 */
    {NULL, NULL},               /* P005 */
    {P006ThkInit, NULL},        /* P006 */
    {P007ThkInit, P007ActInit}, /* P007 */
    {NULL, P008ActInit},        /* P008 */
    {NULL, NULL},               /* P009 */
    {NULL, NULL},               /* P010 */
    {NULL, NULL},               /* P011 */
    {NULL, NULL},               /* P012 */
    {NULL, NULL},               /* P013 */
    {NULL, NULL},               /* P014 */
    {NULL, NULL},               /* P015 */
    {NULL, NULL},               /* P016 */
    {NULL, NULL},               /* P017 */
    {P018ThkInit, P018ActInit}, /* P018 */
    {P019ThkInit, P019ActInit}, /* P019 */
    {NULL, P020ActInit},        /* P020 */
    {NULL, NULL},               /* P021 */
    {NULL, NULL},               /* P022 */
    {NULL, NULL},               /* P023 */
    {NULL, NULL},               /* P024 */
    {P025ThkInit, P025ActInit}, /* P025 */
    {NULL, NULL},               /* P026 */
    {P027ThkInit, P027ActInit}, /* P027 */
    {NULL, NULL},               /* P028 */
    {NULL, NULL},               /* P029 */
    {P030ThkInit, P030ActInit}, /* P030 */
    {NULL, NULL},               /* P031 */
    {NULL, NULL},               /* P032 */
    {NULL, NULL},               /* P033 */
    {NULL, NULL},               /* P034 */
    {NULL, NULL},               /* P035 */
    {NULL, P036ActInit},        /* P036 */
    {NULL, NULL},               /* P037 */
    {NULL, NULL},               /* P038 */
    {NULL, NULL},               /* P039 */
    {NULL, NULL},               /* P040 */
    {NULL, NULL},               /* P041 */
    {NULL, NULL},               /* P042 */
    {NULL, NULL},               /* P043 */
    {NULL, NULL},               /* P044 */
    {NULL, NULL},               /* P045 */
    {NULL, NULL},               /* P046 */
    {NULL, NULL},               /* P047 */
    {NULL, NULL},               /* P048 */
    {NULL, NULL},               /* P049 */
    {NULL, NULL},               /* P050 */
};

/* An enemy's aura: the slot of ENECTRL.SfxHdl that holds it, or -1, and its effect. */
int EneAuraSfx[50][2] = {
#include "Ene/EneAuraSfx.inc"
};

static ENECTRL EneCtrlSt[58];
static ENESAVE EneSaveSt[128];
static ENEPARAM DmyEnePrm;

void EneAppear(int EneId, int EneDataIndex, struct _mdlmng *lpEne, float *Pos, float AngY,
               float *Scl, unsigned char TeamNo, unsigned short AnimId, unsigned char ActFree,
               ENECTRL *lpCtrlSt, ENESAVE *lpEneSave)
{
    ENECTRL *lpCtrl;
    ENEPARAM *lpPrm;
    int i; /* derived name */

    if (GameSt.EnemyOff) {
        return;
    }

    if (TeamNo == 1) {
        if (!SetMdlMng(lpEne, &MdlData[EneDataIndex + 4])) {
            return;
        }
    } else {
        if (!SetMdlMng(lpEne, &MdlData[EneDataIndex + 20])) {
            return;
        }
    }

    sceVu0CopyVector(lpEne->Pos, Pos);
    lpEne->Pos[3] = 1.0f;
    sceVu0CopyVector(lpEne->PosB, lpEne->Pos);
    lpEne->Ang[1] = AngY;
    sceVu0CopyVector(lpEne->AngB, lpEne->Ang);
    sceVu0CopyVector(lpEne->Scl, Scl);

    if (lpCtrlSt) {
        lpCtrl = lpCtrlSt;
    } else {
        lpCtrl = &EneCtrlSt[lpEne - &MdlMng[161]];
    }
    memset(lpCtrl, 0, sizeof(ENECTRL));
    lpEne->lpCtrlSt = lpCtrl;

    if (&MdlMng[161] <= lpEne && lpEne < &MdlMng[210]) {
        lpEne->lpParts = GetMapPartsInfo(2, lpEne - &MdlMng[161]);
    }

    lpPrm = GetEneParam(EneId, TeamNo);
    if (!lpPrm) {
        lpPrm = &DmyEnePrm;
        lpPrm->hitR = 90;
        lpPrm->hitH = 160;
        lpPrm->hp = 10;
        lpPrm->scale = 100;
        lpPrm->shadowSize = 100;
        lpPrm->shadowHigh = 0;
    }
    lpEne->lpMdlData->lpPrm = lpPrm;

    sceVu0ScaleVectorXYZ(lpEne->Scl, lpEne->Scl, lpPrm->scale / 100.0f);
    lpCtrl->SclLimit = lpEne->Scl[0];

    lpEne->HitSize = lpPrm->hitR / 100.0f * lpEne->Scl[0];
    lpEne->HitHigh = lpPrm->hitH / 100.0f * lpEne->Scl[1];
    if (!lpPrm->shadowSize) {
        lpPrm->shadowSize = 100;
    }
    lpEne->ShadowSize = lpPrm->shadowSize / 100.0f * lpEne->Scl[0];
    lpEne->ShadowHigh = lpPrm->shadowHigh / 100.0f * lpEne->Scl[0];

    lpEne->Flags |= 0x10;
    lpEne->Target.angY = lpEne->Ang[1];

    lpEne->TeamNoBase = TeamNo;
    lpEne->TeamNo = lpEne->TeamNoBase;

    lpCtrl->MaxHp = lpPrm->hp;
    lpEne->Hp = lpCtrl->MaxHp;

    lpEne->sceneNo = GameSt.sceneNo;
    lpEne->lpHitMap[0] = NULL;
    lpEne->lpHitMap[1] = NULL;

    if (lpPrm->throughMove) {
        lpEne->Flags |= 0x20;
    }

    for (i = 0; i < 8; i++) {
        lpCtrl->SfxHdl[i] = -1;
    }
    for (i = 0; i < 8; i++) {
        lpCtrl->SeHdl[i] = 81;
    }

    EneThkInit(lpEne, lpCtrl);
    EneActInit(lpEne, lpCtrl);

    if (TeamNo == 1) {
        if (EneInitFunc[EneId][0]) {
            EneInitFunc[EneId][0](lpEne, lpCtrl);
        }
        if (EneInitFunc[EneId][1]) {
            EneInitFunc[EneId][1](lpEne, lpCtrl);
        }
    } else {
        if (EneInitFunc[EneId + 50][0]) {
            EneInitFunc[EneId + 50][0](lpEne, lpCtrl);
        }
        if (EneInitFunc[EneId + 50][1]) {
            EneInitFunc[EneId + 50][1](lpEne, lpCtrl);
        }

        if (lpCtrl->AppearTypeAlpha) {
            lpEne->Alpha = 0.0f;
        } else {
            lpEne->Scl[0] = lpEne->Scl[1] = lpEne->Scl[2] = 0.0f;
        }
        lpEne->HitOff = 1;
    }

    if (lpEneSave) {
        ApplyEneSave(lpEne, lpEneSave);
    } else {
        if (AnimId == 0xffff) {
            ChangeAnimParam(lpEne, 10, 0.0f);
            lpCtrl->func.actID = ENEACT_WALK;
        } else {
            if (TeamNo == 0) {
                ChangeAnimParam(lpEne, AnimId, 0.0f);
                lpCtrl->func.actID = ENEACT_APPEAR;
            } else {
                if (ChangeAnimParam(lpEne, AnimId, 0.0f)) {
                    switch (AnimId) {
                    case 0:
                    case 2:
                    case 3:
                        lpCtrl->func.actID = ENEACT_STAY;
                        break;
                    case 10:
                    case 11:
                        lpCtrl->func.actID = ENEACT_WALK;
                        break;
                    default:
                        lpCtrl->func.actID = ENEACT_APPEAR;
                        break;
                    }
                } else {
                    lpCtrl->func.actID = ENEACT_STAY;
                }
            }
        }

        if (ActFree) {
            lpCtrl->func.actID = ENEACT_FREE;
        }
        sceVu0CopyVector(lpCtrl->InitPos, lpEne->Pos);
    }

    MasterMove(lpEne);
    PlayMi3(lpEne);
    if (lpEne->lpMdlData->lpDss) {
        DssPlay4Init(lpEne);
    }

    if (lpEneSave && lpEneSave->blood_pool_sfx_idx) {
        struct SFX_ADD_CREATE_DATA_ add_data;
        unsigned short sfxId;

        add_data.pCreater = lpEne;
        sfxId = ConvBloodPool_Nml_Reset(lpEneSave->blood_pool_sfx_idx);
        SFX_Create_OnDir_Attach2(sfxId, VW, VZ, lpEne, 0, lpPrm->no, lpEne->AttackNo, &add_data);
    }
    if (lpEneSave) {
        memset(lpEneSave, 0, sizeof(ENESAVE));
    }

    lpEne->HitFlag = CheckHitMapGetMdlMng(lpEne, lpEne->lpHitMap);
    SetEneDrawByMap(lpEne, lpCtrl);

    lpCtrl->Rebirth = lpPrm->revival;
    lpCtrl->PowerScl = 1.0f;

    if (lpEne->lpParts) {
        PATH_MNG *lpPathMng =
            GetMovePath(2, *(int *)((MAP_PARTS_INFO *)lpEne->lpParts)->MapObjData);

        lpEne->lpPathMng = lpPathMng;
        if (lpPathMng) {
            lpPathMng->EndAnimId = 0xffff;
        }
    }

    if (lpEne->TeamNo == 1) {
        switch (GameSt.GameLevel) {
        case 1:
            lpCtrl->PowerScl = 1.2f;
            lpCtrl->MaxHp = 1.2f * lpCtrl->MaxHp;
            break;
        case 2:
            lpCtrl->PowerScl = 1.3f;
            lpCtrl->MaxHp = 1.5f * lpCtrl->MaxHp;
            break;
        case 3:
            lpCtrl->PowerScl = 1.5f;
            lpCtrl->MaxHp = 2.0f * lpCtrl->MaxHp;
            break;
        }
        if (!lpEneSave) {
            lpEne->Hp = lpCtrl->MaxHp;
        }
    }

    if (lpEne->TeamNo == 1 && EneAuraSfx[EneId][0] != -1) {
        int SfxHdl = SFX_Create_OnDir_Attach(EneAuraSfx[EneId][1], VW, V0, lpEne, 0, 0, 0);
        lpCtrl->SfxHdl[EneAuraSfx[EneId][0]] = SfxHdl;
    }
}

void EnePlayAll(void)
{
    struct _mdlmng *lpEne;

    if (GameSt.Pause) {
        return;
    }
    if (GameSt.EnePause) {
        return;
    }
    if (Menu_TD_IsPlay()) {
        return;
    }
    if (!KnMsgMng_CheckMsgNone()) {
        return;
    }

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
        if (lpEne->bUse) {
            EnePlay(lpEne);
        }
    }

    for (lpEne = &MdlMng[211]; lpEne != &MdlMng[219]; lpEne++) {
        if (lpEne->bUse) {
            EnePlay(lpEne);
        }
    }
}

/* Never emitted: expanded in EnePlay.  Derived name. */
static void EneTimerProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpEne->timer++;
    if (lpEne->DmgCnt) {
        lpEne->DmgCnt--;
    }
    if (lpCtrl->attackOff) {
        lpCtrl->attackOff--;
    }
    if (lpEne->NoSearched > 0) {
        lpEne->NoSearched--;
    }
    if (lpCtrl->DisableSearch > 0) {
        lpCtrl->DisableSearch--;
    }
    if (lpCtrl->noDamage != 0xffff && lpCtrl->noDamage) {
        lpCtrl->noDamage--;
    }
}

/* Never emitted: expanded in EnePlay.  Derived name. */
static void EnePadProc(ENECTRL *lpCtrl)
{
    lpCtrl->key.lpPad = lpPadData[GameSt.padport];
    lpCtrl->key.L3H = lpCtrl->key.lpPad->l3h - 128;
    lpCtrl->key.L3V = lpCtrl->key.lpPad->l3v - 128;
    lpCtrl->key.R3H = lpCtrl->key.lpPad->r3h - 128;
    lpCtrl->key.R3V = lpCtrl->key.lpPad->r3v - 128;
}

/* Never emitted: expanded in EnePlay.  Derived name. */
static void EnePullInProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (lpCtrl->lpP019) {
        if (!lpCtrl->lpP019->bUse || lpCtrl->lpP019->Hp <= 0) {
            lpCtrl->lpP019 = NULL;
        } else if (Math_GotoVectorXZ(lpEne->Pos, lpCtrl->lpP019->Pos, 0.05f)) {
            sceVu0CopyVector(lpEne->Pos, lpEne->PosB);
            sceVu0CopyVector(lpEne->Ang, lpEne->AngB);
        }
    }
}

void EnePlay(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (!lpEne->bUse) {
        return;
    }
    if (CheckEneStop(lpEne)) {
        return;
    }

    sceVu0CopyVector(lpEne->PosB, lpEne->Pos);
    sceVu0CopyVector(lpEne->AngB, lpEne->Ang);

    EneTimerProc(lpEne, lpCtrl);
    EnePadProc(lpCtrl);
    EneSearchTarget(lpEne, lpCtrl);
    EneLifeCutProc(lpEne);
    EneThkPlay(lpEne, lpCtrl);
    EneActPlay(lpEne, lpCtrl);
    EneCaptureProc(lpEne, lpCtrl);
    MasterMove(lpEne);
    EnePullInProc(lpEne, lpCtrl);

    if (lpCtrl->func.actID != ENEACT_FREE) {
        CheckHitChar(lpEne);
        if (!lpEne->GravOff) {
            lpEne->Pos[1] += 0.1f;
        }
        if (!lpEne->MapHitOff) {
            lpEne->HitFlag = CheckHitMapGetMdlMng(lpEne, lpEne->lpHitMap);
        }
        SetEneNoFloorDead(lpEne, lpCtrl);
    }
    SetEneDrawByMap(lpEne, lpCtrl);

    if (lpCtrl->func.FrameLastFunc) {
        lpCtrl->func.FrameLastFunc(lpEne, lpCtrl);
    }
}

/* Aims at the nearest one of the other team in sight. */
static struct _mdlmng *EneSearchTarget(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _mdlmng *lpTarget;
    float xx, zz;
    float angY, dist;
    float distMax;
    float searchMin, searchMax, searchAng;
    float HitHigh = lpEne->HitHigh * 0.8f;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    ENEPARAM *lpTargetPrm;
    int DecoySearchMode = 0;
    int FinishAttack = lpEnePrm->Attack[0].finish;
    ENECTRL *lpTargetCtrl;

    searchMin = lpEnePrm->searchArea[0] / 100.0f;
    searchMax = lpEnePrm->searchArea[1] / 100.0f;
    searchAng = lpEnePrm->searchAng / 10.0f;
    distMax = 100000.0f;

    lpEne->Target.lpMdl = NULL;

    if (GameSt.EneSearchOff) {
        return NULL;
    }
    if (lpCtrl->DisableSearch) {
        return NULL;
    }
    if (lpEne->Hp <= 0) {
        return NULL;
    }

    for (lpTarget = &MdlMng[160]; lpTarget != &MdlMng[219]; lpTarget++) {
        if (lpEnePrm->searchType == 2) {
            break;
        }
        if (!lpTarget->bUse) {
            continue;
        }
        if (lpTarget->TeamNo == lpEne->TeamNo) {
            continue;
        }
        if (FinishAttack) {
            if (!CheckEneFlick(lpTarget) && lpTarget->Hp <= 0) {
                continue;
            }
        } else {
            if (lpTarget->Hp <= 0) {
                continue;
            }
        }
        if (lpTarget->NoSearched) {
            continue;
        }

        if (lpTarget->lpMdlData->MdlType == 1) {
            lpTargetCtrl = lpTarget->lpCtrlSt;
            if (lpTargetCtrl->func.actID == ENEACT_FREE && !lpTargetCtrl->FreeDamage) {
                continue;
            }
        }

        lpTargetPrm = lpTarget->lpMdlData->lpPrm;

        xx = lpTarget->Pos[0] - lpEne->Pos[0];
        zz = lpTarget->Pos[2] - lpEne->Pos[2];

        angY = Math_VectorToAngle(-xx, -zz);
        dist = sqrtf(xx * xx + zz * zz) - lpTarget->HitSize;
        if (dist < 0.0f) {
            dist = 0.0f;
        }

        if (!(dist <= searchMax)) {
            continue;
        }

        if (lpTargetPrm->decoy) {
            if (CheckHitObstructMdl(lpEne, lpTarget, HitHigh) < 1.0f) {
                continue;
            }
            if (!DecoySearchMode) {
                DecoySearchMode = 1;
                distMax = 100000.0f;
            }
            if (!(dist <= distMax)) {
                continue;
            }
        } else {
            if (DecoySearchMode) {
                continue;
            }
            if (!(dist <= distMax)) {
                continue;
            }
            if (lpEne->TeamNo == 1) {
                if (lpTarget->lpMdlData->MdlType == 0 && CheckMyDash(lpTarget)) {
                    /* The player is heard running. */
                } else {
                    if (!(dist <= searchMin)) {
                        if (!(ABS(Math_GetAngleDist(lpEne->Ang[1], angY)) <= DEG2RAD(searchAng))) {
                            continue;
                        }
                    }
                }
            } else {
                if (!(dist <= searchMin)) {
                    if (!(ABS(Math_GetAngleDist(lpEne->Ang[1], angY)) <= DEG2RAD(searchAng))) {
                        continue;
                    }
                }
            }
            if (!lpEne->MapHitOff && !lpEnePrm->throughSearch) {
                if (CheckHitObstructMdl(lpEne, lpTarget, HitHigh) < 1.0f) {
                    continue;
                }
            }
        }

        lpEne->Target.lpMdl = lpTarget;
        lpEne->Target.angY = angY;
        lpEne->Target.distXZ = dist;
        distMax = dist;

        if (lpTarget->lpMdlData->MdlType == 0) {
            if (lpEnePrm->searchType == 1)
                break;
        }
    }

    if (lpEne->Target.lpMdl && lpEne->lpPathMng) {
        ((PATH_MNG *)lpEne->lpPathMng)->bLost = 1;
    }

    if (lpEne->TeamNo == 0) {
        if (!lpEne->Target.lpMdl)
            EneSetTarget(lpEne, lpCtrl, &MdlMng[160]);
    }
    if (lpEnePrm->searchType == 2) {
        EneSetTarget(lpEne, lpCtrl, &MdlMng[160]);
    }

    return lpEne->Target.lpMdl;
}

void EneSetTarget(struct _mdlmng *lpEne, ENECTRL *lpCtrl, struct _mdlmng *lpTarget)
{
    float xx, zz;
    float angY, dist;

    lpEne->Target.lpMdl = NULL;

    xx = lpTarget->Pos[0] - lpEne->Pos[0];
    zz = lpTarget->Pos[2] - lpEne->Pos[2];

    angY = Math_VectorToAngle(-xx, -zz);
    dist = sqrtf(xx * xx + zz * zz) - lpTarget->HitSize;

    lpEne->Target.lpMdl = lpTarget;
    lpEne->Target.angY = angY;
    lpEne->Target.distXZ = dist;
}

/* Turns a walk that runs into a wall along the wall. */
void EneCorrectWalkAngle(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    float Vec[4], Pos0[4], Pos1[4];
    HIT_RESULT HitResult;
    float Rate;
    float Length = 1.5f * lpEne->HitSize;

    sceVu0CopyVector(Pos0, lpEne->Pos);
    Pos0[1] -= 0.2f;

    Vec[0] = -Length * sinf(lpEne->Target.angY);
    Vec[2] = -Length * cosf(lpEne->Target.angY);
    Vec[1] = Vec[3] = 0.0f;

    Rate = CheckHitMapLineGetNormal(&Pos0, &Vec, &HitResult);

    if ((HitResult.Hit & 0x200000) || (HitResult.Hit & 0x400000)) {
        Rate = 1.0f;
    }
    if (HitResult.Hit & 1) {
        Rate = 1.0f;
    }
    if (Rate < 1.0f) {
        sceVu0ScaleVector(Pos1, Vec, Rate);
        sceVu0AddVector(Pos1, Pos1, Pos0);
        Pos1[3] = 1.0f;

        sceVu0AddVector(Pos0, Pos0, Vec);
        Pos0[3] = 1.0f;
        sceVu0AddVector(Pos0, HitResult.Normal, Pos1);
        Pos0[3] = 1.0f;

        lpEne->Target.angY =
            Math_VectorToAngle(-(Pos0[0] - lpEne->Pos[0]), -(Pos0[2] - lpEne->Pos[2]));
    }
}

/* A summoned friend grows to its size. */
void EneAppearProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpEne->TeamNo == 0) {
        if (60.0f <= lpAnimCtrl->NumFrame && lpAnimCtrl->NumFrame <= 115.0f) {
            float SclUp = lpCtrl->SclLimit / 55.0f;
            lpEne->Scl[0] += SclUp;
            lpEne->Scl[1] += SclUp;
            lpEne->Scl[2] += SclUp;
            if (lpEne->Scl[0] > lpCtrl->SclLimit) {
                lpEne->Scl[0] = lpCtrl->SclLimit;
                lpEne->Scl[1] = lpCtrl->SclLimit;
                lpEne->Scl[2] = lpCtrl->SclLimit;
            }
        }
        if (CheckAnimNumFrame(lpAnimCtrl, 116.0f)) {
            lpEne->Scl[0] = lpCtrl->SclLimit;
            lpEne->Scl[1] = lpCtrl->SclLimit;
            lpEne->Scl[2] = lpCtrl->SclLimit;
            if (!lpCtrl->bHitOff) {
                lpEne->HitOff = 0;
            }
        }
    }
}

void EneDeadProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    lpEne->HitOff = 1;
    lpEne->GravOff = 1;
    lpEne->MapHitOff = 1;
    lpCtrl->bDead = 1;

    EneSetItemId(lpEne, lpCtrl);

    if (lpEne->TeamNo == 0) {
        if (GetSpiritNum(lpEnePrm->no) == 0) {
            SetMyEquip(&MdlMng[160], lpEne - &MdlMng[211], 0, 0, 0);
        }
        FreeMdlMng(lpEne);
        SetHeartRate(&MdlMng[160], lpEnePrm->useHeart, 8);
    } else if (lpCtrl->bFree) {
        FreeMdlMng(lpEne);
    }

    if (lpEne && lpCtrl->bFired) {
        lpEne->bUseMdlAmbient = 1;
        sceVu0CopyVector(lpEne->AmbientCol, (float[4]){0.05f, 0.05f, 0.05f, 1.0f});
    }
}

/* An enemy stands or goes with the map part under it. */
static void SetEneDrawByMap(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!lpEne->lpHitMap[0]) {
        lpEne->bEraseByMapDraw = 0;
        return;
    }
    if (lpCtrl->bEraseDisable) {
        lpEne->bEraseByMapDraw = 0;
        return;
    }

    switch (lpEne->lpHitMap[0]->lpMdlData->MdlType) {
    case 3:
        if (CheckDrawMapByCamParam(lpEne->lpHitMap[0] - MdlMng)) {
            lpEne->bEraseByMapDraw = 0;
        } else {
            lpEne->bEraseByMapDraw = 1;
        }
        break;
    case 4:
        lpEne->bEraseByMapDraw = lpEne->lpHitMap[0]->bEraseByMapDraw;
        break;
    default:
        lpEne->bEraseByMapDraw = 0;
        break;
    }
}

int CheckEneStop(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (GameSt.EnePause) {
        return 1;
    }
    if (lpCtrl->func.actID != ENEACT_DEAD && lpEne->sceneNo != GameSt.sceneNo) {
        return 1;
    }
    return 0;
}

int CheckEneDead(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (!lpEne->bUse) {
        return 1;
    }
    if (lpCtrl->bDead) {
        return 1;
    }
    return 0;
}

int CheckEneRebirth(struct _mdlmng *lpEne)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    if (!lpEne->bUse) {
        return 0;
    }
    if (lpCtrl->func.actID == ENEACT_REBIRTH) {
        return 1;
    }
    return 0;
}

void InitEneSave(void)
{
    memset(EneSaveSt, 0, sizeof(EneSaveSt));
}

/* The record of an enemy left behind in a scene, if there is one. */
ENESAVE *GetEneSave(unsigned char sceneNo, struct _mdlmng *lpEne)
{
    ENESAVE *lpEneSave;
    unsigned int MdlMngIndex;

    if (lpEne < &MdlMng[161] || lpEne >= &MdlMng[211]) {
        return NULL;
    }

    MdlMngIndex = lpEne - &MdlMng[161];
    for (lpEneSave = EneSaveSt; lpEneSave != &EneSaveSt[128]; lpEneSave++) {
        if (!lpEneSave->bUse)
            continue;
        if (lpEneSave->SceneNo != sceneNo)
            continue;
        if (lpEneSave->MdlMngIndex != MdlMngIndex)
            continue;
        return lpEneSave;
    }
    return NULL;
}

/* Never emitted: expanded in SetEneSave.  Derived name. */
static ENESAVE *GetFreeEneSave(void)
{
    ENESAVE *lpEneSave;

    for (lpEneSave = EneSaveSt; lpEneSave != &EneSaveSt[128]; lpEneSave++) {
        if (!lpEneSave->bUse) {
            return lpEneSave;
        }
    }
    return NULL;
}

void SetEneSave(struct _mdlmng *lpEne)
{
    ENESAVE *lpEneSave = GetFreeEneSave(); /* derived name */
    ENECTRL *lpCtrl;
    struct _animCtrl *lpAnimCtrl;

    if (!lpEneSave) {
        return;
    }
    if (lpEne < &MdlMng[161] || lpEne >= &MdlMng[211]) {
        return;
    }

    lpCtrl = lpEne->lpCtrlSt;
    lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpCtrl->NoSave) {
        return;
    }
    if (lpCtrl->func.actID == ENEACT_FREE) {
        return;
    }
    if (lpCtrl->bFree) {
        return;
    }

    lpEneSave->bUse = 1;
    lpEneSave->SceneNo = GameSt.sceneNo;
    lpEneSave->MdlMngIndex = lpEne - &MdlMng[161];
    lpEneSave->ActID = lpCtrl->func.actID;
    lpEneSave->AnimID = lpEne->IndexAnim;
    lpEneSave->Frame = lpAnimCtrl->NumFrame;
    lpEneSave->Hp = lpEne->Hp;
    sceVu0CopyVector(lpEneSave->Pos, lpEne->Pos);
    sceVu0CopyVector(lpEneSave->Ang, lpEne->Ang);
    sceVu0CopyVector(lpEneSave->Scl, lpEne->Scl);
    lpEneSave->Rebirth = lpCtrl->Rebirth;
    lpEneSave->RebirthTimer = lpCtrl->RebirthTimer;
    lpEneSave->HitOff = lpEne->HitOff;
    lpEneSave->GravOff = lpEne->GravOff;
    lpEneSave->MapHitOff = lpEne->MapHitOff;
    lpEneSave->Weak = lpCtrl->bWeak;
    lpEneSave->bFired = lpCtrl->bFired;
    lpEneSave->ItemId = lpCtrl->ItemId;
    lpEneSave->blood_pool_sfx_idx = lpEne->blood_pool_sfx_idx;

    if (lpCtrl->lpCling) {
        lpEneSave->ActID = ENEACT_STAY;
        lpEneSave->AnimID = 2;
        lpEneSave->HitOff = 0;
        lpEneSave->GravOff = 0;
        lpEneSave->MapHitOff = 0;
        lpCtrl->lpCling = NULL;
    } else if (lpCtrl->func.actID == ENEACT_ATTACK) {
        lpEneSave->ActID = ENEACT_STAY;
        lpEneSave->AnimID = 2;
    }
}

static void ApplyEneSave(struct _mdlmng *lpEne, ENESAVE *lpEneSave)
{
    ENECTRL *lpCtrl = lpEne->lpCtrlSt;

    ChangeAnimParam(lpEne, lpEneSave->AnimID, lpEneSave->Frame);
    SetHokanFrame(lpEne, 0.0f);
    lpCtrl->func.actID = lpEneSave->ActID;
    lpEne->Hp = lpEneSave->Hp;
    lpEne->HitOff = lpEneSave->HitOff;
    lpEne->GravOff = lpEneSave->GravOff;
    lpEne->MapHitOff = lpEneSave->MapHitOff;
    if (lpEne->Hp == 0 && lpCtrl->func.actID != ENEACT_REBIRTH) {
        lpCtrl->bDead = 1;
    }
    lpCtrl->Rebirth = lpEneSave->Rebirth;
    lpCtrl->RebirthTimer = lpEneSave->RebirthTimer;
    lpCtrl->bWeak = lpEneSave->Weak;
    lpCtrl->bFired = lpEneSave->bFired;
    lpCtrl->ItemId = lpEneSave->ItemId;

    sceVu0CopyVector(lpEne->Pos, lpEneSave->Pos);
    sceVu0CopyVector(lpEne->Ang, lpEneSave->Ang);
    sceVu0CopyVector(lpEne->Scl, lpEneSave->Scl);
    sceVu0CopyVector(lpCtrl->InitPos, lpEne->Pos);

    if (lpCtrl->func.actID == ENEACT_DEAD && lpCtrl->bFired) {
        lpEne->bUseMdlAmbient = 1;
        sceVu0CopyVector(lpEne->AmbientCol, (float[4]){0.05f, 0.05f, 0.05f, 1.0f});
    }

    lpEne->blood_pool_sfx_idx = lpEneSave->blood_pool_sfx_idx;
}

/* A captured enemy sinks into the ground and leaves its spirits. */
static void EneCaptureProc(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (lpCtrl->captureLock != 0) {
        if (lpCtrl->captureLock > 1) {
            lpCtrl->captureLock--;
            return;
        }

        lpEne->Scl[1] -= 0.05f;
        if (lpEne->Scl[1] < 0.0f) {
            ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
            int Id;

            lpEne->Scl[1] = 0.0f;
            lpCtrl->captureLock = 0;
            lpCtrl->bFree = 1;
            EneDeadProc(lpEne, lpCtrl);

            Id = lpEnePrm->no;
            switch (Id) {
            case 15:
                Id = 2;
                break;
            case 23:
            case 28:
            case 37:
                Id = 36;
                break;
            }
            AddSpiritNum(Id, rand() % 3 + 3, 1);
        }
    }
}

int CheckEneFlick(struct _mdlmng *lpEne)
{
    if (lpEne->lpMdlData->MdlType != 1) {
        return 0;
    }

    switch (lpEne->IndexAnim) {
    case 45:
    case 46:
    case 47:
    case 48:
        return 1;
    }
    return 0;
}

/* Draws the item a dead enemy leaves. */
static void EneSetItemId(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    if (lpCtrl->ItemId) {
        return;
    }
    if (lpEne->TeamNo != 1) {
        return;
    }

    for (i = 0; i < 2; i++) {
        if (!lpEnePrm->item_id[i]) {
            continue;
        }
        if (rand() % 100 > lpEnePrm->item_rate[i]) {
            continue;
        }
        lpCtrl->ItemId = lpEnePrm->item_id[i];
        return;
    }
    lpCtrl->ItemId = -1;
}

void CheckEneGetItem(void)
{
    struct _mdlmng *lpMy = &MdlMng[160];
    struct _mdlmng *lpEne;
    ENECTRL *lpCtrl;
    float Ang;
    float ItemDist;

    if (!lpPadData[GameSt.padport]->edge.bit.Rright)
        return;
    if (!CheckMyEventStart(lpMy))
        return;
    if (!CheckMyControlOff(lpMy))
        return;
    if (CheckNowFade(3))
        return;
    if (CheckNowFade(6))
        return;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
        if (lpEne->bUse) {
            lpCtrl = lpEne->lpCtrlSt;
            if (lpCtrl->ItemId > 0) {
                ItemDist = Math_GetDistXZ(lpMy->Pos, lpEne->Pos);
                if (ItemDist <= 1.0f + lpEne->HitSize) {
                    Ang = Math_VectorToAngle(-(lpEne->Pos[0] - lpMy->Pos[0]),
                                             -(lpEne->Pos[2] - lpMy->Pos[2]));
                    Ang = ABS(Math_GetAngleDist(lpMy->Ang[1], Ang));
                    if (ABS(Ang) <= PI / 4.0f) {
                        ItemMng_GetItemProc(lpCtrl->ItemId, 0, 0, -1, 1);
                        lpCtrl->ItemId = -1;
                    }
                }
            }
        }
    }
}

void EneEraseAllFriend(void)
{
    struct _mdlmng *lpEne;

    for (lpEne = &MdlMng[211]; lpEne != &MdlMng[219]; lpEne++) {
        if (lpEne->bUse && lpEne->Hp > 0) {
            EneEraseFriend(lpEne);
        }
    }
}

void EneEraseFriend(struct _mdlmng *lpEne)
{
    ENECTRL *lpEneCtrl;

    if (!lpEne->bUse || lpEne->Hp <= 0) {
        return;
    }
    lpEneCtrl = lpEne->lpCtrlSt;
    lpEne->remnant_HP = lpEne->Hp;
    lpEne->Hp = 0;
    lpEneCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpEneCtrl, 7);
}

void EneClearAllPauseDamage(void)
{
    struct _mdlmng *lpEne;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
        if (lpEne->bUse) {
            ((ENECTRL *)lpEne->lpCtrlSt)->PauseTime = 0;
        }
    }
}

void EneClearAllPullIn(void)
{
    struct _mdlmng *lpEne;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[211]; lpEne++) {
        if (lpEne->bUse) {
            if (lpEne->IndexAnim == 34) {
                EneDeadProc(lpEne, lpEne->lpCtrlSt);
            }
        }
    }
}

void EneDramaStartFunc(void)
{
    struct _mdlmng *lpEne;
    ENECTRL *lpEneCtrl;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[219]; lpEne++) {
        if (lpEne->bUse) {
            lpEneCtrl = lpEne->lpCtrlSt;
            if (lpEneCtrl->func.DramaStartFunc) {
                lpEneCtrl->func.DramaStartFunc(lpEne, lpEneCtrl);
            }
        }
    }
}

void EneDramaEndFunc(void)
{
    struct _mdlmng *lpEne;
    ENECTRL *lpEneCtrl;

    for (lpEne = &MdlMng[161]; lpEne != &MdlMng[219]; lpEne++) {
        if (lpEne->bUse) {
            lpEneCtrl = lpEne->lpCtrlSt;
            if (lpEneCtrl->func.DramaEndFunc) {
                lpEneCtrl->func.DramaEndFunc(lpEne, lpEneCtrl);
            }
        }
    }
}

/* An enemy with no floor under it for a second is taken away. */
static void SetEneNoFloorDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (lpEne->MapHitOff)
        return;
    if (lpEne->GravOff)
        return;
    if (lpCtrl->bNoFloorDeadDisable)
        return;
    if (lpEne->Hp <= 0)
        return;
    if (lpCtrl->func.actID == ENEACT_DEAD)
        return;

    if (lpEne->HitFlag & 1)
        lpCtrl->NoFloorDeadTimer = 0;
    else
        lpCtrl->NoFloorDeadTimer++;

    if (lpCtrl->NoFloorDeadTimer >= 60) {
        lpCtrl->ItemId = -1;
        lpCtrl->NoSave = 1;
        lpCtrl->bFree = 1;
        lpCtrl->func.SetActFunc[ENEACT_DEAD](lpEne, lpCtrl, 40);
        EneDeadProc(lpEne, lpCtrl);
    }
}
