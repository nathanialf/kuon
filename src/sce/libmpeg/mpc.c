/* libmpeg.a(mpc.o), from the end of its copy routines to dmaRefImage: the
 * macroblock and slice decoder, the IPU command and bit reader layer, the
 * picture-level header parsers, the reference image bookkeeping and the
 * output path. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>
#include <stdio.h>

static int _slice0(MpegSys *p, int total);
static int _skipMB0(MpegSys *p, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2],
                    int *mb_type);
static int _decMB0(MpegSys *p, int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2],
                   int mv_field_sel[2][2], int *dmvector);
static void _updateTempTackData(MpegSys *p, int temporal_reference);

void _ipuSetMPEG1(int on)
{
    *IPU_CTRL = (*IPU_CTRL & 0xFF7FFFFF) | (on << 23);
}

/* stop both IPU DMA channels and reset the IPU, when the picture is abandoned */
static inline void _stopIpu(void) /* derived name */
{
    int on = DIntr();

    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = 0;
    *D3_CHCR = 0;
    *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
    if (on) {
        EIntr();
    }
    *D3_QWC = 0;
    *D4_QWC = 0;
    *IPU_CTRL = 0x40000000;
}

int _waitBdecOut(MpegSys *p)
{
    int a[8];
    int b[8];
    int ret = 1;
    int bp;
    int on;
    long long top;

    _waitIpuIdle(p);
    while (*D3_QWC != 0 && (*IPU_CTRL & 0x4000) == 0) {
        if (*D4_QWC == 0 && (*D4_CHCR & 0x100) == 0) {
            a[0] = 1;
            _dispatchMpegCallback(p->mp, a);
        }
        if (p->isAborted) {
            _stopIpu();
            return 0;
        }
    }
    bp = *IPU_BP;
    top = *(long long *)IPU_TOP;
    p->top32 = top;
    if (top < 0) {
        p->top32len = (bp & 0x1F) != 0 ? 32 - (bp & 0x1F) : 0;
    } else {
        p->top32len = 32;
    }
    if ((*IPU_CTRL & 0x4000) != 0) {
        _Error(p, "Error code detected(BDEC)");
        b[0] = 2;
        _dispatchMpegCallback(p->mp, b);
        *IPU_CTRL = 0x40000000;
        b[0] = 3;
        _dispatchMpegCallback(p->mp, b);
        on = DIntr();
        *D_ENABLEW = *D_ENABLER | 0x10000;
        *D3_CHCR = 0;
        *D_ENABLEW = *D_ENABLER & 0xFFFEFFFF;
        if (on) {
            EIntr();
        }
        *D3_QWC = 0;
        ret = 0;
    }
    return ret;
}

int _dmVector(MpegSys *p)
{
    return _ipuVdec(p, 3);
}

