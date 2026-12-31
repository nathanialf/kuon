#include "unknown.h"

void SetGoToEndingFade(void)
{
    char name[16] = {0};

    SetFadeMng(1, name, 30, 0, FUN_0013a380, 0, 0);
    SND_RemoveSound();
}
