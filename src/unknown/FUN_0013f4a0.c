#include "unknown.h"

void FUN_0013f4a0(Unknown0013f4a0 *model)
{
    if (model->texture) {
        model->loaded = 1;
        model->packet = FUN_0013f230(model->packet, model->texture);
    }
}
