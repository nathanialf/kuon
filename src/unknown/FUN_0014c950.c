#include "unknown.h"

void FUN_0014c950(void)
{
    Unknown007931e0 *entry;
    void *node;

    for (entry = D_007931e0; entry != &D_007931e0[64]; entry++) {
        if (entry->used && entry->obj) {
            node = FUN_00133b10(entry->obj - D_006a1450);
            FUN_001bb9c0(entry->handle, node, 1);
            FUN_001bb9b0(entry->handle, node, 1);
        }
    }
}
