#include "unknown.h"

void ChangeMyEquipSound(void)
{
    int i;
    int j;
    Unknown008fa560 *entry;

    for (i = 0; i < 2; i++) {
        SND_SecRemoveSpirit(i);
    }
    entry = D_008fa560[0];
    for (j = 0; j < 2; j++) {
        if (entry->active) {
            SND_SecLoadSpirit(j, entry->kind);
        }
        entry++;
    }
}
