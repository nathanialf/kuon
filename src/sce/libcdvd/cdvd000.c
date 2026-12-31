/* libcdvd.a(cdvd000): the ncmd and scmd pre-checks and the search, sync, init
 * and disk-ready entry points.  The member's functions that switch gp for a
 * callback (0x11a518, 0x11a620, 0x11a9d0, 0x11aa50) are not here yet, and
 * split its text; FUN_0011a580.c and FUN_0011a6f0.c hold the rest. */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libcdvd.h>
#include <libcdvd_internal.h>

/* the search RPC's request record: the 0x24-byte file entry the reply fills,
   the 256-byte name, then the request's own address and
   the disc layer to search. */
typedef struct { /* field names derived */
    unsigned char file[0x24];
    char name[0x100];
    void *addr;
    int layer;
} CdSearchReq; /* derived name */

/* The member's .data in link order.  The names the other libcdvd members
   bind to are globals; the rest are statics named for their role.  Every SIF
   RPC buffer is 64-byte aligned, a cache line.  The bind states are -1 until
   the server is bound and 0 after. */
static char sceCdvdVersion[16] = "PsIIlibcdvd 2800"; /* derived name */

int SCE_CD_debug = 0;

int D_00226454 = 0; /* the callback thread */

static int scmd_keep_cmd = 0; /* derived name */

static int ncmd_keep_cmd = 0; /* derived name */

volatile int D_00226460 = -1; /* the semaphore the callback thread waits on */

/* volatile: the power-off interrupt (0x11aa50) reads it */
static volatile int poff_busy = 0; /* derived name */

/* volatile, with the two below: one thread creates and resets the handles,
   others and the SIF interrupt read them */
volatile int _sceCd_ncmd_semid = -1;

volatile int _sceCd_scmd_semid = -1; /* volatile: as above */

volatile int D_00226470 = -1; /* volatile: as above; the semaphore of sceCdDiskReady */

/* volatile: the SIF interrupt and the callback thread clear it */
volatile int _sceCd_c_cb_sem = 0;

/* volatile: sceCdSetEEReadMode sets it from any thread */
volatile int _sceCd_ee_read_mode = 0;

static int ncmd_bind = -1; /* derived name */

static int poff_bind = -1; /* derived name */

static int search_bind = -1; /* derived name */

static int diskready_bind = -1; /* derived name */

static int scmd_bind = -1; /* derived name */

static int init_bind = -1; /* derived name */

static int init_count = 0; /* derived name */

/* The command number the SIF RPC end interrupt writes and the callback thread
   polls: read back after every store, in every function of the member. */
volatile int sceCdCbfunc_num = 0;

/* volatile: written by the SIF interrupt, read by the callback thread */
volatile int sceCdCbfunc_number = 0;

/* the RPC receive and send buffers the IOP reads and writes by SIF DMA, each
   on its own 64-byte line */
int _sceCd_ncmdrdata[32] __attribute__((aligned(64))) = {0};

int _sceCd_ncmdsdata[1024] __attribute__((aligned(64))) = {0};

int _sceCd_rd_intr_data[48] __attribute__((aligned(64))) = {0};

int _sceCd_Read_cur_pos[4] __attribute__((aligned(64))) = {0};

sceSifRpcClientData _sceCd_cd_ncmd = {0};

int _sceCd_scmdrdata[272] __attribute__((aligned(64))) = {0};

int _sceCd_scmdsdata[258] __attribute__((aligned(64))) = {0};

static int diskready_rdata[64] __attribute__((aligned(64))) = {0}; /* derived name */

sceSifRpcClientData _sceCd_cd_scmd = {0};

/* The member's .bss from its first SIF buffer on: each bound server's client
   record and buffers. */
static CdSearchReq search_req __attribute__((aligned(64))); /* derived name */

static int search_rdata[16] __attribute__((aligned(64))); /* derived name */

static sceSifRpcClientData search_cd; /* derived name */

static sceSifRpcClientData init_cd; /* derived name */

static sceSifRpcClientData diskready_cd; /* derived name */

static int init_sdata __attribute__((aligned(64)));      /* derived name */
static int diskready_sdata __attribute__((aligned(16))); /* derived name */

/* has the IOP tell the EE of a power-off */
int PowerOffCB(void)
{
    int eie;

    poff_busy = 1;
    eie = DIntr();
    sceSifAddCmdHandler(0x80000012, _sceCd_Poff_Intr, 0);
    if (eie) {
        EIntr();
    }
    poff_busy = 0;
    poff_bind = 1;
    return 1;
}

/* the file entry the call fills in, libcdvd's sceCdlFILE: the first sector,
   the byte length, the name and the date.  This member copies it whole as
   0x24 bytes and reads its words by offset; the copy's lwl/lwr pairs show the
   record it copies is byte-aligned here, so its body is the bytes. */
