#include "unknown.h"

void FUN_0013f5c0(void *list, int mode)
{
    Unknown0013f5c0 *entry = (Unknown0013f5c0 *)list;

    while (entry) {
        FUN_0013f7e0(list, entry->b, entry->a);
        entry = entry->next;
        if (mode == 2) {
            FUN_00141520();
        }
    }
    if (mode == 1) {
        FUN_00141520();
    }
}
