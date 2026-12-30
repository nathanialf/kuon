#include "unknown.h"

int FUN_001488b0(void)
{
    int result = FUN_00147b50(4, 1, 0, 160, 0x810200, NULL);
    void *reply = FUN_00147b40();
    int i;

    for (i = 0; i < sizeof(D_00784640); i++) {
        D_00784640[i] = ((unsigned char *)reply)[i];
    }
    return result;
}
