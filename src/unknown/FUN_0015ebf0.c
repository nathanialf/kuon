#include "unknown.h"

void EneEraseFriend(Unknown006a1450 *obj)
{
    Unknown006b2e10Work *work;

    if (!obj->kind || obj->life <= 0) {
        return;
    }
    work = (Unknown006b2e10Work *)obj->work;
    obj->lastLife = obj->life;
    obj->life = 0;
    work->damage(obj, work, 7);
}