void _dualPrimeVector(MpegSys *p, int *DMV, int *dmvector, int mvx, int mvy)
{
    int vec;

    if (p->picture_structure == 3) {
        if (p->top_field_first != 0) {
            DMV[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[2] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[3] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        } else {
            DMV[0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[2] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[3] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    } else {
        DMV[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        vec = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        DMV[1] = vec;
        if (p->picture_structure == 1) {
            DMV[1] = vec - 1;
        } else {
            DMV[1] = vec + 1;
        }
    }
}

int _mbAddressIncrement(MpegSys *p)
{
    int cont;
    int sum;
    unsigned int v;

    sum = 0;
    do {
        v = _ipuVdec(p, 0);
        switch (v) {
        case 0x22:
            cont = 1;
            break;
        case 0x23:
            cont = 1;
            sum += 0x21;
            break;
        case 0: {
            int r = _peepBit(p, 0xB);
            if ((p->isMpeg2 != 0) && (r == 0xF)) {
                _flushBuf(p, 0xB);
                cont = 1;
            } else {
                _Error1(p, "Invalid macroblock_address_increment code(0x%08x)", v);
                p->isError = 1;
                return 1;
            }
        } break;
        default:
            sum += v;
            cont = 0;
            break;
        }
    } while (cont);
    return sum;
}

int _pictureData0(MpegSys *p)
{
    int n = p->widthMB * p->heightMB;
    int r;

    p->mbcont.cur = 0;
    p->mbcont.aux = 0;
    if (p->picture_structure != 3) {
        n = n >> 1;
    }
    do {
        r = _slice0(p, n);
    } while (r == 1 || r == 3);
    _waitIpuIdle(p);
    if (_waitBdecOut(p) == 0) {
        if (p->isAborted) {
            return 4;
        }
        r = 2;
    }
    /* volatile: the DMAC clears the channel's start bit; read unsigned */
    while (((*(volatile unsigned int *)D9_CHCR) >> 8) & 1) {}
    if (r == 0) {
        _doMC(p, p->mbcont.cur == 0);
    }
    if (r == 1 || r == 2) {
        _Error(p, "= Skip to the next picture =");
    }
    return r == 0;
}

static int _sliceA0(MpegSys *p, int total, int *mba, int *inc, int PMV[2][2][2])
{
    int id;
    int m;
    int n;

    p->isError = 0;
    _nextStartCode(p);
    id = _peepBit(p, 0x20);
    if ((unsigned int)(id - 0x101) >= 0xAF) {
        _Error1(p, "slice_start_code(0x%08x) out of range", id);
        return 2;
    }
    _flushBuf(p, 0x20);
    m = _sliceB(p);
    n = _mbAddressIncrement(p);
    *inc = n;
    if (p->isError != 0) {
        _Error(p, "_sliceA0(): error happens");
        return 1;
    }
    *mba = ((((m << 7) + (id & 0xFF)) - 1) * p->widthMB + n) - 1;
    *inc = 1;
    p->sp_dcr = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;
    return 0;
}

static int _slice0(MpegSys *p, int total)
{
    int PMV[2][2][2];
    int mv_field_sel[2][2];
    int dmvector[4];
    int mba;
    int n;
    int mb_type;
    int motion_type;
    int dct_type;
    int r;

    mba = 0;
    n = 0;
    r = _sliceA0(p, total, &mba, &n, PMV);
    if (r != 0) {
        return r;
    }
    p->isError = 0;
    for (;;) {
        if (mba >= total) {
            return 0;
        }
        p->mbcont.rec[p->mbcont.cur].skip = 0;
        if (_waitBdecOut(p) == 0) {
            if (p->isAborted) {
                return 4;
            }
            return 2;
        }
        if (n == 0) {
            if (_peepBit(p, 0x17) == 0 || p->isError != 0) {
                p->isError = 0;
                return 3;
            }
            n = _mbAddressIncrement(p);
            if (p->isError != 0) {
                p->isError = 0;
                return 1;
            }
        }
        if (mba >= total) {
            _Error(p, "Too many macroblocks in picture");
            return 2;
        }
        if (n == 1) {
            if (_decMB0(p, &mb_type, &motion_type, &dct_type, PMV, mv_field_sel, dmvector) == 0) {
                p->isError = 0;
                return 1;
            }
        } else {
            if (_skipMB0(p, PMV, &motion_type, mv_field_sel, &mb_type) == 0) {
                p->isError = 0;
                return 2;
            }
        }
        if (_motionComp0(p, mba, n, mb_type, motion_type, PMV, mv_field_sel, dmvector) == 0) {
            p->isError = 0;
            return 2;
        }
        if (mba != 0) {
            _doMC(p, p->mbcont.cur ^ 1);
        }
        p->mbcont.cur = p->mbcont.cur ^ 1;
        mba = mba + 1;
        n = n - 1;
    }
}

static int _skipMB0(MpegSys *p, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2],
                    int *mb_type)
{
    int ret = 1;

    p->mbcont.rec[p->mbcont.cur].skip = 1;
    p->sp_dcr = 1;
    if (p->picture_coding_type == 2) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    }
    if (p->picture_structure == 3) {
        motion_type[0] = 2;
    } else {
        motion_type[0] = 1;
        mv_field_sel[0][0] = mv_field_sel[0][1] = p->picture_structure == 2;
    }
    if (p->picture_coding_type == 1) {
        _Error(p, "skiped macroblock in I picure is not allowed");
        ret = 0;
    }
    mb_type[0] = mb_type[0] & ~1;
    return ret;
}

/* Decode one macroblock's header: the macroblock type, the motion and DCT
 * types, the quantiser scale and the motion vectors, then either start the
 * IPU block decode (the fromIPU channel writing into the current record) or
 * mark the record skipped, and reset the motion vector predictors. PMV is the
 * [r][s][t] predictor array _motionVectors takes. */
static int _decMB0(MpegSys *p, int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2],
                   int mv_field_sel[2][2], int *dmvector)
{
    int mv_count;
    int mv_format;
    int dmv;
    int mvscale;
    int cmd;
    int cmd2;

    *IPU_CTRL = (*IPU_CTRL & 0xF8FFFFFF) | (p->picture_coding_type << 24);
    mb_type[0] = _ipuVdec(p, 1);
    if (mb_type[0] == 0) {
        _Error(p, "Invalid macroblock_type code: 0");
        p->isError = 1;
        return 0;
    }
    if (mb_type[0] & 0xC) {
        if (p->picture_structure == 3 && p->frame_pred_frame_dct != 0) {
            motion_type[0] = 2;
        } else {
            motion_type[0] = _nextBit(p, 2);
        }
    } else if ((mb_type[0] & 1) && p->concealment_motion_vectors != 0) {
        motion_type[0] = p->picture_structure == 3 ? 2 : 1;
    }
    if (p->picture_structure == 3) {
        mv_count = motion_type[0] == 1 ? 2 : 1;
        mv_format = motion_type[0] == 2;
    } else {
        mv_count = motion_type[0] == 2 ? 2 : 1;
        mv_format = 0;
    }
    dmv = motion_type[0] == 3;
    mvscale = 0;
    if (mv_format == 0) {
        mvscale = p->picture_structure == 3;
    }
    dct_type[0] = p->picture_structure == 3 && p->frame_pred_frame_dct == 0 && (mb_type[0] & 3) != 0
                      ? _nextBit(p, 1)
                      : 0;
    if (mb_type[0] & 0x10) {
        p->qscqsc = _nextBit(p, 5);
    }
    if ((mb_type[0] & 8) || ((mb_type[0] & 1) && p->concealment_motion_vectors != 0)) {
        if (p->isMpeg2) {
            _motionVectors(p, PMV, dmvector, mv_field_sel, 0, mv_count, mv_format,
                           p->f_code[0][0] - 1, p->f_code[0][1] - 1, dmv, mvscale);
        } else {
            _motionVector(p, PMV[0][0], dmvector, p->forward_f_code - 1, p->forward_f_code - 1, 0,
                          0, p->full_pel_forward_vector);
        }
    }
    if (p->isError) {
        return 0;
    }
    if (mb_type[0] & 4) {
        if (p->isMpeg2) {
            _motionVectors(p, PMV, dmvector, mv_field_sel, 1, mv_count, mv_format,
                           p->f_code[1][0] - 1, p->f_code[1][1] - 1, 0, mvscale);
        } else {
            _motionVector(p, PMV[0][1], dmvector, p->backward_f_code - 1, p->backward_f_code - 1, 0,
                          0, p->full_pel_backward_vector);
        }
    }
    if (p->isError) {
        return 0;
    }
    if ((mb_type[0] & 1) && p->concealment_motion_vectors != 0) {
        _flushBuf(p, 1);
    }
    if (mb_type[0] & 3) {
        receiveDataFromIPU(p->mbcont.rec[p->mbcont.cur].ipuBuf, 768);
        _waitIpuIdle(p);
        cmd = ((mb_type[0] & 1) << 27) | (p->qscqsc << 16);
        cmd2 = (p->sp_dcr << 26) | 0x20000000;
        _sendIpuCommand(p, cmd | cmd2 | (dct_type[0] << 25));
    } else {
        p->mbcont.rec[p->mbcont.cur].skip = 1;
    }
    p->sp_dcr = 0;
    if (p->isError) {
        return 0;
    }
    if ((mb_type[0] & 1) == 0) {
        p->sp_dcr = 1;
    }
    if ((mb_type[0] & 1) && p->concealment_motion_vectors == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }
    if (p->picture_coding_type == 2 && (mb_type[0] & 9) == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (p->picture_structure == 3) {
            motion_type[0] = 2;
        } else {
            motion_type[0] = 1;
            mv_field_sel[0][0] = p->picture_structure == 2;
        }
    }
    return 1;
}

static void _decode_motion_vector(int *pred, int r_size, int motion_code, int motion_r,
                                  int full_pel)
{
    int lim = 16 << r_size;
    int vec = full_pel ? (*pred >> 1) : *pred;

    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_r + 1;
        if (vec >= lim) {
            vec -= lim + lim;
        }
    } else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_r + 1;
        if (vec < -lim) {
            vec += lim + lim;
        }
    }
    *pred = full_pel ? vec * 2 : vec;
}

