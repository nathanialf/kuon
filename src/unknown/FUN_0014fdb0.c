#include "unknown.h"

int CheckMyDizzyState(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    if (obj->life <= 30 || work->watched) {
        return 1;
    }
    return 0;
}
