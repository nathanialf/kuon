#include "unknown.h"

void SetMdlTexListPacket(Unknown0013f4a0 *model)
{
    if (model->texture) {
        model->loaded = 1;
        model->packet = MakeTexListPacket(model->packet, model->texture);
    }
}