void _motionVectors(MpegSys *p, int PMV[2][2][2], int *dmvector, int mv_field_sel[2][2], int s,
                    int mv_count, int mv_format, int h_r_size, int v_r_size, int dmv, int mvscale)
{
    if (mv_count == 1) {
        if (mv_format == 0 && dmv == 0) {
            mv_field_sel[1][s] = mv_field_sel[0][s] = _nextBit(p, 1);
        }
        _motionVector(p, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    } else {
        mv_field_sel[0][s] = _nextBit(p, 1);
        _motionVector(p, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        mv_field_sel[1][s] = _nextBit(p, 1);
        _motionVector(p, PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

void _motionVector(MpegSys *p, int *PMV, int *dmvector, int h_r_size, int v_r_size, int dmv,
                   int mvscale, int full_pel)
{
    int motion_code;
    int motion_r;

    motion_code = _ipuVdec(p, 2);
    motion_r = h_r_size != 0 && motion_code != 0 ? _nextBit(p, h_r_size) : 0;
    _decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_r, full_pel);
    if (dmv != 0) {
        dmvector[0] = _dmVector(p);
    }
    motion_code = _ipuVdec(p, 2);
    motion_r = v_r_size != 0 && motion_code != 0 ? _nextBit(p, v_r_size) : 0;
    if (mvscale != 0) {
        PMV[1] = PMV[1] >> 1;
    }
    _decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_r, full_pel);
    if (mvscale != 0) {
        PMV[1] = PMV[1] * 2;
    }
    if (dmv != 0) {
        dmvector[1] = _dmVector(p);
    }
}

/* whether the top of the bit buffer is stale after each IPU command, by the
 * command's opcode (cmd >> 28) */
int _isDirty[10] = {1, 1, 0, 0, 0, 1, 1, 1, 1, 1};

void _sendIpuCommand(MpegSys *p, unsigned int cmd)
{
    *IPU_CMD = cmd;
    p->isTop32dirty = _isDirty[cmd >> 28];
}

void _waitIpuIdle(MpegSys *p)
{
    int n = 0;

    /* the IPU control register the hardware clears when the decode retires */
    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (p->isAborted) {
            _stopIpu();
            return;
        }
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            n = 0;
        }
    }
}

long long _waitIpuIdle64(MpegSys *p)
{
    long long v;
    int n = 0;

    /* the 64 bit IPU command register: the top bit stays set while the
     * command is running, and 0x4000 of the control register at 0x10002010
     * is the error the decoder gives up on */
    while ((v = *(volatile long long *)IPU_CMD) < 0 && (*IPU_CTRL & 0x4000) == 0) {
        if (p->isAborted) {
            _stopIpu();
            break;
        }
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            n = 0;
        }
    }
    return v;
}

