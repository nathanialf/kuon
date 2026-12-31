#include "unknown.h"

void SetCameraFov(float fov)
{
    D_00257b00->fov = fov;
    DrawSetViewRange();
}
