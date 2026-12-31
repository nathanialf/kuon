#include "unknown.h"

void EneClearAllPullIn(void)
{
    Unknown006a1450 *obj;

    for (obj = &D_006a1450[161]; obj != &D_006a1450[211]; obj++) {
        if (obj->kind && obj->motion == 34) {
            EneDeadProc(obj, (Unknown006b2e10Work *)obj->work);
        }
    }
}
