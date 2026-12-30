#include "unknown.h"

void FUN_00159750(Unknown00159750 *file)
{
    unsigned int i;
    int j;
    Unknown00159750Entry *entry;
    Unknown00159750Part *part;

    entry = file->entry;
    for (i = 0; i < file->count; i++) {
        if (entry->part[0]) {
            entry->part[0] = (char *)file + (int)entry->part[0];
        }
        if (entry->part[1]) {
            entry->part[1] = (char *)file + (int)entry->part[1];
        }
        if (entry->part[2]) {
            entry->part[2] = (char *)file + (int)entry->part[2];
        }
        if (entry->part[3]) {
            entry->part[3] = (char *)file + (int)entry->part[3];
        }
        part = (Unknown00159750Part *)entry->part[0];
        for (j = 0; j < entry->id; j++) {
            part->index = j;
            part++;
        }
        entry++;
    }
}
