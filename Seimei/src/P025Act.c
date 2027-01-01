#include "sce/stdlib.h"
#include "P025Act.h"

static int GetP025DamageAnim(void *);
static int CalcP025Damage(void *);
static void SetP025Stay(struct _mdlmng *, ENECTRL *, unsigned short);
static void SetP025Walk(struct _mdlmng *, ENECTRL *, unsigned short);
static void SetP025Dead(struct _mdlmng *, ENECTRL *, unsigned short);




























void P025ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.GetDmgAnimFunc = GetP025DamageAnim;
    lpCtrl->func.CalcDmgFunc = CalcP025Damage;


    lpCtrl->func.SetActFunc[ENEACT_STAY] = (void *)SetP025Stay;
    lpCtrl->func.SetActFunc[ENEACT_WALK] = (void *)SetP025Walk;
    lpCtrl->func.SetActFunc[ENEACT_DEAD] = (void *)SetP025Dead;
}






static void SetP025Stay(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;

    lpCtrl->func.actID = ENEACT_STAY;
    if (lpCtrl->bWeak) animID = 91;
    else if (animID == 14 && !CheckAnimParam(lpEne, animID))
        animID = 0;

    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->stayTimer = 0;
}






static void SetP025Walk(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;

    lpCtrl->func.actID = ENEACT_WALK;
    if (lpCtrl->bWeak) animID = 91;
    else if (animID == 5 && !CheckAnimParam(lpEne, animID))
        animID = 10;

    ChangeAnimParam(lpEne, animID, 0.0f);
    lpCtrl->walkTimer = 0;
}

static void SetP025Dead(struct _mdlmng *lpEne, ENECTRL *lpCtrl, unsigned short AnimIndex)
{
    unsigned short animID = AnimIndex;






    if (lpCtrl->bWeak) animID = 92;
    lpCtrl->func.actID = ENEACT_DEAD;
    ChangeAnimParam(lpEne, animID, 0.0f);
}






static int CalcP025Damage(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;


    struct _mdlmng *lpEne = lpDmgPrm->lpTarget; ENECTRL *lpEneCtrl = lpEne->lpCtrlSt;
    float Power;
    float Rate; /* derived name */
    Power =
        ((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo].power * lpDmgPrm->PowerScl;

    Rate = rand() % 10 < 5 ? (rand() % 30) / 100.0f : -((rand() % 30) / 100.0f);
    Power *= 1.0f + Rate;


    if (lpEne->Hp - (int)Power <= 10) {
        Power = lpEne->Hp - 10.0f;
        lpEneCtrl->bWeak = 1;

        lpEne->NoSearched = -1;

        lpEneCtrl->noDamage = 65535;

        lpEne->HitOff = 1;

        SFX_Create_OnAng_Attach(48, VW, V0, lpEne, 0, 0, 0);
    }

    return Power;
}






static int GetP025DamageAnim(void *lpDamageParam)
{
    DAMAGEPARAM *lpDmgPrm = lpDamageParam;

    ENEATTACKPARAM *lpAttack = &((ENEPARAM *)lpDmgPrm->lpMasterPrm)->Attack[lpDmgPrm->AttackNo];
    float Ang;
    int animID;
    Ang = Math_VectorToAngle(lpDmgPrm->lpTarget->Pos[0] - lpDmgPrm->DmgPos[0], lpDmgPrm->lpTarget->Pos[2] - lpDmgPrm->DmgPos[2]);
    Ang = NORMALIZE_ANGLE(Ang - lpDmgPrm->lpTarget->Ang[1]);




    if (!((ENECTRL *)lpDmgPrm->lpTarget->lpCtrlSt)->bWeak) {
        if (lpAttack->blowAt) {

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

            animID = 90;
        }
        else {
            animID = 92;
        }
    }

    if (CheckAnimParam(lpDmgPrm->lpTarget, (unsigned short)animID)) return animID;
    return lpDmgPrm->lpTarget->Hp > 0 ? 22 : 40;



}
