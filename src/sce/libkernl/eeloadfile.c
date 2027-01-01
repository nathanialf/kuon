/* libkernl.a(eeloadfile.o) */

#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>
#include <sifdev.h>

/* -1 until _lf_bind has bound the loadfile server */
static int _bind_check = -1;

/* the stamp _lf_version accepts besides the library's own */
static char *_lfwildcard = "....";

/* the loadfile server's request, and its answer in the first words */
typedef struct { /* field names derived */
    int arg;     /* the address or the module, or a named module's argument length */
    int arglen;
    char name[252];
    char args[252];
} SceLfRpcBuf; /* derived name */

static SceLfRpcBuf _senddata __attribute__((aligned(64)));

static sceSifRpcClientData cd __attribute__((aligned(64)));

static char _lfversion[4]; /* the IOP module's version stamp */

static int _lf_bind(void)
{
    int i;

    if (_bind_check < 0) {
        while (1) {
            if (sceSifBindRpc(&cd, 0x80000006, 0) < 0) {
                return -1;
            }
            if (cd.serve != 0) {
                _bind_check = 0;
                if (sceSifCallRpc(&cd, 255, 0, 0, 0, &_senddata, 4, 0, 0) < 0) {
                    return 0xFFFEFFFF;
                }
                memcpy(_lfversion, &_senddata, 4);
                return 0;
            }
            i = 0x100000;
            while (i--) {}
        }
    }
    return 0;
}

static int _lf_version(void)
{
    char *version = __ps2_klibinfo__ + 12;

    return memcmp(_lfversion, version, 4) != 0 && memcmp(_lfversion, _lfwildcard, 4) != 0 &&
           memcmp(version, _lfwildcard, 4) != 0;
}

int sceSifLoadFileReset(void)
{
    _bind_check = -1;
    memset(_lfversion, 0, 4);
    return 0;
}

static int _sceSifLoadModuleBuffer(void *addr, int arglen, const char *args, int *result)
{
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    _senddata.arg = (int)addr;
    if (args != 0) {
        if (arglen >= 253) {
            memcpy(_senddata.args, args, 252);
            _senddata.arglen = 252;
        } else {
            memcpy(_senddata.args, args, arglen);
            _senddata.arglen = arglen;
        }
    } else {
        _senddata.arglen = 0;
    }
    if (sceSifCallRpc(&cd, 6, 0, &_senddata, sizeof(_senddata), &_senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = _senddata.arg;
    *result = _senddata.arglen;
    return r;
}

int sceSifStopModule(int id, int arglen, const char *args, int *result)
{
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    _senddata.arg = id;
    if (args != 0) {
        if (arglen >= 253) {
            memcpy(_senddata.args, args, 252);
            _senddata.arglen = 252;
        } else {
            memcpy(_senddata.args, args, arglen);
            _senddata.arglen = arglen;
        }
    } else {
        _senddata.arglen = 0;
    }
    if (sceSifCallRpc(&cd, 7, 0, &_senddata, sizeof(_senddata), &_senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = _senddata.arg;
    *result = _senddata.arglen;
    return r;
}

int sceSifUnloadModule(int id)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    _senddata.arg = id;
    if (sceSifCallRpc(&cd, 8, 0, &_senddata, 4, &_senddata, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return _senddata.arg;
}

int sceSifSearchModuleByName(const char *name)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(_senddata.name, name, 252);
    _senddata.name[251] = 0;
    if (sceSifCallRpc(&cd, 9, 0, &_senddata, sizeof(_senddata), &_senddata, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return _senddata.arg;
}

int sceSifSearchModuleByAddress(const void *addr)
{
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    _senddata.arg = (int)addr;
    if (sceSifCallRpc(&cd, 10, 0, &_senddata, 4, &_senddata, 4, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return _senddata.arg;
}

void sceSifLoadModuleBuffer(void *addr, int arglen, const char *args)
{
    int result;

    _sceSifLoadModuleBuffer(addr, arglen, args, &result);
}

int sceSifLoadStartModuleBuffer(void *addr, int arglen, const char *args, int *result)
{
    return _sceSifLoadModuleBuffer(addr, arglen, args, result);
}

static int _sceSifLoadModule(const char *name, int arglen, const char *args, int *result, int rpcno)
{
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(_senddata.name, name, 252);
    _senddata.name[251] = 0;
    if (args != 0) {
        if (arglen >= 253) {
            memcpy(_senddata.args, args, 252);
            _senddata.arg = 252;
        } else {
            memcpy(_senddata.args, args, arglen);
            _senddata.arg = arglen;
        }
    } else {
        _senddata.args[0] = 0;
        _senddata.arg = 0;
    }
    if (sceSifCallRpc(&cd, rpcno, 0, &_senddata, sizeof(_senddata), &_senddata, 8, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = _senddata.arg;
    *result = _senddata.arglen;
    return r;
}

int sceSifLoadModule(const char *name, int arglen, const char *args)
{
    int result;

    return _sceSifLoadModule(name, arglen, args, &result, 0);
}

int sceSifLoadStartModule(const char *name, int arglen, const char *args, int *result)
{
    return _sceSifLoadModule(name, arglen, args, result, 0);
}

static int _sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data, int rpcno)
{
    int r;

    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if (_lf_version() != 0) {
        return 0xFFFEFFFC;
    }
    strncpy(_senddata.name, name, 252);
    _senddata.name[251] = 0;
    strncpy(_senddata.args, secname, 252);
    _senddata.args[251] = 0;
    if (sceSifCallRpc(&cd, rpcno, 0, &_senddata, sizeof(_senddata), &_senddata, 16, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    r = _senddata.arg;
    if (r == 0) {
        return 0xFFFEFFFD;
    }
    data->epc = r;
    data->gp = _senddata.arglen;
    return 0;
}

int sceSifLoadElfPart(const char *name, const char *secname, sceExecData *data)
{
    return _sceSifLoadElfPart(name, secname, data, 1);
}

int sceSifLoadElf(const char *name, sceExecData *data)
{
    return _sceSifLoadElfPart(name, "all", data, 1);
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
    if (_lf_bind() < 0) {
        return 0xFFFF0000;
    }
    if ((unsigned int)type >= 3) {
        return 0xFFFEFFFE;
    }
    ((SceLfAddrReq *)&_senddata)->addr = addr;
    ((SceLfAddrReq *)&_senddata)->type = type;
    if (sceSifCallRpc(&cd, 3, 0, &_senddata, 32, &_senddata, 32, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    if (type == 0) {
        *(unsigned char *)data = *(unsigned char *)&_senddata;
    } else if (type == 1) {
        *(unsigned short *)data = *(unsigned short *)&_senddata;
    } else if (type == 2) {
        *(int *)data = _senddata.arg;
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
    ((SceLfAddrReq *)&_senddata)->addr = addr;
    ((SceLfAddrReq *)&_senddata)->type = type;
    if (type == 0) {
        ((SceLfAddrReq *)&_senddata)->val.b = *(unsigned char *)data;
    } else if (type == 1) {
        ((SceLfAddrReq *)&_senddata)->val.h = *(unsigned short *)data;
    } else if (type == 2) {
        ((SceLfAddrReq *)&_senddata)->val.w = *(int *)data;
    } else {
        return 0xFFFEFFFE;
    }
    if (sceSifCallRpc(&cd, 2, 0, &_senddata, 32, &_senddata, 16, 0, 0) < 0) {
        return 0xFFFEFFFF;
    }
    return 0;
}
