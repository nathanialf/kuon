#include "Anim.h"
#include "CharHit.h"
#include "Ene.h"
#include "Event.h"
#include "Main.h"
#include "MathUtil.h"
#include "MovePath.h"
#include "Param.h"
#include "sce/stdlib.h"

/* How far apart two that stand together keep. */
#define STAY_DIST(lpA, lpB) ((lpA)->HitSize + (lpB)->HitSize + 0.3f) /* derived name */

static void EneThkNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl);
static void EneThkGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl);

void EneThkInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    unsigned int i;




















    for (i = 0; i < 32; i++) { lpCtrl->func.ThkFunc[i] = EneThkNone; }

    lpCtrl->func.ThkFunc[ENEACT_APPEAR] = EneThkAppear;
    lpCtrl->func.ThkFunc[ENEACT_FREE] = EneThkFree;
    lpCtrl->func.ThkFunc[ENEACT_STAY] = EneThkStay;
    lpCtrl->func.ThkFunc[ENEACT_WALK] = EneThkWalk;
    lpCtrl->func.ThkFunc[ENEACT_ATTACK] = EneThkAttack;
    lpCtrl->func.ThkFunc[ENEACT_DAMAGE] = EneThkDamage;
    lpCtrl->func.ThkFunc[ENEACT_DEAD] = EneThkDead;
    lpCtrl->func.ThkFunc[ENEACT_REBIRTH] = EneThkRebirth;
    lpCtrl->func.ThkFunc[ENEACT_GUARD] = EneThkGuard;
}







void EneThkPlay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ThkFunc[lpCtrl->func.actID](lpEne, lpCtrl);
}










static void EneThkNone(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}










static void EneThkAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}










static void EneThkFree(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}






static void EneThkStay(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckEneAttackState(lpEne, lpCtrl)) {
        CheckEneStayState(lpEne, lpCtrl);

        lpCtrl->stayTimer++; }
}






static void EneThkWalk(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!CheckEneAttackState(lpEne, lpCtrl)) {
        CheckEneWalkState(lpEne, lpCtrl);

        lpCtrl->walkTimer++; }
}










static void EneThkAttack(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}










static void EneThkDamage(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}










static void EneThkDead(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}






static void EneThkRebirth(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    struct _mdlmng *lpMy = &MdlMng[MDLMNG_MY];

    switch (lpEne->IndexAnim) {
    case 31:
    case 33:
    case 35:
    case 36:
        break;
    case 45:
        if (lpCtrl->RebirthTimer) lpCtrl->RebirthTimer--;
        else if (Math_GetDistXZ(lpMy->Pos, lpEne->Pos) > lpEne->HitSize + lpMy->HitSize) {

            if (!lpCtrl->captureLock) {
                ChangeAnimParam(lpEne, 31, 0.0f);
                lpEne->HitOff = 0;
                lpEne->GravOff = 0;
                lpEne->MapHitOff = 0;
                break;
            }
        }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 60 == 0 && rand() % 10 < 3) {
            ChangeAnimParam(lpEne, lpEne->IndexAnim, 0.0f);
        }
        break;
    case 46:
        if (lpCtrl->RebirthTimer) lpCtrl->RebirthTimer--;
        else if (Math_GetDistXZ(lpMy->Pos, lpEne->Pos) > lpEne->HitSize + lpMy->HitSize) {

            if (!lpCtrl->captureLock) {
                ChangeAnimParam(lpEne, 33, 0.0f);
                lpEne->HitOff = 0;
                lpEne->GravOff = 0;
                lpEne->MapHitOff = 0;
                break;
            }
        }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 60 == 0 && rand() % 10 < 3) {
            ChangeAnimParam(lpEne, lpEne->IndexAnim, 0.0f);
        }
        break;
    case 48:
        if (lpCtrl->RebirthTimer) lpCtrl->RebirthTimer--;
        else if (Math_GetDistXZ(lpMy->Pos, lpEne->Pos) > lpEne->HitSize + lpMy->HitSize) {

            if (!lpCtrl->captureLock) {
                ChangeAnimParam(lpEne, 36, 0.0f);
                lpEne->HitOff = 0;
                lpEne->GravOff = 0;
                lpEne->MapHitOff = 0;
                break;
            }
        }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 60 == 0 && rand() % 10 < 3) {
            ChangeAnimParam(lpEne, lpEne->IndexAnim, 0.0f);
        }
        break;
    case 47:
        if (lpCtrl->RebirthTimer) lpCtrl->RebirthTimer--;
        else if (Math_GetDistXZ(lpMy->Pos, lpEne->Pos) > lpEne->HitSize + lpMy->HitSize) {

            if (!lpCtrl->captureLock) {
                ChangeAnimParam(lpEne, 35, 0.0f);
                lpEne->HitOff = 0;
                lpEne->GravOff = 0;
                lpEne->MapHitOff = 0;
                break;
            }
        }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 60 == 0 && rand() % 10 < 3) {
            ChangeAnimParam(lpEne, lpEne->IndexAnim, 0.0f);
        }
        break;
    case 40:
    case 30:
    case 42:
        if (lpCtrl->RebirthTimer) { lpCtrl->RebirthTimer--; }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 90 == 0) {
            ChangeAnimParam(lpEne, 45, 0.0f);
        }
        break;
    case 41:
    case 32:
    case 43:
        if (lpCtrl->RebirthTimer) { lpCtrl->RebirthTimer--; }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 90 == 0) {
            ChangeAnimParam(lpEne, 46, 0.0f);
        }
        break;
    case 65:
    case 105:
        if (lpCtrl->RebirthTimer) { lpCtrl->RebirthTimer--; }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 90 == 0) {
            ChangeAnimParam(lpEne, 48, 0.0f);
        }
        break;
    case 71:
    case 111:
        if (lpCtrl->RebirthTimer) { lpCtrl->RebirthTimer--; }

        if (CheckAnimEndFrame(lpAnimCtrl) && lpEne->timer % 90 == 0) {
            ChangeAnimParam(lpEne, 47, 0.0f);
        }


        break;
    }
}










