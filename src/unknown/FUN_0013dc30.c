#include "unknown.h"

void FUN_0013dc30(void)
{
    int port = D_003a6410.port;
    Unknown006f5950 *rumble = &D_006f5950[port];

    FUN_00146ab0(port, 0, 0);
    rumble->level = 0;
    rumble->time = 0;
    rumble->pad12 = 0;
    port = D_003a6410.port;
    FUN_00146a70(port, 0, 0);
    rumble = &D_006f5950[port];
    rumble->motor = 0;
    FUN_00127be0(&D_006f57d0, 0, sizeof(D_006f57d0));
}
