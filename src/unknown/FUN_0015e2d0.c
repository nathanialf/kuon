#include "unknown.h"

void FUN_0015e2d0(int index, Unknown0015e2d0 *source)
{
    Unknown00625c50 *model = &D_00625c50[index];

    if (source) {
        model->data = source->data;
        FUN_0015e180(model->data);
    }
}
