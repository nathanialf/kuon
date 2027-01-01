/* libmpeg.a(bit.o): the 64 bit reader the PSS demultiplexer parses packets
 * with. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

static void _sysbitFlush(SysBit *bs, int n);

void _sysbitInit(SysBit *bs, unsigned char *base, unsigned char *wrap, int size)
{
    bs->base = base;
    bs->p = base;
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos = 0;
    bs->wrap = wrap;
    bs->end = wrap + size;
    bs->size = size;
    _sysbitFlush(bs, 0);
}

int _sysbitNext(SysBit *bs, int n)
{
    return bs->buf >> (64 - n);
}

static void _sysbitFlush(SysBit *bs, int n)
{
    bs->buf <<= n;
    bs->cnt -= n;
    while (bs->cnt < 57) {
        bs->buf |= (long long)*bs->p++ << (56 - bs->cnt);
        if (bs->p >= bs->end) {
            bs->p = bs->wrap;
        }
        bs->cnt += 8;
    }
    bs->pos += n;
}

int _sysbitGet(SysBit *bs, int n)
{
    int ret = _sysbitNext(bs, n);
    _sysbitFlush(bs, n);
    return ret;
}

int _sysbitMarker(SysBit *bs)
{
    int ret = _sysbitNext(bs, 1);
    _sysbitFlush(bs, 1);
    return ret;
}

void _sysbitJump(SysBit *bs, int bytes)
{
    bs->buf = 0;
    bs->cnt = 0;
    bs->pos += bytes << 3;
    bs->p = bs->base + (bs->pos >> 3);
    if (bs->p >= bs->end) {
        bs->p -= bs->size;
    }
    _sysbitFlush(bs, 0);
}

unsigned char *_sysbitPtr(SysBit *bs, int bits)
{
    unsigned char *p = bs->base + (bits >> 3);

    if (p >= bs->end) {
        p -= bs->size;
    }
    return p;
}
