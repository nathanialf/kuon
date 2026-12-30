#include "unknown.h"

void FUN_00141ed0(void)
{
    int i;

    if (!FUN_0011c3e8()) {
        D_007821a0.request = 0;
        D_007821a0.step = 0;
        for (i = 0; i < 4; i++) {
            D_00782180[i] = 0;
            D_00782190[i] = 0;
        }
    }
}