int _ipuVdec(MpegSys *p, int tbl)
{
    long long v;
    int cmd;
    int bp;
    long long top;
    int m = 0;
    int n = 0;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (p->isAborted) {
            break;
        }
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            n = 0;
        }
    }
    cmd = (tbl << 26) | 0x30000000;
    *IPU_CMD = cmd;
    p->isTop32dirty = _isDirty[cmd >> 28];
    /* volatile: the register changes under the wait; read 64 bits wide */
    while ((v = *(volatile long long *)IPU_CMD) < 0) {
        if (p->isAborted) {
            _stopIpu();
            return 0;
        }
        if (m++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            m = 0;
        }
    }
    bp = *IPU_BP;
    /* the IPU TOP register is read once, after the command above has retired,
     * so this read is not qualified: only the two busy-waits above need the
     * qualifier */
    top = *(long long *)IPU_TOP;
    p->top32 = top;
    if (top < 0) {
        p->top32len = (-(bp & 0x1F)) & 0x1F;
    } else {
        p->top32len = 32;
    }
    p->isError = ((int)v == 0);
    return (short)v;
}

int _peepBit(MpegSys *p, int bits)
{
    if (p->isTop32dirty != 0 || p->top32len < bits) {
        int n = 0;

        while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
            if (p->isAborted) {
                break;
            }
            if (n++ >= 5001) {
                _dispatchMpegCbNodata(p->mp);
                n = 0;
            }
        }
        *IPU_CMD = 0x40000000;
        p->isTop32dirty = _isDirty[4];
        p->top32 = _waitIpuIdle64(p);
        p->top32len = 32;
    }
    return (unsigned int)p->top32 >> (32 - bits);
}

