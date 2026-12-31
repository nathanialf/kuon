#include "unknown.h"

Unknown00775ca0 *GetTexMngByName(void *owner, char *name)
{
    Unknown00775ca0 *texture;

    for (texture = D_00775ca0; texture != &D_00775ca0[512]; texture++) {
        if (texture->used && (!owner || texture->owner == owner) && !strcmp(name, texture->name)) {
            return texture;
        }
    }
    return NULL;
}
