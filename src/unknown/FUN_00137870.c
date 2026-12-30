#include "unknown.h"

void FUN_00137870(void)
{
    D_00257b00->field = sceGsSyncV(0);
    FUN_0010dbe0(0);
    sceGsSwapDBuff(D_00257b00, D_00257b00->frame);
    D_00257b00->frame = !D_00257b00->frame;
}
