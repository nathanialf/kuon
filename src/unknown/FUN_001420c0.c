#include "unknown.h"

int FUN_001420c0(int port, int slot, int buffer)
{
    if (D_007821a0.request) {
        return 1;
    }
    if (port > 2 || port < 0) {
        return -1;
    }
    if (slot > 4 || slot < 0) {
        return -1;
    }
    D_007821a0.slot = slot;
    D_007821a0.port = port;
    D_007821a0.request = 11;
    D_007821a0.buffer = buffer;
    D_007821a0.step = 0;
    return 0;
}
