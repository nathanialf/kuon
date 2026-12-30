#include "unknown.h"

/* derived name */
static inline Unknown00262070Node *FindNode(Unknown00262070 *record, int id)
{
    Unknown00262070Node *node = record->data->node;
    int i;

    for (i = 0; i < record->data->nodeCount; i++) {
        if (node->id == id) {
            return node;
        }
        node++;
    }
    return NULL;
}

/* derived name */
static inline void PlaceNode(Unknown00262070Node *node)
{
    Vector4 *spawn = node->spawn;

    if (spawn->x == 0.0f && spawn->y == 0.0f && spawn->z == 0.0f) {
        FUN_0014b120(spawn);
        FUN_00135340(spawn);
    } else {
        FUN_00135340(spawn);
    }
}

void FUN_001323c0(Unknown00262070 *record, int id)
{
    Unknown00262070Node *node = FindNode(record, id);

    PlaceNode(node);
    FUN_00132610(node);
    FUN_001a2190(D_003a6410.room, id & 0xff);
}
