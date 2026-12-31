#include "hit_info.h"
#include "hit_basic.h"
#include "sce/libvu0.h"

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps an
 * array of four floats that no function left owns; 437 lines are free here. The name and the use of
 * the array are derived.
 */
void GetHitPoint(float *P) /* derived name */
{
    float V[4];

    sceVu0CopyVector(V, P);
}

int GetHitLinePolygon(float *LP, float *LV, float *P1, float *V12, float *V13, float *pT)
{
    if (GetHitRateLinePolygon(LP, LV, P1, V12, V13, pT)) {
        if (*pT < 0.0f || *pT > 1.0f)
            return 0;

        return 1;
    }

    return 0;
}
