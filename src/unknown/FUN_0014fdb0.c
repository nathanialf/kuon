#include "unknown.h"

int FUN_0014fdb0(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    if (obj->life <= 30 || work->watched) {
        return 1;
    }
    return 0;
}
