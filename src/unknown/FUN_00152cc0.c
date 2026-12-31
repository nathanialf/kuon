#include "unknown.h"

void MyPadUpdate(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    work->pad = D_00257ed0[D_003a6410.port];
    if (CheckPadEnable(D_003a6410.port)) {
        work->stick[0][0] = work->pad[6] - 128;
        work->stick[0][1] = work->pad[7] - 128;
        work->stick[1][0] = work->pad[4] - 128;
        work->stick[1][1] = work->pad[5] - 128;
    } else {
        work->stick[0][0] = 0;
        work->stick[0][1] = 0;
        work->stick[1][0] = 0;
        work->stick[1][1] = 0;
        work->previousStick[0][0] = 0;
        work->previousStick[0][1] = 0;
        work->previousStick[1][0] = 0;
        work->previousStick[1][1] = 0;
    }
    SetCamDirLockFlag(work->stick[0][1], work->stick[0][0]);
}
