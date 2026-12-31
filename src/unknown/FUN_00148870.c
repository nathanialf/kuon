#include "unknown.h"

int fssdsynthSetMVolume(unsigned short volume)
{
    return fssdCallRpcInt(4, 1, 768, volume);
}
