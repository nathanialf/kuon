#include "unknown.h"

void MyActBlast(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    void *animation = obj->animation;
    int motion;

    switch (obj->motion) {
    case 63:
        if (CheckAnimEndFrame(animation)) {
            ChangeAnimParam(obj, 64, 0.0f);
        }
        break;
    case 64:
        if (CheckAnimEndFrame(animation)) {
            motion = CheckMyTired(obj) != 0;
            work->state = 0;
            ChangeAnimParam(obj, motion, 0.0f);
        }
        break;
    }
}
