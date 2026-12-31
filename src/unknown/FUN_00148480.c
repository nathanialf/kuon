#include "unknown.h"

void fssdsynthAssociateSpu2MemBlockIdWithPort(void *handler, int mask)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            D_007846e0[i] = handler;
        }
    }
}
