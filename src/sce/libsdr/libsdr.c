/* libsdr.a */
#include <eekernel.h>
#include <sifrpc.h>
#include <libsdr.h>

/* The library's .data in link order: the function a call that does not wait
   is finished with and the gp it was registered under (sceSdCallBack sets
   both, sceSdRemote hands them to sceSifCallRpc), then the build stamp. */
int D_002263f8 = 0;
int D_002263fc = 0;
static char sceSdrVersion[16] = "PsIIlibsdr  2800"; /* derived name */

/* the library's .bss: the transfer record of sceSdTransToIOP, the block
   sceSdRemote sends and receives, and the sdrdrv client record, each on its
   own 64-byte DMA line */
static sceSifDmaData sdrDma __attribute__((aligned(64)));          /* derived name */
static int sdrArgs[16] __attribute__((aligned(64)));               /* derived name */
static sceSifRpcClientData sdrClient __attribute__((aligned(64))); /* derived name */

int sceSdRemoteInit(void)
{
    int i;

    sceSifInitRpc(0);
    for (;;) {
        if (sceSifBindRpc(&sdrClient, 0x80000701, 0) < 0) {
            scePrintf("sceSdRemoteInit() RPC bind error!\n");
            return -1;
        }
        i = 10000;
        while (i--) {}
        if (sdrClient.serve != 0) {
            break;
        }
    }
    D_002263f8 = 0;
    D_002263fc = 0;
    FlushCache(0);
    return 0;
}

int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int block)
{
    int id;

    if (block == 0) {
        return -1;
    }
    sdrDma.src = src;
    sdrDma.dest = dest;
    sdrDma.size = size;
    sdrDma.u.attr = 0;
    id = sceSifSetDma(&sdrDma, 1);
    if (id == 0) {
        return -1;
    }
    if (block == 1) {
        while (sceSifDmaStat(id) >= 0) {}
    }
    return 0;
}
