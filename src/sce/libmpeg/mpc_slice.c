/* libmpeg.a(mpc.o), part: the picture, slice and macroblock decoder and the
 * motion vector parse. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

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

int _sliceA0(MpegSys *p, int total, int *mba, int *inc, int PMV[2][2][2])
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

int _slice0(MpegSys *p, int total)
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

int _skipMB0(MpegSys *p, int PMV[2][2][2], int *motion_type, int mv_field_sel[2][2], int *mb_type)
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
int _decMB0(MpegSys *p, int *mb_type, int *motion_type, int *dct_type, int PMV[2][2][2],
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

void _decode_motion_vector(int *pred, int r_size, int motion_code, int motion_r, int full_pel)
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
