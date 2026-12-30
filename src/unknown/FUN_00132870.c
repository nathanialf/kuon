#include "unknown.h"

void FUN_00132870(int release)
{
    Unknown00262070 *record = &D_00322470;

    if (release) {
        FUN_0014af80(record->data);
    }
    FUN_00127be0(record, 0, sizeof(*record));
}
