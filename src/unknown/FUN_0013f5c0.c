#include "unknown.h"

void SetTexList(void *list, int mode)
{
    Unknown0013f5c0 *entry = (Unknown0013f5c0 *)list;

    while (entry) {
        SetTm2Data(list, entry->b, entry->a);
        entry = entry->next;
        if (mode == 2) {
            ResetVramAddr();
        }
    }
    if (mode == 1) {
        ResetVramAddr();
    }
}
