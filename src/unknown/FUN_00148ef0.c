#include "unknown.h"

int fssdsynthRemoveReverb(int index)
{
    Unknown00784cd0 *stream;

    if (index < 0 || index > 4) {
        return -1;
    }
    stream = &D_00784950.stream[index];
    if (stream->handle == -1) {
        return -1;
    }
    stream->handle = -1;
    return 0;
}
