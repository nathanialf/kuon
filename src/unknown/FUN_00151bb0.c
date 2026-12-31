#include "unknown.h"

void CheckMyEquipUpdate(void)
{
    int i;
    Unknown008fa560 *entry = D_008fa560[0];

    for (i = 0; i < 2; i++, entry++) {
        if (entry->loading && entry->active == 1 && D_00625c50[20 + i].source) {
            entry->loading = 0;
        }
    }
}
