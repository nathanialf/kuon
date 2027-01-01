/* libgraph.a member graph001.o */
#include <eestruct.h>
#include <libgraph.h>
#include <eeregs.h>
#include <eekernel.h>

/* the archive's build stamp.  It is 16-aligned in Sony's
   object; as the member's first object its alignment is the section's. */
static char __ps2_libinfo__[16] __attribute__((aligned(16))) = "PsIIlibgraph2800";

void sceGsResetGraph(short mode, short inter, short omode, short ffmd)
{
    sceGsGParam *g;

    switch (mode) {
    case 0:
        g = sceGsGetGParam();
        *GS_CSR = 0x200;
        g->inter = inter;
        g->omode = omode;
        g->version = (*GS_CSR >> 16) & 0xFF;
        GsPutIMR(0xFF00);
        g->ffmd = ffmd != 0;
        if (g->intcUsed != 0) {
            DisableIntc(2);
            RemoveIntcHandler(2, g->handler);
            g->intcUsed = 0;
            g->handler = 0;
        }
        SetGsCrt(inter & 1, omode & 0xFF, ffmd & 1);
        break;
    case 1:
        *GS_CSR = 0x100;
        break;
    case 5:
        g = sceGsGetGParam();
        g->inter = inter;
        g->omode = omode;
        g->version = (*GS_CSR >> 16) & 0xFF;
        g->ffmd = ffmd != 0;
        SetGsCrt(inter & 1, omode & 0xFF, ffmd & 1);
        break;
    }
}

sceGsGParam *sceGsGetGParam(void)
{
    /* interlaced NTSC frame mode until sceGsResetGraph sets it */
    static sceGsGParam gp = {1, 2, 1, 3, 0, 0};

    return &gp;
}
