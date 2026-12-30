/* libsdr.a */
#include <eekernel.h>
#include <sifrpc.h>
#include <libsdr.h>

/* The library's .data in link order: the function a call that does not wait
   is finished with and the gp it was registered under (sceSdCallBack sets
   both, sceSdRemote hands them to sceSifCallRpc), then the build stamp. */
static int sceSdEndFunc = 0;
static int sceSdEndGp = 0;
static char __ps2_libinfo__[16] = "PsIIlibsdr  2800";

/* the library's .bss: the block
   sceSdRemote sends and receives, and the sdrdrv client record, each on its
   own 64-byte DMA line */
static int sbuff[16] __attribute__((aligned(64)));
static sceSifRpcClientData sceSd_gCd __attribute__((aligned(64)));

int sceSdRemoteInit(void)
{
    int i;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&sceSd_gCd, 0x80000701, 0) < 0) {
            scePrintf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        i = 10000;
        while (i--) {}
        if (sceSd_gCd.serve != 0) {
            break;
        }
    }
    sceSdEndFunc = 0;
    sceSdEndGp = 0;
    FlushCache(0);
    return 0;
}

int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int block)
{
    static sceSifDmaData transData __attribute__((aligned(64)));
    int id;

    if (block == 0) {
        return -1;
    }
    transData.src = src;
    transData.dest = dest;
    transData.size = size;
    transData.u.attr = 0;
    id = sceSifSetDma(&transData, 1);
    if (id == 0) {
        return -1;
    }
    if (block == 1) {
        while (sceSifDmaStat(id) >= 0) {}
    }
    return 0;
}
