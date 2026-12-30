#include "unknown.h"

float FUN_0013b920(Vector4 *a, Vector4 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}
