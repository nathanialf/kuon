#include "unknown.h"

void SetCameraAng(Vector4 *target)
{
    D_00257b00->target.x = target->x;
    D_00257b00->target.y = target->y;
    D_00257b00->target.z = target->z;
    D_00257b00->target.w = 1.0f;
}
