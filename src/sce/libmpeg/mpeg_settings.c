/* libmpeg.a(mpeg.o), middle: the settings and the arena allocator, from the
 * end of the callback dispatch to _getpic, which are not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

int _dispatchMpegCbNodata(sceMpeg *mp)
{
    int buf[8];
    buf[0] = 1;
    _dispatchMpegCallback(mp, buf);
    return 1;
}

int sceMpegSetDefaultPtsGap(sceMpeg *mp, long long gap)
{
    MpegSys *p = mp->sys;
    p->usePtsGap = 1;
    p->ptsGap = gap;
    return 1;
}

int sceMpegResetDefaultPtsGap(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    p->usePtsGap = 0;
    p->ptsGap = 0;
    return 1;
}

int sceMpegSetImageBuff(sceMpeg *mp, int buff)
{
    MpegSys *q = mp->sys;
    q->imageBuff = buff;
    return 1;
}

int sceMpegDispWidth(sceMpeg *mp)
{
    return mp->sys->dispWidth;
}

int sceMpegDispHeight(sceMpeg *mp)
{
    return mp->sys->dispHeight;
}

int *sceMpegDispCenterOffX(sceMpeg *mp)
{
    return mp->sys->centerOffX;
}

/* returns the horizontal offsets too, as the ROM's code does */
int *sceMpegDispCenterOffY(sceMpeg *mp)
{
    return mp->sys->centerOffX;
}

int sceSetBrokenLink(sceMpeg *mp, int pending)
{
    MpegSys *p = mp->sys;
    int old = p->brokenLink;
    p->brokenLink = pending;
    return old;
}

int sceSetPtm(sceMpeg *mp, long long ptm)
{
    MpegSys *p = mp->sys;
    p->ptm = ptm;
    p->ptmState = 1;
    return 1;
}

void _alalcInit(MpegHeap *heap, int base, int size)
{
    heap->base = base;
    heap->size = size;
    heap->cur = base;
    heap->dynamic = base;
}

void _alalcSetDynamic(MpegHeap *heap)
{
    heap->dynamic = heap->cur;
}

void _alalcFree(MpegHeap *heap)
{
    heap->cur = heap->dynamic;
}

int _alalcAlloc(MpegSys *p, MpegHeap *heap, int size, unsigned int align)
{
    unsigned int rounded;
    unsigned int total;
    rounded = ((heap->cur + align - 1) / align) * align;
    total = rounded + size;
    if (heap->base + heap->size >= total) {
        heap->cur = total;
        return rounded;
    }
    _Error(p, "work area size is too small");
    return 0;
}

int _alalcRest(MpegHeap *heap)
{
    return heap->base + heap->size - heap->cur;
}
