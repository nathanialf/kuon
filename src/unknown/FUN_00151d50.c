#include "unknown.h"

void FUN_00151d50(void)
{
    int i;
    int j;
    Unknown008fa560 *entry;

    for (i = 0; i < 2; i++) {
        FUN_001a8fe0(i);
    }
    entry = D_008fa560[0];
    for (j = 0; j < 2; j++) {
        if (entry->active) {
            FUN_001a9060(j, entry->kind);
        }
        entry++;
    }
}
