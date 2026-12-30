/* libcdvd.a(cdvd000): the callback thread's start, the read's end interrupt,
 * the library's semaphores and its shutdown. */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libcdvd_internal.h>

int FUN_0011a6f0(int priority, void *stack, int stackSize)
{
    int r = 1;

    if (D_00226454 == 0) {
        D_00260798 = GetThreadId();
        ReferThreadStatus(D_00260798, &D_002607a0);
        D_002607d0.stackSize = stackSize;
        D_002607d0.gpReg = 0; /* the loop loads the callback's own */
        D_002607d0.entry = FUN_0011a620;
        D_002607d0.stack = stack;
        D_002607d0.initPriority = priority;
        D_00226454 = CreateThread(&D_002607d0);
        StartThread(D_00226454, 0);
    } else {
        ChangeThreadPriority(D_00226454, priority);
        r = 0;
    }
    return r;
}

/* the read RPC's reply record: the byte counts and destinations of the
   unaligned head and tail of a read, then the two 64-byte bounce buffers. */
typedef struct { /* field names derived */
    int size1;
    int size2;
    char *dest1;
    char *dest2;
    char buf1[64];
    char buf2[64];
} CdReadEnd; /* derived name */

void _sceCd_cd_read_intr(void *pkt)
{
    CdReadEnd *r = (CdReadEnd *)((int)pkt | 0x20000000);
    char *dst;
    char *udst;
    int i;

    if (r->size1 > 0) {
        udst = (char *)((int)r->dest1 | 0x20000000);
        dst = r->dest1;
        for (i = 0; i < r->size1; i++) {
            dst[i] = udst[i] = r->buf1[i];
        }
    }
    if (r->size2 > 0) {
        udst = (char *)((int)r->dest2 | 0x20000000);
        dst = r->dest2;
        for (i = 0; i < r->size2; i++) {
            dst[i] = udst[i] = r->buf2[i];
        }
    }
    _sceCd_cd_callback((void *)&sceCdCbfunc_num);
}

void FUN_0011a878(void)
{
    struct SemaParam buf;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || D_00226470 == -1) {
        buf.option = 0;
        buf.initCount = 1;
        buf.maxCount = 1;
        _sceCd_ncmd_semid = CreateSema(&buf);
        _sceCd_scmd_semid = CreateSema(&buf);
        D_00226470 = CreateSema(&buf);
        buf.initCount = 0;
        D_00226460 = CreateSema(&buf);
        _sceCd_c_cb_sem = 0;
    }
}

void FUN_0011a930(void)
{
    int eie;

    if (D_00226454 != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(D_00226460);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(D_00226470);
    DeleteSema(D_00226460);
    eie = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (eie) {
        EIntr();
    }
}
