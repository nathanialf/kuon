/* libsdr.a */
#include <eekernel.h>
#include <gpreg.h>
#include <sifrpc.h>
#include <stdarg.h>
#include <libsdr.h>

/* the function a call that does not wait is finished with, and the gp it was
   given under; then the build stamp */
static void (*sceSdEndFunc)(void *) = 0;
static unsigned int sceSdEndGp = 0;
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

/* gives the function a call that does not wait is finished with; answers the
   one before */
void (*sceSdCallBack(void (*func)(void *)))(void *)
{
    void (*old)(void *);

    old = sceSdEndFunc;
    sceSdEndFunc = func;
    sceSdEndGp = GetGp();
    return old;
}

/* the commands that give the handlers of the SPU2's interrupts */
#define SD_TRANS_INTR_HANDLER 0x8160 /* derived name */
#define SD_SPU2_INTR_HANDLER 0x8170  /* derived name */

/* what commands 0x81C0 and 0x81D0 send: these 8 bytes and count entries of 8
   bytes after them */
typedef struct { /* derived name, as the fields' */
    short pad0;
    unsigned short count;
    int arg; /* command 0x81D0 only: the caller's fifth argument */
} SdBatch;   /* derived name */

/* sends a command of the IOP's sound driver with up to six arguments: waits
   for the reply when block is set, else runs sceSdCallBack's function on it */
int sceSdRemote(int block, ...)
{
    va_list ap;
    int cmd;
    int *p;
    int i;
    int mode;
    void (*end)(void *) = 0;
    unsigned int gp = 0;
    int old;
    int ret;
    SdBatch *batch;
    void *recv;
    int size;

    va_start(ap, block);
    cmd = va_arg(ap, int);
    sbuff[0] = (int)sbuff;
    p = &sbuff[1];
    for (i = 0; i < 6; i++) {
        *p++ = va_arg(ap, int);
    }
    if (block == 0) {
        mode = 1; /* sceSifCallRpc does not wait */
        end = sceSdEndFunc;
    } else {
        mode = 0;
    }

    old = 0;
    if (cmd == SD_TRANS_INTR_HANDLER) {
        if (sbuff[1] == 0) {
            old = _sce_sdr_transIntr0Hdr;
            _sce_sdr_transIntr0Hdr = sbuff[2];
            _sce_sdr_transIntr0Arg = sbuff[3];
            _sce_sdr_transIntr0Gp = GetGp();
        } else {
            old = _sce_sdr_transIntr1Hdr;
            _sce_sdr_transIntr1Hdr = sbuff[2];
            _sce_sdr_transIntr1Arg = sbuff[3];
            _sce_sdr_transIntr1Gp = GetGp();
        }
    } else if (cmd == SD_SPU2_INTR_HANDLER) {
        old = _sce_sdr_spu2IntrHdr;
        _sce_sdr_spu2IntrHdr = sbuff[1];
        _sce_sdr_spu2IntrArg = sbuff[2];
        _sce_sdr_spu2IntrGp = GetGp();
    }

    ret = 0;
    if (cmd == 0x8130 || cmd == 0x81A0 || cmd == 0x81B0) {
        if (end != 0) {
            gp = SetGp(sceSdEndGp);
        }
        sceSifCallRpc(&sceSd_gCd, cmd | sbuff[1], mode, (void *)sbuff[2], 64, sbuff, 64, end,
                      (void *)sbuff[0]);
        if (end != 0) {
            SetGp(gp);
        }
        ret = sbuff[0];
    } else if (cmd == 0x8140) {
        if (end != 0) {
            gp = SetGp(sceSdEndGp);
        }
        sceSifCallRpc(&sceSd_gCd, sbuff[1] | 0x8140, mode, sbuff, 64, (void *)sbuff[2], 64, end,
                      (void *)sbuff[2]);
        if (end != 0) {
            SetGp(gp);
        }
    } else if (cmd == 0x81C0 || cmd == 0x81D0) {
        batch = (SdBatch *)sbuff[1];
        batch->count = sbuff[2];
        if (cmd == 0x81D0) {
            batch->arg = sbuff[5];
        }
        recv = (void *)sbuff[3];
        size = sbuff[4];
        if (recv == 0) {
            recv = &ret;
            size = 4;
        }
        if (end != 0) {
            gp = SetGp(sceSdEndGp);
        }
        sceSifCallRpc(&sceSd_gCd, cmd, mode, (void *)sbuff[1], (sbuff[2] + 1) * 8, recv, size, end,
                      sbuff);
        if (end != 0) {
            SetGp(gp);
        }
        if (sbuff[3] != 0) {
            ret = *(int *)sbuff[3];
        }
    } else if (cmd >= 0x9000 && cmd <= 0x90F0) {
        if (end != 0) {
            gp = SetGp(sceSdEndGp);
        }
        sceSifCallRpc(&sceSd_gCd, cmd, mode, (void *)sbuff[1], sbuff[2], sbuff, 16, end, sbuff);
        if (end != 0) {
            SetGp(gp);
        }
        ret = sbuff[0];
    } else {
        if (end != 0) {
            gp = SetGp(sceSdEndGp);
        }
        sceSifCallRpc(&sceSd_gCd, cmd, mode, sbuff, 64, sbuff, 16, end, sbuff);
        if (end != 0) {
            SetGp(gp);
        }
        ret = sbuff[0];
    }

    if (cmd == SD_TRANS_INTR_HANDLER || cmd == SD_SPU2_INTR_HANDLER) {
        ret = old;
    }
    return ret;
}