static void EneThkGuard(struct _mdlmng *lpEne, ENECTRL *lpCtrl) {}






unsigned int CheckEneStayState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;

    if (lpEne->Target.lpMdl) {
        if (CheckEneRollState(lpEne, lpCtrl)) return 1;
        if (lpEne->Target.lpMdl->TeamNo != lpEne->TeamNo) {
            switch (lpEne->IndexAnim) {
            case 14:
            case 1:
                break;

            case 0:
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 1);
                return 1;
            case 2:
                if (!lpCtrl->attackOff) {

                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
                }

                else {
                    if (CheckAnimEndFrame(lpAnimCtrl)) {
                        SetEneAttackOff(lpEne, lpCtrl);
                    }
                }
                return 1;

            default:
                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                return 1;
            }
        }


        else {
            if (lpEne->Target.distXZ > STAY_DIST(lpEne, lpEne->Target.lpMdl) + 0.3f) {

                lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                return 1;
            }
            else if (CheckAnimParam(lpEne, 3) && CheckAnimEndFrame(lpAnimCtrl)) {

                if (rand() % 100 < 40) {
                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 3);
                }
            }
        }
    }
    else {
        if (UpdateMovePath(lpEne)) {
            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
            return 1;
        }
        else {
            if (lpEne->IndexAnim == 0) {

                if (lpCtrl->stayTimer > 120 && rand() % 100 < 5) {
                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                    return 1;
                }
            }
            else if (lpEne->IndexAnim == 2) {

                if (CheckAnimEndFrame(lpAnimCtrl)) {
                    lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 5);
                    return 1;
                }
            }
        }
    }
    return 0;
}






unsigned int CheckEneWalkState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl; float approachMax;
    float StayDist;
    int rnd;
    approachMax = ((ENEPARAM *)lpEne->lpMdlData->lpPrm)->searchArea[1] / 100.0f * 0.4f;

    if (lpEne->Target.lpMdl) {
        if (lpEne->Target.lpMdl->TeamNo != lpEne->TeamNo) {
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                switch (lpEne->IndexAnim) {
                case 10:
                case 11:
                case 17:
                case 80:
                case 81:
                case 18:
                case 19:
                case 28:
                case 29:
                    if (lpCtrl->attackOff && lpEne->IndexAnim != 17) {

                        SetEneAttackOff(lpEne, lpCtrl);
                    }
                    else if (0.0f < lpEne->Target.distXZ && lpEne->Target.distXZ < approachMax &&
                               lpCtrl->approachTimer < 300 && CheckAnimParam(lpEne, 17)) {

                        if (lpEne->IndexAnim != 17) {

                            lpCtrl->approachTimer = 0;
                            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 16);
                        }

                        else {
                            lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 17);
                        }
                    }

                    else {
                        lpCtrl->approachTimer = 0;
                        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 11);
                    }
                    return 1;
                }
            }
        }
        else {
            StayDist = STAY_DIST(lpEne, lpEne->Target.lpMdl);
            switch (lpEne->IndexAnim) {
            case 18:
            case 19:
            case 28:
            case 29:
                if (CheckAnimEndFrame(lpAnimCtrl)) {

                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
                }
                break;
            default:

                if (lpEne->Target.distXZ < StayDist) {
                    lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 0);
                    return 1;
                }
                break;
            }
        }
    }

    else {
        switch (lpEne->IndexAnim) {
        case 18:
        case 19:
        case 28:
        case 29:
        case 11:
        case 17:
        case 80:
        case 81:
            if (CheckAnimEndFrame(lpAnimCtrl)) {
                lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 14);
                return 1; }
            break;
        }


        if (!UpdateMovePath(lpEne)) {

            if (lpCtrl->walkTimer % 60 == 0) {
                rnd = rand() % 100;
                if (rnd < 10) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(180.0f));
                }
                else if (rnd < 20) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(180.0f));
                }
                else if (rnd < 50) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY + DEG2RAD(20.0f));
                }
                else if (rnd < 80) {
                    lpEne->Target.angY = NORMALIZE_ANGLE(lpEne->Target.angY - DEG2RAD(20.0f));
                }
            }
        }
    }
    return 0;
}






