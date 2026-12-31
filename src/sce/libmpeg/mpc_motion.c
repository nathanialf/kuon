/* libmpeg.a(mpc.o), first part: motion compensation.  The copy routines after
 * it are assembly and are not in the tree. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>

int _motionComp0(MpegSys *p, int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector)
{
    int col = mba % p->widthMB;
    int row = mba / p->widthMB;
    int x = col * 16;
    int y = row * 16;
    int intra = mb_type & 1;

    if (intra) {
        /* volatile: the DMAC clears the channel's start bit; read unsigned */
        while ((*(volatile unsigned int *)D9_CHCR >> 8) & 1) {}
        p->mbcont.rec[p->mbcont.cur].busy = 0;
    } else {
        if ((unsigned int)(motion_type - 1) >= 3) {
            _Error1(p, "Invalid modion type -- ignored(%d)", motion_type);
            p->isError = 1;
            return 0;
        }
        _getAllRefs(p, x, y, mb_type, motion_type, PMV, mv_field_sel, dmvector);
        /* volatile: the DMAC clears the channel's start bit; read unsigned */
        while ((*(volatile unsigned int *)D9_CHCR >> 8) & 1) {}
        dmaRefImage(p);
        p->mbcont.rec[p->mbcont.cur].busy = 1;
    }
    if (inc == 1 && (mb_type & 2)) {
        p->mbcont.rec[p->mbcont.cur].coded = inc;
    } else {
        p->mbcont.rec[p->mbcont.cur].coded = 0;
    }
    p->mbcont.rec[p->mbcont.cur].intra = intra;
    if (p->picture_structure == 3) {
        RefImage *img = p->curFrame;

        p->mbcont.rec[p->mbcont.cur].dst = (void *)(img->buf + (col * img->heightMB + row) * 384);
    } else {
        RefImage *img = p->picture_structure == 2 ? p->curBot : p->curTop;

        p->mbcont.rec[p->mbcont.cur].dst = (void *)(img->buf + (col * img->heightMB + row) * 384);
    }
    return 1;
}

/* Append the references a macroblock predicts from: one per vector, two or
 * four for the dual prime types.  fld is the frame picture's field step for
 * _getRef0; on a field picture it picks the row of fields, the forward pair
 * or the second field's own frame. */
