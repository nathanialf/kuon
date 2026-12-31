/* libgraph.a member graph007.o */
#include <eestruct.h>
#include <libgraph.h>

int sceGsSetDefClear(sceGsClear *cl, short ztst, short x, short y, short w, short h,
                     unsigned char r, unsigned char g, unsigned char b, unsigned char a,
                     unsigned int z)
{
    cl->testaaddr = 0x47;
    *(long *)&cl->testa = 0x00030000;
    cl->primaddr = 0;
    *(long *)&cl->prim = 6;
    cl->rgbaqaddr = 1;
    *(long *)&cl->rgbaq = (unsigned long)r | ((unsigned long)g << 8) | ((unsigned long)b << 16) |
                          ((unsigned long)a << 24) | ((unsigned long)0x3F800000 << 32);
    cl->xyz2aaddr = 5;
    *(long *)&cl->xyz2a =
        (unsigned long)(x << 4) | ((unsigned long)(y << 4) << 16) | ((unsigned long)z << 32);
    cl->xyz2baddr = 5;
    *(long *)&cl->xyz2b = (unsigned long)((x + w) << 4) | ((unsigned long)((y + h) << 4) << 16) |
                          ((unsigned long)z << 32);
    cl->testbaddr = 0x47;
    if (ztst) {
        *(long *)&cl->testb = ((unsigned long)(ztst & 3) << 17) | 0x00010000;
    } else {
        *(long *)&cl->testb = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 6;
}
