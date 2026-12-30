#include "unknown.h"

void FUN_001516a0(void)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;
    Unknown0013c500Parameter *parameter = obj->model->parameter;

    work->pad393 = 1;
    if (obj->life < 70) {
        FUN_001543e0(obj, work, 1);
    } else {
        FUN_001543e0(obj, work, 0);
    }
    obj->height = parameter->height / 100.0f * obj->scale.y;
}
