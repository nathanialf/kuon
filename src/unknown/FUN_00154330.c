#include "unknown.h"

void FUN_00154330(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    if (work->state == 7) {
        FUN_00192f50(1, 1);
    }
    work->state = 4;
    FUN_0012f3f0(obj, motion, 0.0f);
    switch (motion) {
    case 70:
    case 100:
    case 120:
    case 143:
        work->dead = 1;
        break;
    }
}
