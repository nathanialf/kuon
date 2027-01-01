/* libmpeg.a(init.o): the decoder state resets, the error reporting, the
 * bitstream DMA and the sequence-level header parsers. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

static void _initRefImages(RefImage *frame0, RefImage *frame1, RefImage *frame2, RefImage *top0,
                           RefImage *top1, RefImage *top2, RefImage *bot0, RefImage *bot1,
                           RefImage *bot2, int y, int cb, int cr, int width, int height);
static void _setDefaultQM(MpegSys *p, int cmd, unsigned char *qm);

void _initSeqAgain(MpegSys *p)
{
    p->isMpeg2 = 0;
    _ipuSetMPEG1(1);
}

void _lastFrame(MpegSys *p)
{
    int frame = p->totalFrames;

    if (p->isSecondField) {
        _Error(p, "the second field is missing");
        p->isSecondField = 0;
        return;
    }
    if (p->picture_structure == 3) {
        _dispRefImage(p, p->backFrame, frame - 1);
    } else {
        _dispRefImageField(p, p->backTop, p->backBot, frame - 1);
    }
    p->isSecondField = 0;
}

/* the macroblock state's buffers are laid out in the scratchpad */
void _clearOnce(MpegSys *p)
{
    int spr = 0x70000000;

    _ipuSetMPEG1(1);
    p->mbcont.rec[0].refBuf = spr;
    p->mbcont.rec[0].ipuBuf = spr + 6144;
    p->mbcont.rec[1].refBuf = spr + 6912;
    p->mbcont.rec[1].ipuBuf = spr + 13056;
    p->mbcont.cur = 0;
}

void _clearEach(MpegSys *p)
{
    int on;

    p->sp_dcr = 0;
    p->isTop32dirty = 1;
    on = DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = 0;
    *D4_CHCR = 0;
    *D9_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    *D9_QWC = 0;
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
}

void _ErrMessage(char *msg)
{
    scePrintf("[MPEG ERROR]%s\n", msg);
}

void _Error1(MpegSys *p, char *fmt, int val)
{
    char buf[256];

    sprintf(buf, fmt, val);
    _Error(p, buf);
}

void _Error(MpegSys *p, char *msg)
{
    sceMpeg *mp = p->mp;

    if (mp != 0 && p != 0 && p->cb[sceMpegCbError].func != 0) {
        sceMpegCbDataError cbdata;

        cbdata.type = sceMpegCbError;
        cbdata.errMessage = msg;
        _dispatchMpegCallback(mp, (sceMpegCbData *)&cbdata);
        return;
    }
    _ErrMessage(msg);
}

void _sendDataToIPU(MpegSys *p, int data, int size)
{
    unsigned int tags = (((unsigned int)p->ipuTags + 15) >> 4) << 4;
    long long *tag = (long long *)tags;

    while (size > 0) {
        int len = size > 0xFFF40 ? 0xFFF40 : size;
        int addr = data & 0x0FFFFFFF;
        int id;
        int qwc;

        size -= len;
        id = size != 0 ? 3 : 0;
        qwc = (len + 15) / 16;
        *tag = ((long long)addr << 32) | ((long long)id << 28) | (unsigned int)qwc;
        __asm__ __volatile__("sync");
        data += len;
        tag += 2;
    }
    FlushCache(0);
    {
        int on = DIntr();

        *D4_TADR = tags & 0x0FFFFFFF;
        *D4_QWC = 0;
        *D4_CHCR = 0x105;
        if (on) {
            EIntr();
        }
    }
}

static int _RefImageInit(RefImage *img, int width, int height)
{
    img->width = width;
    img->height = height;
    img->widthMB = width >> 4;
    img->heightMB = height >> 4;
    return 1;
}

void _sequenceHeader(MpegSys *p)
{
    unsigned int v;

    p->picStructure = 0;
    v = _nextBit(p, 32);
    p->vertical_size = (v >> 8) & 0xFFF;
    p->horizontal_size = v >> 20;
    if (p->vertical_size > 2800) {
        _Error(p, "vertical size > 2800");
    }
    v = _nextBit(p, 30);
    p->vbv_buffer_size_value = (v >> 1) & 0x3FF;
    p->bit_rate_value = v >> 12;
    if ((p->load_intra_quantizer_matrix = _nextBit(p, 1)) != 0) {
        _waitIpuIdle(p);
        _sendIpuCommand(p, 0x50000000);
        _waitIpuIdle(p);
    } else {
        _setDefaultQM(p, 0x50000000, _defIQM);
    }
    if ((p->load_non_intra_quantizer_matrix = _nextBit(p, 1)) != 0) {
        _waitIpuIdle(p);
        _sendIpuCommand(p, 0x58000000);
        _waitIpuIdle(p);
    } else {
        _setDefaultQM(p, 0x58000000, _defNIQM);
    }
    _extensionAndUserData(p);
    _initSeq(p->mp);
}

