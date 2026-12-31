/* libgraph.a member graph007.o */
#include <eestruct.h>
#include <libgraph.h>

typedef unsigned long long u_long128;

int sceGsSetDefClear(sceGsClear *cl, short ztst, short x, short y, short w, short h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                     unsigned int z)
{
    cl->testaaddr = 0x47;
    *(long *)&cl->testa = 0x00030000;
    cl->primaddr = 0;
    *(long *)&cl->prim = 6;
    cl->rgbaqaddr = 1;
    *(long *)&cl->rgbaq = (u_long128)r | ((u_long128)g << 8) | ((u_long128)b << 16) |
                          ((u_long128)a << 24) | ((u_long128)0x3F800000 << 32);
    cl->xyz2aaddr = 5;
    *(long *)&cl->xyz2a = (u_long128)(x << 4) | ((u_long128)(y << 4) << 16) | ((u_long128)z << 32);
    cl->xyz2baddr = 5;
    *(long *)&cl->xyz2b =
        (u_long128)((x + w) << 4) | ((u_long128)((y + h) << 4) << 16) | ((u_long128)z << 32);
    cl->testbaddr = 0x47;
    if (ztst) {
        *(long *)&cl->testb = ((u_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        *(long *)&cl->testb = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 6;
}
