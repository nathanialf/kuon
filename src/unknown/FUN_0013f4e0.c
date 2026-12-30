#include "unknown.h"

/* derived name */
static inline Unknown00775ca0 *FindTexture(void *owner, char *name)
{
    Unknown00775ca0 *texture;

    for (texture = D_00775ca0; texture != &D_00775ca0[512]; texture++) {
        if (texture->used && (!owner || texture->owner == owner) && !strcmp(name, texture->name)) {
            return texture;
        }
    }
    return NULL;
}

void FUN_0013f4e0(void *list)
{
    Unknown0013f5c0 *entry = (Unknown0013f5c0 *)list;
    Unknown00775ca0 *texture;

    if (!list) {
        return;
    }
    while (entry) {
        texture = FindTexture(list, (char *)entry->a);
        if (texture) {
            texture->used = 0;
            memset(texture, 0, sizeof(*texture));
        }
        entry = entry->next;
    }
}
