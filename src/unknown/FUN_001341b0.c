#include "unknown.h"

void SetCameraPos(Vector4 *eye)
{
    D_00257b00->eye.x = eye->x;
    D_00257b00->eye.y = eye->y;
    D_00257b00->eye.z = eye->z;
    D_00257b00->eye.w = 1.0f;
}
