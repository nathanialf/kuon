/* libmc.a member libmc.o */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libmc.h>
#include <string.h>

/* the request block of the calls that name a file: the card, the call's
   flags, the directory-entry count sceMcGetDir asks for, and the buffer the
   answer goes to */
typedef struct { /* field names derived */
    int port;
    int slot;
    int flags;
    int maxent;
    void *data;
    char name[1024];
} NameReq; /* derived name */

/* the 48-byte RPC command block of the calls that name no file.  sceMcWrite
   sends the unaligned head of the caller's buffer in the block itself, origin
   its length, and the 16-byte aligned rest by address.
   sceMcChangeThreadPriority gives the priority in origin. */
typedef struct {   /* field names derived */
    int fd;        /* 0x00 */
    int port;      /* 0x04 */
    int slot;      /* 0x08 */
    int size;      /* 0x0C */
    int offset;    /* 0x10 */
    int origin;    /* 0x14 */
    void *addr;    /* 0x18 */
    void *recv;    /* 0x1C */
    char head[16]; /* 0x20 */
} McCmd;           /* derived name */

/* The member's .data in link order: the build stamp, the number of the call
   in flight that sceMcSync completes, the semaphore every entry point takes,
   and the one the end callbacks signal and sceMcSync waits on; both are -1
   until sceMcInit creates them. */
static char __ps2_libinfo__[16] = "PsIIlibmc   2800";

static int mcRunCmdNo = 0;

static int semaidRegFunc = -1;

static int semaid_timerfunc = -1;

/* The member's .bss in link order, all file statics: the mcserv client
   record, the three answer pointers sceMcGetInfo leaves for its end
   callback, and the RPC buffers, each SIF buffer on its own 64-byte cache
   line. */
static sceSifRpcClientData mcClientID __attribute__((aligned(64)));

static int *typeAddr;

static int *freeAddr;

static int *formAddr;

/* the file information of sceMcSetFileInfo, and sceMcRename's new name */
static sceMcTblGetDir buffFileInfo __attribute__((aligned(64)));

static McCmd sifParamOrd __attribute__((aligned(64)));

static NameReq sifParamFname;

static char sifParamNext[192] __attribute__((aligned(64)));

static char currentDir[4096] __attribute__((aligned(64)));

static int retval[16] __attribute__((aligned(64)));

int sceMcInit(void)
{
    struct SemaParam sema;
    int i;
    int r;

    if (semaidRegFunc < 0) {
        sema.initCount = 1;
        sema.maxCount = 1;
        sema.option = 0;
        semaidRegFunc = CreateSema(&sema);
        sema.maxCount = 1;
        sema.initCount = 0;
        sema.option = 0;
        semaid_timerfunc = CreateSema(&sema);
    }
    sceMcSync(0, 0, 0);
    WaitSema(semaidRegFunc);
    sceSifInitRpc(0);
    while (1) {
        if (sceSifBindRpc(&mcClientID, 0x80000400, 0) < 0) {
            scePrintf("bind error libmc \n");
            for (;;) {}
        }
        if (mcClientID.serve != 0) {
            break;
        }
        for (i = 0x100000; i != 0; i--) {}
    }
    r = sceSifCallRpc(&mcClientID, 254, 0, &sifParamOrd, 48, retval, 12, 0, 0);
    SignalSema(semaidRegFunc);
    if (r < 0) {
        mcClientID.serve = 0;
        return r - 100;
    }
    if (retval[1] < 0x20A) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        mcClientID.serve = 0;
        return -120;
    }
    if (retval[2] < 0x20E) {
        scePrintf("libmc: too old release of mcman.irx\n");
        mcClientID.serve = 0;
        return -121;
    }
    return retval[0];
}

int sceMcEnd(void)
{
    if (semaidRegFunc >= 0) {
        DeleteSema(semaidRegFunc);
        semaidRegFunc = -1;
        DeleteSema(semaid_timerfunc);
    }
    return 1;
}

/* gives another library the answer buffer, the call in flight and the client */
void *_lmcGetClientPtr(int *rdata, int *func)
{
    rdata[0] = (int)retval;
    func[0] = (int)&mcRunCmdNo;
    retval[15] = semaidRegFunc;
    return &mcClientID;
}

