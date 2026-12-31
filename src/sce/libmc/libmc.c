/* libmc.a member libmc.o */
#include <eekernel.h>
#include <sifrpc.h>
#include <sifcmd.h>
#include <libmc.h>
#include <string.h>

/* the auxiliary block of a file call: the file information sceMcSetFileInfo
   copies whole from its caller, and the new name sceMcRename gives */
typedef struct { /* field names derived */
    char info[0x20];
    char name[0x20];
} AuxReq; /* derived name */

/* the request block of the calls that name a file: the card, the call's
   flags, the directory-entry count sceMcGetDir asks for, and the buffer the
   answer goes to */
typedef struct { /* field names derived */
    int port;
    int slot;
    int flags;
    int maxent;
    void *data;
    char name[0x400];
} NameReq; /* derived name */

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

static AuxReq buffFileInfo __attribute__((aligned(64)));

static char sifParamOrd[0x30] __attribute__((aligned(64)));

static NameReq sifParamFname;

static char sifParamNext[0xC0] __attribute__((aligned(64)));

static char currentDir[0x1000] __attribute__((aligned(64)));

static char retval[0x40] __attribute__((aligned(64)));

int sceMcInit(void)
{
    struct SemaParam sema;
    sceSifRpcClientData *cd;
    sceSifRpcClientData *dev;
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
        cd = &mcClientID;
        if (cd->serve != 0) {
            break;
        }
        for (i = 0x100000; i != 0; i--) {}
    }
    dev = &mcClientID;
    r = sceSifCallRpc(dev, 0xFE, 0, sifParamOrd, 0x30, retval, 0xC, 0, 0);
    SignalSema(semaidRegFunc);
    if (r < 0) {
        dev->serve = 0;
        return r - 0x64;
    }
    if (((int *)retval)[1] < 0x20A) {
        scePrintf("libmc: too old release of mcserv.irx\n");
        dev->serve = 0;
        return -0x78;
    }
    if (((int *)retval)[2] < 0x20E) {
        scePrintf("libmc: too old release of mcman.irx\n");
        dev->serve = 0;
        return -0x79;
    }
    return *(int *)retval;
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

/* The two answer words are stored as integers: typed as pointer stores, the
   semaidRegFunc load below moves above the first of them. */
void *_lmcGetClientPtr(int *rdata, int *func)
{
    rdata[0] = (int)retval;
    func[0] = (int)&mcRunCmdNo;
    *(int *)(retval + 0x3C) = semaidRegFunc;
    return &mcClientID;
}

/* the end callback of the calls that have nothing to copy out */
static void mceSifRpcEndFunc(void *arg)
{
    iSignalSema(semaid_timerfunc);
}

