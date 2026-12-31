/* libkernl.a(filestub.o) */

#include <eekernel.h>
#include <sifrpc.h>
#include <string.h>
#include <libkernl_internal.h>
#include <sifcmd.h>

/* the async requests: the semaphores _sceFs_Rcv_Intr matches a reply against,
   -1 for a free slot, read and written under _fs_fsq_semid.  The interrupt
   writes it, so every access is volatile. */
volatile int _sceFs_q[32] = {
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
};

/* which of the two reply buffers the IOP filled last */
static int ee_retbuf_sel = 0;

static int _fs_init = 0;

/* whether the IOP module uses both reply buffers */
static int _fs_rcv_bufdbl = 0;

static int _fs_semid = -1;

static int _fs_iob_semid = -1;

static int _fs_fsq_semid = -1;

/* a descriptor: the IOP's number for the open file and the open mode, 0 when
   the slot is free */
typedef struct { /* field names derived */
    int fd;
    int inuse;
    int pad8[2];
} SceIob; /* derived name */

/* The requests the FS calls send in _send_data.  Each starts with the
   semaphore the caller waits on (negated for a no-wait request), the word the
   reply's result goes to and the reply mode; the rest is the call's
   arguments, with the descriptor's index in the iob table where the call
   names a descriptor. */
typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    int fd;
    void *buf;
    int nbyte;
    int pad6;
    int iob;
} FsReadReq; /* derived name */

/* the write request carries the unaligned head of the caller's buffer, the
   rest goes by DMA from its 16-byte aligned address */
typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    int fd;
    void *buf;
    int nbyte;
    int headLen;
    char head[16];
    int iob;
} FsWriteReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    void *drv;
} FsAddDrvReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    void *stat;
    unsigned char name[0x400];
} FsGetstatReq; /* derived name */

typedef struct { /* field names derived */
    int sema;
    int *result;
    int mode;
    unsigned int len;
    void *buf;
    char name[0x400];
} FsReadlinkReq; /* derived name */

static union { /* field names derived */
    int w[0x310];
    FsReadReq rd;
    FsWriteReq wr;
    FsAddDrvReq drv;
    FsGetstatReq st;
    FsReadlinkReq rl;
} _send_data __attribute__((aligned(64))); /* derived name */

static int _rcv_data_rpc[16] __attribute__((aligned(64)));

/* a reply: the request's semaphore, its command, where its result goes and
   the result's size, the result, then the command's own data */
typedef struct { /* field names derived */
    int sema;
    int cmd;
    int buf;
    int size;
    char result[4];
    char data[1068];
} FsReply; /* derived name */

static FsReply _rcv_data_cmd[2] __attribute__((aligned(64)));

static SceIob _iob[32];

static sceSifRpcClientData _cd;

static char _fsversion[4];

static char _sif_FsRcv_Data[0x40] __attribute__((aligned(64)));

/* the power-off handler and its argument */
typedef struct { /* field names derived */
    int (*func)(void *);
    void *arg;
    int reserved[14];
} FsPoffData; /* derived name */

static FsPoffData _sif_FsPoff_Data __attribute__((aligned(64)));

static unsigned int sceCbPoff_Gp;

static void _sceFsIobSemaMK(void)
{
    struct SemaParam args;
    if (_fs_iob_semid == -1) {
        args.option = 0;
        args.initCount = 1;
        args.maxCount = 1;
        _fs_iob_semid = CreateSema(&args);
        _fs_fsq_semid = CreateSema(&args);
    }
}

static void *new_iob(void)
{
    SceIob *p;
    SceIob *end;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    p = _iob;
    end = p + 32;
    while (p < end) {
        if (p->inuse == 0) {
            p->inuse = 0x10000000;
            SignalSema(_fs_iob_semid);
            return p;
        }
        p++;
    }
    SignalSema(_fs_iob_semid);
    return 0;
}

static void *get_iob(unsigned int i)
{
    SceIob *p;

    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    if (i < 32) {
        goto ok;
    }
    SignalSema(_fs_iob_semid);
    return 0;
ok:
    p = &_iob[i];
    SignalSema(_fs_iob_semid);
    return p;
}

