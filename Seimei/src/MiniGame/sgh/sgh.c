#include "sgh.h"

static SGHINFO gSGHInfo = {0};































SGHINFO *sghGetGameInfo(void)
{
    return &gSGHInfo;
}
