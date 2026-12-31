#include "unknown.h"

void FreeMdlData(Unknown00625c50 *model, int release)
{
    if (!model) {
        return;
    }
    if (model->kind != 2 || D_003a6410.mode == 4) {
        MemFree(model->motion);
        MemFree(model->shadow);
    }
    FreeTexList(model->texture);
    if (release) {
        MemFree(model->file);
    }
    memset(model, 0, sizeof(*model));
}
