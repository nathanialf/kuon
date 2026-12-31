#include "unknown.h"

int fssdsynthAddReverb(int id, short a, short b, short c, short d, short e, short f, int handle)
{
    Unknown00784cd0 *stream = D_00784950.stream;
    int i;
    int index;

    for (i = 0; i < 4; i++) {
        if (stream->handle == -1) {
            index = i;
            break;
        }
        stream++;
    }
    if (i >= 4) {
        return -2;
    }
    stream->handle = handle;
    stream->id = id | 0x100;
    stream->a = a;
    stream->b = b;
    stream->c = c;
    stream->d = d;
    stream->e = e;
    stream->f = f;
    return index;
}
