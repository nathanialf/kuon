/* libmpeg.a(mpeg.o): the library's entry points, the callbacks, the work
 * area's allocator and the picture loop */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <string.h>

static int _getpic(sceMpeg *mp);
static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit);
static int _decodeOrSkip(sceMpeg *mp, int count, int limit);
static int _decodeOrSkipField(sceMpeg *mp, int count, int limit);

int sceMpegInit(void)
{
    int on = DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR &= 0xFFFFFEFF;
    *D4_CHCR &= 0xFFFFFEFF;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    sceIpuInit();
    return 1;
}

int sceMpegCreate(sceMpeg *mp, void *buf, int size)
{
    MpegSys *p;
    unsigned int n;

    memset(buf, 0, size);
    p = (MpegSys *)((((unsigned int)buf + 3) >> 2) << 2);
    n = size - ((char *)p - (char *)buf);

    if (n < sizeof(MpegSys)) {
        _Error(p, "The size of work area is too small");
        return 0;
    }
    mp->sys = p;
    _alalcInit(&p->heap, (int)(p + 1), n - sizeof(MpegSys));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    p->centerOffX[0] = 0;
    p->centerOffX[1] = 0;
    p->centerOffX[2] = 0;
    p->centerOffY[0] = 0;
    p->centerOffY[1] = 0;
    p->centerOffY[2] = 0;
    p->dispWidth = 0;
    p->dispHeight = 0;
    p->picStructure = 0;
    p->imageBuff = 0;
    p->buffWidth = 0;
    p->buffHeight = 0;
    p->buffSize = 0;
    p->brokenLink = 0;
    p->ptmState = 0;
    p->cb[sceMpegCbError].func = 0;
    p->cb[sceMpegCbNodata].func = 0;
    p->cb[sceMpegCbBackground].func = 0;
    p->cb[sceMpegCbTimeStamp].func = 0;
    p->cb[sceMpegCbStr].func = 0;
    p->ptm = -1;
    p->cb[sceMpegCbStopDMA].func = _defStopDMA;
    p->cb[sceMpegCbRestartDMA].func = _defRestartDMA;
    p->strCb = (struct StrCb *)_alalcAlloc(p, &p->heap, 2048, 8);
    p->nStrCb = 0;
    p->frameBuff[0] = 0;
    p->frameBuff[1] = 0;
    p->frameBuff[2] = 0;
    p->usePtsGap = 0;
    p->ptsGap = 0;
    p->lastPts = -1;
    p->lastShow = 0;
    p->halfCount = 0;
    p->frameBase = 0;
    p->csc = 1;
    p->ni = -1;
    p->np = -1;
    p->nb = -1;
    p->mp = mp;
    _clearOnce(p);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    p->forwFrame = &p->refFrame0;
    p->backFrame = &p->refFrame1;
    p->zFrame = &p->refFrame2;
    p->forwTop = &p->refTop0;
    p->backTop = &p->refTop1;
    p->zTop = &p->refTop2;
    p->forwBot = &p->refBot0;
    p->backBot = &p->refBot1;
    p->zBot = &p->refBot2;
    _alalcSetDynamic(&p->heap);
    p->trFrameNumberA = -1;
    p->refBlockp = 0x70003600;
    p->tmpRefBase = 0;
    p->tmpRefGOPreset = 0;
    return 1;
}

int sceMpegDelete(sceMpeg *m)
{
    return 1;
}

int sceMpegAddBs(sceMpeg *mp, int data, int size)
{
    _sendDataToIPU(mp->sys, data, (size + 19) / 16 * 16);
    return 1;
}

