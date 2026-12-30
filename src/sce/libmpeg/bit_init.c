/* libmpeg.a(bit.o), first part: the reader's set-up.  _sysbitNext, between
 * this part and bit.c, is not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

void _sysbitInit(int *bs, int base, int wrap, int size)
{
    bs[2] = base;
    bs[3] = base;
    *(long long *)bs = 0;
    bs[4] = 0;
    *(long long *)(bs + 6) = 0;
    bs[8] = wrap;
    bs[9] = wrap + size;
    bs[0xA] = size;
    _sysbitFlush((SysBit *)bs, 0);
}
