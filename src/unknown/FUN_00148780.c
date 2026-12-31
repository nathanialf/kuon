#include "unknown.h"

int fssdsynthUpdateSeState(void)
{
    int result = fssdCallRpcStruct(4, 1, 0, 8, 0x11f00, 0);
    unsigned char *reply = (unsigned char *)FUN_00147b40();

    D_00257f38[0] = reply[0];
    D_00257f38[1] = reply[1];
    D_00257f38[2] = reply[2];
    D_00257f38[3] = reply[3];
    D_00257f38[4] = reply[4];
    D_00257f38[5] = reply[5];
    D_00257f38[6] = reply[6];
    D_00257f38[7] = reply[7];
    return result;
}
