#include "sce/eeregs.h"
#include "unknown.h"

void Timer0Handler(void)
{
    D_00257eac++;
    *T0_MODE |= 0x400;
}
