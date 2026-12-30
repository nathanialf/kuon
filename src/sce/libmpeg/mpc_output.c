/* libmpeg.a(mpc.o), part: the picture-level parsers after
 * _pictureCodingExtension, the reference image bookkeeping and the output
 * path. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

void _extrainfo(MpegSys *p)
{
    while (_nextBit(p, 1) != 0) {
        _flushBuf(p, 8);
    }
}

void _updateTempTackData(MpegSys *p, int temporal_reference)
{
    int wrapped = 0;
    int lastRef = 0;

    if (p->picture_coding_type != 3 && temporal_reference != lastRef) {
        if (wrapped != 0) {
            wrapped = 0;
            p->tmpRefBase += 1024;
        }
        if (temporal_reference < lastRef && p->tmpRefGOPreset == 0) {
            wrapped = 1;
        }
        p->tmpRefGOPreset = 0;
        lastRef = temporal_reference;
    }
    p->trFrameNumber = p->tmpRefBase + temporal_reference;
    if (wrapped != 0 && lastRef >= temporal_reference) {
        p->trFrameNumber = p->tmpRefBase + temporal_reference + 1024;
    }
    p->trFrameNumberA = p->trFrameNumberA < p->trFrameNumber ? p->trFrameNumber : p->trFrameNumberA;
}

void _groupOfPicturesHeader(MpegSys *p)
{
    p->brokenLink = 0;
    p->tmpRefBase = p->trFrameNumberA + 1;
    p->tmpRefGOPreset = 1;
    _nextBit(p, 1);
    _nextBit(p, 5);
    _nextBit(p, 6);
    _nextBit(p, 1);
    _nextBit(p, 6);
    _nextBit(p, 6);
    p->closed_gop = _nextBit(p, 1);
    p->broken_link = _nextBit(p, 1);
    _extensionAndUserData(p);
}

void _quantMatrixExtension(MpegSys *p)
{
    if ((p->load_intra_quantizer_matrix = _nextBit(p, 1)) != 0) {
        _waitIpuIdle(p);
        _sendIpuCommand(p, 0x50000000);
        _waitIpuIdle(p);
    }
    if ((p->load_non_intra_quantizer_matrix = _nextBit(p, 1)) != 0) {
        _waitIpuIdle(p);
        _sendIpuCommand(p, 0x58000000);
        _waitIpuIdle(p);
    }
    if (_nextBit(p, 1) != 0) {
        _Error(p, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (_nextBit(p, 1) != 0) {
        _Error(p, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}

void _pictureDisplayExtension(MpegSys *p)
{
    int n;
    int i;

    if (p->progressive_sequence != 0) {
        if (p->repeat_first_field != 0) {
            n = p->top_field_first != 0 ? 3 : 2;
        } else {
            n = 1;
        }
    } else {
        if (p->picture_structure != 3) {
            n = 1;
        } else {
            n = p->repeat_first_field != 0 ? 3 : 2;
        }
    }
    for (i = 0; i < n; i++) {
        p->frame_center_horizontal_offset[i] = _nextBit(p, 16);
        _nextBit(p, 1);
        p->frame_center_vertical_offset[i] = _nextBit(p, 16);
        _nextBit(p, 1);
    }
}

void _copyrightExtension(MpegSys *p)
{
    _nextBit(p, 1);
    _nextBit(p, 8);
    _nextBit(p, 1);
    /* seven reserved bits, then the marker bit before each field */
    _nextBit(p, 7);
    _nextBit(p, 1);
    _nextBit(p, 20);
    _nextBit(p, 1);
    _nextBit(p, 22);
    _nextBit(p, 1);
    _nextBit(p, 22);
}

int _decPicture(MpegSys *p)
{
    RefImage *img;
    int r;

    if (p->picture_structure == 3 && p->isSecondField != 0) {
        _Error(p, "odd number of field pictures");
        p->isSecondField = 0;
    }
    switch (p->picture_structure) {
    case 3:
        img = p->curFrame;
        break;
    case 1:
        img = p->curTop;
        break;
    case 2:
        img = p->curBot;
        break;
    default:
        img = p->curFrame;
        _Error(p, "unknown picture sutructure");
        break;
    }
    r = _pictureData0(p);
    if (r != 0) {
        img->decoded = 1;
    }
    return r;
}

void _outputFrame(MpegSys *p, int frame, int refCount)
{
    if (refCount != 0) {
        RefImage *top;
        RefImage *bot;

        if (p->picture_structure == 3) {
            if (p->picture_coding_type == 3) {
                top = p->zFrame;
            } else {
                top = p->forwFrame;
            }
            _dispRefImage(p, top, frame - 1);
        } else {
            if (p->picture_coding_type == 3) {
                top = p->zTop;
                bot = p->zBot;
            } else {
                top = p->forwTop;
                bot = p->forwBot;
            }
            _dispRefImageField(p, top, bot, frame - 1);
        }
    }
    if (p->ptmState == 1) {
        p->ptmState = 2;
    }
}

