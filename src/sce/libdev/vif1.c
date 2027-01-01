/* the VIF1 device functions' member */
#include <eeregs.h>

typedef unsigned int u_long128 __attribute__((mode(TI)));

/* VIF1's registers as sceDevVif1GetCnd saves them. */
typedef struct {          /* field names derived */
    int row[4];           /* 0x00 */
    int col[4];           /* 0x10 */
    int mask;             /* 0x20 */
    int code;             /* 0x24 */
    int stat;             /* 0x28 */
    unsigned short itop;  /* 0x2C */
    unsigned short itops; /* 0x2E */
    unsigned short base;  /* 0x30 */
    unsigned short ofst;  /* 0x32 */
    unsigned short top;   /* 0x34 */
    unsigned short tops;  /* 0x36 */
    unsigned short mark;  /* 0x38 */
    unsigned short num;   /* 0x3A */
    unsigned char err;    /* 0x3C */
    unsigned char cl;     /* 0x3D CYCLE's low byte */
    unsigned char wl;     /* 0x3E and its second */
    unsigned char mode;   /* 0x3F */
} Vif1State;              /* derived name */

static int sceDevVif1Sync(void);

/* reset the interface and mask its two error interrupts */
void sceDevVif1Reset(void)
{
    *VIF1_FBRST = 1;
    *VIF1_ERR = 6;
}

/* stop a busy interface: mode 0 breaks at once, 1 stops after the VIFcode */
int sceDevVif1Pause(int mode)
{
    int stat = sceDevVif1Sync();

    if (stat == 0) {
        return 0;
    }
    if (stat == 1) {
        return 0;
    }
    if (mode == 0) {
        *VIF1_FBRST = 2;
    } else if (mode == 1) {
        *VIF1_FBRST = 4;
    }
    return 1;
}

/* restart a stopped interface */
int sceDevVif1Continue(void)
{
    if (sceDevVif1Sync() != 1) {
        return 0;
    }
    *VIF1_FBRST = 8;
    return 1;
}

/* set the masks of the interrupt and the two error stalls */
int sceDevVif1PutErr(int mii, int me0, int me1)
{
    int err = mii | (me0 << 1) | (me1 << 2);

    *VIF1_ERR = err;
    return err;
}

int sceDevVif1GetErr(void)
{
    return *VIF1_ERR;
}

/* 0 idle, 1 stopped or stalled, 2 waiting on the VU, 3 decoding or
 * transferring, 4 waiting for data */
static int sceDevVif1Sync(void)
{
    int stat = *VIF1_STAT;

    if ((stat & 3) == 0) {
        return 0;
    }
    if (stat & 0x700) {
        return 1;
    }
    if (stat & 0xC) {
        return 2;
    }
    if (stat & 0x3000) {
        return 3;
    }
    return 4;
}

/* copy the interface's registers out while it is idle or stopped */
int sceDevVif1GetCnd(Vif1State *st)
{
    unsigned int cycle = *VIF1_CYCLE;
    int stat = sceDevVif1Sync();

    if (stat != 0 && stat != 1) {
        return 0;
    }
    st->row[0] = *VIF1_R0;
    st->row[1] = *VIF1_R1;
    st->row[2] = *VIF1_R2;
    st->row[3] = *VIF1_R3;
    st->col[0] = *VIF1_C0;
    st->col[1] = *VIF1_C1;
    st->col[2] = *VIF1_C2;
    st->col[3] = *VIF1_C3;
    st->mask = *VIF1_MASK;
    st->code = *VIF1_CODE;
    st->stat = *VIF1_STAT;
    st->itop = *VIF1_ITOP;
    st->itops = *VIF1_ITOPS;
    st->base = *VIF1_BASE;
    st->ofst = *VIF1_OFST;
    st->top = *VIF1_TOP;
    st->tops = *VIF1_TOPS;
    st->mark = *VIF1_MARK;
    st->num = *VIF1_NUM;
    st->err = *VIF1_ERR;
    st->cl = cycle;
    st->wl = cycle >> 8;
    st->mode = *VIF1_MODE;
    return 1;
}

/* write quadwords to the FIFO until it is full, returning how many went */
int sceDevVif1PutFifo(u_long128 *src, int n)
{
    int done = 0;

    while (n--) {
        if (*VIF1_STAT & 0x10000000) {
            return done;
        }
        *(volatile u_long128 *)VIF1_FIFO = *src++; /* volatile: hardware FIFO */
        done++;
    }
    return done;
}

/* read quadwords from the FIFO until it is empty, returning how many came */
int sceDevVif1GetFifo(u_long128 *dst, int n)
{
    int done = 0;

    while (n--) {
        if ((*VIF1_STAT & 0x1F000000) == 0) {
            return done;
        }
        *dst++ = *(volatile u_long128 *)VIF1_FIFO; /* volatile: hardware FIFO */
        done++;
    }
    return done;
}
