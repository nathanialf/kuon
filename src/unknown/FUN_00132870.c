#include "unknown.h"

void FreeGameCamData(int release)
{
    Unknown00262070 *record = &D_00322470;

    if (release) {
        MemFree(record->data);
    }
    memset(record, 0, sizeof(*record));
}
