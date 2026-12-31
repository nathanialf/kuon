/* libkernl.a(eeloadfile.o) */

#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>

/* eeloadfile.o's .data: -1 until _lf_bind has bound the loadfile server, then
   the stamp _lf_version accepts besides the library's own (its four dots are
   the member's first .rodata). */
static int _bind_check = -1;

static char *_lfwildcard = "....";

/* the member's .bss: the loadfile RPC buffer (512 bytes sent), the
   server's client record and the IOP module's version stamp */
static char _senddata[512] __attribute__((aligned(64)));

static sceSifRpcClientData cd __attribute__((aligned(64)));

static char _lfversion[4];

static int _lf_bind(void)
{
    int i;
    int r;
    int val;
    if (_bind_check >= 0)
        goto ret0;
loop:
    r = sceSifBindRpc(&cd, 0x80000006, 0);
    if (r < 0)
        return -1;
    val = (int)cd.serve;
    if (val == 0)
        goto delay;
    _bind_check = 0;
    r = sceSifCallRpc(&cd, 255, 0, 0, 0, _senddata, 4, 0, 0);
    if (r < 0)
        return 0xFFFEFFFF;
    __builtin_memcpy(_lfversion, _senddata, 4);
    return 0;
delay:
    /* IOP-side retry back-off: spin 0x100000 times, no memory touched. */
    i = 0x100000;
    do {
        i--;
    } while (i != -1);
    goto loop;
ret0:
    return 0;
}

static int _lf_version(void)
{
    void *s3 = __ps2_klibinfo__ + 12;
    void *s1 = _lfversion;
    int s2 = 0;
    char *v;
    if (memcmp(s1, s3, 4) == 0)
        goto done;
    v = _lfwildcard;
    if (memcmp(s1, v, 4) == 0)
        goto done;
    v = _lfwildcard;
    s2 = (0 < (unsigned int)memcmp(s3, v, 4));
done:
    return s2;
}

int sceSifLoadFileReset(void)
{
    _bind_check = -1;
    memset(_lfversion, 0, 4);
    return 0;
}

/* The request's 252-byte argument block.  The oversize copy below is a record
   assignment, which gcc expands inline through movstrsi; memcpy stays a call at
   -fno-builtin, so the inline ldl/ldr run can only come from a record. */
typedef struct { /* field names derived */
    char v[252];
} SceLfArgBuf; /* derived name */

/* The loadfile RPC send buffer at _senddata (512 bytes sent, 8 read back). */
typedef struct { /* field names derived */
    int addr;
    int arglen;
    char name[252];
    SceLfArgBuf args;
} SceLfRpcBuf; /* derived name */