int sceMcChangeThreadPriority(int arg)
{
    sceSifRpcClientData *dev;
    char *blk;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    blk = sifParamOrd;
    *(int *)(blk + 0x14) = arg;
    r = sceSifCallRpc(dev, 0x14, 1, blk, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x14;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcGetSlotMax(int arg)
{
    sceSifRpcClientData *dev;
    char *blk;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    blk = sifParamOrd;
    *(int *)(blk + 4) = arg;
    r = sceSifCallRpc(dev, 0x15, 0, blk, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        SignalSema(semaidRegFunc);
        return r;
    }
    SignalSema(semaidRegFunc);
    return *(int *)retval;
}

int sceMcOpen(int port, int slot, char *name, int flags)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.port = port;
    sifParamFname.flags = flags;
    sifParamFname.slot = slot;
    sifParamFname.name[0x3FF] = 0;
    r = sceSifCallRpc(dev, 2, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 2;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcMkdir(int port, int slot, char *name)
{
    int ret = sceMcOpen(port, slot, name, 0x40);
    if (ret == 0) {
        mcRunCmdNo = 0xB;
    }
    return ret;
}

int sceMcClose(int arg)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    *(int *)sifParamOrd = arg;
    r = sceSifCallRpc(dev, 0x3, 1, sifParamOrd, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x3;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcSeek(int fd, int offset, int origin)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    *(int *)sifParamOrd = fd;
    *(int *)(sifParamOrd + 0x10) = offset;
    *(int *)(sifParamOrd + 0x14) = origin;
    r = sceSifCallRpc(dev, 4, 1, sifParamOrd, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 4;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

typedef struct {   /* field names derived */
    int n0;        /* 0x00 */
    int n1;        /* 0x04 */
    char *d0;      /* 0x08 */
    char *d1;      /* 0x0C */
    char b0[0x40]; /* 0x10 */
    char b1[0x70]; /* 0x50 */
} FixAlign;        /* derived name */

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

/* the 0x30-byte RPC command block sceMcWrite sends: the unaligned head of
   the caller's buffer travels in the block itself, the 16-byte aligned rest
   by address.  The words sceMcWrite leaves alone are named after the other
   calls that fill the same block: the card sceMcGetSlotMax, sceMcFormat and
   sceMcUnformat put at 0x04 and 0x08, the offset sceMcSeek puts at 0x10. */
typedef struct {          /* field names derived */
    int fd;               /* 0x00 */
    int port;             /* 0x04 */
    int slot;             /* 0x08 */
    int size;             /* 0x0C */
    int offset;           /* 0x10 */
    unsigned int headLen; /* 0x14 */
    void *addr;           /* 0x18 */
    void *recv;           /* 0x1C */
    char head[16];        /* 0x20 */
} McCmd;                  /* derived name */

int sceMcRead(int fd, void *buf, int len)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    *(int *)sifParamOrd = fd;
    ((McCmd *)sifParamOrd)->recv = sifParamNext;
    ((McCmd *)sifParamOrd)->addr = buf;
    *(int *)(sifParamOrd + 0xC) = len;
    sceSifWriteBackDCache(buf, len);
    sceSifWriteBackDCache(sifParamNext, 0xC0);
    r = sceSifCallRpc(dev, 5, 1, sifParamOrd, 0x30, retval, 4, mceIntrReadFixAlign, sifParamNext);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 5;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcWrite(int fd, void *buf, int len)
{
    sceSifRpcClientData *dev;
    int n;
    unsigned int i;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    ((McCmd *)sifParamOrd)->fd = fd;
    if (len < 0x11) {
        ((McCmd *)sifParamOrd)->headLen = len;
        ((McCmd *)sifParamOrd)->size = 0;
        ((McCmd *)sifParamOrd)->addr = 0;
    } else {
        n = (int)(((((unsigned int)buf - 1) & 0xFFFFFFF0) + 0x10) - (unsigned int)buf);
        ((McCmd *)sifParamOrd)->headLen = n;
        ((McCmd *)sifParamOrd)->size = len - n;
        ((McCmd *)sifParamOrd)->addr = (char *)buf + n;
    }
    for (i = 0; i < ((McCmd *)sifParamOrd)->headLen; i++) {
        ((McCmd *)sifParamOrd)->head[i] = ((char *)buf)[i];
    }
    FlushCache(0);
    r = sceSifCallRpc(&mcClientID, 6, 1, sifParamOrd, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 6;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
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
            *result = *(int *)retval;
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

/* sceMcGetInfo's view of the same 0x30-byte command block: the card to ask,
   a flag per answer wanted, and the result buffer.  The file and buffer words
   at 0x00 and 0x18, which sceMcGetInfo leaves alone, are named as sceMcWrite's
   view names them. */
typedef struct {    /* field names derived */
    int fd;         /* 0x00 */
    int port;       /* 0x04 */
    int slot;       /* 0x08 */
    int wantFormat; /* 0x0C */
    int wantFree;   /* 0x10 */
    int wantType;   /* 0x14 */
    void *addr;     /* 0x18 */
    char *result;   /* 0x1C */
} McInfoCmd;        /* derived name */

int sceMcGetInfo(int port, int slot, int *type, int *free, int *format)
{
    sceSifRpcClientData *dev;
    int r;

    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    ((McInfoCmd *)sifParamOrd)->port = port;
    ((McInfoCmd *)sifParamOrd)->slot = slot;
    ((McInfoCmd *)sifParamOrd)->result = sifParamNext;
    if (type != 0) {
        ((McInfoCmd *)sifParamOrd)->wantType = 1;
    } else {
        ((McInfoCmd *)sifParamOrd)->wantType = 0;
    }
    if (free != 0) {
        ((McInfoCmd *)sifParamOrd)->wantFree = 1;
    } else {
        ((McInfoCmd *)sifParamOrd)->wantFree = 0;
    }
    if (format != 0) {
        ((McInfoCmd *)sifParamOrd)->wantFormat = 1;
    } else {
        ((McInfoCmd *)sifParamOrd)->wantFormat = 0;
    }
    typeAddr = type;
    freeAddr = free;
    formAddr = format;
    sceSifWriteBackDCache(sifParamNext, 0xC0);
    r = sceSifCallRpc(&mcClientID, 1, 1, sifParamOrd, 0x30, retval, 4, mceGetInfoApdx,
                      sifParamNext);
    if (r == 0) {
        mcRunCmdNo = 1;
    } else {
        SignalSema(semaidRegFunc);
    }
    return r;
}

int sceMcUdCheckNewCard(void)
{
    if (sceSifCallRpc(&mcClientID, 53, 0, sifParamOrd, 0x30, retval, 4, mceSifRpcEndFunc, 0) != 0) {
        scePrintf("sceMcUdCheckNewCard RPC faild\n");
        return -1;
    }
    return *(int *)retval;
}

int sceMcGetDir(int port, int slot, char *name, unsigned int flags, int nblk,
                struct sceMcTblGetDir *table)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    sifParamFname.maxent = nblk;
    sifParamFname.data = table;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    if (nblk >= 0) {
        sceSifWriteBackDCache(table, nblk * 64);
    }
    r = sceSifCallRpc(dev, 0xD, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0xD;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

static void mceStorePwd(void *arg)
{
    char *pwd = arg;
    int n;
    if (pwd != 0) {
        if ((unsigned int)strlen((char *)((int)currentDir | 0x20000000)) < 0x400) {
            n = strlen((char *)((int)currentDir | 0x20000000));
        } else {
            n = 0x3FF;
        }
        memcpy(pwd, (char *)((int)currentDir | 0x20000000), n);
        pwd[n] = 0;
    }
    iSignalSema(semaid_timerfunc);
}

int sceMcChdir(int port, int slot, char *name, char *pwd)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.data = currentDir;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    sceSifWriteBackDCache(currentDir, 0x400);
    r = sceSifCallRpc(dev, 0xC, 1, &sifParamFname, 0x414, retval, 4, mceStorePwd, pwd);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0xC;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcFormat(int port, int slot)
{
    sceSifRpcClientData *dev;
    char *blk;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    blk = sifParamOrd;
    *(int *)(blk + 4) = port;
    *(int *)(blk + 8) = slot;
    r = sceSifCallRpc(dev, 0x10, 1, blk, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x10;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcDelete(int port, int slot, char *name)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.name[0x3FF] = 0;
    sifParamFname.flags = 0;
    r = sceSifCallRpc(dev, 0xF, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0xF;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcFlush(int arg)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    *(int *)sifParamOrd = arg;
    r = sceSifCallRpc(dev, 0xA, 1, sifParamOrd, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0xA;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcSetFileInfo(int port, int slot, char *name, void *src, int flags)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    flags &= 7;
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = flags;
    buffFileInfo = *(AuxReq *)src;
    sifParamFname.data = &buffFileInfo;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    FlushCache(0);
    r = sceSifCallRpc(dev, 0xE, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0xE;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcRename(int port, int slot, char *name, char *newname)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name == 0) {
        goto badname;
    }
    if (newname != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    sifParamFname.flags = 0x10;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    strncpy(buffFileInfo.name, newname, 0x20);
    buffFileInfo.name[0x1F] = 0;
    sifParamFname.data = &buffFileInfo;
    FlushCache(0);
    r = sceSifCallRpc(dev, 0xE, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x13;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcUnformat(int port, int slot)
{
    sceSifRpcClientData *dev;
    char *blk;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    blk = sifParamOrd;
    *(int *)(blk + 4) = port;
    *(int *)(blk + 8) = slot;
    r = sceSifCallRpc(dev, 0x11, 1, blk, 0x30, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x11;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}

int sceMcGetEntSpace(int port, int slot, char *name)
{
    sceSifRpcClientData *dev;
    int r;
    dev = &mcClientID;
    if (dev->serve == 0) {
        return -100;
    }
    if (PollSema(semaidRegFunc) < 0) {
        return -200;
    }
    if (name == 0) {
        goto badname;
    }
    if (*name != 0) {
        goto ok;
    }
badname:
    SignalSema(semaidRegFunc);
    return -0xD2;
ok:
    sifParamFname.port = port;
    sifParamFname.slot = slot;
    strncpy(sifParamFname.name, name, 0x3FF);
    sifParamFname.name[0x3FF] = 0;
    r = sceSifCallRpc(dev, 0x12, 1, &sifParamFname, 0x414, retval, 4, mceSifRpcEndFunc, 0);
    if (r != 0) {
        goto unlock;
    }
    mcRunCmdNo = 0x12;
    goto done;
unlock:
    SignalSema(semaidRegFunc);
done:
    return r;
}
