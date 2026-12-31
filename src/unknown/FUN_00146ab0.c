#include "unknown.h"

void fspad_PadSetVibra(int port, int slot, unsigned char level)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    if (!pad->vibrationForced) {
        if (level > 0) {
            pad->vibration = 1;
        } else {
            pad->vibration = 0;
        }
    }
    pad->vibrationLevel = level;
}
