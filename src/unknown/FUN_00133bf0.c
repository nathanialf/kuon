#include "unknown.h"

int FUN_00133bf0(Vector4 *v)
{
    float angle;

    angle = FUN_0013b740(FUN_0013bb60(v->x - D_00257b00->eye.x, v->z - D_00257b00->eye.z),
                         D_00257b00->target.y);
    if (angle < 0.0f) {
        angle = -angle;
    }
    if (angle > 0.01745f * 45.0f) {
        return 1;
    }
    return 0;
}
