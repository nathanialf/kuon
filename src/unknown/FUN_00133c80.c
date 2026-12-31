#include "unknown.h"

int CheckBackOfCamera(Vector4 *v)
{
    if (D_00257b00->nearPlane.x * v->x + D_00257b00->nearPlane.y * v->y +
            D_00257b00->nearPlane.z * v->z + D_00257b00->nearPlane.w >
        0.0f) {
        return 1;
    }
    return 0;
}
