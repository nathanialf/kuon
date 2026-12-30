#include "unknown.h"

unsigned char *FUN_00146b70(int port, int slot)
{
    return D_00782200[port * 4 + slot].data;
}
