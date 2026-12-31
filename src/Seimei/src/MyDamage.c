#include "MyDamage.h"
#include "Ene.h"
#include "Fade.h"
#include "KuonMsg.h"
#include "MathUtil.h"
#include "My.h"
#include "MyAct.h"
#include "Param.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"

#define PI 3.14159265f                 /* derived name */
#define RADIAN(deg) ((deg) * 0.01745f) /* derived name */

/* Derived name. */
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Brings an angle back into -PI to PI.  Derived name. */
#define NORM_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

static int GetMyDamageAnim(void *lpDamageParam);

int CheckMyDamage(struct _mdlmng *lpMy, struct _mdlmng *lpEne)
{
    MY_CTRL *lpMyCtrl;

    if (!lpMy->bUse)
        return 0;
    if (lpMy->Hp <= 0)
        return 0;
    if (lpMy->DmgCnt)
        return 0;

    lpMyCtrl = lpMy->lpCtrlSt;
    if (lpMyCtrl->bClinged) {
        if (!lpEne)
            return 0;
        if (lpEne->lpMdlData->MdlType != 1)
            return 0;

        if (((ENECTRL *)lpEne->lpCtrlSt)->lpCling != lpMy)
            return 0;
    }
    if (lpMyCtrl->bControlOff)
        return 0;

    switch (lpMyCtrl->func.actID) {
    case 6:
    case 8:
    case 9:
    case 10:
    case 12:
        return 0;
    }

    switch (lpMy->IndexAnim) {
    case 40:
        return 0;
    }

    if (CheckNowFade(6))
        return 0;

    if (KnMsgMng_CheckMsgNone())
        return 1;
    return 0;
}

void SetMyDamageProc(void *lpDamageParam)
{
    DAMAGE_PARAM *lpDmgPrm = lpDamageParam;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    struct _mdlmng *lpMy = lpDmgPrm->lpTarget;
    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;
    ENEPARAM *lpMyPrm = lpMy->lpMdlData->lpPrm;
    int AnimID;

    SetHeartRate(lpMy, lpAttack->power * lpDmgPrm->PowerScl, 0);

    if (lpAttack->fire)
        SFX_BurnModel(lpMy);

    AnimID = GetMyDamageAnim(lpDmgPrm);
    if (lpMy->Hp > 0) {
        switch (lpMy->IndexAnim) {
        case 72:
        case 102:
        case 78:
        case 108:
        case 122:
            break;
        default:
            SetMyDamage(lpMy, lpMyCtrl, AnimID);
            break;
        }
    } else {
        SetMyDead(lpMy, lpMyCtrl, AnimID);
    }

    lpMy->DmgCnt =
        (lpMyPrm->no_damage_time == 0 ? 60 : lpMyPrm->no_damage_time) - lpAttack->disnodamage;
    if (lpMy->DmgCnt < 0)
        lpMy->DmgCnt = 0;
}

static int GetMyDamageAnim(void *lpDamageParam)
{
    DAMAGE_PARAM *lpDmgPrm = lpDamageParam;
    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    struct _mdlmng *lpMy = lpDmgPrm->lpTarget;
    float Ang;

    Ang =
        Math_VectorToAngle(lpMy->Pos[0] - lpDmgPrm->DmgPos[0], lpMy->Pos[2] - lpDmgPrm->DmgPos[2]) -
        lpMy->Ang[1];
    Ang = NORM_ANGLE(Ang);

    switch (lpMy->IndexAnim) {
    case 70:
    case 71:
    case 72:
    case 100:
    case 101:
    case 102:
    case 122:
        return lpMy->IndexAnim;
    case 76:
    case 77:
    case 78:
    case 106:
    case 107:
    case 108:
        return lpMy->IndexAnim;
    }

    if (!lpAttack->blowAt) {
        if (lpMy->Hp > 0) {
            if (ABS(Ang) < RADIAN(45.0f))
                return 15;
            if (ABS(Ang) > RADIAN(135.0f))
                return 16;

            if (Ang < 0.0f)
                return 21;
            if (Ang > 0.0f)
                return 20;
        } else {
            if (ABS(Ang) < RADIAN(90.0f))
                return 30;
            return 31;
        }
    }

    return -1;
}

int CheckP030Counter(void *lpDamageParam, struct _mdlmng *lpMaster)
{
    DAMAGE_PARAM *lpDmgPrm = lpDamageParam;
    struct _mdlmng *lpMy = lpDmgPrm->lpTarget;
    MY_CTRL *lpMyCtrl = lpMy->lpCtrlSt;
    ENECTRL *lpP030Ctrl;
    DAMAGE_PARAM P030DmgPrm;
    float Ang;
    float DmgPos[4];

    if (!lpMyCtrl->lpP030)
        return 0;
    if (!lpMyCtrl->lpP030->bUse) {
        lpMyCtrl->lpP030 = NULL;
        return 0;
    }

    lpP030Ctrl = lpMyCtrl->lpP030->lpCtrlSt;
    if (lpP030Ctrl->func.actID == ENEACT_DAMAGE || lpP030Ctrl->func.actID == ENEACT_DEAD)
        return 1;

    memset(&P030DmgPrm, 0, sizeof(P030DmgPrm));
    P030DmgPrm.lpTarget = lpMyCtrl->lpP030;
    P030DmgPrm.lpMasterPrm = lpDmgPrm->lpMasterPrm;
    P030DmgPrm.PowerScl = lpP030Ctrl->PowerScl;
    SetEneDamageProc(&P030DmgPrm);

    if (lpMaster)
        sceVu0CopyVector(DmgPos, lpMaster->Pos);
    else
        sceVu0CopyVector(DmgPos, lpDmgPrm->DmgPos);

    Ang = Math_VectorToAngle(-(DmgPos[0] - lpMy->Pos[0]), -(DmgPos[2] - lpMy->Pos[2]));
    lpMyCtrl->lpP030->Ang[1] = NORM_ANGLE(Ang);

    return 1;
}
