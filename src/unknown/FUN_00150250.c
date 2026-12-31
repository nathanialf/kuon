#include "unknown.h"

void SetMyDizzy(int hold)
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
        SetDizzy(weak);
    } else {
        SetDizzy(0);
    }
}
