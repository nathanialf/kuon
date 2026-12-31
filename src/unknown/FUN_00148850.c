#include "unknown.h"

int fssdsynthGetTransStatus(int value)
{
    return fssdCallRpc(4, 1, 2048, value, 0);
}
