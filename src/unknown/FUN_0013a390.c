#include "unknown.h"

void SetGoToTitleFade(void)
{
    char name[16] = {0};

    SetFadeMng(10, name, 30, 0, FUN_0013a410, 0, 0);
    D_003a6410.paused = 0;
    SND_RemoveSound();
}
