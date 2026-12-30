#include "unknown.h"

void FUN_00139f20(void)
{
    Unknown00775ca0 *texture;

    texture = FUN_0013fac0(NULL, D_00325bb0);
    if (texture) {
        texture->used = 0;
    }
    texture = FUN_0013fac0(NULL, "tex/load/load001.tm2");
    if (texture) {
        texture->used = 0;
    }
}
