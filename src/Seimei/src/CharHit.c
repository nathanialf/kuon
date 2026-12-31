#include "CharHit.h"
#include "sce/libvu0.h"
#include "sce/math.h"

unsigned int CheckHitChar(struct _mdlmng *lpChar)
{
    struct _mdlmng *lpTarget;
    float xx, yy, zz, ww, ll;

    if (lpChar->HitOff) {
        return 0;
    }
    if (lpChar->CharHitOutOff) {
        return 0;
    }

    for (lpTarget = &MdlMng[160]; lpTarget != &MdlMng[219]; lpTarget++) {
        if (lpTarget->bUse && lpTarget != lpChar) {
            if (lpTarget->HitOff) {
                continue;
            }

            xx = lpTarget->Pos[0] - lpChar->Pos[0];
            yy = lpTarget->Pos[1] - lpChar->Pos[1];
            zz = lpTarget->Pos[2] - lpChar->Pos[2];
            ww = lpTarget->HitSize + lpChar->HitSize;
            ll = xx * xx + zz * zz;

            if (yy >= -lpTarget->HitHigh && yy <= lpChar->HitHigh) {
                if (ll <= ww * ww) {
                    if (ll > 0.0001f) {
                        ll = sqrtf(ll);
                        if (ww - ll > 0.1f) {
                            lpChar->Pos[0] -= 0.1f * (xx / ll);
                            lpChar->Pos[2] -= 0.1f * (zz / ll);
                        } else {
                            lpChar->Pos[0] = lpTarget->Pos[0] - ww * (xx / ll);
                            lpChar->Pos[2] = lpTarget->Pos[2] - ww * (zz / ll);
                        }
                    } else {
                        lpChar->Pos[0] = 0.1f + lpTarget->Pos[0];
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

unsigned int CheckHitTargetMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, int HitOffEnable)
{
    float xx, yy, zz, ww, ll;

    if (HitOffEnable) {
        if (lpChar->HitOff) {
            return 0;
        }
        if (lpTarget->HitOff) {
            return 0;
        }
    }

    xx = lpTarget->Pos[0] - lpChar->Pos[0];
    yy = lpTarget->Pos[1] - lpChar->Pos[1];
    zz = lpTarget->Pos[2] - lpChar->Pos[2];
    ww = lpTarget->HitSize + lpChar->HitSize;
    ll = xx * xx + zz * zz;

    if (yy < -lpTarget->HitHigh || yy > lpChar->HitHigh) {
        return 0;
    }

    return !(ll > ww * ww);
}

float CheckHitObstructLine(struct _mdlmng *lpChar, float High, float Length)
{
    sceVu0FVECTOR Vec, Pos0;
    HIT_RESULT HitResult;
    float Rate;

    sceVu0CopyVector(Pos0, lpChar->Pos);
    Pos0[1] -= High;

    Vec[0] = -Length * sinf(lpChar->Ang[1]);
    Vec[2] = -Length * cosf(lpChar->Ang[1]);
    Vec[1] = Vec[3] = 0.0f;

    Rate = CheckHitMapLineGetNormal(&Pos0, &Vec, &HitResult);

    if ((HitResult.Hit & 0x200000) || (HitResult.Hit & 0x400000)) {
        Rate = 1.0f;
    }
    if (HitResult.Hit & 1) {
        Rate = 1.0f;
    }
    return Rate;
}

float CheckHitObstructMdl(struct _mdlmng *lpChar, struct _mdlmng *lpTarget, float High)
{
    sceVu0FVECTOR Vec, Pos0, Pos1;
    HIT_RESULT HitResult;
    float Rate;

    sceVu0CopyVector(Pos0, lpChar->Pos);
    Pos0[1] -= High;
    sceVu0CopyVector(Pos1, lpTarget->Pos);
    Pos1[1] -= High;
    sceVu0SubVector(Vec, Pos1, Pos0);

    Rate = CheckHitMapLineGetNormal(&Pos0, &Vec, &HitResult);

    if ((HitResult.Hit & 0x200000) || (HitResult.Hit & 0x400000)) {
        Rate = 1.0f;
    }
    if (HitResult.Hit & 1) {
        Rate = 1.0f;
    }
    return Rate;
}