void _getAllRefs(MpegSys *p, int x, int y, int mbflags, int motion_type, int PMV[2][2][2],
                 int mv_field_sel[2][2], int *dmvector)
{
    int DMV[4];
    RefImage *fields[2][2];
    int fld = 1;
    int bottom;
    int avg = 0;

    p->mbcont.rec[p->mbcont.cur].count = 0;
    if ((mbflags & 8) || p->picture_coding_type == 2) {
        if (p->picture_structure == 3) {
            if (motion_type == 2 || (mbflags & 8) == 0) {
                _getRef0(p, p->forwFrame, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            } else if (motion_type == 1) {
                _getRef0(p, p->forwFrame, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0],
                         PMV[0][0][1] >> 1, fld, 0);
                _getRef0(p, p->forwFrame, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0],
                         PMV[1][0][1] >> 1, fld, 0);
            } else if (motion_type == 3) {
                _dualPrimeVector(p, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(p, p->forwFrame, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld,
                         0);
                _getRef0(p, p->forwFrame, 1, 0, 0, 8, x, y, DMV[0], DMV[1], fld, 1);
                _getRef0(p, p->forwFrame, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld,
                         0);
                _getRef0(p, p->forwFrame, 0, 1, 0, 8, x, y, DMV[2], DMV[3], fld, 1);
            } else {
                _Error1(p, "(a) invalid motion_type(%d)-0", motion_type);
            }
        } else {
            fields[0][0] = p->forwTop;
            fields[0][1] = p->forwBot;
            fields[1][0] = p->backTop;
            fields[1][1] = p->backBot;
            bottom = p->picture_structure == 2;
            if (p->picture_coding_type == 2 && p->isSecondField != 0 &&
                bottom != mv_field_sel[0][0]) {
                fld = 1;
            } else {
                fld = 0;
            }
            if (motion_type == 1 || (mbflags & 8) == 0) {
                _getRef0(p, fields[fld][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0],
                         PMV[0][0][1], 0, 0);
            } else if (motion_type == 2) {
                _getRef0(p, fields[fld][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0],
                         PMV[0][0][1], 0, 0);
                fld = 0;
                if (p->picture_coding_type == motion_type && p->isSecondField != 0 &&
                    bottom != mv_field_sel[1][0]) {
                    fld = 1;
                }
                _getRef0(p, fields[fld][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0],
                         PMV[1][0][1], 0, 0);
            } else if (motion_type == 3) {
                fld = 0;
                if (p->isSecondField != 0) {
                    fld = 1;
                }
                _dualPrimeVector(p, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(p, fields[0][bottom], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(p, fields[fld][bottom ? 0 : 1], 0, 0, 0, 16, x, y, DMV[0], DMV[1], 0, 1);
            } else {
                _Error1(p, "(b) invalid motion_type(%d)-1", motion_type);
            }
        }
        avg = 1;
    }
    if (mbflags & 4) {
        if (p->picture_structure == 3) {
            fld = 1;

            if (motion_type == 2) {
                _getRef0(p, p->backFrame, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, avg);
            } else {
                _getRef0(p, p->backFrame, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0],
                         PMV[0][1][1] >> 1, fld, avg);
                _getRef0(p, p->backFrame, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0],
                         PMV[1][1][1] >> 1, fld, avg);
            }
        } else if (motion_type == 1) {
            _getRef0(p, mv_field_sel[0][1] ? p->backBot : p->backTop, 0, 0, 0, 16, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, avg);
        } else if (motion_type == 2) {
            _getRef0(p, mv_field_sel[0][1] ? p->backBot : p->backTop, 0, 0, 0, 8, x, y,
                     PMV[0][1][0], PMV[0][1][1], 0, avg);
            _getRef0(p, mv_field_sel[1][1] ? p->backBot : p->backTop, 0, 0, 8, 8, x, y,
                     PMV[1][1][0], PMV[1][1][1], 0, avg);
        } else {
            _Error1(p, "(c) invalid motion_type(%d)-2", motion_type);
        }
    }
}

/* the eight luma (_rix_*) and the eight chroma (_ri0_*) prediction copy
 * routines, picked by the half-pel bits of the vector and by whether this
 * reference is averaged; _doMC calls them with the descriptor */
static void (*_rix[8])(MCRefDesc *ref) = {_rix_000, _rix_001, _rix_010, _rix_011, _rix_100,
                                          _rix_101, _rix_110, _rix_111}; /* derived name */

static void (*_ri0[8])(MCRefDesc *ref) = {_ri0_000, _ri0_001, _ri0_010, _ri0_011, _ri0_100,
                                          _ri0_101, _ri0_110, _ri0_111}; /* derived name */

/* Append one reference block to the current macroblock record: its luma and
 * chroma copy descriptors, then the two source addresses and the two copy
 * routines in the record's srcAddr, lumaFn and chromaFn arrays.
 * fld is 1 when the reference is read field-organised out of a frame buffer,
 * which doubles every vertical step and halves every vertical extent. The
 * chroma half reuses the luma half's position, fraction and half-pel
 * variables. */
