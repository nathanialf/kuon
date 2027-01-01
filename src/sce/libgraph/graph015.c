/* libgraph.a member graph015.o */
#include <eekernel.h>
#include <eestruct.h>
#include <libgraph.h>

typedef unsigned int u128 __attribute__((mode(TI))); /* derived name */

int sceGsSetDefLoadImage(sceGsLoadImage *di, short dbp, short dbw, short dpsm, short dsax,
                         short dsay, short rrw, short rrh)
{
    int size = 0;

    switch (dpsm) {
    case 0:
    case 48:
        size = (rrw * rrh) >> 2;
        break;
    case 1:
    case 49:
        size = (rrw * rrh * 3) >> 4;
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        size = (rrw * rrh) >> 3;
        break;
    case 19:
    case 27:
        size = (rrw * rrh) >> 4;
        break;
    case 20:
    case 36:
    case 44:
        size = (rrw * rrh) >> 5;
        break;
    }
    if (size > 0x7FFF) {
        scePrintf("sceGsSetDefLoadImage: too big size\r\n");
        return 0;
    }
    *(u128 *)&di->giftag0 = 0;
    di->giftag0.NLOOP = 4;
    di->giftag0.NREG = 1;
    di->giftag0.REGS0 = 0xE;
    *(long *)&di->bitbltbuf =
        ((long long)dbp << 32) | ((long long)dbw << 48) | ((long long)dpsm << 56);
    di->bitbltbufaddr = 0x50;
    *(long *)&di->trxpos = ((long long)dsax << 32) | ((long long)dsay << 48);
    di->trxposaddr = 0x51;
    *(long *)&di->trxreg = (long long)rrw | ((long long)rrh << 32);
    di->trxregaddr = 0x52;
    *(long *)&di->trxdir = 0;
    di->trxdiraddr = 0x53;
    *(u128 *)&di->giftag1 = 0;
    di->giftag1.NLOOP = size;
    di->giftag1.EOP = 1;
    di->giftag1.FLG = 2;
    __asm__ __volatile__("sync");
    return 6;
}
