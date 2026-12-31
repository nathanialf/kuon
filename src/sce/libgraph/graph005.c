/* libgraph.a member graph005.o */
#include <eestruct.h>
#include <libgraph.h>

short sceGszbufaddr(short psm, short width, short height)
{
    sceGsGParam *gp;
    int h;
    int w;

    gp = sceGsGetGParam();
    h = (width + 0x3F) / 0x40;
    if (psm & 2)
        w = (height + 0x3F) / 0x40;
    else
        w = (height + 0x1F) / 0x20;
    if (gp->inter == 1 && gp->ffmd == 0)
        return h * w;
    return h * w * 2;
}
