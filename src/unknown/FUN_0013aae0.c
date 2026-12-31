#include "sce/eeregs.h"
#include "unknown.h"

int D_00257eac;

void ClearTime(void)
{
    *T0_COUNT = 0;
    D_00257eac = 0;
}