void _flushBuf(MpegSys *p, int bits)
{
    int n = 0;
    int cmd;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (p->isAborted) {
            break;
        }
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            n = 0;
        }
    }
    cmd = bits | 0x40000000;
    *IPU_CMD = cmd;
    p->isTop32dirty = _isDirty[(unsigned int)cmd >> 28];
    p->top32 = _waitIpuIdle64(p);
    p->top32len = 32;
}

unsigned int _nextBit(MpegSys *p, int bits)
{
    int n = 0;
    int cmd;
    int shift;
    unsigned int r;

    while ((*IPU_CTRL & 0x80004000) == 0x80000000) {
        if (p->isAborted) {
            break;
        }
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(p->mp);
            n = 0;
        }
    }
    if (p->isTop32dirty != 0 || p->top32len < bits) {
        *IPU_CMD = 0x40000000;
        p->isTop32dirty = _isDirty[4];
        p->top32 = _waitIpuIdle64(p);
    }
    shift = 32 - bits;
    p->top32len = 32;
    r = (unsigned int)p->top32 >> shift;
    cmd = bits | 0x40000000;
    *IPU_CMD = cmd;
    p->isTop32dirty = _isDirty[(unsigned int)cmd >> 28];
    p->top32 = _waitIpuIdle64(p);
    return r;
}

void _nextStartCode(MpegSys *p)
{
    int v;
    _waitIpuIdle(p);
    v = (-(*IPU_BP & 7)) & 7;
    if (v)
        _flushBuf(p, v);
    while (_peepBit(p, 24) != 1 && p->isAborted == 0) {
        _flushBuf(p, 8);
    }
}

int _sliceB(MpegSys *p)
{
    p->qscqsc = _nextBit(p, 5);
    if (_nextBit(p, 1) != 0) {
        _nextBit(p, 1);
        _flushBuf(p, 7);
        _extrainfo(p);
    }
    return 0;
}

