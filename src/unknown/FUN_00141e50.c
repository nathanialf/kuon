#include "unknown.h"

int fsmc_GetFreeMemory(int port, int slot)
{
    int free;

    if (!D_00782140[port][slot] && !D_00782120[port][slot]) {
        D_00782180.result = 1;
        return -1;
    }
    free = D_00782140[port][slot] - 2;
    if (free <= 0) {
        D_00782180.result = 30;
        free = 0;
    }
    D_00782180.result = 0;
    return free;
}
