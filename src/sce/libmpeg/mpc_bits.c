/* libmpeg.a(mpc.o), part: the peek and flush of the IPU bit reader.  _nextBit
 * after them is not matched. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>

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
        p->isTop32dirty = top32Dirty[4];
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
    p->isTop32dirty = top32Dirty[(unsigned int)cmd >> 28];
    p->top32 = _waitIpuIdle64(p);
    p->top32len = 32;
}
