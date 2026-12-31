#include "unknown.h"

Unknown00775ca0 *GetTexMngByBaseName(void *owner, char *file)
{
    Unknown00775ca0 *texture;

    for (texture = D_00775ca0; texture != &D_00775ca0[512]; texture++) {
        if (texture->used && (!owner || texture->owner == owner) && !strcmp(file, texture->file)) {
            return texture;
        }
    }
    return NULL;
}
