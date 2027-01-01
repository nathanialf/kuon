/* libdev's VU1 device functions: whether either VU runs, VU0's memory, and
 * VU1's state, its control and its registers. Control register 28 of VU0 is
 * FBRST, 29 VPU_STAT, 31 CMSAR1. */
#include <libdev_internal.h>

static int sceDevVu1Sync(void);

/* whether VU0 or VU1 runs */
static int sceVuCheckBusy(void)
{
    int stat;

    __asm__ __volatile__("cfc2 %0, $29" : "=r"(stat));
    if ((stat & 0xF) == 1) {
        return 1;
    }
    if ((stat & 0xF00) == 0x100) {
        return 1;
    }
    return 0;
}

/* the store to quadword addr of VU0 memory; the vi1 and vf1 it uses are put
   back */
static void sceVu0MemWriteQ(unsigned short addr, VuQword val)
{
    int vi;
    u_long128 vf;

    __asm__ __volatile__("cfc2 %0, $vi1\n"
                         "qmfc2 %1, $vf1\n"
                         "qmtc2 %3, $vf1\n"
                         "ctc2 %2, $vi1\n"
                         "vsqi.xyzw $vf1, ($vi1++)\n"
                         "ctc2 %0, $vi1\n"
                         "qmtc2 %1, $vf1"
                         : "=&r"(vi), "=&r"(vf)
                         : "r"(addr), "r"(val.q));
}

/* the load of quadword addr of VU0 memory, the same way */
static VuQword sceVu0MemReadQ(unsigned short addr)
{
    VuQword val;
    int vi;
    u_long128 vf;

    __asm__ __volatile__("cfc2 %1, $vi1\n"
                         "qmfc2 %2, $vf1\n"
                         "ctc2 %3, $vi1\n"
                         "vlqi.xyzw $vf1, ($vi1++)\n"
                         "qmfc2 %0, $vf1\n"
                         "ctc2 %1, $vi1\n"
                         "qmtc2 %2, $vf1"
                         : "=&r"(val.q), "=&r"(vi), "=&r"(vf)
                         : "r"(addr));
    return val;
}

void sceDevVu1Reset(void)
{
    unsigned int fbrst;

    __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
    fbrst |= 0x200;
    __asm__ __volatile__("ctc2 %0, $28" : : "r"(fbrst));
}

/* breaks a running VU1 off; answers 0 if it had stopped at a D or a T bit */
int sceDevVu1Pause(void)
{
    unsigned int fbrst;
    int ret = 0;

    switch (sceDevVu1Sync()) {
    case 4:
        __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
        fbrst |= 0x100;
        __asm__ __volatile__("ctc2 %0, $28" : : "r"(fbrst));
    case 0:
    case 3:
        ret = 1;
        break;
    case 1:
    case 2:
        break;
    }
    return ret;
}

/* restarts a stopped VU1 where it stopped */
int sceDevVu1Continue(void)
{
    int ret = 0;
    int stat = sceDevVu1Sync();

    if (stat < 4) {
        if (stat > 0) {
            ret = 1;
            sceDevVu1Exec(sceDevVu1GetTpc());
        }
    }
    return ret;
}

/* whether VU1 stops at a D bit */
void sceDevVu1PutDBit(int on)
{
    unsigned int fbrst;

    __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
    if (on == 1) {
        fbrst |= 0x400;
    } else {
        fbrst &= 0xFFFFFBFF;
    }
    __asm__ __volatile__("ctc2 %0, $28" : : "r"(fbrst));
}

/* and at a T bit */
void sceDevVu1PutTBit(int on)
{
    unsigned int fbrst;

    __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
    if (on == 1) {
        fbrst |= 0x800;
    } else {
        fbrst &= 0xFFFFF7FF;
    }
    __asm__ __volatile__("ctc2 %0, $28" : : "r"(fbrst));
}

int sceDevVu1GetDBit(void)
{
    unsigned int fbrst;

    __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
    return (fbrst >> 10) & 1;
}

int sceDevVu1GetTBit(void)
{
    unsigned int fbrst;

    __asm__ __volatile__("cfc2 %0, $28" : "=r"(fbrst));
    return (fbrst >> 11) & 1;
}

/* 0 idle, 1 stopped by a D bit, 2 by a T bit, 3 broken off, 4 running */
static int sceDevVu1Sync(void)
{
    int stat;
    int ret;

    __asm__ __volatile__("cfc2 %0, $29" : "=r"(stat));
    if (stat & 0x200) {
        ret = 1;
    } else if (stat & 0x400) {
        ret = 2;
    } else if (stat & 0x800) {
        ret = 3;
    } else if (stat & 0x100) {
        ret = 4;
    } else {
        ret = 0;
    }
    return ret;
}

void sceDevVu1Exec(unsigned short addr)
{
    __asm__ __volatile__("ctc2 %0, $31" : : "r"(addr));
}

unsigned short sceDevVu1GetTpc(void)
{
    return sceVu0MemReadQ(1082).h[0];
}

/* saves VU1's registers, while it is idle */
int sceDevVu1GetCnd(Vu1State *st)
{
    unsigned int i;

    if (sceVuCheckBusy()) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        st->vf[i].q = sceVu0MemReadQ(VU1_VF + i).q;
    }
    st->status = sceVu0MemReadQ(VU1_STATUS).w[0];
    st->mac = sceVu0MemReadQ(VU1_MAC).w[0];
    st->clip = sceVu0MemReadQ(VU1_CLIP).w[0];
    st->r = sceVu0MemReadQ(VU1_R).w[0];
    st->i = sceVu0MemReadQ(VU1_I).w[0];
    st->q = sceVu0MemReadQ(VU1_Q).w[0];
    st->tpc = sceVu0MemReadQ(VU1_TPC).w[0];
    for (i = 0; i < 16; i++) {
        st->vi[i] = sceVu0MemReadQ(VU1_VI + i).h[0];
    }
    return 1;
}

/* loads them back */
int sceDevVu1PutCnd(Vu1State *st)
{
    VuQword val;
    unsigned int i;

    if (sceVuCheckBusy()) {
        return 0;
    }
    for (i = 0; i < 32; i++) {
        val.q = st->vf[i].q;
        sceVu0MemWriteQ(VU1_VF + i, val);
    }
    val.q = 0;
    val.d[0] = st->status;
    sceVu0MemWriteQ(VU1_STATUS, val);
    val.d[0] = st->mac;
    sceVu0MemWriteQ(VU1_MAC, val);
    val.d[0] = st->clip;
    sceVu0MemWriteQ(VU1_CLIP, val);
    val.d[0] = st->r;
    sceVu0MemWriteQ(VU1_R, val);
    val.d[0] = st->i;
    sceVu0MemWriteQ(VU1_I, val);
    val.d[0] = st->q;
    sceVu0MemWriteQ(VU1_Q, val);
    val.d[0] = st->tpc;
    sceVu0MemWriteQ(VU1_TPC, val);
    for (i = 0; i < 16; i++) {
        val.d[0] = st->vi[i];
        sceVu0MemWriteQ(VU1_VI + i, val);
    }
    return 1;
}
