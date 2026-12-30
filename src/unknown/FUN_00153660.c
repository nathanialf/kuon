#include "unknown.h"

void FUN_00153660(void)
{
    char name[128];
    int i;

    sprintf(name, "player/c%03d.bnd", D_003a6410.chapter + 1);
    FUN_0013d0a0(name, 0, NULL);
    if (D_003a6410.chapter != 2) {
        for (i = 0; i < 3; i++) {
            sprintf(name, "player/c%03d_w%02d.bnd", D_003a6410.chapter + 1, i + 1);
            FUN_0013d0a0(name, i + 268, NULL);
        }
    }
}
