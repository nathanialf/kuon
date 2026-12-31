#include "unknown.h"

int CheckDrawMapByCamParam(int index)
{
    Unknown00262070 *record;

    switch (D_003a6410.mode) {
    case 1:
        record = &D_00262070[D_00257b4c->record];
        break;
    default:
        record = &D_00322470;
        break;
    }
    switch (D_00257e88) {
    case 3:
        if (record->nodeFlags[D_00257e8c].flags[index]) {
            return 0;
        }
        break;
    default:
        if (record->nodeFlags[record->pad4].flags[index]) {
            return 0;
        }
        break;
    }
    return 1;
}
