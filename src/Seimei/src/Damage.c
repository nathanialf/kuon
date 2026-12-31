#include "Damage.h"
#include "Anim.h"
#include "Camera.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "My.h"
#include "MyDamage.h"
#include "Param.h"
#include "Peep.h"
#include "sce/libvu0.h"
#include "sce/string.h"

#define DAMAGE_MAX 128  /* derived name */
#define MDLMNG_CHAR 219 /* derived name: the end of the characters in MdlMng */

/* An attack at a place, not at a part of a model. */
#define DAMAGE_NOPARTS 255 /* derived name */

static DAMAGEMNG DamageMng[DAMAGE_MAX];
static unsigned int DamageNum;

static void GetDmgMasterPrm(struct _mdlmng *lpMdlMng, short SfxId, DAMAGEPARAM *lpDmgPrm);
static int CheckFinishAttack(struct _mdlmng *lpMaster, DAMAGEPARAM *lpDmgPrm);

void InitDamageMng(void)
{
    memset(DamageMng, 0, sizeof(DamageMng));
    DamageNum = 0;
}

void SetDamageMng(struct _mdlmng *lpMaster, unsigned char ObjId, float (*lpHitPos)[4],
                  float HitSize, unsigned char TeamNo, void *lpData, void (*lpFunc)(), short DataId,
                  unsigned char AttackNo)
{
    DAMAGEMNG *lpDamage;

    if (DamageNum >= DAMAGE_MAX) {
        return;
    }
    if (GameSt.GameMode) {
        return;
    }

    lpDamage = &DamageMng[DamageNum];

    lpDamage->lpMaster = lpMaster;
    if (ObjId != DAMAGE_NOPARTS) {
        sceVu0ApplyMatrix(lpDamage->Pos, lpMaster->lpObjMat[ObjId], *lpHitPos);
    } else {
        sceVu0CopyVector(lpDamage->Pos, *lpHitPos);
    }
    lpDamage->Size = HitSize;
    lpDamage->TeamNo = TeamNo;
    lpDamage->AttackNo = AttackNo;
    lpDamage->DataId = DataId;
    lpDamage->lpData = lpData;
    lpDamage->lpFunc = lpFunc;

    DamageNum++;
}

/* Never emitted: expanded in DamageProc.  Derived name. */
static int CheckCylinderHit(float *Pos0, float Size0, float *Pos1, float Size1, float High1)
{
    float x = Pos1[0] - Pos0[0];
    float y = Pos1[1] - Pos0[1];
    float z = Pos1[2] - Pos0[2];
    float r = Size1 + Size0;

    if (y > High1 + Size0 || y < -Size0) {
        return 0;
    }
    if (x * x + z * z > r * r) {
        return 0;
    }
    return 1;
}

