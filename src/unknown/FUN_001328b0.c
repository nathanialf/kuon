#include "unknown.h"

int CheckCamDirLock(signed char from, signed char to)
{
    Unknown00262070 *record = &D_00322470;

    if (record->fadeState < 2) {
        return 0;
    }
    if (record->fadeState == 2) {
        if (record->fadeFrom - 20 > from || record->fadeFrom + 20 < from ||
            record->fadeTo - 20 > to || record->fadeTo + 20 < to) {
            record->fadeState++;
        }
    } else if (record->fadeState++ == 5) {
        record->fadeState = 0;
        record->fadeFrom = 0;
        record->fadeTo = 0;
        return 0;
    }
    return 1;
}
