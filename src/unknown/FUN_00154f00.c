#include "unknown.h"

void FUN_00154f00(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    void *animation = obj->animation;
    int motion;

    switch (obj->motion) {
    case 63:
        if (FUN_0012f290(animation)) {
            FUN_0012f3f0(obj, 64, 0.0f);
        }
        break;
    case 64:
        if (FUN_0012f290(animation)) {
            motion = FUN_001517b0(obj) != 0;
            work->state = 0;
            FUN_0012f3f0(obj, motion, 0.0f);
        }
        break;
    }
}
