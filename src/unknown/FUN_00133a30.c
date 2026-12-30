#include "unknown.h"

Unknown00262070Node *FUN_00133a30(Unknown00262070 *record, int id)
{
    Unknown00262070Data *data = record->data;
    Unknown00262070Node *node = data->node;
    int i;

    for (i = 0; i < data->nodeCount; i++) {
        if (node->id == id) {
            return node;
        }
        node++;
    }
    return NULL;
}
