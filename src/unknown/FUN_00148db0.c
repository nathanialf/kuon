#include "unknown.h"

void sub_SeStreamNoteOn(unsigned char *out, int voice, unsigned char channel, int a, int b, int c,
                        int d, unsigned short e)
{
    unsigned int id;

    out[0] = 254;
    out[1] = 1;
    id = voice + 0x10000000;
    out[2] = id;
    out[3] = id >> 8;
    out[4] = id >> 16;
    out[5] = id >> 24;
    out[6] = (channel & 15) | 0xa0;
    out[7] = a;
    out[8] = b;
    out[9] = c;
    out[10] = d;
    out[11] = e & 127;
    out[12] = (e >> 7) & 127;
}
