#include "unknown.h"

void _fspad_SetRepeatData(Unknown00782200 *pad)
{
    unsigned short mask;
    Unknown00782200Repeat *repeat;
    int i;

    pad->repeated = 0;
    for (i = 0; i < 16; i++) {
        mask = 1 << i;
        if (!(pad->repeatMask & mask)) {
            continue;
        }
        repeat = &pad->repeat[i];
        if (!(pad->held & mask)) {
            repeat->state = 0;
        } else if (pad->pressed & mask) {
            pad->repeated |= mask;
            repeat->state = 1;
            repeat->timer = repeat->delay;
        } else {
            if (--repeat->timer <= 0) {
                pad->repeated |= mask;
                repeat->state = 2;
                repeat->timer = repeat->interval;
            }
        }
    }
}
