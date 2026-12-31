#include "unknown.h"

int CheckPosOutOfSight(Vector4 *v)
{
    float angle;

    angle =
        Math_GetAngleDist(Math_VectorToAngle(v->x - D_00257b00->eye.x, v->z - D_00257b00->eye.z),
                          D_00257b00->target.y);
    if (angle < 0.0f) {
        angle = -angle;
    }
    if (angle > 0.01745f * 45.0f) {
        return 1;
    }
    return 0;
}
