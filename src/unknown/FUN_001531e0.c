#include "unknown.h"

void FUN_001531e0(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    work->sound = -1;
    FUN_00151400();
    work->dead = 0;
    work->pad393 = 0;
    work->pad436 = 0;
    obj->pad307 = 0;
    D_006a1450[160].work->pad435 = 0;
    if (work->slowed) {
        obj->height = obj->model->parameter->height / 100.0f * obj->scale.y;
        FUN_00192f50(2, 1);
        work->slowed = 0;
    }
    if (work->pad397) {
        work->pad397 = 0;
        obj->life = work->savedLife;
    }
    D_00257f54 = 0;
    FUN_00157030(0);
}
