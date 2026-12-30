#include "unknown.h"

void FUN_00148480(void *handler, int mask)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            D_007846e0[i] = handler;
        }
    }
}