void DamageProc(void)
{
    DAMAGEMNG *lpDamage;
    struct _mdlmng *lpTarget;
    DAMAGEPARAM DmgPrm;

    for (lpDamage = DamageMng; lpDamage != &DamageMng[DamageNum]; lpDamage++) {
        for (lpTarget = &MdlMng[MDLMNG_MY]; lpTarget != &MdlMng[MDLMNG_ENE]; lpTarget++) {
            if (!CheckMyDamage(lpTarget, lpDamage->lpMaster)) {
                continue;
            }
            if (lpDamage->lpMaster && lpDamage->lpMaster == lpTarget) {
                continue;
            }
            if (lpTarget->TeamNo == lpDamage->TeamNo) {
                continue;
            }
            if (!CheckCylinderHit(lpDamage->Pos, lpDamage->Size, lpTarget->Pos, lpTarget->HitSize,
                                  lpTarget->HitHigh)) {
                continue;
            }

            if (GetCamCtrlMode() == 2) {
                if (!StopPeepCamera()) {
                    continue;
                }
            }

            memset(&DmgPrm, 0, sizeof(DmgPrm));
            DmgPrm.lpTarget = lpTarget;
            sceVu0CopyVector(DmgPrm.DmgPos, lpDamage->Pos);
            DmgPrm.TeamNo = lpDamage->TeamNo;
            DmgPrm.AttackNo = lpDamage->AttackNo;
            GetDmgMasterPrm(lpDamage->lpMaster, lpDamage->DataId, &DmgPrm);

            if (CheckP030Counter(&DmgPrm, lpDamage->lpMaster)) {
                continue;
            }
            SetMyDamageProc(&DmgPrm);

            if (lpDamage->lpFunc) {
                lpDamage->lpFunc(lpDamage->lpData, lpTarget);
            }
        }

        for (lpTarget = &MdlMng[MDLMNG_ENE]; lpTarget != &MdlMng[MDLMNG_CHAR]; lpTarget++) {
            if (!CheckEneDamage(lpTarget)) {
                continue;
            }
            if (lpDamage->lpMaster && lpDamage->lpMaster == lpTarget) {
                continue;
            }
            if (lpTarget->TeamNo == lpDamage->TeamNo) {
                continue;
            }
            if (!CheckCylinderHit(lpDamage->Pos, lpDamage->Size, lpTarget->Pos, lpTarget->HitSize,
                                  lpTarget->HitHigh)) {
                continue;
            }

            memset(&DmgPrm, 0, sizeof(DmgPrm));
            DmgPrm.lpTarget = lpTarget;
            sceVu0CopyVector(DmgPrm.DmgPos, lpDamage->Pos);
            DmgPrm.TeamNo = lpDamage->TeamNo;
            DmgPrm.AttackNo = lpDamage->AttackNo;
            GetDmgMasterPrm(lpDamage->lpMaster, lpDamage->DataId, &DmgPrm);

            if (!CheckFinishAttack(lpDamage->lpMaster, &DmgPrm)) {
                continue;
            }
            SetEneDamageProc(&DmgPrm);

            if (lpDamage->lpFunc) {
                lpDamage->lpFunc(lpDamage->lpData, lpTarget);
            }
        }
    }

    DamageNum = 0;
}

static void GetDmgMasterPrm(struct _mdlmng *lpMdlMng, short SfxId, DAMAGEPARAM *lpDmgPrm)
{
    ENEPARAM *lpPrm = NULL;
    float PowerScl = 1.0f;
    ENECTRL *lpMasterCtrl;
    struct _animCtrl *lpAnimCtrl;

    if (lpMdlMng && lpMdlMng->lpMdlData->lpPrm) {
        switch (lpMdlMng->lpMdlData->MdlType) {
        case 1:
        case 2:
        case 0:
            lpPrm = lpMdlMng->lpMdlData->lpPrm;
            break;
        }
    } else if (lpMdlMng == NULL && SfxId >= 0) {
        lpPrm = GetEneParam(SfxId, lpDmgPrm->TeamNo);
    }

    if (lpPrm) {
        lpDmgPrm->lpMasterPrm = lpPrm;

        if (lpMdlMng) {
            lpMasterCtrl = lpMdlMng->lpCtrlSt;
            if (lpPrm->Attack[lpDmgPrm->AttackNo].pauseAt) {
                lpAnimCtrl = lpMdlMng->lpAnimCtrl;
                lpDmgPrm->PauseTime = (unsigned int)(lpAnimCtrl->EndFrame - lpAnimCtrl->NumFrame);
            }
            switch (lpMdlMng->lpMdlData->MdlType) {
            case 1:
            case 2:
                PowerScl = lpMasterCtrl->PowerScl;
                break;
            }
        }
        lpDmgPrm->PowerScl = PowerScl;
    }
}

static int CheckFinishAttack(struct _mdlmng *lpMaster, DAMAGEPARAM *lpDmgPrm)
{
    ENECTRL *lpCtrl = lpDmgPrm->lpTarget->lpCtrlSt;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];

    if (lpCtrl->func.actID != ENEACT_REBIRTH) {
        return 1;
    }
    if (!lpAttack->finish) {
        return 0;
    }

    /* Of the player's attacks only the finishing one counts. */
    if (lpMaster && lpMaster->lpMdlData->MdlType == 0) {
        if (CheckAnimParam(lpMaster, 53)) {
            if (lpMaster->IndexAnim != 53) {
                return 0;
            }
        }
    }
    if (!CheckEneFlick(lpDmgPrm->lpTarget)) {
        return 0;
    }

    lpCtrl->Rebirth = 0;
    lpDmgPrm->bFinish = 1;
    return 1;
}
