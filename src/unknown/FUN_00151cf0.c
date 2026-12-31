#include "unknown.h"

void ReadAllMyEquipSound(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (D_008fa560[0][i].active) {
            SND_SecLoadSpirit(i, D_008fa560[0][i].kind);
        }
    }
}