unsigned int CheckEneAttackState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int i;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;



    if (!CheckEneAttackEnable(lpEne, lpCtrl)) { return 0; }

    for (i = 0; i < 5; i++) {

        if (!EneSearchAttackRange(lpEne, lpCtrl, i))
            continue;
        if (lpEnePrm->Attack[i].clingAt) {
            if (!SetEneClingAndPush(lpEne, lpCtrl)) continue;
        }

        else {
            ChangeAnimParam(lpEne, (unsigned short)(i + 50), 0.0f);
        }
        lpEne->AttackNo = i;
        lpCtrl->func.actID = ENEACT_ATTACK;
        return 1;
    }

    return 0;
}






unsigned int CheckEneRollState(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{

    struct _animCtrl *lpAnimCtrl = lpEne->lpAnimCtrl;
    float ang;

    if (!lpEne->Target.lpMdl) { return 0; }

    switch (lpEne->IndexAnim) {
    case 18:
    case 19:
    case 28:
    case 29:
        return 0;
    }

    if (!CheckAnimParam(lpEne, 18)) { return 0; }

    ang = ABS(Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.angY));

    if (ang < DEG2RAD(90.0f)) { return 0; }

    if (ABS(Math_GetAngleDist(NORMALIZE_ANGLE(lpEne->Ang[1] + PI / 2.0f), lpEne->Target.angY)) < PI / 2.0f) {
        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 19);
    }
    else {
        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 18);
    }

    lpCtrl->rollAng = ang / lpAnimCtrl->MaxFrame;

    return 1;
}






unsigned int EneSearchAttackRange(struct _mdlmng *lpEne, ENECTRL *lpCtrl, int AttackNo)
{

    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;
    float searchMin = lpEnePrm->Attack[AttackNo].area[0] / 100.0f;
    float searchMax = lpEnePrm->Attack[AttackNo].area[1] / 100.0f;
    float searchAng = lpEnePrm->Attack[AttackNo].ang / 10.0f;
    int perFrame = lpEnePrm->Attack[AttackNo].perframe;
    float HitHigh;
    float HitDist;
    if (lpEnePrm->Attack[AttackNo].blastAt && GameSt.DizzyTest) { return 0; }

    if (lpEne->TeamNo == lpEne->Target.lpMdl->TeamNo) { return 0; }

    if (perFrame && lpEne->timer % perFrame) { return 0; }

    if (rand() % 100 > lpEnePrm->Attack[AttackNo].per) { return 0; }

    if (searchMin <= lpEne->Target.distXZ && lpEne->Target.distXZ < searchMax) {

        if (ABS(Math_GetAngleDist(lpEne->Ang[1], lpEne->Target.angY)) < DEG2RAD(searchAng)) {
            HitHigh = lpEne->HitHigh * 0.8f;
            HitDist = lpEne->Target.distXZ;

            if (!lpEne->MapHitOff && !lpEnePrm->throughSearch) {
                if (CheckHitObstructLine(lpEne, HitHigh, HitDist) < 1.0f) return 0;
            }

            return 1;
        }
    }
    return 0;
}






void SetEneAttackOff(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    int waitRnd = rand() % 100;

    if (waitRnd < 15 && CheckAnimParam(lpEne, 80) && lpEne->IndexAnim != 80) {


        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 80);
    }
    else if (waitRnd < 30 && CheckAnimParam(lpEne, 81) && lpEne->IndexAnim != 81) {


        lpCtrl->func.SetActFunc[ENEACT_WALK](lpEne, lpCtrl, 81);
    }

    else {
        lpCtrl->func.SetActFunc[ENEACT_STAY](lpEne, lpCtrl, 2);
    }
}







unsigned int CheckEneAttackEnable(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    if (!lpEne->Target.lpMdl || lpCtrl->attackOff) { return 0; }


    if (lpCtrl->lpP019) { return 0; }


    switch (lpEne->IndexAnim) {
    case 80:
    case 81:
        return 0;
    }
    return 1;
}
