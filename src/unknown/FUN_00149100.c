#include "unknown.h"

int fssdsynthStopSq(int index)
{
    Unknown00784b90 *bank;

    if (index < 0 || index > 4) {
        return -1;
    }
    bank = &D_00784950.bank[index];
    if (!bank->busy) {
        return -1;
    }
    if (fssdCallRpc(4, 1, 0x20400, bank->address)) {
        return -1;
    }
    return 0;
}
