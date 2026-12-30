#include "unknown.h"

void FUN_0015abd0(Unknown006a1450 *owner)
{
    Unknown008fa750 *entry;

    for (entry = D_008fa750; entry != &D_008fa750[150]; entry++) {
        if (entry->owner == owner) {
            Unknown008fa750_Clear(entry);
            break;
        }
    }
}
