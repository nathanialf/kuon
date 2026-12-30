#include "unknown.h"

void FUN_0013d0a0(char *name, int index, void *buffer)
{
    Unknown00625c50 *model = &D_00625c50[index];

    if (!buffer) {
        FUN_0015e920(name, &model->file, index, 0);
    } else {
        model->file = buffer;
        FUN_0015e920(name, &model->file, index, 128);
    }
}
