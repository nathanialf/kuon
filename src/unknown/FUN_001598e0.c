#include "unknown.h"

float CheckHitObstructLine(Unknown006a1450 *obj, float height, float distance)
{
    Vector4 direction;
    Vector4 start;
    Unknown0015cc90Hit hit;
    float result;

    sceVu0CopyVector(&start, &obj->position);
    start.y -= height;
    direction.x = -distance * sinf(obj->rotation.y);
    direction.z = -distance * cosf(obj->rotation.y);
    direction.w = 0.0f;
    direction.y = 0.0f;
    result = CheckHitMapLineGetNormal(&start, &direction, &hit);
    if (hit.attribute & 0x200000 || hit.attribute & 0x400000) {
        result = 1.0f;
    }
    if (hit.attribute & 1) {
        result = 1.0f;
    }
    return result;
}
