/* libgraph.a member graph006.o */
#include <eestruct.h>
#include <libgraph.h>

int sceGsSetDefDrawEnv(sceGsDrawEnv *env, short psm, short w, short h, short ztst, short zpsm)
{
    env->frame1addr = 0x4C;
    *(long *)&env->frame1 = ((long)(((w + 63) >> 6) & 0x3F) << 16) | ((long)(psm & 0xF) << 24);
    env->zbuf1addr = 0x4E;
    if (ztst == 0) {
        *(long *)&env->zbuf1 =
            (long)(short)sceGszbufaddr(psm, w, h) | ((long)(zpsm & 0xF) << 24) | ((long)1 << 32);
    } else {
        *(long *)&env->zbuf1 = (long)(short)sceGszbufaddr(psm, w, h) | ((long)(zpsm & 0xF) << 24);
    }
    env->xyoffset1addr = 0x18;
    *(long *)&env->xyoffset1 =
        (((long)2048 - (short)(w >> 1)) << 4) | (((long)2048 - (short)(h >> 1)) << 36);
    env->scissor1addr = 0x40;
    *(long *)&env->scissor1 = ((long)(w - 1) << 16) | ((long)(h - 1) << 48);
    env->prmodecontaddr = 0x1A;
    *(long *)&env->prmodecont |= 1;
    env->colclampaddr = 0x46;
    *(long *)&env->colclamp |= 1;
    env->dtheaddr = 0x45;
    if (psm & 2) {
        *(long *)&env->dthe |= 1;
    } else {
        *(long *)&env->dthe &= ~1;
    }
    env->test1addr = 0x47;
    if (ztst) {
        *(long *)&env->test1 = ((long)(ztst & 3) << 17) | 0x00010000;
    } else {
        *(long *)&env->test1 = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 8;
}
