#include "unknown.h"

/* derived name */
static inline void Unknown006a1450_Kill(Unknown006a1450 *obj)
{
    Unknown006b2e10Work *work;

    if (obj->kind && obj->life > 0) {
        work = (Unknown006b2e10Work *)obj->work;
        obj->lastLife = obj->life;
        obj->life = 0;
        work->damage(obj, work, 7);
    }
}

void EneEraseAllFriend(void)
{
    Unknown006a1450 *obj;

    for (obj = &D_006a1450[211]; obj != &D_006a1450[219]; obj++) {
        if (obj->kind && obj->life > 0) {
            Unknown006a1450_Kill(obj);
        }
    }
}
