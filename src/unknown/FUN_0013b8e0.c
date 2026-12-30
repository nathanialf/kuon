#include "unknown.h"

float FUN_0013b8e0(Vector4 *a, Vector4 *b)
{
    float x = b->x - a->x;
    float z = b->z - a->z;

    return sqrtf(x * x + z * z);
}
