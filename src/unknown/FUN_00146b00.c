#include "unknown.h"

void fspad_PadSetRepeat(int port, int slot, unsigned short mask, int delay, int interval)
{
    int i;
    Unknown00782200 *pad = &D_00782200[port * 4 + slot];

    pad->repeatMask |= mask;
    for (i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            pad->repeat[i].delay = delay;
            pad->repeat[i].interval = interval;
            pad->repeat[i].timer = 0;
            pad->repeat[i].state = 0;
        }
    }
}
