#include "unknown.h"

int fspad_PadModeAnalog(int port, int slot, int mode)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    if (!(pad->capability & 1)) {
        return 0;
    }
    pad->modeRequest = 1;
    pad->mode = mode;
    return 1;
}
