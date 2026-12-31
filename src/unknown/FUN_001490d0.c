#include "unknown.h"

int fssdsynthSqVolume(int index, short value)
{
    return fssdCallRpc(4, 1, 0x10600, D_00784950.bank[index].address, value);
}
