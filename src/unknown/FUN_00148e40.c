#include "unknown.h"

void fssdsynthSetReverb(int index)
{
    if (index < 0 || index > 4) {
        return;
    }
    D_00784950.stream[4] = D_00784950.stream[index];
    FlushCache(0);
    fssdCallRpcStruct(4, 1, 24, 4, 0x400700, &D_00784950.stream[4]);
}
