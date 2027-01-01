/* libkernl.a(iopheap.o) */

#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>

/* iopheap.o's .data: -1 until sceSifInitIopHeap has bound the server */
static int _bind = -1;

/* the request block of every call but LoadIopHeap: one word, or the three
   of the call that gives a type and an address */
typedef struct { /* field names derived */
    int arg;     /* 0x00 */
    int type;    /* 0x04 */
    int addr;    /* 0x08 */
} SifHeapArg;    /* derived name */

/* the member's .bss: the heap server's client record and the RPC buffers,
   each on its own 64-byte DMA line */
static sceSifRpcClientData cd __attribute__((aligned(64)));
static int rdata __attribute__((aligned(64)));
static SifHeapArg sdata __attribute__((aligned(64)));

int sceSifInitIopHeap(void)
{
    int i;
    int ret;
    int val;
    for (;;) {
        ret = sceSifBindRpc(&cd, 0x80000003, 0);
        if (ret < 0)
            return -1;
        val = (int)cd.serve;
        if (val != 0) {
            _bind = 0;
            break;
        }
        /* IOP-side retry back-off: spin 0x100000 times, no memory touched. */
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    return 0;
}

int sceSifAllocIopHeap(int size)
{
    int ret = _bind;
    if (ret < 0)
        return 0;
    sdata.arg = size;
    ret = sceSifCallRpc(&cd, 1, 0, &sdata, 4, &rdata, 4, 0, 0);
    if (ret >= 0)
        return rdata;
    return 0;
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
    int v2 = _bind;
    if (v2 < 0)
        return 0;
    sdata.arg = addr;
    v2 = sceSifCallRpc(&cd, 2, 0, &sdata, 4, &rdata, 4, 0, 0);
    if (v2 < 0)
        return -1;
    return rdata;
}

int sceSifFreeIopHeap(int addr)
{
    return sceSifFreeSysMemory(addr);
}

/* The LoadIopHeap RPC request block: the address argument at offset 0, the
 * module name copied in at offset 4, and i + 5 bytes sent, so the record is
 * one int followed by a 252-byte name and the sent length is the name length
 * plus the int plus the terminator. */
typedef struct {    /* field names derived */
    int addr;       /* 0x00 */
    char name[252]; /* 0x04 */
} SifHeapReq;       /* derived name */

/* the LoadIopHeap RPC's send buffer, on its own 64-byte DMA line like the
   buffers above */
static SifHeapReq _lih_data __attribute__((aligned(64)));

int sceSifLoadIopHeap(char *name, void *addr)
{
    int i;

    if (_bind < 0) {
        return 0;
    }
    /* the terminator test reads the byte back out of the destination */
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