/* the end callback of the calls that have nothing to copy out */
static void mceSifRpcEndFunc(void *arg)
{
    iSignalSema(semaid_timerfunc);
}

int sceMcChangeThreadPriority(int priority)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.origin = priority;
    r = sceSifCallRpc(&mcClientID, 20, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 20;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcGetSlotMax(int port)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.port = port;
    r = sceSifCallRpc(&mcClientID, 21, 0, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        SignalSema(semaidRegFunc);
        return r;
    }
    SignalSema(semaidRegFunc);
    return retval[0];
}

int sceMcOpen(int port, int slot, char *name, int flags)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.port = port;
    sifParamFname.flags = flags;
    sifParamFname.slot = slot;
    sifParamFname.name[1023] = 0;
    r = sceSifCallRpc(&mcClientID, 2, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 2;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcMkdir(int port, int slot, char *name)
{
    int ret = sceMcOpen(port, slot, name, 0x40);
    if (ret == 0) {
        mcRunCmdNo = 11;
    }
    return ret;
}

int sceMcClose(int fd)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.fd = fd;
    r = sceSifCallRpc(&mcClientID, 3, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 3;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcSeek(int fd, int offset, int origin)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.offset = offset;
    sifParamOrd.origin = origin;
    r = sceSifCallRpc(&mcClientID, 4, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 4;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

typedef struct {  /* field names derived */
    int n0;       /* 0x00 */
    int n1;       /* 0x04 */
    char *d0;     /* 0x08 */
    char *d1;     /* 0x0C */
    char b0[64];  /* 0x10 */
    char b1[112]; /* 0x50 */
} FixAlign;       /* derived name */

static void mceIntrReadFixAlign(void *arg)
{
    FixAlign *p;
    char *d;
    int i;

    p = (FixAlign *)((unsigned int)arg | 0x20000000);
    if (p->n0 != 0) {
        d = p->d0;
        for (i = 0; i < p->n0; i++) {
            *d++ = p->b0[i];
        }
    }
    if (p->n1 != 0) {
        d = p->d1;
        for (i = 0; i < p->n1; i++) {
            *d++ = p->b1[i];
        }
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcRead(int fd, void *buf, int len)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.fd = fd;
    sifParamOrd.recv = sifParamNext;
    sifParamOrd.addr = buf;
    sifParamOrd.size = len;
    sceSifWriteBackDCache(buf, len);
    sceSifWriteBackDCache(sifParamNext, 192);
    r = sceSifCallRpc(&mcClientID, 5, 1, &sifParamOrd, 48, retval, 4, mceIntrReadFixAlign,
                      sifParamNext);
    if (r == 0) {
        mcRunCmdNo = 5;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcWrite(int fd, void *buf, int len)
{
    int n;
    unsigned int i;
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.fd = fd;
    if (len < 17) {
        sifParamOrd.origin = len;
        sifParamOrd.size = 0;
        sifParamOrd.addr = 0;
    } else {
        n = (int)(((((unsigned int)buf - 1) & 0xFFFFFFF0) + 16) - (unsigned int)buf);
        sifParamOrd.origin = n;
        sifParamOrd.size = len - n;
        sifParamOrd.addr = (char *)buf + n;
    }
    for (i = 0; i < sifParamOrd.origin; i++) {
        sifParamOrd.head[i] = ((char *)buf)[i];
    }
    FlushCache(0);
    r = sceSifCallRpc(&mcClientID, 6, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 6;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcSync(int mode, int *cmd, int *result)
{
    int r;

    if (mcRunCmdNo == 0) {
        return -1;
    }
    if (PollSema(semaid_timerfunc) < 0) {
        r = 1;
    } else {
        r = 0;
    }
    if (mode == 0 && r != 0) {
        WaitSema(semaid_timerfunc);
        r = 0;
    }
    r = (r == 0);
    if (cmd != 0) {
        *cmd = mcRunCmdNo;
    }
    if (r != 0) {
        mcRunCmdNo = 0;
        if (result != 0) {
            *result = retval[0];
        }
        SignalSema(semaidRegFunc);
    }
    return r;
}

static void mceGetInfoApdx(void *arg)
{
    int *info = (int *)((unsigned int)arg | 0x20000000);
    if (typeAddr)
        *typeAddr = info[0];
    if (freeAddr)
        *freeAddr = info[1];
    if (formAddr)
        *formAddr = info[36];
    iSignalSema(semaid_timerfunc);
}

/* asks for what the three pointers are given for: in the block origin stands for
   the type, offset for the free space and size for the format */
int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    sifParamOrd.recv = sifParamNext;
    if (type != 0) {
        sifParamOrd.origin = 1;
    } else {
        sifParamOrd.origin = 0;
    }
    if (free != 0) {
        sifParamOrd.offset = 1;
    } else {
        sifParamOrd.offset = 0;
    }
    if (format != 0) {
        sifParamOrd.size = 1;
    } else {
        sifParamOrd.size = 0;
    }
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(sifParamNext, 192);
    r = sceSifCallRpc(&mcClientID, 1, 1, &sifParamOrd, 48, retval, 4, mceGetInfoApdx, sifParamNext);
    if (r == 0) {
        mcRunCmdNo = 1;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, 53, 0, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0) != 0) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return -1;
    }
    return retval[0];
}

int sceMcGetDir(int port, int slot, char *name, unsigned int flags, int nblk, sceMcTblGetDir *table)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    sifParamFname.maxent = nblk;
    sifParamFname.data = table;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    if (nblk >= 0) {
        sceSifWriteBackDCache(table, nblk * 64);
    }
    r = sceSifCallRpc(&mcClientID, 13, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 13;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

static void mceStorePwd(void *arg)
{
    char *pwd = arg;
    int n;

    if (pwd != 0) {
        if (strlen((char *)((int)currentDir | 0x20000000)) < 1024) {
            n = strlen((char *)((int)currentDir | 0x20000000));
        } else {
            n = 1023;
        }
        memcpy(pwd, (char *)((int)currentDir | 0x20000000), n);
        pwd[n] = 0;
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcChdir(int port, int slot, char *name, char *pwd)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.data = currentDir;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    sceSifWriteBackDCache(currentDir, 1024);
    r = sceSifCallRpc(&mcClientID, 12, 1, &sifParamFname, 1044, retval, 4, mceStorePwd, pwd);
    if (r == 0) {
        mcRunCmdNo = 12;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcFormat(int port, int slot)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    r = sceSifCallRpc(&mcClientID, 16, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 16;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcDelete(int port, int slot, char *name)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.name[1023] = 0;
    sifParamFname.flags = 0;
    r = sceSifCallRpc(&mcClientID, 15, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 15;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcFlush(int fd)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.fd = fd;
    r = sceSifCallRpc(&mcClientID, 10, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 10;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcSetFileInfo(int port, int slot, char *name, sceMcTblGetDir *src, int flags)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    flags &= 7;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    buffFileInfo = *src;
    sifParamFname.data = &buffFileInfo;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    FlushCache(0);
    r = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 14;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcRename(int port, int slot, char *name, char *newname)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0 || newname == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = 0x10;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    strncpy((char *)buffFileInfo.EntryName, newname, 32);
    buffFileInfo.EntryName[31] = 0;
    sifParamFname.data = &buffFileInfo;
    FlushCache(0);
    r = sceSifCallRpc(&mcClientID, 14, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 19;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcUnformat(int port, int slot)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    sifParamOrd.port = port;
    sifParamOrd.slot = slot;
    r = sceSifCallRpc(&mcClientID, 17, 1, &sifParamOrd, 48, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 17;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcGetEntSpace(int port, int slot, char *name)
{
    int r;

    if (mcClientID.serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0 || *name == 0) {
        SignalSema(semaidRegFunc);
        return -210;
    }
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 1023);
    sifParamFname.name[1023] = 0;
    r = sceSifCallRpc(&mcClientID, 18, 1, &sifParamFname, 1044, retval, 4, mceSifRpcEndFunc, 0);
    if (r == 0) {
        mcRunCmdNo = 18;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}
