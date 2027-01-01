#include "P004Act.h"

static int GetP004DamageAnim(void *);
static void SetP004Stay(struct _mdlmng *, ENECTRL *, unsigned short);
static void SetP004Walk(struct _mdlmng *, ENECTRL *, unsigned short);
































void P004ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.GetDmgAnimFunc = GetP004DamageAnim;


    lpCtrl->func.SetActFunc[ENEACT_STAY] = (void *)SetP004Stay;
    lpCtrl->func.SetActFunc[ENEACT_WALK] = (void *)SetP004Walk;
}






static void SetP004Stay(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;


    if (lpCtrl->bWeak) {
        switch (animID) {
        case 0:
        case 2:
        case 14:
        case 1:
            animID = 90;
            break;
        case 3:
            animID = 91;
            break;
        }
    }
    lpCtrl->func.actID = ENEACT_STAY;
    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->stayTimer = 0;
}






static void SetP004Walk(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;


    if (lpCtrl->bWeak) {
        switch (animID) {
        case 10:
        case 11:
        case 5:
            animID = 92;
            break;
        case 19:
            animID = 29;
            break;
        case 18:
            animID = 28;
            break;
        }
    }
    lpCtrl->func.actID = ENEACT_WALK;
    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->walkTimer = 0;
}






static int GetP004DamageAnim(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;

    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo]; float Ang;
    ENECTRL *lpEneCtrl;
    int animID;
    Ang = Math_VectorToAngle(lpDmgPrm->lpTarget->Pos[0] - lpDmgPrm->DmgPos[0], lpDmgPrm->lpTarget->Pos[2] - lpDmgPrm->DmgPos[2]);
    Ang = NORMALIZE_ANGLE(Ang - lpDmgPrm->lpTarget->Ang[1]);
    lpEneCtrl = lpDmgPrm->lpTarget->lpCtrlSt;



    if (!lpEneCtrl->bWeak) {

        if (lpDmgPrm->lpTarget->Hp < lpEneCtrl->MaxHp / 2) {
            lpEneCtrl->bWeak = 1;
            animID = 93;
        }
        else if (lpAttack->blowAt) {

            if (ABS(Ang) < DEG2RAD(90)) {
                animID = 30;
            }
            else {
                animID = 32;
            }
        }

        else {
            if (lpDmgPrm->lpTarget->Hp > 0) {
                if (ABS(Ang) < DEG2RAD(45)) {
                    animID = 22;
                }
                else if (ABS(Ang) > DEG2RAD(135)) {
                    animID = 23;
                }
                else if (Ang < 0.0f) {
                    animID = 21;
                }
                else if (Ang > 0.0f) {
                    animID = 20;
                }
            }
            else {
                if (ABS(Ang) < DEG2RAD(90)) {
                    animID = 40;
                }
                else {
                    animID = 41;
                }
            }
        }
    }

    else {
        if (lpDmgPrm->lpTarget->Hp > 0) {
            animID = 94;
        }
        else {
            animID = 95;
        }
    }

    if (CheckAnimParam(lpDmgPrm->lpTarget, (unsigned short)animID)) { return animID; }
    if (lpDmgPrm->lpTarget->Hp > 0) { return 22; }
    else {
        return 40;
    }
}
