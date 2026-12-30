#include "unknown.h"

void FUN_00152c80(Unknown006a1450 *obj, Unknown006a1450Work *work)
{
    int i;

    for (i = 0; i < 2; i++) {
        work->partTimer[i] = 0;
        work->partCount[i] = 0;
        work->previousPart[i][0] = work->part[i][0];
        work->previousPart[i][1] = work->part[i][1];
    }
}
