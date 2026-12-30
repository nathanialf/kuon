/* libcdvd.a(cdvd000): the callback thread's start, the read's end interrupt,
 * the library's semaphores and its shutdown. */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libcdvd_internal.h>

int sceCdInitEeCB(int priority, void *stack, int stackSize)
{
    int r = 1;

    if (cb_thid == 0) {
        my_thid = GetThreadId();
        ReferThreadStatus(my_thid, &my_th_info);
        cb_tp.stackSize = stackSize;
        cb_tp.gpReg = 0; /* the loop loads the callback's own */
        cb_tp.entry = _Cdvd_cbLoop;
        cb_tp.stack = stack;
        cb_tp.initPriority = priority;
        cb_thid = CreateThread(&cb_tp);
        StartThread(cb_thid, 0);
    } else {
        ChangeThreadPriority(cb_thid, priority);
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
} CdReadEnd;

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

void cmd_sem_init(void)
{
    struct SemaParam buf;

    if (_sceCd_ncmd_semid == -1 || _sceCd_scmd_semid == -1 || _sceCd_rcmd_semid == -1) {
        buf.option = 0;
        buf.initCount = 1;
        buf.maxCount = 1;
        _sceCd_ncmd_semid = CreateSema(&buf);
        _sceCd_scmd_semid = CreateSema(&buf);
        _sceCd_rcmd_semid = CreateSema(&buf);
        buf.initCount = 0;
        cb_semid = CreateSema(&buf);
        _sceCd_c_cb_sem = 0;
    }
}

void cdvd_exit(void)
{
    int eie;

    if (cb_thid != 0) {
        sceCdCbfunc_num = -1;
        SignalSema(cb_semid);
    }
    DeleteSema(_sceCd_ncmd_semid);
    DeleteSema(_sceCd_scmd_semid);
    DeleteSema(_sceCd_rcmd_semid);
    DeleteSema(cb_semid);
    eie = DIntr();
    sceSifRemoveCmdHandler(0x80000012);
    if (eie) {
        EIntr();
    }
}
