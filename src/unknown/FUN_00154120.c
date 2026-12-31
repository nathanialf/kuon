#include "unknown.h"

void SetMyBlast(Unknown006a1450 *obj, int frame)
{
    obj->work->state = 8;
    ChangeAnimParam(obj, (unsigned short)frame, 0.0f);
    FECard_SetFade(1, 1);
}
