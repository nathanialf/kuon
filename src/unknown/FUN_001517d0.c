#include "unknown.h"

void FUN_001517d0(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    if (work->effect != -1) {
        FUN_001ab7a0(work->effect);
        work->effect = -1;
    }
}
