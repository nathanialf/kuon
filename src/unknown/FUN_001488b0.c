#include "unknown.h"

int fssdsynthUpdateVoiceInfo(void)
{
    int result = fssdCallRpcStruct(4, 1, 0, 160, 0x810200, NULL);
    void *reply = FUN_00147b40();
    int i;

    for (i = 0; i < sizeof(D_00784640); i++) {
        D_00784640[i] = ((unsigned char *)reply)[i];
    }
    return result;
}
