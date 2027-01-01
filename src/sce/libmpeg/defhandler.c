/* libmpeg.a(defhandler.o): the default DMA stop and restart handlers
 * sceMpegCreate installs. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <libipu.h>

int _defStopDMA(sceMpeg *mp, void *cbdata, void *data)
{
    sceIpuStopDMA(&mp->sys->dmaEnv);
    return 1;
}

int _defRestartDMA(sceMpeg *mp, void *cbdata, void *data)
{
    sceIpuRestartDMA(&mp->sys->dmaEnv);
    return 1;
}
