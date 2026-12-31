#include "unknown.h"

void FreeAllMyEquipSound(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        SND_SecRemoveSpirit(i);
    }
}
