#include "unknown.h"

int fssdsynthPortSoundOff(int value)
{
    return fssdCallRpcInt(4, 1, 0x10300, value);
}
