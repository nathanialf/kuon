#include "unknown.h"

void SetAllMyEquip(void)
{
    int i;
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown008fa560 *entry;
    int active;
    int kind;

    for (i = 0; i < 2; i++) {
        entry = &D_008fa560[obj - &D_006a1450[160]][i];
        active = entry->active;
        kind = entry->kind;
        memset(entry, 0, sizeof(*entry));
        SetMyEquip(obj, i, active, kind, 1);
    }
}
