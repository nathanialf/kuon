#include "hit_info.h"
#include "hit_basic.h"

int GetHitLinePolygon(float *LP, float *LV, float *P1, float *V12, float *V13, float *pT)
{
    if (GetHitRateLinePolygon(LP, LV, P1, V12, V13, pT)) {
        if (*pT < 0.0f || *pT > 1.0f)
            return 0;

        return 1;
    }

    return 0;
}
