#include "sce/eeregs.h"
#include "unknown.h"

int GetTime(void)
{
    return *T0_COUNT + D_00257eac * 60000;
}