/* The four-byte filesystem version stamp the IOP hands back
   in the RPC receive buffer; _fs_version() memcmps it against the two
   built-in stamps. */
typedef struct { /* field names derived */
    char v[4];
} SceFsVersion; /* derived name */

/* the FS reply packet the IOP leaves in _rcv_data_cmd; the handler reads it
   through the uncached accelerated window, so every record copy below is a
   byte-array assignment and gcc expands each one inline with the unaligned
   pairs the window forces. */
/* the readdir reply record and the 0x40-byte stat record */
typedef struct { /* field names derived */
    char v[0x144];
} SceFsDirent; /* derived name */

typedef struct { /* field names derived */
    char v[0x40];
} SceFsStatRec; /* derived name */

/* The SIF command handler for the FS reply.  Each reply word is its own
   local (the header's request id, command, buffer and size, then a
   command's destination and length), filled by a four-byte record copy
   through the uncached window. */
static void _sceFs_Rcv_Intr(void *pkt, void *arg)
{
    int id;
    int cmd;
    int buf;
    int size;
    int addr;
    int len;
    char *rcv;
    int *q;
    char *dst;
    char *udst;
    int i;
    int k;

    ee_retbuf_sel = _fs_rcv_bufdbl != 0 ? ((SifCmdHeader *)pkt)->opt : 0;
    rcv = (char *)((int)&_rcv_data_cmd[ee_retbuf_sel] | 0x20000000);
    *(SceFsVersion *)&id = *(SceFsVersion *)(rcv + 0x0);
    *(SceFsVersion *)&cmd = *(SceFsVersion *)(rcv + 0x4);
    *(SceFsVersion *)&buf = *(SceFsVersion *)(rcv + 0x8);
    *(SceFsVersion *)&size = *(SceFsVersion *)(rcv + 0xC);
    if (id >= 0) {
        memcpy((void *)buf, rcv + 0x10, size);
    }
    switch (cmd) {
    case 2:
        q = (int *)(rcv + 0x14);
        if (q[0] > 0) {
            dst = (char *)q[2];
            udst = (char *)((int)dst | 0x20000000);

            for (i = 0; i < q[0]; i++) {
                char *src = (char *)q + 0x10;

                dst[i] = udst[i] = src[i];
            }
        }
        if (q[1] > 0) {
            dst = (char *)q[3];
            udst = (char *)((int)dst | 0x20000000);

            for (i = 0; i < q[1]; i++) {
                char *src = (char *)q + 0x50;

                dst[i] = udst[i] = src[i];
            }
        }
        break;
    case 11:
        if (*(int *)buf > 0) {
            *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
            *(SceFsDirent *)addr = *(SceFsDirent *)(rcv + 0x18);
        }
        break;
    case 12:
        *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
        *(SceFsStatRec *)addr = *(SceFsStatRec *)(rcv + 0x18);
        break;
    case 23:
    case 25:
    case 26:
        *(SceFsVersion *)&addr = *(SceFsVersion *)(rcv + 0x14);
        *(SceFsVersion *)&len = *(SceFsVersion *)(rcv + 0x18);
        k = len;
        if (1024 < (unsigned int)k) {
            len = 1024;
            k = 1024;
        }
        memcpy((void *)addr, rcv + 0x1C, k);
        break;
    }
    if (id < 0) {
        id = -id;
        for (i = 0; i < 32; i++) {
            if (_sceFs_q[i] == id) {
                _sceFs_q[i] = -1;
                break;
            }
        }
    } else {
        iSignalSema(id);
    }
}

static void _sceFsSemInit(void)
{
    struct SemaParam self;
    if (_fs_semid == -1) {
        self.initCount = 1;
        self.maxCount = 1;
        self.option = 0;
        _fs_semid = CreateSema(&self);
    }
}

static int _sceFsWaitS(int arg)
{
    _sceFsSemInit();
    WaitSema(_fs_semid);
    return 0;
}

static void _sceFsSigSema(void)
{
    SignalSema(_fs_semid);
}

