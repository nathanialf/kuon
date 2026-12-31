/* libdma.a.  The archive's member boundaries in this build are not known,
 * so this file is the archive's whole run. */
#include <eekernel.h>
#include <eeregs.h>
#include <libdma.h>

/* libdma.a's build stamp, exactly sixteen characters with no terminator. */
static char __ps2_libinfo__[16] = "PsIIlibdma  2800";

/* The ten channel register blocks, VIF0 to toSPR. */
DmaChan *dch[10] = {
    (DmaChan *)D0_CHCR, (DmaChan *)D1_CHCR, (DmaChan *)D2_CHCR, (DmaChan *)D3_CHCR,
    (DmaChan *)D4_CHCR, (DmaChan *)D5_CHCR, (DmaChan *)D6_CHCR, (DmaChan *)D7_CHCR,
    (DmaChan *)D8_CHCR, (DmaChan *)D9_CHCR,
};

static DmaEnv sceDmaCurrentEnv;

static void WaitDma(DmaChan *ch)
{
    int n = 0x1000000;

    while (ch->chcr & 0x100) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(ch);
        }
    }
}

static void WatchDma(DmaChan *ch, unsigned int addr, int timeout)
{
    int n = 0x1000000;

    if (timeout != 0) {
        n = timeout;
    }
    while (*(volatile unsigned int *)&ch->madr < addr) { /* volatile: the DMAC advances it */
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(ch);
        }
    }
}

/* A scratchpad address (0x7xxxxxxx) as the DMAC takes it, with the SPR bit. */
static unsigned int CheckAddress(unsigned int addr)
{
    if (addr >> 28 == 7) {
        addr &= 0x0FFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}

static void memclr(void *p, int n)
{
    char *d = p;

    while (n-- != 0) {
        *d++ = 0;
    }
}

/* Which channels sceDmaReset clears: all but the three SIF channels. */
static const int isclr[10] = {1, 1, 1, 1, 1, 0, 0, 0, 1, 1};

/* sceDmaPutEnv's lookups from the DmaEnv's first three bytes, each a channel number, to
 * the D_CTRL STS, STD and MFD field codes. */
static const unsigned char ststbl[10] = {0, 0, 0, 3, 0, 1, 0, 0, 2};

static const unsigned char stdtbl[10] = {0, 1, 2, 0, 0, 0, 3};

static const unsigned char mfdtbl[10] = {0, 2, 3};

DmaChan *sceDmaGetChan(unsigned int id)
{
    if (id < 0xA) {
        return dch[id];
    }
    return 0;
}

int sceDmaReset(int mode)
{
    DmaEnv env;
    int old;
    int i;

    old = *D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (isclr[i] != 0) {
            int *ch = (int *)dch[i];
            ch[0x00 / 4] = 0;
            ch[0x30 / 4] = 0;
            ch[0x10 / 4] = 0;
            ch[0x50 / 4] = 0;
            ch[0x40 / 4] = 0;
            ch[0x80 / 4] = 0;
        }
    }
    *D_STAT = 0xFF1F;
    *D_STAT = *D_STAT & 0xFF1F0000;
    memclr(&env, 0x14);
    sceDmaPutEnv(&env);
    if (mode == 1) {
        *D_CTRL = *D_CTRL | 1;
    }
    return old;
}

int sceDmaPutEnv(DmaEnv *env)
{
    int ctrl = *D_CTRL;
    int pcr = *D_PCR;
    int sqwc = *D_SQWC;
    int rbor = *D_RBOR;
    int rbsr = *D_RBSR;

    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (ststbl[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (stdtbl[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (mfdtbl[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->cde << 16) | env->cpc;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (int)env->rbadr;
    rbsr = env->rbsize;
    *D_CTRL = ctrl;
    *D_PCR = pcr;
    *D_SQWC = sqwc;
    *D_RBOR = rbor;
    *D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}

DmaEnv *sceDmaGetEnv(DmaEnv *env)
{
    *env = sceDmaCurrentEnv;
    return env;
}

int sceDmaPutStallAddr(unsigned int addr)
{
    int old = *D_STADR;

    *D_STADR = addr;
    return old;
}

void sceDmaSend(DmaChan *ch, unsigned int addr)
{
    addr = CheckAddress(addr);
    WaitDma(ch);
    if ((unsigned int)ch->tadr != 0xFFFFFFFF) {
        ch->tadr = addr;
    }
    ch->qwc = 0;
    ch->chcr = (ch->chcr & ~0xC) | 0x105;
}

void sceDmaSendN(DmaChan *ch, unsigned int addr, int size)
{
    addr = CheckAddress(addr);
    WaitDma(ch);
    if ((unsigned int)ch->madr != 0xFFFFFFFF) {
        ch->madr = addr;
    }
    ch->qwc = size;
    ch->chcr = (ch->chcr & ~0xC) | 0x101;
}

void sceDmaSendI(DmaChan *ch, unsigned int addr, int size)
{
    addr = CheckAddress(addr);
    WaitDma(ch);
    if ((unsigned int)ch->madr != 0xFFFFFFFF) {
        ch->madr = addr;
    }
    ch->qwc = size;
    ch->chcr = (ch->chcr & ~0xC) | 0x109;
}

void sceDmaRecv(DmaChan *ch)
{
    WaitDma(ch);
    ch->qwc = 0;
    ch->chcr = (((ch->chcr & ~0xC) | 4) & ~1) | 0x100;
}

void sceDmaRecvN(DmaChan *ch, unsigned int addr, int size)
{
    int chcr;

    addr = CheckAddress(addr);
    WaitDma(ch);
    if ((unsigned int)ch->madr != 0xFFFFFFFF) {
        ch->madr = addr;
    }
    ch->qwc = size;
    chcr = ch->chcr;
    chcr &= ~0xC;
    chcr &= ~1;
    chcr |= 0x100;
    ch->chcr = chcr;
}

void sceDmaRecvI(DmaChan *ch, unsigned int addr, int size)
{
    addr = CheckAddress(addr);
    WaitDma(ch);
    if ((unsigned int)ch->madr != 0xFFFFFFFF) {
        ch->madr = addr;
    }
    ch->qwc = size;
    ch->chcr = (((ch->chcr & ~0xC) | 8) & ~1) | 0x100;
}

int sceDmaSync(DmaChan *ch, int mode, int timeout)
{
    if (mode == 1) {
        return ((unsigned int)ch->chcr >> 8) & 1;
    }
    WaitDma(ch);
    return 0;
}

int sceDmaWatch(DmaChan *ch, unsigned int addr, int mode, int timeout)
{
    if (mode == 1) {
        return (unsigned int)ch->madr < addr;
    }
    WatchDma(ch, addr, timeout);
    return 0;
}

/* Clears a channel's start bit with the whole DMAC held (D_ENABLEW bit 16),
   and returns the CHCR it had, which sceDmaRestart takes back. */
int sceDmaPause(DmaChan *ch)
{
    int inter;
    unsigned int enable;
    int chcr;

    inter = DIntr();
    enable = *D_ENABLER;
    if (!(enable & 0x10000)) {
        *D_ENABLEW = enable | 0x10000;
    }
    *D_CTRL;
    chcr = ch->chcr;
    ch->chcr = chcr & 0xFFFFFEFF;
    *D_ENABLEW = enable;
    if (inter) {
        EIntr();
    }
    return chcr;
}

int sceDmaRestart(DmaChan *ch, int chcr)
{
    int old = ch->chcr;

    ch->chcr = chcr;
    return ((unsigned int)old >> 8) & 1;
}
