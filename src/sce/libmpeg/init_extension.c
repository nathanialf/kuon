/* libmpeg.a(init.o), last part: the sequence-level extension parsers.
 * _setDefaultQM, between this part and init.c, is not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>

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
