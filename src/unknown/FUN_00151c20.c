#include "unknown.h"

int CheckMyEquipLoad(Unknown006a1450 *obj, int index)
{
    Unknown008fa560 *entry = &D_008fa560[obj - &D_006a1450[160]][index];

    if (FUN_00138b50()) {
        return 1;
    }
    return entry->loading;
}
