#include "unknown.h"

int fssdSetMasterVolume(int core, int left, int right)
{
    return fssdCallRpc(0, 1, 0x40000, core, (unsigned short)left, (unsigned short)right);
}
