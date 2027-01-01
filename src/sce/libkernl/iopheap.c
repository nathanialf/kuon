/* libkernl.a(iopheap.o) */

#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>

/* -1 until sceSifInitIopHeap has bound the server */
static int _bind = -1;

/* the request block of every call but LoadIopHeap: one word, or the three
   of the call that gives a type and an address */
typedef struct { /* field names derived */
    int arg;     /* 0x00 */
    int type;    /* 0x04 */
    int addr;    /* 0x08 */
} SifHeapArg;    /* derived name */

/* the heap server's client record and the RPC buffers, each on its own
   64-byte DMA line */
static sceSifRpcClientData cd __attribute__((aligned(64)));
static int rdata __attribute__((aligned(64)));
static SifHeapArg sdata __attribute__((aligned(64)));

int sceSifInitIopHeap(void)
{
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, 0x80000003, 0) < 0) {
            return -1;
        }
        if (cd.serve != 0) {
            _bind = 0;
            break;
        }
        i = 0x100000;
        while (i--) {}
    }
    return 0;
}

int sceSifAllocIopHeap(int size)
{
    if (_bind < 0)
        return 0;
    sdata.arg = size;
    if (sceSifCallRpc(&cd, 1, 0, &sdata, 4, &rdata, 4, 0, 0) < 0)
        return 0;
    return rdata;
}

int sceSifAllocSysMemory(int type, int size, int addr)
{
    if (_bind < 0)
        return 0;
    sdata.arg = size;
    sdata.type = type;
    sdata.addr = addr;
    if (sceSifCallRpc(&cd, 4, 0, &sdata, 12, &rdata, 4, 0, 0) < 0)
        return 0;
    return rdata;
}

int sceSifFreeSysMemory(int addr)
{
    if (_bind < 0)
        return 0;
    sdata.arg = addr;
    if (sceSifCallRpc(&cd, 2, 0, &sdata, 4, &rdata, 4, 0, 0) < 0)
        return -1;
    return rdata;
}

int sceSifFreeIopHeap(int addr)
{
    return sceSifFreeSysMemory(addr);
}

/* sceSifLoadIopHeap's request: the address and the file's name */
typedef struct {    /* field names derived */
    int addr;       /* 0x00 */
    char name[252]; /* 0x04 */
} SifHeapReq;       /* derived name */

static SifHeapReq _lih_data __attribute__((aligned(64)));

int sceSifLoadIopHeap(char *name, void *addr)
{
    int i;

    if (_bind < 0) {
        return 0;
    }
    for (i = 0; i < 252; i++) {
        _lih_data.name[i] = name[i];
        if (_lih_data.name[i] == 0) {
            break;
        }
    }
    if (i == 252) {
        _lih_data.name[251] = 0;
        i = 251;
    }
    _lih_data.addr = (int)addr;
    _lih_data.name[251] = 0;
    if (sceSifCallRpc(&cd, 3, 0, &_lih_data, i + 5, &rdata, 4, 0, 0) >= 0) {
        return rdata;
    }
    return -1;
}

unsigned int sceSifQueryMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 5, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return rdata;
}

unsigned int sceSifQueryMaxFreeMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 6, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return rdata;
}

unsigned int sceSifQueryTotalFreeMemSize(void)
{
    if (_bind < 0)
        return 0;
    if (sceSifCallRpc(&cd, 7, 0, 0, 0, &rdata, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return rdata;
}

unsigned int sceSifQueryBlockTopAddress(int addr)
{
    if (_bind < 0)
        return 0;
    sdata.arg = addr;
    if (sceSifCallRpc(&cd, 8, 0, &sdata, 4, &rdata, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return rdata;
}

unsigned int sceSifQueryBlockSize(int addr)
{
    if (_bind < 0)
        return 0;
    sdata.arg = addr;
    if (sceSifCallRpc(&cd, 9, 0, &sdata, 4, &rdata, 4, 0, 0) < 0)
        return 0xFFFFFFFF;
    return rdata;
}
