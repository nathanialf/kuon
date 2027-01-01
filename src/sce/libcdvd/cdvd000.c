/* libcdvd.a(cdvd000.o): the N and S commands' checks, the callbacks, and the
   search, sync, init and disk-ready entry points */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libcdvd.h>
#include <libcdvd_internal.h>

/* the search RPC's request record: the 0x24-byte file entry the reply fills,
   the 256-byte name, then the request's own address and
   the disc layer to search. */
typedef struct { /* field names derived */
    unsigned char file[36];
    char name[256];
    void *addr;
    int layer;
} CdSearchReq; /* derived name */

/* The member's .data in link order.  The names the other libcdvd members
   bind to are globals, the rest statics.  Every SIF
   RPC buffer is 64-byte aligned, a cache line.  The bind states are -1 until
   the server is bound and 0 after. */
static char __ps2_libinfo__[16] = "PsIIlibcdvd 2800";

int SCE_CD_debug = 0;

static int cb_thid = 0; /* the callback thread */

static int scmd_sema_keep_cmd = 0;

static int ncmd_sema_keep_cmd = 0;

static volatile int cb_semid = -1; /* the semaphore the callback thread waits on */

/* volatile: the power-off interrupt (_sceCd_Poff_Intr) reads it */
static volatile int Init_seq = 0;

/* volatile, with the two below: one thread creates and resets the handles,
   others and the SIF interrupt read them */
volatile int _sceCd_ncmd_semid = -1;

volatile int _sceCd_scmd_semid = -1; /* volatile: as above */

volatile int _sceCd_rcmd_semid = -1; /* volatile: as above; the semaphore of sceCdDiskReady */

/* volatile: the SIF interrupt and the callback thread clear it */
volatile int _sceCd_c_cb_sem = 0;

/* volatile: sceCdSetEEReadMode sets it from any thread */
volatile int _sceCd_ee_read_mode = 0;

static int _ncmd_bind = -1;

static int _icmd_bind = -1;

static int _sf_bind = -1;

static int _scmd_dr_bind = -1;

static int _scmd_bind = -1;

static int _it_bind = -1;

/* the function an N command's end is told to, and the gp it was given under */
static void (*sceCdCbfunc)(int);
static unsigned int sceCdCb_Gp;

/* the same for a power-off, and its argument */
static void (*sceCdPoffCbfunc)(void *);
static unsigned int sceCdCbPoff_Gp;
static void *sceCdPoffCbdata;
static volatile int sceCdPoffCbfunc_num; /* volatile, as sceCdCbfunc_num */

static int my_thid;                   /* the thread that started the callback thread */
static struct ThreadParam my_th_info; /* its status */
static struct ThreadParam cb_tp;      /* the callback thread's parameters */

static CdSearchReq _sf_data __attribute__((aligned(64)));

static int sfrdata[16] __attribute__((aligned(64)));

static sceSifRpcClientData cdrdsf;

static sceSifRpcClientData cdit;

static sceSifRpcClientData cddr;

static int _i_mode __attribute__((aligned(64)));
static int _dr_mode __attribute__((aligned(16)));

static void cmd_sem_init(void);
static void cdvd_exit(void);
static void _sceCd_Poff_Intr(void *pkt, void *data);
static int PowerOffCB(void);

/* gives the function an N command's end is told to; answers the one before,
   or 0 while a command runs */
void (*sceCdCallback(void (*func)(int)))(int)
{
    void (*old)(int);
    int eie;

    if (sceCdSync(1) != 0) {
        return 0;
    }
    eie = DIntr();
    old = sceCdCbfunc;
    sceCdCbfunc = func;
    __asm__ __volatile__("sw $28, %0" : "=m"(sceCdCb_Gp));
    if (eie) {
        EIntr();
    }
    return old;
}

void _sceCd_cd_callback(void *data)
{
    int *result = data;

    sceCdCbfunc_num = result[0];
    sceCdCbfunc_number = sceCdCbfunc_num;
    if (sceCdCbfunc_num == 11) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        return;
    }
    iSignalSema(_sceCd_ncmd_semid);
    if (cb_thid != 0 && sceCdCbfunc != 0) {
        iSignalSema(cb_semid);
    } else {
        _sceCd_c_cb_sem = 0;
    }
    sceCdCbfunc_num = 0;
}

/* the callback thread: runs the function for each command that ends */
void _Cdvd_cbLoop(void *arg)
{
    unsigned int old;

    for (;;) {
        WaitSema(cb_semid);
        if (sceCdCbfunc_num == -1) {
            _sceCd_c_cb_sem = 0;
            sceCdCbfunc_num = 0;
            cb_thid = 0;
            sceCdPoffCbfunc_num = 0;
            ExitDeleteThread();
        }
        if (SCE_CD_debug > 0) {
            scePrintf("sceCdCbfunc= %d sceCdCbfunc_num= %d\n", sceCdCbfunc, sceCdCbfunc_number);
        }
        if (sceCdCbfunc != 0 && sceCdCbfunc_number != 0) {
            __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(sceCdCb_Gp));
            sceCdCbfunc(sceCdCbfunc_number);
            __asm__ __volatile__("move $28, %0" : : "r"(old));
        }
        _sceCd_c_cb_sem = 0;
    }
}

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

