#include "unknown.h"

void FUN_00150250(int hold)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;
    int weak;

    work->released = !hold;
    if (hold) {
        if (obj->life <= 30 || work->watched) {
            weak = 1;
        } else {
            weak = 0;
        }
        FUN_00179390(weak);
    } else {
        FUN_00179390(0);
    }
}