/* The reference images are record pointers.  The two 64-bit stamps are
   written through the record seen as long longs. */
int _updateRefImage(MpegSys *p, int second)
{
    RefImage *out = 0;
    int ret = 0;
    int n = p->picture_structure == 3 ? 2 : 4;

    if (p->picture_coding_type == 3) {
        p->curFrame = p->zFrame;
        p->curTop = p->zTop;
        p->curBot = p->zBot;
        if (p->iCount + p->pCount >= n) {
            p->brokenLink = 0;
            p->broken_link = 0;
            p->closed_gop = 0;
        }
        if ((p->brokenLink != 0 || p->broken_link != 0) && p->closed_gop == 0) {
            p->forwFrame->decoded = 0;
            p->forwTop->decoded = 0;
            p->forwBot->decoded = 0;
        }
        p->brokenLink = 0;
        p->broken_link = 0;
        if (p->picture_structure == 3) {
            if ((p->forwFrame->decoded == 1 || p->closed_gop != 0) && p->backFrame->decoded == 1) {
                ret = 1;
            }
        } else {
            if (((p->forwTop->decoded == 1 && p->forwBot->decoded == 1) || p->closed_gop != 0) &&
                p->backTop->decoded == 1 && p->backBot->decoded == 1) {
                ret = 1;
            }
        }
    } else {
        if (second == 0) {
            RefImage *t;
            t = p->forwFrame;
            p->forwFrame = p->backFrame;
            p->backFrame = t;
            t = p->forwTop;
            p->forwTop = p->backTop;
            p->backTop = t;
            t = p->forwBot;
            p->forwBot = p->backBot;
            p->backBot = t;
        }
        p->curFrame = p->backFrame;
        p->curTop = p->backTop;
        p->curBot = p->backBot;
        if (p->picture_structure == 3) {
            if (p->picture_coding_type != 2 || p->forwFrame->decoded == 1) {
                ret = 1;
            }
        } else {
            RefImage *q = p->picture_structure == 1 ? p->backBot : p->backTop;
            if (p->picture_coding_type != 2 || (second != 0 && q->decoded == 1) ||
                (p->forwTop->decoded == 1 && p->forwBot->decoded == 1)) {
                ret = 1;
            }
        }
    }
    switch (p->picture_structure) {
    case 3:
        out = p->curFrame;
        break;
    case 1:
        out = p->curTop;
        break;
    case 2:
        out = p->curBot;
        break;
    }
    out->decoded = 0;
    out->pts = p->headerPts;
    out->dts = p->headerDts;
    out->picture_coding_type = p->picture_coding_type;
    out->picture_structure = p->picture_structure;
    out->progressive_sequence = p->progressive_sequence;
    out->progressive_frame = p->progressive_frame;
    out->top_field_first = p->top_field_first;
    out->repeat_first_field = p->repeat_first_field;
    out->centerOffX[0] = p->frame_center_horizontal_offset[0];
    out->centerOffX[1] = p->frame_center_horizontal_offset[1];
    out->centerOffX[2] = p->frame_center_horizontal_offset[2];
    out->centerOffY[0] = p->frame_center_vertical_offset[0];
    out->centerOffY[1] = p->frame_center_vertical_offset[1];
    out->centerOffY[2] = p->frame_center_vertical_offset[2];
    out->dispWidth = p->display_horizontal_size;
    out->dispHeight = p->display_vertical_size;
    return ret;
}

int _isOutSizeOK(MpegSys *p, RefImage *img)
{
    int h = p->buffHeight;
    int flag;
    if (h != 0) {
        flag = p->buffWidth >= img->width && h >= img->height;
    } else {
        flag = p->buffSize >= img->widthMB * img->heightMB;
    }
    if (flag == 0) {
        char buf[256];
        sprintf(buf, "Too small buffer size for %dx%d picture\n", img->width, img->height);
        _Error(p, buf);
    }
    return flag;
}

void _cpr8(MpegSys *p, RefImage *im)
{
    int n;
    int src = im->buf & 0x0FFFFFFF;
    int dst = p->imageBuff & 0x0FFFFFFF;
    int e;
    int sstride;
    int dstride;
    int qwc;
    int i;
    int j;

    if (p->picture_structure == 3 || p->buffHeight == 0) {
        e = p->buffHeight;
        sstride = im->heightMB * 0x180;
        qwc = sstride >> 4;
        if (e != 0) {
            dstride = (e >> 4) * 0x180;
        } else {
            dstride = sstride;
        }
        n = 1;
    } else {
        e = p->buffHeight;
        sstride = (im->heightMB >> 1) * 0x180;
        qwc = sstride >> 4;
        dstride = (e >> 4) * 0xC0;
        n = 2;
    }
    for (j = 0; j < n; j++) {
        int d = dst;
        int on;

        for (i = 0; i < im->widthMB; i++) {
            on = DIntr();
            *D9_SADR = 0;
            *D9_MADR = src;
            *D9_QWC = qwc;
            *D9_CHCR = 0x101;
            if (on) {
                EIntr();
            }
            while (*D9_CHCR & 0x100) {}
            on = DIntr();
            *D8_SADR = 0;
            *D8_MADR = d;
            *D8_QWC = qwc;
            *D8_CHCR = 0x100;
            if (on) {
                EIntr();
            }
            while (*D8_CHCR & 0x100) {}
            while (*D8_QWC != 0) {}
            d += dstride;
            src += sstride;
        }
        dst += p->buffSize * 0xC0;
    }
}