static int _sceSifLoadModuleBuffer(void *addr, int arglen, int args, void *ret)
{
    SceLfRpcBuf *p;
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    p = (SceLfRpcBuf *)_senddata;
    ((SceLfRpcBuf *)_senddata)->addr = (int)addr;
    if (args != 0) {
        if (arglen >= 253) {
            p->args = *(SceLfArgBuf *)args;
            /* this store goes through the buffer itself, not p */
            ((SceLfRpcBuf *)_senddata)->arglen = 252;
        } else {
            memcpy(&p->args, (char *)args, arglen);
            p->arglen = arglen;
        }
    } else {
        p->arglen = 0;
    }
    if (sceSifCallRpc(&cd, 6, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = ((SceLfRpcBuf *)_senddata)->addr;
    *(int *)ret = ((SceLfRpcBuf *)_senddata)->arglen;
    return r;
}

int sceSifStopModule(int id, int arglen, int args, void *ret)
{
    SceLfRpcBuf *p;
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    p = (SceLfRpcBuf *)_senddata;
    ((SceLfRpcBuf *)_senddata)->addr = id;
    if (args != 0) {
        if (arglen >= 253) {
            p->args = *(SceLfArgBuf *)args;
            /* this store goes through the buffer itself, not p */
            ((SceLfRpcBuf *)_senddata)->arglen = 252;
        } else {
            memcpy(&p->args, (char *)args, arglen);
            p->arglen = arglen;
        }
    } else {
        p->arglen = 0;
    }
    if (sceSifCallRpc(&cd, 7, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = ((SceLfRpcBuf *)_senddata)->addr;
    *(int *)ret = ((SceLfRpcBuf *)_senddata)->arglen;
    return r;
}

int sceSifUnloadModule(int arg)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    *(int *)_senddata = arg;
    if (sceSifCallRpc(&cd, 8, 0, _senddata, 4, _senddata, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return *(int *)_senddata;
}

int sceSifSearchModuleByName(char *name)
{
    char *buf;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy((_senddata + 8), name, 252);
    buf = (_senddata + 8) - 8;
    buf[259] = 0;
    if (sceSifCallRpc(&cd, 9, 0, buf, 512, buf, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return *(int *)buf;
}

int sceSifSearchModuleByAddress(int arg)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    *(int *)_senddata = arg;
    if (sceSifCallRpc(&cd, 10, 0, _senddata, 4, _senddata, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return *(int *)_senddata;
}

void sceSifLoadModuleBuffer(void *addr, int arglen, int args)
{
    int local[4];
    _sceSifLoadModuleBuffer(addr, arglen, args, &local);
}

int sceSifLoadStartModuleBuffer(void *addr, int arglen, int args, void *ret)
{
    return _sceSifLoadModuleBuffer(addr, arglen, args, ret);
}

static int _sceSifLoadModule(void *name, int arglen, int args, int ret, int rpcno)
{
    char *buf;
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy((_senddata + 8), (char *)name, 252);
    buf = (_senddata + 8) - 8;
    buf[259] = 0;
    if (args != 0) {
        if (arglen >= 253) {
            *(SceLfArgBuf *)(buf + 260) = *(SceLfArgBuf *)args;
            *(int *)_senddata = 252;
        } else {
            memcpy(buf + 260, (char *)args, arglen);
            *(int *)buf = arglen;
        }
    } else {
        buf[260] = 0;
        *(int *)buf = 0;
    }
    if (sceSifCallRpc(&cd, rpcno, 0, _senddata, 512, _senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = ((SceLfRpcBuf *)_senddata)->addr;
    *(int *)ret = ((SceLfRpcBuf *)_senddata)->arglen;
    return r;
}

int sceSifLoadModule(void *name, int arglen, const char *args)
{
    int local;
    return _sceSifLoadModule(name, arglen, (int)args, (int)&local, 0);
}

int sceSifLoadStartModule(void *name, int arglen, int args, int ret)
{
    return _sceSifLoadModule(name, arglen, args, ret, 0);
}

static int _sceSifLoadElfPart(void *name, int sec, int out, int rpcno)
{
    char *buf;
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy((_senddata + 8), (char *)name, 252);
    buf = (_senddata + 8) - 8;
    buf[259] = 0;
    strncpy((_senddata + 8) + 252, (char *)sec, 252);
    buf[511] = 0;
    if (sceSifCallRpc(&cd, rpcno, 0, buf, 512, buf, 16, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = *(int *)buf;
    if (r == 0) {
        return 0xFFFEFFFD;
    }
    ((int *)out)[0] = r;
    ((int *)out)[1] = *(int *)(buf + 4);
    return 0;
}

int sceSifLoadElfPart(void *name, int sec, int out)
{
    return _sceSifLoadElfPart(name, sec, out, 1);
}

int sceSifLoadElf(void *name, int out)
{
    return _sceSifLoadElfPart(name, (int)"all", out, 1);
}

/* the request that reads or writes IOP memory: the address, the width (0 a
   byte, 1 a half-word, 2 a word) and the value a write carries */
typedef struct { /* field names derived */
    int addr;
    int type;

    union {
        unsigned char b;
        unsigned short h;
        int w;
    } val;
} SceLfAddrReq; /* derived name */

int sceSifGetIopAddr(int addr, void *data, int type)
{
    int r;
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if ((unsigned int)type >= 3) {
        return 0xFFFEFFFE;
    }
    ((SceLfAddrReq *)_senddata)->addr = addr;
    ((SceLfAddrReq *)_senddata)->type = type;
    r = sceSifCallRpc(&cd, 3, 0, _senddata, 32, _senddata, 32, 0, 0);
    if (r < 0) {
        return 0xFFFEFFFF;
    }
    if (type == 0) {
        *(unsigned char *)data = *(unsigned char *)_senddata;
    } else if (type == 1) {
        *(unsigned short *)data = *(unsigned short *)_senddata;
    } else if (type == 2) {
        *(int *)data = *(int *)_senddata;
    } else {
        return 0xFFFEFFFE;
    }
    return 0;
}

int sceSifSetIopAddr(int addr, void *data, int type)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    ((SceLfAddrReq *)_senddata)->addr = addr;
    ((SceLfAddrReq *)_senddata)->type = type;
    if (type == 0) {
        ((SceLfAddrReq *)_senddata)->val.b = *(unsigned char *)data;
    } else if (type == 1) {
        ((SceLfAddrReq *)_senddata)->val.h = *(unsigned short *)data;
    } else if (type == 2) {
        ((SceLfAddrReq *)_senddata)->val.w = *(int *)data;
    } else {
        return 0xFFFEFFFE;
    }
    if (sceSifCallRpc(&cd, 2, 0, _senddata, 32, _senddata, 16, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return 0;
}
