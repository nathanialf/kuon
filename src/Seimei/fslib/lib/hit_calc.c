#include "hit_calc.h"

float InnerProduct(float *fv1, float *fv2)
{
    return fv1[0] * fv2[0] + fv1[1] * fv2[1] + fv1[2] * fv2[2];
}

void SubVector(float *ans, float *fv1, float *fv2)
{
    ans[0] = fv1[0] - fv2[0];
    ans[1] = fv1[1] - fv2[1];
    ans[2] = fv1[2] - fv2[2];
}

void OuterProduct(float *ans, float *fv1, float *fv2)
{
    ans[0] = fv1[1] * fv2[2] - fv1[2] * fv2[1];
    ans[1] = fv1[2] * fv2[0] - fv1[0] * fv2[2];
    ans[2] = fv1[0] * fv2[1] - fv1[1] * fv2[0];
}
