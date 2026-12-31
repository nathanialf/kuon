#include "unknown.h"

void SetMyDead(Unknown006a1450 *obj, Unknown006a1450Work *work, unsigned short motion)
{
    if (work->state == 7) {
        FECard_SetFade(1, 1);
    }
    SND_Play3DPoint(D_003a6410.chapter * 100 + 3054, 25.0f, 100, 0, &obj->position);
    work->state = 5;
    if (motion != 0xffff) {
        ChangeAnimParam(obj, motion, 0.0f);
    }
}
