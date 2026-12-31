#include "unknown.h"

float CheckHitMapLineGetNormal(Vector4 *start, Vector4 *direction, Unknown0015cc90Hit *hit)
{
    float distance;

    memset(hit, 0, sizeof(*hit));
    D_008fc8b0.result = hit;
    D_008fc8b0.active = 1;
    distance = CheckHitMapLine(start, direction);
    D_008fc8b0.active = 0;
    return distance;
}
