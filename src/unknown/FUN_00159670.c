#include "unknown.h"

void SubVector(Vector4 *out, Vector4 *a, Vector4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}
