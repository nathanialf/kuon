#include "unknown.h"

float Math_GetDistXZ(Vector4 *a, Vector4 *b)
{
    float x = b->x - a->x;
    float z = b->z - a->z;

    return sqrtf(x * x + z * z);
}
