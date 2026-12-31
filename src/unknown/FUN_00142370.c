#include "unknown.h"

int fsmc_DataWrite(int port, int slot, char *path, void *data, int size)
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
    D_00782180.request = 5;
    D_00782180.path = path;
    D_00782180.readData = data;
    D_00782180.size = size;
    D_00782180.result = 60;
    D_00782180.step = 0;
    D_00782180.retry = 0;
    return 0;
}
