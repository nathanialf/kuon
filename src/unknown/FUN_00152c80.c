#include "unknown.h"

void ClearMyStruggleStick(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    int i;

    for (i = 0; i < 2; i++) {
        work->stickTimer[i] = 0;
        work->stickCount[i] = 0;
        work->previousStick[i][0] = work->stick[i][0];
        work->previousStick[i][1] = work->stick[i][1];
    }
}
