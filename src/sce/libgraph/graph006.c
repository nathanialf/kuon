/* libgraph.a member graph006.o */
#include <eestruct.h>
#include <libgraph.h>

typedef long long s_long128;

int sceGsSetDefDrawEnv(sceGsDrawEnv *env, short psm, short w, short h, short ztst, short zpsm)
{
    env->frame1addr = 0x4C;
    *(long *)&env->frame1 =
        ((s_long128)(((w + 0x3F) >> 6) & 0x3F) << 16) | ((s_long128)(psm & 0xF) << 24);
    env->zbuf1addr = 0x4E;
    if (ztst == 0) {
        *(long *)&env->zbuf1 = (s_long128)(short)sceGszbufaddr(psm, w, h) |
                               ((s_long128)(zpsm & 0xF) << 24) | ((s_long128)1 << 32);
    } else {
        *(long *)&env->zbuf1 =
            (s_long128)(short)sceGszbufaddr(psm, w, h) | ((s_long128)(zpsm & 0xF) << 24);
    }
    env->xyoffset1addr = 0x18;
    *(long *)&env->xyoffset1 =
        (((s_long128)0x800 - (short)(w >> 1)) << 4) | (((s_long128)0x800 - (short)(h >> 1)) << 36);
    env->scissor1addr = 0x40;
    *(long *)&env->scissor1 = ((s_long128)(w - 1) << 16) | ((s_long128)(h - 1) << 48);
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
        *(long *)&env->test1 = ((s_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        *(long *)&env->test1 = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 8;
}