void _markOutput(MpegSys *p)
{
    if (p->outState != 2) {
        int v = p->totalFrames;
        p->outState = 2;
        p->frameBase = v;
    }
    p->isOutputPicture = 1;
}

void _getPtsDtsFlags(MpegSys *p, RefImage *img, long long *pts, long long *dts, long long *flags)
{
    long long t;
    int show;
    int last;
    int odd;
    int carry;

    if (p->usePtsGap != 0) {
        t = img->pts;
        if (t < 0 && (last = p->lastPts) >= 0) {
            show = (int)p->lastShow;
            odd = show & 1;
            carry = odd & (p->ptsGap & 1) & (p->halfCount & 1);
            *pts = last + ((int)((p->ptsGap * show) >> 1) + carry);
            if ((odd & p->ptsGap) != 0) {
                p->halfCount = p->halfCount + 1;
            }
        } else {
            *pts = t;
        }
    } else {
        *pts = img->pts;
    }
    if (p->ptmState == 2) {
        long long v = p->ptm;

        if (v >= 0) {
            *pts = v;
            p->ptmState = 0;
            p->ptm = -1;
        }
    }
    *dts = img->dts;
    *flags = ((long long)img->progressive_sequence << 8) |
             ((long long)img->progressive_frame << 7) | ((long long)img->top_field_first << 6) |
             ((long long)img->repeat_first_field << 5) | ((long long)img->picture_structure << 3) |
             img->picture_coding_type;
}

/* the display count of a picture by its repeat and field flags */
unsigned int _showCount[16] = {2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6};

void _dispRefImage(MpegSys *p, RefImage *img, int frame)
{
    _getPtsDtsFlags(p, img, &p->mp->pts, &p->mp->dts, &p->mp->flags);
    p->lastPts = p->mp->pts;
    p->lastShow = _showCount[(int)(p->mp->flags >> 5) & 0xF];
    p->dispWidth = img->dispWidth;
    p->dispHeight = img->dispHeight;
    p->centerOffX[0] = img->centerOffX[0];
    p->centerOffX[1] = img->centerOffX[1];
    p->centerOffX[2] = img->centerOffX[2];
    p->centerOffY[0] = img->centerOffY[0];
    p->centerOffY[1] = img->centerOffY[1];
    p->centerOffY[2] = img->centerOffY[2];
    if (_isOutSizeOK(p, img) != 0 && img->decoded == 1) {
        if (p->csc != 0) {
            _csc_storeRefImage(p, img);
        } else {
            _cpr8(p, img);
        }
        _markOutput(p);
    }
}

/* a field pair goes out as one frame: both fields' stamps on the handle, and
 * the stamp, show count and output geometry in the decoder record */
void _dispRefImageField(MpegSys *p, RefImage *top, RefImage *bot, int frame)
{
    RefImage *f;
    RefImage *s;
    int m = 0;

    if (p->picture_structure == 2) {
        f = top;
        s = bot;
        m = 0x40;
    } else {
        f = bot;
        s = top;
    }
    _getPtsDtsFlags(p, f, &p->mp->pts, &p->mp->dts, &p->mp->flags);
    p->lastPts = p->mp->pts;
    p->lastShow = 1;
    _getPtsDtsFlags(p, s, &p->mp->pts2nd, &p->mp->dts2nd, &p->mp->flags2nd);
    p->lastPts = p->mp->pts2nd;
    p->lastShow = 1;
    p->mp->flags |= m;
    p->mp->flags2nd |= m;
    p->dispWidth = f->dispWidth;
    p->dispHeight = f->dispHeight;
    p->centerOffX[0] = f->centerOffX[0];
    p->centerOffX[1] = s->centerOffX[1];
    p->centerOffY[0] = f->centerOffY[0];
    p->centerOffY[1] = s->centerOffY[1];
    if (_isOutSizeOK(p, top) != 0 && top->decoded == 1 && bot->decoded == 1) {
        top->heightMB = top->heightMB * 2;
        if (p->csc != 0) {
            _csc_storeRefImage(p, top);
        } else {
            _cpr8(p, top);
        }
        top->heightMB = top->heightMB >> 1;
        _markOutput(p);
    }
}
