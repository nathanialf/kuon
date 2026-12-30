#include "unknown.h"

void FUN_00131560(Unknown00131560 *animation, float time)
{
    Unknown00131560Frame *frame = animation->header->frame;
    unsigned int i;
    unsigned int count;

    if (time > animation->length) {
        animation->time = animation->length;
    } else {
        animation->time = time;
    }
    animation->previous = animation->time - 1.0f;
    count = animation->header->count - 1;
    for (i = 0; i < count; i++) {
        if (time <= (unsigned int)frame[1].time) {
            break;
        }
        frame++;
    }
    animation->frame = frame;
}
