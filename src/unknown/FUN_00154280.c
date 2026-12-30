#include "unknown.h"

void FUN_00154280(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    if (work->state == 7) {
        FUN_00192f50(1, 1);
    }
    FUN_001ab880(D_003a6410.chapter * 100 + 3054, 25.0f, 100, 0, &obj->position);
    work->state = 5;
    if (motion != 0xffff) {
        FUN_0012f3f0(obj, motion, 0.0f);
    }
}
