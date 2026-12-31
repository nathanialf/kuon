#include "unknown.h"

void RemapBinderFile(Unknown0015e7a0 *archive)
{
    unsigned int i;
    Unknown0015e7a0Entry *entry;

    if (archive) {
        entry = archive->entry;
        for (i = 0; i < archive->count; i++) {
            entry->data = (char *)entry->data + (int)archive;
            entry->extra = (char *)entry->extra + (int)archive;
            entry++;
        }
    }
}