int _nextHeader(MpegSys *p)
{
    int buf[8];
    unsigned int code;

    for (;;) {
        if (p->isAborted) {
            return -1;
        }
        _nextStartCode(p);
        code = _nextBit(p, 32);
        switch (code) {
        case 0x1B3:
            _sequenceHeader(p);
            break;
        case 0x1B8:
            _groupOfPicturesHeader(p);
            break;
        case 0x100:
            _pictureHeader(p);
            buf[0] = 5;
            *(long long *)&buf[2] = -1;
            *(long long *)&buf[4] = -1;
            _dispatchMpegCallback(p->mp, buf);
            p->headerPts = *(long long *)&buf[2];
            p->headerDts = *(long long *)&buf[4];
            return p->picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}

void _pictureHeader(MpegSys *p)
{
    int temporal_reference;

    temporal_reference = _nextBit(p, 10);
    p->picture_coding_type = _nextBit(p, 3);
    _nextBit(p, 16);
    if (p->picture_coding_type == 2 || p->picture_coding_type == 3) {
        int temporal_reference;

        p->full_pel_forward_vector = _nextBit(p, 1);
        p->forward_f_code = _nextBit(p, 3);
    }
    if (p->picture_coding_type == 3) {
        int temporal_reference;

        p->full_pel_backward_vector = _nextBit(p, 1);
        p->backward_f_code = _nextBit(p, 3);
    }
    _extrainfo(p);
    _extensionAndUserData(p);
    _updateTempTackData(p, temporal_reference);
}

void _extensionAndUserData(MpegSys *p)
{
    /* one entry per extension id, entry 0 is the unknown-extension handler every
 * id past the last known one falls back to */
    void (*extHandler[11])(MpegSys *p) = {_unknown_extension,
                                          _sequenceExtension,
                                          _sequenceDisplayExtension,
                                          _quantMatrixExtension,
                                          _copyrightExtension,
                                          _sequenceScalableExtension,
                                          _unknown_extension,
                                          _pictureDisplayExtension,
                                          _pictureCodingExtension,
                                          _pictureSpatialScalableExtension,
                                          _pictureTemporalScalableExtension};
    int code;

    _nextStartCode(p);
    while ((code = _peepBit(p, 32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            unsigned int id;

            _flushBuf(p, 32);
            id = _nextBit(p, 4);
            id = id > 10 ? 0 : id;
            extHandler[id](p);
            _nextStartCode(p);
        } else {
            _flushBuf(p, 32);
            _nextStartCode(p);
        }
    }
}

void _pictureCodingExtension(MpegSys *p)
{
    int intra_dc_precision;

    p->f_code[0][0] = _nextBit(p, 4);
    p->f_code[0][1] = _nextBit(p, 4);
    p->f_code[1][0] = _nextBit(p, 4);
    p->f_code[1][1] = _nextBit(p, 4);
    intra_dc_precision = _nextBit(p, 2);
    *IPU_CTRL = (*IPU_CTRL & 0xFFFCFFFF) | (intra_dc_precision << 16);
    p->picture_structure = _nextBit(p, 2);
    if (p->picStructure == 0) {
        p->picStructure = p->picture_structure;
    }
    p->top_field_first = _nextBit(p, 1);
    p->frame_pred_frame_dct = _nextBit(p, 1);
    p->concealment_motion_vectors = _nextBit(p, 1);
    *IPU_CTRL = (*IPU_CTRL & 0xFFBFFFFF) | (_nextBit(p, 1) << 22);
    *IPU_CTRL = (*IPU_CTRL & 0xFFDFFFFF) | (_nextBit(p, 1) << 21);
    *IPU_CTRL = (*IPU_CTRL & 0xFFEFFFFF) | (_nextBit(p, 1) << 20);
    p->repeat_first_field = _nextBit(p, 1);
    _nextBit(p, 1);
    p->progressive_frame = _nextBit(p, 1);
    if (_nextBit(p, 1) != 0) {
        _nextBit(p, 1);
        _nextBit(p, 3);
        _nextBit(p, 1);
        _nextBit(p, 7);
        _nextBit(p, 8);
    }
}

void _extrainfo(MpegSys *p)
{
    while (_nextBit(p, 1) != 0) {
        _flushBuf(p, 8);
    }
}

static void _updateTempTackData(MpegSys *p, int temporal_reference)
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

static int _isOutSizeOK(MpegSys *p, RefImage *img)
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

static void _markOutput(MpegSys *p)
{
    if (p->outState != 2) {
        int v = p->totalFrames;
        p->outState = 2;
        p->frameBase = v;
    }
    p->isOutputPicture = 1;
}

static void _getPtsDtsFlags(MpegSys *p, RefImage *img, long long *pts, long long *dts,
                            long long *flags)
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
