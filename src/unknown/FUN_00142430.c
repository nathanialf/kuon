#include "unknown.h"

int FUN_00142430(int port, int slot, char *path, int mode, int size, char *names)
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
    D_00782180.request = 4;
    D_00782180.path = path;
    D_00782180.size = mode;
    D_00782180.mode = size;
    D_00782180.names = names;
    D_00782180.step = 0;
    return 0;
}
