#include "unknown.h"

int fssdsynthPlaySq(int index, int a, int b)
{
    Unknown00784b90 *bank;

    if (!D_00784950.started) {
        return -1;
    }
    if (index < 0 || index > 4) {
        return -1;
    }
    bank = &D_00784950.bank[index];
    if (!bank->busy) {
        return -1;
    }
    if (fssdCallRpc(4, 1, 0x20300, bank->address, a, b)) {
        return -1;
    }
    return 0;
}
