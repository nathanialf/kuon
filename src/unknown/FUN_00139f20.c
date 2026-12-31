#include "unknown.h"

void FreeLoadingTexture(void)
{
    Unknown00775ca0 *texture;

    texture = GetTexMngByName(NULL, D_00325bb0);
    if (texture) {
        texture->used = 0;
    }
    texture = GetTexMngByName(NULL, "tex/load/load001.tm2");
    if (texture) {
        texture->used = 0;
    }
}