/* the power-off handler scePowerOffHandler sets, its argument and its gp */
int (*scePowerOffHandler(int (*func)(void *), void *arg))(void *)
{
    int (*old)(void *);
    int eie;
    FsPoffData *poff = &_sif_FsPoff_Data;

    _sceFsWaitS(27);
    if (_fs_init == 0) {
        sceFsInit();
    }
    eie = DIntr();
    old = poff->func;
    poff->arg = arg;
    poff->func = func;
    __asm__ __volatile__("sw $28, %0" : "=m"(sceCbPoff_Gp));
    if (eie) {
        EIntr();
    }
    _sceFsSigSema();
    return old;
}

static void _sceFs_Poff_Intr(void *pkt, void *data)
{
    FsPoffData *poff = data;
    int (*func)(void *) = poff->func;
    unsigned int old;

    if (func != 0) {
        __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(sceCbPoff_Gp));
        func(poff->arg);
        __asm__ __volatile__("move $28, %0" : : "r"(old));
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
}

int sceFsInit(void)
{
    static FsReply *rcv_adr[2];
    FsPoffData *poff = &_sif_FsPoff_Data;
    SceIob *p;
    SceIob *end;
    int i;
    int eie;
    int version;

    sceSifInitRpc(0);
    poff->func = 0;
    poff->arg = 0;
    eie = DIntr();
    sceSifAddCmdHandler(0x80000011, _sceFs_Rcv_Intr, &_sif_FsRcv_Data);
    sceSifAddCmdHandler(0x80000013, _sceFs_Poff_Intr, poff);
    if (eie) {
        EIntr();
    }
    for (;;) {
        if (sceSifBindRpc(&_cd, 0x80000001, 0) < 0) {
            return -1;
        }
        if (_cd.serve != 0) {
            break;
        }
        for (i = 0x100000; i != -1; i--) {
            ;
        }
    }
    _sceFsIobSemaMK();
    WaitSema(_fs_iob_semid);
    p = _iob;
    end = p + 32;
    while (p < end) {
        p->inuse = 0;
        p++;
    }
    SignalSema(_fs_iob_semid);
    rcv_adr[0] = &_rcv_data_cmd[0];
    rcv_adr[1] = &_rcv_data_cmd[1];
    if (sceSifCallRpc(&_cd, 0xFF, 0, rcv_adr, 8, _rcv_data_rpc, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    *(SceFsVersion *)_fsversion = *(SceFsVersion *)((int)&_rcv_data_rpc[0] | 0x20000000);
    *(SceFsVersion *)&version = *(SceFsVersion *)((int)&_rcv_data_rpc[1] | 0x20000000);
    _fs_rcv_bufdbl = version == 2;
    _fs_init = 1;
    return 0;
}

/* the stamp _fs_version accepts besides the library's own.  Defined here,
   after _sceFs_Rcv_Intr, its four dots follow that function's jump table in
   the member's .rodata, and the pointer is still the member's last .data
   word. */
static char *_fswildcard = "....";

static int _fs_version(void)
{
    char *s3 = __ps2_klibinfo__ + 12;
    char *s1 = _fsversion;
    int s2 = 0;
    int v0;
    v0 = memcmp(s1, s3, 4);
    if (v0 == 0)
        goto done;
    v0 = memcmp(s1, _fswildcard, 4);
    if (v0 == 0)
        goto done;
    v0 = memcmp(s3, _fswildcard, 4);
    s2 = (unsigned)0 < (unsigned)v0;
done:
    return s2;
}

int sceFsReset(void)
{
    _fs_init = 0;
    memset(_fsversion, 0, 4);
    return 0;
}

/* Varargs: the mode is the first anonymous argument, read after the
   new_iob() check.  One status local, rc, carries the RPC result, the
   uncached reply word and the returned index, the way sceLseek keeps its
   own.  The descriptor is stored before the in-use flag is or-ed. */
int sceOpen(unsigned char *name, int flags, ...)
{
    int *g = _send_data.w;
    int mode;
    SceIob *iob;
    int i;
    int idx;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0);
    if (_fs_init == 0)
        sceFsInit();
    if (_fs_version() != 0) {
        _sceFsSigSema();
        return 0xFFFEFFFC;
    }
    iob = new_iob();
    if (iob == 0) {
        _sceFsSigSema();
        return -0x13;
    }
    mode = *(int *)((char *)__builtin_next_arg(flags) - 0x30);
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0x14) = name[i];
        if (*((char *)g + i + 0x14) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x413] = 0;
    }
    idx = iob - _iob;
    g[3] = flags & 0x7FFFFFFF;
    g[4] = mode;
    g[0x414 / 4] = idx;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 0, 0, _send_data.w, 0x418, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    rc = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (rc == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        WaitSema(_fs_iob_semid);
        iob->inuse = 0;
        SignalSema(_fs_iob_semid);
        return result;
    }
    rc = idx;
    WaitSema(_fs_iob_semid);
    iob->fd = result;
    iob->inuse |= flags;
    SignalSema(_fs_iob_semid);
    return rc;
}

