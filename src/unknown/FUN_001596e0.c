#include "unknown.h"

int GetHitLinePolygon(Vector4 *start, Vector4 *end, Vector4 *corner, Vector4 *edge0, Vector4 *edge1,
                      float *t)
{
    if (GetHitRateLinePolygon(start, end, corner, edge0, edge1, t)) {
        if (*t < 0.0f || *t > 1.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}
