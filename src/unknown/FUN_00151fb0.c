#include "unknown.h"

void GetMyEquipInfo(Unknown006a1450 *obj, int index, int *active, int *kind, int *count)
{
    Unknown008fa560 *entry = &D_008fa560[obj - &D_006a1450[160]][index];

    *active = entry->active;
    *kind = entry->kind;
    *count = entry->count;
}
