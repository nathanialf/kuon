#include "unknown.h"

int fssdsynthRemoveSqNoRelease(int index)
{
    Unknown00784b90 *bank = &D_00784950.bank[index];

    if (bank->busy) {
        bank->busy = 0;
        bank->pad4 = 0;
    } else {
        return -1;
    }
    FlushCache(0);
    return 0;
}
