#include "unknown.h"

void Vu1Init(void)
{
    sceDevVif1Reset();
    sceDevVu1Reset();
    sceDevVu1PutTBit(1);
}
