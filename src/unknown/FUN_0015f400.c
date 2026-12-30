#include "unknown.h"

Unknown0096a1c0 *FUN_0015f400(unsigned char kind, Unknown006a1450 *obj)
{
    Unknown0096a1c0 *entry;
    int owner;

    if (obj < &D_006a1450[161] || obj >= &D_006a1450[211]) {
        return NULL;
    }
    owner = obj - &D_006a1450[161];
    for (entry = D_0096a1c0; entry != &D_0096a1c0[128]; entry++) {
        if (entry->used && entry->kind == kind && entry->owner == owner) {
            return entry;
        }
    }
    return NULL;
}
