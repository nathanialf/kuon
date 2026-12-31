#include "unknown.h"

int AddAnimFrame(Unknown00131560 *animation, float step)
{
    Unknown00131560Frame *frame = animation->header->frame;

    animation->previous = animation->time;
    animation->time += step;
    if (animation->time >= animation->end) {
        if (animation->loop) {
            animation->time = animation->start + animation->time - animation->end;
            animation->frame = animation->header->frame;
        } else {
            animation->time = animation->end;
        }
    }
    if (animation->time >= animation->length) {
        animation->time = animation->length;
        return 0;
    }
    while (animation->time >= (unsigned int)frame[1].time) {
        frame++;
    }
    animation->frame = frame;
    return 1;
}
