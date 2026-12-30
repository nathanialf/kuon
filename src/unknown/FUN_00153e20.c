#include "unknown.h"

void FUN_00153e20(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    work->state = 13;
    FUN_0012f3f0(obj, 120, 0.0f);
    obj->hidden = 1;
    obj->locked = 1;
    FUN_00152c80(obj, work);
}
