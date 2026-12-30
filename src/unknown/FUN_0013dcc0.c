#include "unknown.h"

void FUN_0013dcc0(int on)
{
    int port;
    Unknown006f5950 *rumble;

    D_003a6410.vibration = on;
    if (!on) {
        port = D_003a6410.port;
        rumble = &D_006f5950[port];
        FUN_00146ab0(port, 0, 0);
        rumble->level = 0;
        rumble->time = 0;
        rumble->pad12 = 0;
        port = D_003a6410.port;
        FUN_00146a70(port, 0, 0);
        rumble = &D_006f5950[port];
        rumble->motor = 0;
        memset(&D_006f57d0, 0, sizeof(D_006f57d0));
    }
}
