#include "unknown.h"

void *GetBindOffsetByName(Unknown0015e7a0 *archive, char *name)
{
    unsigned int i;
    Unknown0015e7a0Entry *entry;

    if (!archive) {
        return NULL;
    }
    entry = archive->entry;
    for (i = 0; i < archive->count; i++) {
        if (!strcmp((char *)entry->extra, name)) {
            return entry->data;
        }
        entry++;
    }
    return NULL;
}
