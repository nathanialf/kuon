#include "unknown.h"

int fssdsynthRemoveSq(int index)
{
    Unknown00784b90 *bank = &D_00784950.bank[index];

    if (bank->busy) {
        if (FUN_00114d58(bank->busy)) {
            return -1;
        }
        bank->busy = 0;
        bank->pad4 = 0;
    } else {
        return -1;
    }
    FlushCache(0);
    return 0;
}
