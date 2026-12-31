#include "unknown.h"

void SetPadDefaultRepeat(void)
{
    int port;

    for (port = 0; port < 2; port++) {
        fspad_PadSetRepeat(port, 0, 0xf000, 45, 10);
        fspad_PadSetRepeat(port, 0, 0x00f0, 45, 10);
        fspad_PadSetRepeat(port, 0, 0x0f00, 45, 10);
    }
}
