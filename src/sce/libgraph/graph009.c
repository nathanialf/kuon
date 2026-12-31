/* libgraph.a member graph009.o */
#include <eestruct.h>
#include <libgraph.h>

typedef int u_int128 __attribute__((mode(TI)));

void sceGsSetDefDBuff(sceGsDBuff *db, short psm, short w, short h, short ztst, short zpsm,
                      short flag)
{
    sceGsGParam *gp = sceGsGetGParam();
    int zb;
    short fbp;

    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztst, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztst, zpsm);
    if (flag) {
        sceGsSetDefClear(&db->clear0, ztst, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0,
                         0);
        sceGsSetDefClear(&db->clear1, ztst, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0,
                         0);
    }

    *(u_int128 *)&db->giftag0 = 0;
    *(u_int128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = flag ? 0xE : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = flag ? 0xE : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;

    zb = sceGszbufaddr(psm, w, h);
    if ((gp->inter == 1 && gp->ffmd == 1) || gp->inter == 0) {
        fbp = zb >> 1;
        db->disp[1].dispfb.FBP = fbp;
        db->draw0.frame1.FBP = zb >> 1;
    }
}
