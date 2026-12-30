#include "unknown.h"

void FUN_0015eb20(void)
{
    Unknown006a1450 *obj;

    for (obj = &D_006a1450[161]; obj != &D_006a1450[211]; obj++) {
        if (obj->kind && obj->motion == 34) {
            FUN_0015f660(obj, (Unknown006b2e10Work *)obj->work);
        }
    }
}
