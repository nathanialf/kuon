#include "unknown.h"

void *GetBindOffsetByIndex(Unknown0015e7a0 *archive, unsigned short id)
{
    unsigned int i;
    Unknown0015e7a0Entry *entry;

    if (!archive) {
        return NULL;
    }
    entry = archive->entry;
    for (i = 0; i < archive->count; i++) {
        if (entry->id == id) {
            return entry->data;
        }
        entry++;
    }
    return NULL;
}
