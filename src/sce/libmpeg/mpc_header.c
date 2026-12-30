/* libmpeg.a(mpc.o), part: the start code scan, the picture header and the
 * extension dispatch. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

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
