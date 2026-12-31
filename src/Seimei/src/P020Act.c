#include "sce/math.h"
#include "P020Act.h"

static void P020ActAppear(struct _mdlmng *, ENECTRL *);
static void P020SearchTarget(struct _mdlmng *, ENECTRL *, int);

void P020ActInit(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    lpCtrl->func.ActFunc[ENEACT_APPEAR] = P020ActAppear;

    lpCtrl->AppearTypeAlpha = 1;
}

static void P020ActAppear(struct _mdlmng *lpEne, ENECTRL *lpCtrl)
{
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    if (lpCtrl->stayTimer == 0) {
        lpEne->Alpha = 1.0f;

        P020SearchTarget(lpEne, lpCtrl, 0);

        if (lpEne->Target.lpMdl) {
            ((ENECTRL *)lpEne->Target.lpMdl->lpCtrlSt)->captureLock = 60;

            SFX_Create_OnAng(432, lpEne->Target.lpMdl->Pos, V0);
        } else {
            sceVu0FVECTOR SfxPos;
            struct SFX_ADD_CREATE_DATA_ add_data;

            P020SearchTarget(lpEne, lpCtrl, 1);
            if (lpEne->Target.lpMdl) {
                sceVu0CopyVector(SfxPos, lpEne->Target.lpMdl->Pos);
            } else {
                SfxPos[0] = lpEne->Pos[0] - sinf(lpEne->Ang[1]);
                SfxPos[2] = lpEne->Pos[2] - cosf(lpEne->Ang[1]);
                SfxPos[1] = lpEne->Pos[1];
                SfxPos[3] = 1.0f;
            }
            lpEne->Target.lpMdl = NULL;

            add_data.pCreater = lpEne;
            SFX_Create_OnDir_Dmg2(440, SfxPos, V0, lpEnePrm->no, lpEne->AttackNo, &add_data);
        }
    } else if (lpCtrl->stayTimer == 60) {
        EneDeadProc(lpEne, lpCtrl);
        return;
    }
    lpCtrl->stayTimer++;
}

static void P020SearchTarget(struct _mdlmng *lpEne, ENECTRL *lpCtrl, int bFailed)
{
    struct _mdlmng *lpTarget;
    ENECTRL *lpTargetCtrl;
    float xx, zz, angY, dist, distMax;
    float searchMax, searchAng, HitHigh;
    ENEPARAM *lpEnePrm = lpEne->lpMdlData->lpPrm;

    searchMax = lpEnePrm->searchArea[1] / 100.0f;
    searchAng = lpEnePrm->searchAng / 10.0f;
    distMax = 100000.0f;

    lpEne->Target.lpMdl = NULL;

    for (lpTarget = &MdlMng[161]; lpTarget != &MdlMng[219]; lpTarget++) {
        if (!lpTarget->bUse) {
            continue;
        }
        if (lpTarget->TeamNo == lpEne->TeamNo) {
            continue;
        }
        lpTargetCtrl = lpTarget->lpCtrlSt;
        if (lpTargetCtrl->captureLock) {
            continue;
        }
        if (!bFailed) {
            if (lpTargetCtrl->func.actID != ENEACT_REBIRTH) {
                continue;
            }
            if (lpTarget->IndexAnim == 31 || lpTarget->IndexAnim == 33 ||
                lpTarget->IndexAnim == 35) {
                continue;
            }
        }

        xx = lpTarget->Pos[0] - lpEne->Pos[0];
        zz = lpTarget->Pos[2] - lpEne->Pos[2];

        angY = Math_VectorToAngle(-xx, -zz);
        dist = sqrtf(xx * xx + zz * zz) - lpTarget->HitSize;

        if (dist <= searchMax) {
            if (dist <= distMax) {
                if (ABS(Math_GetAngleDist(lpEne->Ang[1], angY)) <= DEG2RAD(searchAng)) {
                    HitHigh = lpEne->HitHigh * 0.8f;

                    if (lpEne->MapHitOff || CheckHitObstructMdl(lpEne, lpTarget, HitHigh) >= 1.0f) {
                        lpEne->Target.lpMdl = lpTarget;
                        lpEne->Target.angY = angY;
                        lpEne->Target.distXZ = dist;
                        distMax = dist;
                    }
                }
            }
        }
    }
}
