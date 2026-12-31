#include "unknown.h"

void StopHeartBeatSnd(Unknown006a1450 *obj)
{
    Unknown006a1450Work *work = obj->work;

    if (work->effect != -1) {
        SND_Stop(work->effect);
        work->effect = -1;
    }
}
