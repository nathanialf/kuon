#include "unknown.h"

void UpdateMapSfx(void)
{
    Unknown007931e0 *entry;
    int hidden;

    for (entry = D_007931e0; entry != &D_007931e0[64]; entry++) {
        if (entry->used && entry->obj) {
            hidden = CheckDrawMapByCamParam(entry->obj - D_006a1450);
            FUN_001bb9c0(entry->handle, hidden, 1);
            FUN_001bb9b0(entry->handle, hidden, 1);
        }
    }
}