static void cmd_sem_init(void)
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

static void cdvd_exit(void)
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

/* gives the function a power-off runs; answers the one before */
void (*sceCdPOffCallback(void (*func)(void *), void *data))(void *)
{
    void (*old)(void *);
    int eie;

    if (_icmd_bind < 0) {
        PowerOffCB();
    }
    eie = DIntr();
    old = sceCdPoffCbfunc;
    sceCdPoffCbdata = data;
    sceCdPoffCbfunc = func;
    __asm__ __volatile__("sw $28, %0" : "=m"(sceCdCbPoff_Gp));
    if (eie) {
        EIntr();
    }
    return old;
}

/* the power-off command's handler, from the SIF interrupt */
static void _sceCd_Poff_Intr(void *pkt, void *data)
{
    unsigned int old;

    if (sceCdPoffCbfunc != 0 && Init_seq == 0) {
        __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(sceCdCbPoff_Gp));
        sceCdPoffCbfunc(sceCdPoffCbdata);
        __asm__ __volatile__("move $28, %0" : : "r"(old));
    }
}

/* has the IOP tell the EE of a power-off */
static int PowerOffCB(void)
{
    int eie;

    Init_seq = 1;
    eie = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (eie) {
        EIntr();
    }
    Init_seq = 0;
    _icmd_bind = 1;
    return 1;
}

/* the file entry as the member copies it: the copy's lwl/lwr pairs show a
   byte-aligned record, so its body is the bytes */
typedef struct {
    unsigned char b[36];
} CdlFileBytes; /* derived name */

int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)
{
    char *req;
    int w;
    int i;
    int v;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdSearchFile\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    for (i = 0; i < 256; i++) {
        if ((_sf_data.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 256) {
        _sf_data.name[i - 1] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("ee call cmd search %s\n", _sf_data.name);
    }
    _sf_data.layer = layer;
    req = (char *)&_sf_data;
    *(char **)(req + 292) = req;
    sceSifWriteBackDCache(req, 300);
    if (sceSifCallRpc(&cdrdsf, 0, 0, req, 300, sfrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    *(CdlFileBytes *)fp = *(CdlFileBytes *)((int)req | 0x20000000);
    if (SCE_CD_debug > 0) {
        scePrintf("search name %s\n", (char *)fp + 8);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search size %d\n", ((int *)fp)[1]);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search loc lbn %d\n", ((int *)fp)[0]);
    }
    v = *(int *)((int)sfrdata | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return v;
}

int sceCdSearchFile(sceCdlFILE *fp, const char *name)
{
    return sceCdLayerSearchFile(fp, name, 0);
}

/* Same bind block and handle accesses as sceCdSearchFile. */
int _sceCd_ncmd_prechk(int cmd)
{
    int w;

    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, ncmd_sema_keep_cmd);
        }
        return 0;
    }
    ncmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_ncmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_ncmd, 0x80000595, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err N CMD\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (_sceCd_cd_ncmd.serve != 0) {
                _ncmd_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    return 1;
}

int sceCdNcmdDiskReady(void)
{
    int *p;
    int v;
    if (_sceCd_ncmd_prechk(2) == 0) {
        return 0;
    }
    p = _sceCd_ncmdrdata;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 14, 0, 0, 0, p, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    v = *(int *)((int)p | 0x20000000);
    SignalSema(_sceCd_ncmd_semid);
    return v;
}

int sceCdSync(int mode)
{
    if (!mode) {
        if (SCE_CD_debug > 0)
            scePrintf("N cmd wait\n");
        while (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd)) {
            DelayThread(4000);
        }
        return 0;
    }
    if (_sceCd_c_cb_sem != 0 || sceSifCheckStatRpc(&_sceCd_cd_ncmd) != 0) {
        return 1;
    }
    return 0;
}

int sceCdSyncS(int mode)
{
    if (!mode) {
        if (SCE_CD_debug > 0)
            scePrintf("S cmd wait\n");
        while (sceSifCheckStatRpc(&_sceCd_cd_scmd)) {
            DelayThread(4000);
        }
        return 0;
    }
    return sceSifCheckStatRpc(&_sceCd_cd_scmd);
}

/* The scmd counterpart of _sceCd_ncmd_prechk. */
int _sceCd_scmd_prechk(int cmd)
{
    int w;

    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, scmd_sema_keep_cmd);
        }
        return 0;
    }
    scmd_sema_keep_cmd = cmd;
    ReferThreadStatus(my_thid, &my_th_info);
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, 0x80000593, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err S cmd\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (_sceCd_cd_scmd.serve != 0) {
                _scmd_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    return 1;
}