int sceMpegGetPicture(sceMpeg *mp, unsigned int buf, int size)
{
    MpegSys *p = mp->sys;
    buf = (buf & 0x0FFFFFFF) | 0x20000000;
    p->csc = 1;
    p->imageBuff = buf;
    p->buffSize = size;
    p->buffHeight = 0;
    p->buffWidth = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int buf, int size)
{
    MpegSys *p = mp->sys;
    p->buffSize = size;
    p->imageBuff = (buf & 0x0FFFFFFF) | 0x20000000;
    p->csc = 0;
    p->buffHeight = 0;
    p->buffWidth = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8xy(sceMpeg *mp, unsigned int buf, int mbw, int mbh)
{
    MpegSys *p = mp->sys;
    int prod;
    p->buffHeight = mbh << 4;
    p->imageBuff = (buf & 0x0FFFFFFF) | 0x20000000;
    prod = mbw * mbh;
    p->buffSize = prod;
    p->buffWidth = mbw << 4;
    p->csc = 0;
    return _getpic(mp);
}

/* the picture loop gives up at the next check */
void sceMpegGetPictureAbort(sceMpeg *mp)
{
    mp->sys->isAborted = 1;
}

void sceMpegSetDecodeMode(sceMpeg *mp, int ni, int np, int nb)
{
    MpegSys *p = mp->sys;
    p->ni = ni;
    p->np = np;
    p->nb = nb;
}

void sceMpegGetDecodeMode(sceMpeg *mp, int *ni, int *np, int *nb)
{
    MpegSys *p = mp->sys;
    *ni = p->ni;
    *np = p->np;
    *nb = p->nb;
}

int sceMpegIsEnd(sceMpeg *mp)
{
    return mp->sys->isEnd;
}

int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    return p->refCount == 0;
}

int sceMpegReset(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    p->isAborted = 0;
    p->isEnd = 0;
    p->refCount = 0;
    p->outState = 0;
    mp->frameCount = 0;
    p->lastPts = -1;
    p->frameBase = 0;
    _clearEach(p);
    p->totalFrames = 0;
    _initSeqAgain(p);
    return 1;
}

int sceMpegClearRefBuff(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    if (p->forwFrame != 0)
        p->forwFrame->decoded = 0;
    if (p->forwTop != 0)
        p->forwTop->decoded = 0;
    if (p->forwBot != 0)
        p->forwBot->decoded = 0;
    if (p->backFrame != 0)
        p->backFrame->decoded = 0;
    if (p->backTop != 0)
        p->backTop->decoded = 0;
    if (p->backBot != 0)
        p->backBot->decoded = 0;
    return 1;
}

/* gives the function of a callback type; answers the one before */
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *data)
{
    MpegSys *p = mp->sys;
    sceMpegCallback old = p->cb[type].func;

    p->cb[type].func = func;
    p->cb[type].data = data;
    __asm__ __volatile__("move %0, $28" : "=r"(p->cb[type].gp) : : "memory");
    return old;
}

/* runs the callback of the type cbdata names, under its own gp */
int _dispatchMpegCallback(sceMpeg *mp, sceMpegCbData *cbdata)
{
    int ret = 0;
    unsigned int old;

    if (mp != 0) {
        MpegSys *p = mp->sys;
        if (p != 0) {
            sceMpegCallback func = p->cb[cbdata->type].func;
            if (func != 0) {
                __asm__ __volatile__("move %0, $28\n\tmove $28, %1"
                                     : "=&r"(old)
                                     : "r"(p->cb[cbdata->type].gp)
                                     : "memory");
                ret = func(mp, cbdata, p->cb[cbdata->type].data);
                __asm__ __volatile__("move $28, %0" : : "r"(old) : "memory");
            }
        }
    }
    return ret;
}

