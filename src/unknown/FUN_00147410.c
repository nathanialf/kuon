#include "unknown.h"

int FUN_00147410(int port, int slot)
{
    D_00783000[port] |= 1 << slot;
    return scePadPortOpen(port, slot, &D_00782200[port * 4 + slot]);
}
