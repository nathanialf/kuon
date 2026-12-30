#include "unknown.h"

int FUN_00141e50(int port, int slot)
{
    int free;

    if (!D_00782140[port][slot] && !D_00782120[port][slot]) {
        D_007821a0.result = 1;
        return -1;
    }
    free = D_00782140[port][slot] - 2;
    if (free <= 0) {
        D_007821a0.result = 30;
        free = 0;
    }
    D_007821a0.result = 0;
    return free;
}
