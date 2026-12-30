#include "unknown.h"

void FUN_0014feb0(int id)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;
    Unknown001a52b0 *item = FUN_001a52b0(3, id);

    if (item) {
        FUN_00157030(2);
        work->state = 11;
        FUN_0012f3f0(obj, 12, 0.0f);
        obj->item = item;
        item->held = 1;
    }
}
