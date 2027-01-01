/* libkernl.a(iopreset.o) */

#include <eekernel.h>
#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>
#include <libkernl_internal.h>

/* the reset command packet sceSifSendCmd DMAs to the IOP, on its own 64-byte
   line */
static SifCmdResetData rdata __attribute__((aligned(64)));

int sceSifResetIop(char *arg, int mode)
{
    sceSifDmaData dma;
    int i;
    unsigned int addr;

    sceSifExecNotifyHandler(0, 0);
    sceSifExecNotifyHandler(1, 0);
    sceSifStopDma();
    addr = sceSifGetReg(0x80000000);
    rdata.mode = mode;
    for (i = 0; arg[i] != 0; i++) {
        rdata.arg[i] = arg[i];
    }
    rdata.arglen = i;
    rdata.header.dest = 0;
    rdata.header.cid = 0x80000003;
    rdata.header.dsize = 0;
    rdata.header.psize = sizeof(rdata);
    dma.data = (unsigned int)&rdata;
    dma.addr = addr;
    dma.size = sizeof(rdata);
    dma.mode = 0x44;
    sceSifWriteBackDCache(&rdata, sizeof(rdata));
    sceSifSetReg(4, 0x40000);
    if (sceSifSetDma(&dma, 1) != 0) {
        sceSifSetReg(4, 0x10000);
        sceSifSetReg(4, 0x20000);
        sceSifSetReg(0x80000002, 0);
        sceSifSetReg(0x80000000, 0);
        return 1;
    }
    return 0;
}

int sceSifIsAliveIop(void)
{
    if (sceSifGetReg(4) & 0x10000) {
        return 1;
    }
    return 0;
}

int sceSifSyncIop(void)
{
    if (sceSifGetReg(4) & 0x40000) {
        sceResetttyinit();
        sceSifExecNotifyHandler(1, 1);
        sceSifExecNotifyHandler(0, 1);
        return 1;
    }
    return 0;
}

int sceSifRebootIop(const char *arg)
{
    char buf[80];
    char *s = "rom0:UDNL ";
    char *d;
    char *p;

    for (p = (char *)arg; *p != 0; p++) {}
    /* the ten characters of "rom0:UDNL " plus the terminator */
    if ((unsigned int)(p + 11 - (char *)arg) > 80) {
        scePrintf("too long parameter '%s'\n", arg);
        return 0;
    }
    sceSifInitRpc(0);
    sceSifExitRpc();
    d = buf;
    while (*s != 0) {
        *d++ = *s++;
    }
    while (*arg != 0) {
        *d++ = *arg++;
    }
    *d = 0;
    return sceSifResetIop(buf, 0);
}
