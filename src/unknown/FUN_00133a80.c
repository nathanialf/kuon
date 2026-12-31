#include "unknown.h"

void SetEraseMapData(Unknown00262070 *record)
{
    Unknown00262070Data *data = record->data;
    Unknown00262070Node *node;
    int i;
    int j;

    if (data) {
        node = data->node;
        for (i = 0; i < data->nodeCount; i++) {
            for (j = 0; j < data->flagCount; j++) {
                record->nodeFlags[node->id].flags[j] = ((unsigned char *)node->flags)[j];
            }
            node++;
        }
    }
}
