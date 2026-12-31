#include "unknown.h"

Unknown00775ca0 *GetTexMngByID(unsigned short id)
{
    Unknown00775ca0 *entry;

    for (entry = D_00775ca0; entry != &D_00775ca0[512]; entry++) {
        if (entry->used && entry->id == id) {
            return entry;
        }
    }
    return NULL;
}
