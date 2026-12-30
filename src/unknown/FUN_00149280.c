#include "unknown.h"

int FUN_00149280(int index)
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
    FUN_0010dbe0(0);
    return 0;
}
