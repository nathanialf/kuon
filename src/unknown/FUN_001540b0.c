#include "unknown.h"

void SetMyCrouch(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    work->state = 9;
    ChangeAnimParam(obj, 85, 0.0f);
    work->slowed = 1;
    obj->height *= 0.5f;
    FECard_SetFade(2, 0);
}
