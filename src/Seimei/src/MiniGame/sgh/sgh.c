#include "sgh.h"

static SGHINFO gSGHInfo;

SGHINFO *sghGetGameInfo(void)
{
    return &gSGHInfo;
}
