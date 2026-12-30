/* libmpeg.a(mpeg.o), first part: the entry points up to the callback
 * registration, which reads the gp register and is not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <string.h>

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
    p->cb[0].func = 0;
    p->cb[1].func = 0;
    p->cb[4].func = 0;
    p->cb[5].func = 0;
    p->cb[6].func = 0;
    p->ptm = -1;
    p->cb[2].func = _defStopDMA;
    p->cb[3].func = _defRestartDMA;
    p->strCb = (struct StrCb *)_alalcAlloc(p, &p->heap, 0x800, 8);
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
    _sendDataToIPU(mp->sys, data, (size + 0x13) / 16 * 16);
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

int sceMpegGetPictureRAW8(sceMpeg *mp, unsigned int buf, int size, int a3)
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
