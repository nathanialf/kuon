#include "unknown.h"

int CheckMyEventStart(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    if (D_006a1450[160].work->pad393) {
        return 0;
    }
    switch (work->state) {
    case 0:
    case 1:
    case 9:
        break;
    default:
        return 0;
    }
    if (work->dead) {
        return 0;
    }
    return 1;
}
