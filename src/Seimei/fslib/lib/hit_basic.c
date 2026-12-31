#include "sce/libvu0.h"
#include "sce/math.h"
#include "hit_basic.h"
#include "hit_calc.h"

int GetHitRateLinePolygon(float *LP, float *LV, float *P1, float *V12, float *V13, float *pT)
{
    float w, u, v;
    sceVu0FVECTOR E, S, T;

    SubVector(E, LP, P1);
    OuterProduct(S, LV, V13);
    OuterProduct(T, E, V12);

    w = InnerProduct(S, V12);

    if (fabsf(w) < 0.0001f)
        return 0;

    w = 1.0f / w;

    u = w * InnerProduct(S, E);
    v = w * InnerProduct(T, LV);

    if (u < 0.0f || v < 0.0f || u + v > 1.0f)
        return 0;

    *pT = w * InnerProduct(T, V13);

    return 1;
}
