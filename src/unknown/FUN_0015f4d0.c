#include "unknown.h"

int CheckEneRebirth(Unknown006a1450 *obj)
{
    Unknown006b2e10Work *work = (Unknown006b2e10Work *)obj->work;

    if (!obj->kind) {
        return 0;
    }
    if (work->kind == 7) {
        return 1;
    }
    return 0;
}
