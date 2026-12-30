#include "unknown.h"

void FUN_00146a40(int port, int slot, int forced)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    pad->vibrationForced = forced;
}
