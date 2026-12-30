#include "unknown.h"

void FUN_0013c810(Unknown00625c50 *model, int release)
{
    if (!model) {
        return;
    }
    if (model->kind != 2 || D_003a6410.mode == 4) {
        FUN_0014af80(model->motion);
        FUN_0014af80(model->shadow);
    }
    FUN_0013f4e0(model->texture);
    if (release) {
        FUN_0014af80(model->file);
    }
    FUN_00127be0(model, 0, sizeof(*model));
}
