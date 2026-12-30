#include "unknown.h"

int FUN_001420c0(int port, int slot, int buffer)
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
    D_00782180.slot = slot;
    D_00782180.port = port;
    D_00782180.request = 11;
    D_00782180.buffer = buffer;
    D_00782180.step = 0;
    return 0;
}
