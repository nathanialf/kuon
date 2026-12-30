#include "unknown.h"

int FUN_0015f530(Unknown006a1450 *obj)
{
    Unknown006b2e10Work *work = (Unknown006b2e10Work *)obj->work;

    if (D_003a6410.forced) {
        return 1;
    }
    if (work->kind != 4 && obj->room != D_003a6410.room) {
        return 1;
    }
    return 0;
}
