#include "unknown.h"

float Math_GetDist2(Vector4 *a, Vector4 *b)
{
    float x = b->x - a->x;
    float y = b->y - a->y;
    float z = b->z - a->z;

    return x * x + y * y + z * z;
}