typedef struct sceCdlFILE {
    unsigned char b[0x24];
} sceCdlFILE;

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
    ncmd_keep_cmd = 1;
    ReferThreadStatus(D_00260798, &D_002607a0);
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (search_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&search_cd, 0x80000597, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdSearchFile\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (search_cd.serve != 0) {
                search_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    for (i = 0; i < 0x100; i++) {
        if ((search_req.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 0x100) {
        search_req.name[i - 1] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("ee call cmd search %s\n", search_req.name);
    }
    search_req.layer = layer;
    req = (char *)&search_req;
    *(char **)(req + 0x124) = req;
    sceSifWriteBackDCache(req, 300);
    if (sceSifCallRpc(&search_cd, 0, 0, req, 300, search_rdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    *fp = *(sceCdlFILE *)((int)req | 0x20000000);
    if (SCE_CD_debug > 0) {
        scePrintf("search name %s\n", (char *)fp + 8);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search size %d\n", ((int *)fp)[1]);
    }
    if (SCE_CD_debug > 0) {
        scePrintf("search loc lbn %d\n", ((int *)fp)[0]);
    }
    v = *(int *)((int)search_rdata | 0x20000000);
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
            scePrintf("Ncmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, ncmd_keep_cmd);
        }
        return 0;
    }
    ncmd_keep_cmd = cmd;
    ReferThreadStatus(D_00260798, &D_002607a0);
    if (sceCdSync(1) != 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (ncmd_bind < 0) {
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
                ncmd_bind = 0;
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
    if (sceSifCallRpc(&_sceCd_cd_ncmd, 0xE, 0, 0, 0, p, 4, 0, 0) < 0) {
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
            scePrintf("Scmd fail sema cur_cmd:%d keep_cmd:%d\n", cmd, scmd_keep_cmd);
        }
        return 0;
    }
    scmd_keep_cmd = cmd;
    ReferThreadStatus(D_00260798, &D_002607a0);
    if (sceCdSyncS(1) != 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    if (scmd_bind < 0) {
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
                scmd_bind = 0;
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

    if (sceCdSyncS(1) != 0) {
        return 0;
    }
    sceSifInitRpc(0);
    D_00260798 = GetThreadId();
    poff_busy = 1;
    search_bind = -1;
    ncmd_bind = -1;
    scmd_bind = -1;
    diskready_bind = -1;
    init_bind = -1;
    poff_bind = -1;
    _sceCd_ee_read_mode = 0;
    init_count++;
    while (1) {
        r = sceSifBindRpc(&init_cd, 0x80000592, 0);
        if (r < 0) {
            if (SCE_CD_debug > 0) {
                scePrintf("Libcdvd bind err %d CD_Init %d\n", r, init_count);
            }
            w = 0x100000;
            while (w--) {}
            continue;
        }
        if (init_cd.serve != 0) {
            init_sdata = mode;
            init_bind = 0;
            sceSifWriteBackDCache(&init_sdata, 4);
            p = _sceCd_scmdrdata;
            if (sceSifCallRpc(&init_cd, 0, 0, &init_sdata, 4, p, 16, 0, 0) < 0) {
                poff_busy = 0;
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
    poff_busy = 0;
    switch (mode) {
    case 5:
        if (SCE_CD_debug > 0) {
            scePrintf("Libcdvd Exit\n");
        }
        cdvd_exit();
        _sceCd_ncmd_semid = -1;
        _sceCd_scmd_semid = -1;
        D_00226460 = -1;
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
    if (diskready_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&diskready_cd, 0x8000059A, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (diskready_cd.serve != 0) {
                diskready_bind = 0;
                break;
            }
            w = 0x100000;
            while (w--) {}
        }
    }
    diskready_sdata = mode;
    sceSifWriteBackDCache(&diskready_sdata, 4);
    if (sceSifCallRpc(&diskready_cd, 0, 0, &diskready_sdata, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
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
    if (D_00226470 != PollSema(D_00226470)) {
        return (mode != 8) ? 6 : -1;
    }
    sceSifInitRpc(0);
    i = 0;
    if (diskready_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&diskready_cd, 0x8000059C, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf("Libcdvd bind err CdDiskReady\n");
                }
                w = 0x100000;
                while (w--) {}
                continue;
            }
            if (diskready_cd.serve != 0) {
                diskready_bind = 0;
                break;
            }
            if (i > 16) {
                SignalSema(D_00226470);
                return sceCdDiskReady_old(mode);
            }
            w = 0x100000;
            while (w--) {}
            i++;
        }
    }
    diskready_sdata = mode;
    sceSifWriteBackDCache(&diskready_sdata, 4);
    if (sceSifCallRpc(&diskready_cd, 0, 0, &diskready_sdata, 4, diskready_rdata, 4, 0, 0) < 0) {
        SignalSema(D_00226470);
        return (mode != 8) ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf("DiskReady ended\n");
    }
    v = *(int *)((int)diskready_rdata | 0x20000000);
    SignalSema(D_00226470);
    return v;
}
