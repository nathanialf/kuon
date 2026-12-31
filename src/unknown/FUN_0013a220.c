#include "unknown.h"

void LoadPrevTitleLoop(void)
{
    if (!D_00257e9c) {
        ReadEneParam();
        LoadDebugParam();
        LoadGameTexture();
        D_00257e9c = 1;
    }
}
