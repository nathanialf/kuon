#include "unknown.h"

void SetEneNoFloorDead(Unknown006a1450 *obj, Unknown006b2e10Work *work)
{
    if (obj->locked) {
        return;
    }
    if (obj->hidden) {
        return;
    }
    if (work->pad588) {
        return;
    }
    if (obj->life <= 0) {
        return;
    }
    if (work->kind == 4) {
        return;
    }
    if (obj->pad308 & 1) {
        work->pad587 = 0;
    } else {
        work->pad587++;
    }
    if (work->pad587 >= 60) {
        work->voice = -1;
        work->pad584 = 1;
        work->pad499 = 1;
        work->damage(obj, work, 40);
        EneDeadProc(obj, work);
    }
}
