#include "unknown.h"

Unknown00775ca0 *FUN_0013fac0(void *owner, char *name)
{
    Unknown00775ca0 *texture;

    for (texture = D_00775ca0; texture != &D_00775ca0[512]; texture++) {
        if (texture->used && (!owner || texture->owner == owner) &&
            !FUN_00129ce0(name, texture->name)) {
            return texture;
        }
    }
    return NULL;
}
