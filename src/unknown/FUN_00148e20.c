#include "unknown.h"

int fssdsynthDefineSeStream(int a, int b)
{
    return fssdCallRpc(4, 1, 0x11600, a, b);
}
