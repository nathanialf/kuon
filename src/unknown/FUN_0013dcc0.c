#include "unknown.h"

void SetPadVibFlag(int on)
{
    int port;
    Unknown006f5950 *rumble;

    D_003a6410.vibration = on;
    if (!on) {
        port = D_003a6410.port;
        rumble = &D_006f5950[port];
        fspad_PadSetVibra(port, 0, 0);
        rumble->level = 0;
        rumble->time = 0;
        rumble->pad12 = 0;
        port = D_003a6410.port;
        fspad_PadSetSmallVibra(port, 0, 0);
        rumble = &D_006f5950[port];
        rumble->motor = 0;
        memset(&D_006f57d0, 0, sizeof(D_006f57d0));
    }
}