int sceClose(unsigned int fd)
{
    int *g = _send_data.w;
    SceIob *iob;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(1);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = iob->fd;
    g[3] = handle;
    g[4] = iob - _iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.w[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 1, 0, g, 0x14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    iob->inuse = 0;
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }
    return 0;
}

/* whether a descriptor was opened with the no-wait flag (0x8000, SCE_NOWAIT
   in the public SDK naming), read from the open-mode half of the
   descriptor's in-use word.  The name is ours. */
static inline int isNowait(unsigned short mode)
{
    return mode & 0x8000;
}

int sceLseek(unsigned int fd, int offset, int whence)
{
    int *g = _send_data.w;
    SceIob *iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(4);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }
    g[3] = iob->fd;
    g[4] = offset;
    g[5] = whence;
    g[6] = iob - _iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.w[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    if (inuse & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g[0];
                g[0] = -g[0];
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    rc = sceSifCallRpc(&_cd, 4, 0, _send_data.w, 0x1C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRead(int fd, void *buf, int nbyte)
{
    FsReadReq *g = &_send_data.rd;
    SceIob *iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    iob = get_iob(fd);
    _sceFsWaitS(2);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }
    g->fd = iob->fd;
    g->iob = iob - _iob;
    g->buf = buf;
    g->nbyte = nbyte;
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    _send_data.rd.sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    if (inuse & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if ((inuse & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }
    sceSifWriteBackDCache(g, 0x20);
    rc = sceSifCallRpc(&_cd, 2, 0, &_send_data.rd, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceWrite(int fd, void *buf, int nbyte)
{
    FsWriteReq *g = &_send_data.wr;
    SceIob *iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    int j;
    char *dst;
    int nb;
    int result;
    struct SemaParam sema;

    iob = get_iob(fd);
    _sceFsWaitS(3);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }
    g->fd = iob->fd;
    g->iob = iob - _iob;
    g->nbyte = nbyte;
    g->buf = buf;
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    _send_data.wr.sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    if (inuse & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g->sema;
                g->sema = -g->sema;
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    if (((unsigned int)buf & 0xF) == 0) {
        nb = 0;
    } else {
        nb = (unsigned int)buf / 16 * 16 + 16 - (unsigned int)buf;
    }
    if (nb > nbyte) {
        nb = nbyte;
    }
    if ((inuse & 0x20000000) == 0) {
        sceSifWriteBackDCache(buf, nbyte);
    }
    buf = (char *)((unsigned int)buf | 0x20000000);
    g->headLen = nb;
    /* the unaligned head of the buffer travels in the request */
    for (j = 0; j < nb; j++) {
        dst = g->head;
        dst[j] = ((char *)buf)[j];
    }
    rc = sceSifCallRpc(&_cd, 3, 0, &_send_data.wr, 0x30, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

/* the 8-byte status word the IOP leaves for requests 0x2 and 0x3 */

typedef struct { /* field names derived */
    char b[1024];
} SceIoctlArg; /* derived name */

int sceIoctl(unsigned int fd, int request, void *argp)
{
    static int *ip0;
    int *g = _send_data.w;
    SceIob *iob;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    rc = 1; /* a dead assignment the 2001 source carried: the sceSifCallRpc
               result below overwrites it, and nothing reads it before. */

    iob = get_iob(fd);
    _sceFsWaitS(5);
    ip0 = argp;
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }
    g[0x105] = 0;
    g[0x106] = 0;
    switch (request) {
    case 1:
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] != -1) {
                break;
            }
        }
        if (i == 0x20) {
            *(int *)ip0 = 0;
        } else {
            *(int *)ip0 = 1;
        }
        SignalSema(_fs_fsq_semid);
        _sceFsSigSema();
        return 0;
    case 2:
        *(int *)argp = *(int *)((int)_rcv_data_cmd[ee_retbuf_sel].result | 0x20000000);
        _sceFsSigSema();
        return 0;
    case 3:
        *(long long *)argp = *(long long *)((int)_rcv_data_cmd[ee_retbuf_sel].result | 0x20000000);
        _sceFsSigSema();
        return 0;
    }
    g[3] = iob->fd;
    g[4] = request;
    if (argp == 0) {
        g[0x107] = 0;
    } else {
        g[0x107] = 1024;
        *(SceIoctlArg *)((char *)g + 0x14) = *(SceIoctlArg *)argp;
    }
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    h = CreateSema(&sema);
    g[2] = 4;
    *(void **)(g + 1) = &result;
    g[0] = h;
    sceSifWriteBackDCache(_send_data.w, 0x420);
    rc = sceSifCallRpc(&_cd, 5, 0, _send_data.w, 0x420, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceIoctl2(unsigned int fd, int request, void *argp, unsigned int arglen, void *bufp,
              unsigned int buflen)
{
    int *g = _send_data.w;
    SceIob *iob;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(0x1A);
    if (_fs_init == 0) {
        sceFsInit();
    }
    if (iob == 0 || iob->inuse == 0) {
        _sceFsSigSema();
        return -9;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -0x16;
    }
    if (argp == 0) {
        g[0x107] = 0;
    } else {
        memcpy((char *)g + 0x14, argp, arglen);
    }
    g[3] = iob->fd;
    g[4] = request;
    g[0x107] = arglen;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[0x106] = buflen;
    g[2] = 4;
    *(void **)(g + 0x105) = bufp;
    g[0] = h;
    sceSifWriteBackDCache(_send_data.w, 0x420);
    rc = sceSifCallRpc(&_cd, 0x1A, 0, _send_data.w, 0x420, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

static int _sceCallCode(void *name, int code)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(code);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = ((char *)name)[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x40B) = 0;
        i = 0x3FF;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, code, 0, _send_data.w, i + 0xD, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRemove(void *name)
{
    return _sceCallCode(name, 6);
}

int sceMkdir(char *name, int mode)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(7);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0x10) = name[i];
        if (*((char *)g + i + 0x10) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x40F) = 0;
        i = 0x3FF;
    }
    g[3] = mode;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 7, 0, _send_data.w, i + 0x11, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRmdir(void *name)
{
    return _sceCallCode(name, 8);
}

int sceFormat(unsigned char *dev, unsigned char *blockdev, unsigned char *arg, int arglen)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xE);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = dev[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    if (blockdev == 0) {
        ((char *)g)[0x40C] = 0;
    } else {
        for (i = 0; i < 0x400; i++) {
            char *d = (char *)g + 0x40C;
            d[i] = blockdev[i];
            if (d[i] == 0) {
                break;
            }
        }
        if (i == 0x400) {
            ((char *)g)[0x80B] = 0;
        }
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++) {
        char *d = (char *)g + 0x80C;
        d[i] = arg[i];
    }
    g[0x303] = arglen;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(_send_data.w, 0xC10);
    rc = sceSifCallRpc(&_cd, 0xE, 0, _send_data.w, 0xC10, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceAddDrv(void *drv)
{
    FsAddDrvReq *g = &_send_data.drv;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xF);
    if (_fs_init == 0) {
        sceFsInit();
    }
    g->drv = drv;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.drv.sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xF, 0, g, 0x10, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -1;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -1;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceDelDrv(void *name)
{
    return _sceCallCode(name, 0x10);
}

int sceDopen(void *name)
{
    SceIob *iob;
    int rc;

    _sceFsWaitS(9);
    if (_fs_init == 0) {
        sceFsInit();
    }
    _sceFsSigSema();
    iob = new_iob();
    if (iob == 0) {
        return -19;
    }
    rc = _sceCallCode(name, 9);
    if (rc < 0) {
        WaitSema(_fs_iob_semid);
        iob->inuse = 0;
        SignalSema(_fs_iob_semid);
        return rc;
    }
    WaitSema(_fs_iob_semid);
    iob->fd = rc;
    rc = iob - _iob;
    SignalSema(_fs_iob_semid);
    return rc;
}

int sceDclose(unsigned int fd)
{
    int *g = _send_data.w;
    void *obj;
    int handle;
    int uv;
    int h;
    int rc;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xA);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (obj == 0 || ((int *)obj)[1] == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = ((int *)obj)[0];
    g[3] = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.w[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 0xA, 0, g, 0x14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    ((int *)obj)[1] = 0;
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    if (result < 0) {
        return result;
    }
    return 0;
}

int sceDread(unsigned int fd, int dbuf)
{
    int *g = _send_data.w;
    void *obj;
    int handle;
    int uv;
    int rc;
    int result;
    struct SemaParam buf;

    obj = get_iob(fd);
    _sceFsWaitS(0xB);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (obj == 0 || ((int *)obj)[1] == 0) {
        _sceFsSigSema();
        return -9;
    }
    handle = ((int *)obj)[0];
    g[4] = dbuf;
    g[3] = handle;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    _send_data.w[0] = dbuf = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 0xB, 0, g, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        WaitSema(dbuf);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(dbuf);
        return -0xB;
    }
    WaitSema(dbuf);
    DeleteSema(dbuf);
    return result;
}

int sceGetstat(unsigned char *name, void *stat)
{
    FsGetstatReq *g = &_send_data.st;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xC);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        g->name[0x3FF] = 0;
        i = 0x3FF;
    }
    g->stat = stat;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g->sema = h = CreateSema(&buf);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0xC, 0, &_send_data.st, i + 0x11, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

/* the 0x40-byte stat record the request carries; the copy below is a record
   assignment, which gcc expands inline, since memcpy stays a call at
   -fno-builtin */
typedef struct { /* field names derived */
    char v[0x40];
} SceFsStat; /* derived name */

int sceChstat(unsigned char *name, void *stat, int mask)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0xD);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((unsigned char *)g + i + 0x50) = name[i];
        if (*((unsigned char *)g + i + 0x50) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        *((char *)g + 0x44F) = 0;
        i = 0x3FF;
    }
    *(SceFsStat *)((char *)g + 0x10) = *(SceFsStat *)stat;
    g[3] = mask;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(_send_data.w, 0x450);
    rc = sceSifCallRpc(&_cd, 0xD, 0, _send_data.w, i + 0x51, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceRename(unsigned char *oldname, unsigned char *newname)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = oldname[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = newname[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(_send_data.w, 0x80C);
    rc = sceSifCallRpc(&_cd, 0x11, 0, _send_data.w, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceChdir(void *name)
{
    return _sceCallCode(name, 0x12);
}

int sceSync(unsigned char *name, int flag)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x13);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0x14) = name[i];
        if (*((char *)g + i + 0x14) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x413] = 0;
    }
    g[4] = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 0x13, 0, _send_data.w, 0x414, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceMount(unsigned char *fsname, unsigned char *devname, int flag, unsigned char *arg,
             int arglen)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x14);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = fsname[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = devname[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    if (arglen > 0x400) {
        _sceFsSigSema();
        return -7;
    }
    for (i = 0; i < arglen; i++) {
        char *d = (char *)g + 0x80C;
        d[i] = arg[i];
    }
    g[0x304] = arglen;
    g[0x303] = flag;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    sceSifWriteBackDCache(_send_data.w, 0xC14);
    rc = sceSifCallRpc(&_cd, 0x14, 0, _send_data.w, 0xC14, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceUmount(void *name)
{
    return _sceCallCode(name, 0x15);
}

long long sceLseek64(int fd, long long offset, int whence)
{
    int *g = _send_data.w;
    SceIob *iob;
    int inuse;
    int uv;
    int h;
    int rc;
    int i;
    long long result;
    struct SemaParam buf;

    iob = get_iob(fd);
    _sceFsWaitS(0x16);
    if (_fs_init == 0) {
        _sceFsSigSema();
        return -1;
    }
    if (iob == 0 || (inuse = iob->inuse) == 0) {
        _sceFsSigSema();
        return -9;
    }
    *(long long *)(g + 4) = offset;
    g[3] = iob->fd;
    g[6] = whence;
    g[7] = iob - _iob;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 8;
    _send_data.w[0] = h;
    if (inuse & 0x8000) {
        WaitSema(_fs_fsq_semid);
        for (i = 0; i < 0x20; i++) {
            if (_sceFs_q[i] == -1) {
                _sceFs_q[i] = g[0];
                g[0] = -g[0];
                break;
            }
        }
        SignalSema(_fs_fsq_semid);
    }
    rc = sceSifCallRpc(&_cd, 0x16, 0, _send_data.w, 0x20, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    if (isNowait(inuse)) {
        DeleteSema(h);
        return 0;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceDevctl(unsigned char *name, int cmd, unsigned char *arg, unsigned int arglen, void *bufp,
              unsigned int buflen)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x17);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = name[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        _sceFsSigSema();
        return -0x16;
    }
    for (i = 0; i < arglen; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = arg[i];
    }
    g[0x204] = arglen;
    g[0x203] = cmd;
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    h = CreateSema(&buf);
    g[0x206] = buflen;
    *(void **)(g + 1) = &result;
    g[2] = 4;
    *(void **)(g + 0x205) = bufp;
    g[0] = h;
    sceSifWriteBackDCache(_send_data.w, 0x81C);
    rc = sceSifCallRpc(&_cd, 0x17, 0, _send_data.w, 0x81C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceSymlink(unsigned char *existing, unsigned char *newpath)
{
    int *g = _send_data.w;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam buf;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        *((char *)g + i + 0xC) = existing[i];
        if (*((char *)g + i + 0xC) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x40B] = 0;
    }
    for (i = 0; i < 0x400; i++) {
        char *d = (char *)g + 0x40C;
        d[i] = newpath[i];
        if (d[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        ((char *)g)[0x80B] = 0;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    buf.option = 0;
    g[0] = h = CreateSema(&buf);
    *(void **)(g + 1) = &result;
    g[2] = 4;
    rc = sceSifCallRpc(&_cd, 0x18, 0, _send_data.w, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}

int sceReadlink(unsigned char *name, void *buf, unsigned int len)
{
    FsReadlinkReq *g = &_send_data.rl;
    int uv;
    int h;
    int rc;
    int i;
    int result;
    struct SemaParam sema;

    _sceFsWaitS(0x11);
    if (_fs_init == 0) {
        sceFsInit();
    }
    for (i = 0; i < 0x400; i++) {
        g->name[i] = name[i];
        if (g->name[i] == 0) {
            break;
        }
    }
    if (i == 0x400) {
        g->name[0x3FF] = 0;
    }
    if (len >= 0x400) {
        len = 0x3FF;
    }
    g->buf = buf;
    g->len = len;
    sceSifWriteBackDCache(buf, len);
    sema.maxCount = 1;
    sema.initCount = 0;
    sema.option = 0;
    g->sema = h = CreateSema(&sema);
    g->result = &result;
    g->mode = 4;
    rc = sceSifCallRpc(&_cd, 0x19, 0, &_send_data.rl, 0x80C, _rcv_data_rpc, 4, 0, 0);
    if (rc < 0) {
        DeleteSema(h);
        _sceFsSigSema();
        return -0xB;
    }
    uv = *(int *)((int)_rcv_data_rpc | 0x20000000);
    _sceFsSigSema();
    if (uv == 0) {
        DeleteSema(h);
        return -0xB;
    }
    WaitSema(h);
    DeleteSema(h);
    return result;
}
