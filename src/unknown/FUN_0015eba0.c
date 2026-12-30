#include "unknown.h"

void FUN_0015eba0(void)
{
    Unknown006a1450 *obj;

    for (obj = &D_006a1450[161]; obj != &D_006a1450[211]; obj++) {
        if (obj->kind) {
            ((Unknown006b2e10Work *)obj->work)->timer = 0;
        }
    }
}
