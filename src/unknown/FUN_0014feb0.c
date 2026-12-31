#include "unknown.h"

void SetMyTotterMode(int id)
{
    Unknown006a1450 *obj = &D_006a1450[160];
    Unknown006a1450Work *work = obj->work;
    Unknown001a52b0 *item = GetMovePath(3, id);

    if (item) {
        SetMyPadMode(2);
        work->state = 11;
        ChangeAnimParam(obj, 12, 0.0f);
        obj->item = item;
        item->held = 1;
    }
}
