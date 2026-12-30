#include "unknown.h"

int FUN_001469c0(int port, int slot, int enabled)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    pad->enabled = enabled;
    return 1;
}
