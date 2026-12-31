#include "unknown.h"

int CheckMyWeapon(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    if (D_003a6410.chapter == 2) {
        return -1;
    }
    if (work->hidden) {
        return 0;
    }
    return 1;
}
