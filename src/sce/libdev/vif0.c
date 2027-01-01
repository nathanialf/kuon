/* the VIF0 device functions' member */
#include <eeregs.h>

typedef unsigned int u_long128 __attribute__((mode(TI)));

/* VIF0's registers as sceDevVif0GetCnd saves them. */
typedef struct {          /* field names derived */
    int row[4];           /* 0x00 */
    int col[4];           /* 0x10 */
    int mask;             /* 0x20 */
    int code;             /* 0x24 */
    int stat;             /* 0x28 */
    unsigned short itop;  /* 0x2C */
    unsigned short itops; /* 0x2E */
    unsigned short mark;  /* 0x30 */
    unsigned short num;   /* 0x32 */
    unsigned char err;    /* 0x34 */
    unsigned char cl;     /* 0x35 CYCLE's low byte */
    unsigned char wl;     /* 0x36 and its second */
    unsigned char mode;   /* 0x37 */
} Vif0State;              /* derived name */

static int sceDevVif0Sync(void);

/* reset the interface and mask its two error interrupts */
void sceDevVif0Reset(void)
{
    *VIF0_FBRST = 1;
    *VIF0_ERR = 6;
}

/* stop a busy interface: mode 0 breaks at once, 1 stops after the VIFcode */
int sceDevVif0Pause(int mode)
{
    int stat = sceDevVif0Sync();

    if (stat == 0) {
        return 0;
    }
    if (stat == 1) {
        return 0;
    }
    if (mode == 0) {
        *VIF0_FBRST = 2;
    } else if (mode == 1) {
        *VIF0_FBRST = 4;
    }
    return 1;
}

/* restart a stopped interface */
int sceDevVif0Continue(void)
{
    if (sceDevVif0Sync() != 1) {
        return 0;
    }
    *VIF0_FBRST = 8;
    return 1;
}

/* set the masks of the interrupt and the two error stalls */
int sceDevVif0PutErr(int mii, int me0, int me1)
{
    int err = mii | (me0 << 1) | (me1 << 2);

    *VIF0_ERR = err;
    return err;
}

int sceDevVif0GetErr(void)
{
    return *VIF0_ERR;
}

/* 0 idle, 1 stopped or stalled, 2 waiting on the VU, 3 decoding or
 * transferring, 4 waiting for data */
static int sceDevVif0Sync(void)
{
    int stat = *VIF0_STAT;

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
int sceDevVif0GetCnd(Vif0State *st)
{
    unsigned int cycle = *VIF0_CYCLE;
    int stat = sceDevVif0Sync();

    if (stat != 0 && stat != 1) {
        return 0;
    }
    st->row[0] = *VIF0_R0;
    st->row[1] = *VIF0_R1;
    st->row[2] = *VIF0_R2;
    st->row[3] = *VIF0_R3;
    st->col[0] = *VIF0_C0;
    st->col[1] = *VIF0_C1;
    st->col[2] = *VIF0_C2;
    st->col[3] = *VIF0_C3;
    st->mask = *VIF0_MASK;
    st->code = *VIF0_CODE;
    st->stat = *VIF0_STAT;
    st->itop = *VIF0_ITOP;
    st->itops = *VIF0_ITOPS;
    st->mark = *VIF0_MARK;
    st->num = *VIF0_NUM;
    st->err = *VIF0_ERR;
    st->cl = cycle;
    st->wl = cycle >> 8;
    st->mode = *VIF0_MODE;
    return 1;
}

/* write quadwords to the FIFO until it is full, returning how many went */
int sceDevVif0PutFifo(u_long128 *src, int n)
{
    int done = 0;

    while (n--) {
        if (*VIF0_STAT & 0x10000000) {
            return done;
        }
        *(volatile u_long128 *)VIF0_FIFO = *src++; /* volatile: hardware FIFO */
        done++;
    }
    return done;
}
