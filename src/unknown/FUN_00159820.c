#include "unknown.h"

float FUN_00159820(Unknown006a1450 *obj, Unknown006a1450 *other, float height)
{
    Vector4 direction;
    Vector4 start;
    Vector4 end;
    Unknown0015cc90Hit hit;
    float result;

    sceVu0CopyVector(&start, &obj->position);
    start.y -= height;
    sceVu0CopyVector(&end, &other->position);
    end.y -= height;
    FUN_00103cd0(&direction, &end, &start);
    result = FUN_0015cc90(&start, &direction, &hit);
    if (hit.attribute & 0x200000 || hit.attribute & 0x400000) {
        result = 1.0f;
    }
    if (hit.attribute & 1) {
        result = 1.0f;
    }
    return result;
}
