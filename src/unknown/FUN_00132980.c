#include "unknown.h"

void FUN_00132980(int from, int to)
{
    Unknown00262070 *record = &D_00322470;

    if (record->fadeState == 1) {
        record->fadeFrom = from;
        record->fadeTo = to;
        record->fadeState = 2;
    }
}
