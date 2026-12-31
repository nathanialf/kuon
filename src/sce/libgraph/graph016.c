/* libgraph.a member graph016.o */
#include <eestruct.h>
#include <libgraph.h>

typedef unsigned int u128 __attribute__((mode(TI))); /* derived name */

int sceGsSetDefStoreImage(sceGsStoreImage *di, short sbp, short sbw, short spsm, short ssax,
                          short ssay, short rrw, short rrh)
{
    di->vifcode[0] = 0;
    di->vifcode[1] = 0x06008000;
    di->vifcode[2] = 0x13000000;
    di->vifcode[3] = 0x50000006;
    *(u128 *)&di->giftag = 0;
    di->giftag.NLOOP = 5;
    di->giftag.EOP = 1;
    di->giftag.NREG = 1;
    di->giftag.REGS0 = 0xE;
    *(long *)&di->bitbltbuf = (long long)sbp | ((long long)sbw << 16) | ((long long)spsm << 24);
    di->bitbltbufaddr = 0x50;
    *(long *)&di->trxpos = (long long)ssax | ((long long)ssay << 16);
    di->trxposaddr = 0x51;
    *(long *)&di->trxreg = (long long)rrw | ((long long)rrh << 32);
    di->trxregaddr = 0x52;
    *(long *)&di->finish = 0;
    di->finishaddr = 0x61;
    *(long *)&di->trxdir = 1;
    di->trxdiraddr = 0x53;
    __asm__ __volatile__("sync");
    return 7;
}
