#include "unknown.h"

void DrawSetClearColor(int *color)
{
    D_00257b00->clearColor0[0] = color[0];
    D_00257b00->clearColor0[1] = color[1];
    D_00257b00->clearColor0[2] = color[2];
    D_00257b00->clearColor0[3] = color[3];
    D_00257b00->clearColor1[0] = color[0];
    D_00257b00->clearColor1[1] = color[1];
    D_00257b00->clearColor1[2] = color[2];
    D_00257b00->clearColor1[3] = color[3];
}
