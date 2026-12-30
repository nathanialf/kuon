#include "unknown.h"

void FUN_00151cf0(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (D_008fa560[0][i].active) {
            FUN_001a9060(i, D_008fa560[0][i].kind);
        }
    }
}
