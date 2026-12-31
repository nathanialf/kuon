#include "unknown.h"

int fssdsynthSetParam(int a, int b)
{
    return fssdCallRpc(4, 1, 3328, (unsigned short)a, (unsigned short)b);
}
