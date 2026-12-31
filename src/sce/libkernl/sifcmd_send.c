/* libkernl.a(sifcmd.o), second part: sending a command */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <libkernl_internal.h>
#include <sifcmd_internal.h>

/* a negative id is a system command's */
#define SYSTEM_CMD 0x80000000

void sceSifRemoveCmdHandler(int cid)
{
    if (cid < 0) {
        sifcmd_data_table.systbl[cid & ~SYSTEM_CMD].fn = 0;
    } else {
        sifcmd_data_table.usrtbl[cid].fn = 0;
    }
}

static int _sceSifSendCmd(int cid, int mode, void *pkt, int pktsize, void *src, void *dest,
                          int size)
{
    sceSifDmaData dmat[2];
    SifCmdHeader *header;
    int count;

    if (pktsize < 16 || pktsize > 112) {
        return 0;
    }
    header = pkt;
    count = 0;
    if (size > 0) {
        header->dsize = size;
        dmat[0].src = (unsigned int)src;
        dmat[0].dest = (unsigned int)dest;
        dmat[0].size = size;
        header->dest = dest;
        dmat[0].u.attr = 0;
        count = 1;
        if (mode & 4) {
            sceSifWriteBackDCache(src, size);
        }
    } else {
        header->dsize = 0;
        header->dest = 0;
    }
    dmat[count].src = (unsigned int)pkt;
    dmat[count].dest = (unsigned int)sifcmd_data_table.iopbuf;
    dmat[count].size = pktsize;
    header->cid = cid;
    header->psize = pktsize;
    dmat[count].u.attr = 0x44;
    count++;
    sceSifWriteBackDCache(pkt, pktsize);
    if (mode & 1) {
        return isceSifSetDma(dmat, count);
    }
    return sceSifSetDma(dmat, count);
}

unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return _sceSifSendCmd(cid, 0, pkt, pktsize, src, dest, size);
}

unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size)
{
    return _sceSifSendCmd(cid, 1, pkt, pktsize, src, dest, size);
}
