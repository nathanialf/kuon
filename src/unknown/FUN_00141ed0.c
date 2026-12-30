#include "unknown.h"

void FUN_00141ed0(void)
{
    int i;

    if (!sceMcInit()) {
        D_00782180.request = 0;
        D_00782180.step = 0;
        for (i = 0; i < 4; i++) {
            D_00782180.pad0[i] = 0;
            D_00782180.pad16[i] = 0;
        }
    }
}
