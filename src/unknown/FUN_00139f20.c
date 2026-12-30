#include "unknown.h"

void FUN_00139f20(void)
{
    unsigned char *texture;

    texture = FUN_0013fac0(0, D_00325bb0);
    if (texture) {
        texture[0] = 0;
    }
    texture = FUN_0013fac0(0, "tex/load/load001.tm2");
    if (texture) {
        texture[0] = 0;
    }
}
