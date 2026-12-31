#include "unknown.h"

void SetMyPullIn(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    work->state = 13;
    ChangeAnimParam(obj, 120, 0.0f);
    obj->hidden = 1;
    obj->locked = 1;
    ClearMyStruggleStick(obj, work);
}