/* answers one of the library's own objects, for the members outside it */
int _sceCdSC(int which, int *out)
{
    *out = (which != 0x8001
                ? (which != 0x8003
                       ? (which != 0x8002
                              ? (which != 0x8004
                                     ? (which != 0x8011
                                            ? (which != 0x8013
                                                   ? (which != 0x8012
                                                          ? (which != 0x8014 ? 0
                                                                             : (int)&_sceCd_cd_scmd)
                                                          : (int)_sceCd_scmdsdata)
                                                   : (int)_sceCd_scmdrdata)
                                            : _sceCd_scmd_semid)
                                     : (int)&_sceCd_cd_ncmd)
                              : (int)_sceCd_ncmdsdata)
                       : (int)_sceCd_ncmdrdata)
                : _sceCd_ncmd_semid);
    return 1;
}

/* Binds the init RPC and reads the IOP module's version reply; mode 5 shuts the
 * library down. */
int sceCdInit(int mode)
{
    int *p;
    int ver;
    int r;
    int w;
    int type;
    int v1;
    int v2;
    static int c_cnt = 0;

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    my_thid = GetThreadId();
    Init_seq = 1;
    _sf_bind = -1;
    _ncmd_bind = -1;
    _scmd_bind = -1;
    _scmd_dr_bind = -1;
    _it_bind = -1;
    _icmd_bind = -1;
    _sceCd_ee_read_mode = 0;
    c_cnt++;
    while (1) {
        r = sceSifBindRpc(&cdit, 0x80000592, 0);
        if (r < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf("Libcdvd bind err %d CD_Init %d\n", r, c_cnt);
            }
            w = 0x100000;
            while (w--) {}
            continue;
        }
        if (cdit.serve != 0) {
            _i_mode = mode;
            _it_bind = 0;
            sceSifWriteBackDCache(&_i_mode, 4);
            p = _sceCd_scmdrdata;
            if (sceSifCallRpc(&cdit, 0, 0, &_i_mode, 4, p, 16, 0, 0) < 0) {
                Init_seq = 0;
                return 0;
            }
            break;
        }
        w = 0x100000;
        while (w--) {}
    }
    v1 = *(int *)((int)(p + 1) | 0x20000000);
    v2 = *(int *)((int)(p + 2) | 0x20000000);
    type = *(int *)((int)(p + 3) | 0x20000000);
    ver = 1;
    if (type == 0xFF) {
    } else if (type == 0xFE) {
        SCE_CD_debug = 1;
    } else if (v1 / 256 < 2 || v2 / 256 < 2) {
        ver = 2;
    }
    Init_seq = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            scePrintf("Libcdvd Exit\n");
        }
        cdvd_exit();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        cb_semid = -1;
        break;
    case 0:
    case 1:
    default:
        cmd_sem_init();
        PowerOffCB();
        break;
    }
    return ver;
}

/* The command number the SIF RPC end interrupt writes and the callback thread
   polls: read back after every store, in every function of the member. */
volatile int sceCdCbfunc_num = 0;

/* volatile: written by the SIF interrupt, read by the callback thread */
volatile int sceCdCbfunc_number = 0;

/* the RPC receive and send buffers the IOP reads and writes by SIF DMA, each
   on its own 64-byte line */
int _sceCd_ncmdrdata[24] __attribute__((aligned(64))) = {0};

int _sceCd_ncmdsdata[1024] __attribute__((aligned(64))) = {0};

int _sceCd_rd_intr_data[36] __attribute__((aligned(64))) = {0};

int _sceCd_Read_cur_pos[4] __attribute__((aligned(64))) = {0};

sceSifRpcClientData _sceCd_cd_ncmd = {0};

int _sceCd_scmdrdata[264] __attribute__((aligned(64))) = {0};

int _sceCd_scmdsdata[258] __attribute__((aligned(64))) = {0};

int _sceCd_rcmdrdata[64] __attribute__((aligned(64))) = {0};

sceSifRpcClientData _sceCd_cd_scmd = {0};

int sceCdDiskReady_old(int mode)
{
    int v;
    int w;

    if (SCE_CD_debug > 0) {
        scePrintf("OLD DiskReady Call\n");
    }
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        return 6;
    }
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCd_scmd_semid);
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059A, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return (mode != 8) ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady ended\n");
    }
    v = *(int *)((int)_sceCd_scmdrdata | 0x20000000);
    SignalSema(_sceCd_scmd_semid);
    return v;
}

int sceCdDiskReady(int mode)
{
    int v;
    int w;
    int i;

    if (SCE_CD_debug > 0) {
        scePrintf("NEW DiskReady Call\n");
    }
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    i = 0;
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, 0x8000059C, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            if (i > 16) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            w = 0x100000;
            while (w--) {}
            i++;
        }
    }
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        return (mode != 8) ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady ended\n");
    }
    v = *(int *)((int)_sceCd_rcmdrdata | 0x20000000);
    SignalSema(_sceCd_rcmd_semid);
    return v;
}
