#include "sghTime.h"

static int gWaitTime = 0;































void sghTime_SetWait(int time_)
{
    gWaitTime = time_;
}











int sghTime_GetWait(void)
{
    return gWaitTime;
}
