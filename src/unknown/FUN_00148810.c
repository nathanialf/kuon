#include "unknown.h"

void fssdsynthSetCoreAttr(int a, int b)
{
    fssdCallRpc(4, 1, 4096, (unsigned short)a, (unsigned short)b);
}
