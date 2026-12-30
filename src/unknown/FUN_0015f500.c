#include "unknown.h"

int FUN_0015f500(Unknown006a1450 *obj)
{
    Unknown006b2e10Work *work = (Unknown006b2e10Work *)obj->work;

    if (!obj->kind) {
        return 1;
    }
    if (work->captured) {
        return 1;
    }
    return 0;
}
