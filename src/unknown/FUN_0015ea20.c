#include "unknown.h"

void EneDramaEndFunc(void)
{
    Unknown006a1450 *obj;
    Unknown006b2e10Work *work;

    for (obj = &D_006a1450[161]; obj != &D_006a1450[219]; obj++) {
        if (obj->kind) {
            work = (Unknown006b2e10Work *)obj->work;
            if (work->drawShadow) {
                work->drawShadow(obj, work);
            }
        }
    }
}
