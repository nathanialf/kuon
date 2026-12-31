/* libgraph.a member graph005.o */
#include <eestruct.h>
#include <libgraph.h>

short sceGszbufaddr(short psm, short width, short height)
{
    sceGsGParam *gp;
    int h;
    int w;

    gp = sceGsGetGParam();
    h = (width + 63) / 64;
    if (psm & 2)
        w = (height + 63) / 64;
    else
        w = (height + 31) / 32;
    if (gp->inter == 1 && gp->ffmd == 0)
        return h * w;
    return h * w * 2;
}