void _getRef0(MpegSys *p, RefImage *img, int lineOff, int predIdx, int yoff, int h, int x, int y,
              int mvx, int mvy, int fld, int avg)
{
    int n;
    MCRefDesc *luma;
    MCRefDesc *chroma;
    int dst;
    int lumaCmd, chromaCmd;
    int ix, rx, ry, px, py, fy, blk, t, xh, yh;
    int cmvx, cmvy, cpx, cpy, cyoff, ch;
    int base, idx, lrow, lrow2, cbase, crow, crow2;

    n = p->mbcont.rec[p->mbcont.cur].count;
    luma = &p->mbcont.rec[p->mbcont.cur].luma[n];
    chroma = &p->mbcont.rec[p->mbcont.cur].chroma[n];
    ix = mvx >> 1;
    dst = p->refBlockp;
    rx = ix + x;
    if (fld) {
        ry = (mvy >> 1) * 2 + lineOff + yoff + y;
    } else {
        ry = (mvy >> 1) + lineOff + yoff + y;
    }
    px = rx >> 4;
    py = ry >> 4;
    blk = px * img->heightMB + py;
    fy = ry - py * 16;
    xh = mvx & 1;
    yh = mvy & 1;
    luma->xoff = rx - px * 16;
    luma->dst = (void *)(dst + (predIdx + yoff) * 32);
    if (yh) {
        if (fy + (h << fld) >= 16) {
            t = (16 >> fld) - (fy >> fld) - 1;
            luma->rows0 = t;
            luma->rows1 = h - t;
        } else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    } else {
        if (fy + (h << fld) >= 17) {
            t = (16 >> fld) - (fy >> fld);
            luma->rows0 = t;
            luma->rows1 = h - t;
        } else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    }
    base = p->mbcont.rec[p->mbcont.cur].refBuf + n * 0x600;
    lrow = fy * 16;
    luma->src0 = (void *)(base + lrow);
    lrow2 = lrow + 0x300;
    luma->src1 = (void *)(base + lrow2);
    luma->stride = 16 << fld;
    lumaCmd = (avg << 2) | (xh << 1) | yh;

    cmvx = mvx / 2;
    cmvy = mvy / 2;
    rx = (cmvx >> 1) + (x >> 1);
    cyoff = yoff >> 1;
    ch = h >> 1;
    if (fld) {
        ry = (cmvy >> 1) * 2 + lineOff + cyoff + (y >> 1);
    } else {
        ry = (cmvy >> 1) + lineOff + cyoff + (y >> 1);
    }
    cpx = rx >> 3;
    cpy = ry >> 3;
    fy = ry - cpy * 8;
    xh = cmvx & 1;
    yh = cmvy & 1;
    chroma->xoff = rx - cpx * 8;
    chroma->dst = (void *)(dst + 0x200 + (predIdx + cyoff) * 16);
    if (yh) {
        if (fy + (ch << fld) >= 8) {
            t = (8 >> fld) - (fy >> fld) - 1;
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        } else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    } else {
        if (fy + (ch << fld) >= 9) {
            t = (8 >> fld) - (fy >> fld);
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        } else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    }
    cbase = ((cpx - px) * 2 + (cpy - py)) * 384 + base;
    crow = fy * 8 + 0x100;
    crow2 = fy * 8 + 0x400;
    chroma->src0 = (void *)(cbase + crow);
    chroma->src1 = (void *)(cbase + crow2);
    chroma->stride = 8 << fld;
    chromaCmd = (avg << 2) | (xh << 1) | yh;

    idx = p->mbcont.cur;
    p->mbcont.rec[idx].srcAddr[0][n] = (void *)(img->buf + blk * 384);
    p->mbcont.rec[idx].srcAddr[1][n] = (void *)(img->buf + (blk + img->heightMB) * 384);
    p->mbcont.rec[idx].lumaFn[n] = _rix[lumaCmd];
    p->mbcont.rec[idx].chromaFn[n] = _ri0[chromaCmd];
    p->mbcont.rec[idx].count += 1;
}

/* Finish record idx: run each reference's luma and chroma copy routines into
 * the prediction buffer, then copy the intra block, the prediction (skipped
 * macroblock) or the prediction plus the residual to the destination. */
void _doMC(MpegSys *p, int idx)
{
    int i;

    if (p->mbcont.rec[idx].busy != 0) {
        for (i = 0; i < p->mbcont.rec[idx].count; i++) {
            p->mbcont.rec[idx].lumaFn[i](&p->mbcont.rec[idx].luma[i]);
            p->mbcont.rec[idx].chromaFn[i](&p->mbcont.rec[idx].chroma[i]);
        }
    }
    if (p->mbcont.rec[idx].intra != 0 && p->mbcont.rec[idx].skip != 0) {
        _Error(p, "intra && skip MB");
    }
    if (p->mbcont.rec[idx].intra != 0) {
        _copyRefImage(p->mbcont.rec[idx].dst, (void *)p->mbcont.rec[idx].ipuBuf);
    } else if (p->mbcont.rec[idx].skip != 0) {
        _copyRefImage(p->mbcont.rec[idx].dst, (void *)p->refBlockp);
    } else {
        _copyAddRefImage(p->mbcont.rec[idx].dst, (void *)p->refBlockp,
                         (void *)p->mbcont.rec[idx].ipuBuf);
    }
}
