#include "unknown.h"

int FUN_001484d0(void)
{
    int handles[4] = {-1, -1, -1, -1};
    Unknown00784b90 *bank = D_00784950.bank;
    int i;
    int *handle = handles;

    for (i = 0; i < 4; i++) {
        if (bank->busy && bank->pad8 != -1) {
            *handle = bank->address;
        }
        handle++;
        bank++;
    }
    return FUN_00147b50(4, 1, 16, 4, 0x20200, handles);
}
