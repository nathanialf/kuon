#include "unknown.h"

void DrawSetViewRange16(void)
{
    DrawSetViewScreenClipMatrix(D_00257b00->worldView, D_00257b00->viewScreen, D_00257b00->viewClip,
                                D_00257b00->fov, 0.4f, 0.5f, 2048.0f, 2048.0f, 0.0f, 65535.0f,
                                0.05f, 100.0f, 2047.0f, 2047.0f);
}
