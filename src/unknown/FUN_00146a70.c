#include "unknown.h"

void fspad_PadSetSmallVibra(int port, int slot, int on)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    if (pad->vibrationForced) {
        pad->vibration = on;
    }
}
