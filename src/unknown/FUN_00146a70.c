#include "unknown.h"

void FUN_00146a70(int port, int slot, int on)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    if (pad->vibrationForced) {
        pad->vibration = on;
    }
}
