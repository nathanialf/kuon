/* libmpeg.a(pack.o), middle: the demultiplexer on a linear buffer. */
#include <libmpeg.h>

int sceMpegDemuxPss(sceMpeg *mp, void *buf, int size)
{
    return sceMpegDemuxPssRing(mp, buf, size, 0, -1);
}
