#include "unknown.h"

int fsmc_GetFileInfo(int port, int slot)
{
    if (D_00782180.request) {
        return 1;
    }
    if (port > 2 || port < 0) {
        return -1;
    }
    if (slot > 4 || slot < 0) {
        return -1;
    }
    D_00782180.port = port;
    D_00782180.slot = slot;
    D_00782180.request = 3;
    D_00782180.step = 0;
    return 0;
}
