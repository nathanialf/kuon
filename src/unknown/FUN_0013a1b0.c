#include "unknown.h"

void FreeMiniGameData(void)
{
    MGFreeTexture();
    MGFreeModel();
    SND_SecRemoveMap();
}