int _dispatchMpegCbNodata(sceMpeg *mp)
{
    sceMpegCbData cbdata;

    cbdata.type = sceMpegCbNodata;
    _dispatchMpegCallback(mp, &cbdata);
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

/* answers the horizontal offsets too: the library's own mistake */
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

/* decodes pictures until one is output or the stream ends */
static int _getpic(sceMpeg *mp)
{
    int code = 1;
    int ret = 0;
    MpegSys *p = mp->sys;
    int buff = p->imageBuff;

    p->isEnd = 0;
    if ((buff & 63) != 0) {
        _Error1(p, "image buffer needs to be aligned to 64byte boundary(0x%08x)", buff);
        return -1;
    }
    if (p->isAborted) {
        scePrintf("Need to re-setup libipu since sceMpegGetPicture was aborted\n");
        return -1;
    }
    p->isOutputPicture = 0;
    do {
        if (ret != -1) {
            do {
                code = _nextHeader(p);
                if (code < 0) {
                    return -1;
                }
            } while (code != 0 && p->picture_structure != p->picStructure && p->isMpeg2 != 0);
        }
        switch (code) {
        case 0:
            _sceMpegFlush(mp);
            p->isEnd = 1;
            break;
        case 1:
            p->bCount = 0;
            p->pCount = 0;
            p->iCount = 0;
            ret = _decodeOrSkip(mp, 0, p->ni);
            p->iCount = p->iCount + 1;
            break;
        case 2:
            ret = _decodeOrSkip(mp, p->pCount, p->np);
            p->pCount = p->pCount + 1;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, p->bCount, p->nb);
            p->bCount = p->bCount + 1;
            break;
        }
        if (p->isAborted) {
            scePrintf("sceMpegGetPicture is aborted\n");
            return -1;
        }
        if (p->isOutputPicture) {
            break;
        }
    } while (p->isEnd == 0);
    return 1;
}

static int _decodeOrSkipFrame(sceMpeg *mp, int count, int limit)
{
    int skip = 0;
    int ret;
    MpegSys *p = mp->sys;

    if (limit == -1 || count < limit) {
        int ok;
        int decoded;

        if (p->outState == 0) {
            mp->frameCount = 0;
            p->outState = 1;
        }
        ok = _updateRefImage(p, 0);
        decoded = 0;
        if (ok != 0) {
            decoded = _decPicture(p) != 0;
        }
        ret = decoded;
    } else {
        ret = _updateRefImage(p, 0);
        _dispatchMpegCbNodata(mp);
        skip = 1;
    }
    if (p->isAborted) {
        return 0;
    }
    _outputFrame(p, p->totalFrames, p->refCount);
    if (p->picture_structure != 3 && skip == 0) {
        p->isSecondField = p->isSecondField == 0;
    }
    mp->frameCount = p->totalFrames - p->frameBase;
    if (p->isSecondField == 0) {
        p->totalFrames++;
        p->refCount++;
    }
    return ret;
}

static int _decodeOrSkip(sceMpeg *mp, int count, int limit)
{
    if (mp->sys->picture_structure != 3) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

static int _decodeOrSkipField(sceMpeg *mp, int count, int limit)
{
    int dec = 0;
    int ret;
    int want;
    int ok;
    MpegSys *p = mp->sys;

    p->isSecondField = 0;
    if (limit == -1 || count < limit) {
        dec = 1;
    }
    if (p->outState == 0) {
        mp->frameCount = 0;
        p->outState = 1;
    }
    if (_updateRefImage(p, 0) != 0 && dec != 0) {
        _decPicture(p);
    }
    if (p->isAborted) {
        return 0;
    }
    p->isSecondField = 1;
    if (_nextHeader(p) == 0) {
        _sceMpegFlush(mp);
        p->isEnd = 1;
        return 0;
    }
    want = 2;
    if (p->picStructure != 1) {
        want = 1;
    }
    if (p->picture_structure != want) {
        return -1;
    }
    ret = 0;
    ok = 0;
    if (_updateRefImage(p, 1) != 0) {
        ok = 1;
    }
    if (ok != 0 && dec != 0) {
        if (_decPicture(p) != 0) {
            ret = 1;
        }
    }
    if (p->isAborted) {
        return 0;
    }
    _outputFrame(p, p->totalFrames, p->refCount);
    p->isSecondField = 0;
    mp->frameCount = p->totalFrames - p->frameBase;
    p->totalFrames++;
    p->refCount++;
    if (dec == 0) {
        _dispatchMpegCbNodata(mp);
    }
    return ret;
}

int _sceMpegFlush(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    int ret = 0;

    if (p->refCount != 0 && p->outState != 0) {
        _lastFrame(p);
        mp->frameCount = p->totalFrames - p->frameBase;
        p->refCount = 0;
        ret = 1;
    }
    return ret;
}
