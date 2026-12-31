#include "unknown.h"

void Math_VectorToAngleXY(Vector4 *angle, Vector4 *direction)
{
    float length = sqrtf(direction->x * direction->x + direction->z * direction->z);

    if (length == 0.0f) {
        if (direction->y < 0.0f) {
            angle->x = 1.5707964f;
        } else if (direction->y > 0.0f) {
            angle->x = -1.5707964f;
        } else {
            angle->x = 0.0f;
        }
    } else {
        angle->x = atanf(-direction->y / length);
    }
    angle->y = atan2f(direction->x, direction->z);
    angle->z = 0.0f;
    angle->w = 0.0f;
}
