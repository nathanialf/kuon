#include "unknown.h"

void FUN_00148e40(int index)
{
    if (index < 0 || index > 4) {
        return;
    }
    D_00784950.stream[4] = D_00784950.stream[index];
    FlushCache(0);
    FUN_00147b50(4, 1, 24, 4, 0x400700, &D_00784950.stream[4]);
}
