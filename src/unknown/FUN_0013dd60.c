#include "unknown.h"

void FUN_0013dd60(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        FUN_00146b00(port, 0, 0xf000, 45, 10);
        FUN_00146b00(port, 0, 0x00f0, 45, 10);
        FUN_00146b00(port, 0, 0x0f00, 45, 10);
    }
}
