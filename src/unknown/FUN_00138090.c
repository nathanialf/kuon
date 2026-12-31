#include "unknown.h"

void DrawSetViewRange(void)
{
    DrawSetViewScreenClipMatrix(D_00257b00->worldView, D_00257b00->viewScreen, D_00257b00->viewClip,
                                D_00257b00->fov, 0.8f, 1.0f, 2048.0f, 2048.0f, 0.0f, 16776960.0f,
                                0.05f, 100.0f, 2047.0f, 2047.0f);
}
