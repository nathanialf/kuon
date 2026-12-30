#include "unknown.h"

void FUN_001540b0(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    work->state = 9;
    FUN_0012f3f0(obj, 85, 0.0f);
    work->slowed = 1;
    obj->height *= 0.5f;
    FUN_00192f50(2, 0);
}
