#include "unknown.h"

int fspad_PadSetAnalogEdgeMode(int port, int slot, int enabled)
{
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    pad->enabled = enabled;
    return 1;
}
