#include "unknown.h"

void ResetVramAddr(void)
{
    D_00257b18->current = D_00257b18->base;
}
