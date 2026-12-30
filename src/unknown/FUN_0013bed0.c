#include "unknown.h"

Unknown0013bed0Node *FUN_0013bed0(Unknown0013bed0 *model, unsigned char group, unsigned char index)
{
    int i;

    for (i = 0; i < model->count; i++) {
        if ((group == 255 || model->node[i].group == group) && model->node[i].index == index) {
            return &model->node[i];
        }
    }
    return NULL;
}