void _initSeq(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    int width, height;

    if (p->isMpeg2 == 0) {
        p->progressive_sequence = 1;
        p->chroma_format = 1;
        p->progressive_frame = 1;
        p->picture_structure = 3;
        p->frame_pred_frame_dct = 1;
        p->matrix_coefficients = 5;
    }
    p->widthMB = (p->horizontal_size + 15) >> 4;
    p->heightMB = (p->isMpeg2 != 0 && p->progressive_sequence == 0)
                      ? ((p->vertical_size + 31) >> 5) * 2
                      : (p->vertical_size + 15) >> 4;
    width = p->widthMB * 16;
    height = p->heightMB * 16;
    if (width != mp->width || height != mp->height) {
        MpegHeap *heap;
        unsigned int size;

        mp->width = width;
        mp->height = height;
        heap = &p->heap;
        size = (unsigned int)(width * 384 * height) >> 8;
        _alalcFree(heap);
        p->frameBuff[0] = _alalcAlloc(p, heap, size, 64);
        p->frameBuff[1] = _alalcAlloc(p, heap, size, 64);
        p->frameBuff[2] = _alalcAlloc(p, heap, size, 64);
        _initRefImages(&p->refFrame0, &p->refFrame1, &p->refFrame2, &p->refTop0, &p->refTop1,
                       &p->refTop2, &p->refBot0, &p->refBot1, &p->refBot2, p->frameBuff[0],
                       p->frameBuff[1], p->frameBuff[2], width, height);
        _RefImageInit(&p->refFrame0, width, height);
        _RefImageInit(&p->refFrame1, width, height);
        _RefImageInit(&p->refFrame2, width, height);
        _RefImageInit(&p->refTop0, width, height / 2);
        _RefImageInit(&p->refTop1, width, height / 2);
        _RefImageInit(&p->refTop2, width, height / 2);
        _RefImageInit(&p->refBot0, width, height / 2);
        _RefImageInit(&p->refBot1, width, height / 2);
        _RefImageInit(&p->refBot2, width, height / 2);
    }
}

/* The uncached alias of a frame buffer address, an inline helper computed
 * afresh at each of its three uses; the helper's name is ours. */
static inline int _uncachedAddr(int addr) /* derived name */
{
    return (addr & 0x0FFFFFFF) | 0x20000000;
}

static void _initRefImages(RefImage *frame0, RefImage *frame1, RefImage *frame2, RefImage *top0,
                           RefImage *top1, RefImage *top2, RefImage *bot0, RefImage *bot1,
                           RefImage *bot2, int y, int cb, int cr, int width, int height)
{
    int size = width * height;

    frame0->buf = _uncachedAddr(y);
    frame1->buf = _uncachedAddr(cb);
    frame2->buf = _uncachedAddr(cr);
    top0->buf = _uncachedAddr(y);
    top1->buf = _uncachedAddr(cb);
    top2->buf = _uncachedAddr(cr);
    bot0->buf = _uncachedAddr(y + size / 512 * 384);
    bot1->buf = _uncachedAddr(cb + size / 512 * 384);
    bot2->buf = _uncachedAddr(cr + size / 512 * 384);
}

static void _setDefaultQM(MpegSys *p, int cmd, unsigned char *qm)
{
    sceMpegCbData cbdata;
    int on;

    cbdata.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(p->mp, &cbdata);
    _waitIpuIdle(p);
    *IPU_CMD = 0;
    _waitIpuIdle(p);
    /* channel 4 (to IPU) sends the four quadwords of the matrix */
    on = DIntr();
    *D4_MADR = (int)qm & 0x0FFFFFFF;
    *D4_QWC = 4;
    *D4_CHCR = 0x101;
    if (on) {
        EIntr();
    }
    _sendIpuCommand(p, cmd);
    _waitIpuIdle(p);
    cbdata.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(p->mp, &cbdata);
}

void _sequenceExtension(MpegSys *p)
{
    unsigned int v;
    unsigned int profile;
    int horiz_ext;
    int vert_ext;
    int bit_rate_ext;
    int vbv_ext;

    p->isMpeg2 = 1;
    _ipuSetMPEG1(0);
    v = _nextBit(p, 28);
    bit_rate_ext = (v >> 1) & 0xFFF;
    p->chroma_format = (v >> 17) & 3;
    vert_ext = (v >> 13) & 3;
    horiz_ext = (v >> 15) & 3;
    if (p->chroma_format != 1) {
        _Error(p, "_chroma_format needs to be 1: 420");
    }
    p->progressive_sequence = (v >> 19) & 1;
    profile = v >> 20;
    v = _nextBit(p, 16);
    vbv_ext = v >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44) {
        _Error(p, "Unsupported profile/level");
    }
    p->horizontal_size = (horiz_ext << 12) | (p->horizontal_size & 0xFFF);
    p->vertical_size = (vert_ext << 12) | (p->vertical_size & 0xFFF);
    p->bit_rate_value = p->bit_rate_value + (bit_rate_ext << 18);
    p->vbv_buffer_size_value = p->vbv_buffer_size_value + (vbv_ext << 10);
}

void _sequenceDisplayExtension(MpegSys *p)
{
    _nextBit(p, 3);
    if (_nextBit(p, 1) != 0) {
        _nextBit(p, 8);
        _nextBit(p, 8);
        p->matrix_coefficients = _nextBit(p, 8);
    }
    p->display_horizontal_size = _nextBit(p, 14);
    _nextBit(p, 1);
    p->display_vertical_size = _nextBit(p, 14);
}

void _sequenceScalableExtension(MpegSys *p)
{
    _Error(p, "_sequenceScalableExtension() is not implemented");
}

void _unknown_extension(MpegSys *p)
{
    _Error(p, "Unknown Extension");
}

void _pictureSpatialScalableExtension(MpegSys *p)
{
    _Error(p, "_pictureSpatialScalableExtension is not supported");
}

void _pictureTemporalScalableExtension(MpegSys *p)
{
    _Error(p, "_pictureTemporalScalableExtension is not supported");
}
