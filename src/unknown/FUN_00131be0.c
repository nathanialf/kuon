#include "unknown.h"

void FUN_00131be0(Vector4 *out, Vector4 *a, Vector4 *b, float t)
{
    out->x = a->x + t * (b->x - a->x);
    out->y = a->y + t * (b->y - a->y);
    out->z = a->z + t * (b->z - a->z);
    out->w = 1.0f;
}
