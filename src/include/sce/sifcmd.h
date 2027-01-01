/*
 * sce/sifcmd.h
 *
 * The SIF command records this archive's sifrpc, iopreset and sifcmd members
 * share, under the PS2 SDK's public name for the SIF command interface's
 * header.  The SIF DMA and RPC records are in sifrpc.h.  Nothing here is
 * copied from an SDK header.
 */
#ifndef SCE_LIBKERNL_SIFCMD_H
#define SCE_LIBKERNL_SIFCMD_H

#include <sifrpc.h>

/* the head of every SIF command packet, which is 16-byte aligned: psize is the
   byte count of the whole packet and dsize the DMA payload's */
typedef struct { /* field names derived */
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    int cid;
    unsigned int opt;
} SifCmdHeader; /* derived name */

/* the command that asks the IOP's kernel for a reset */
typedef struct { /* field names derived */
    SifCmdHeader header;
    int arglen;
    int mode;
    char arg[80];
} SifCmdResetData; /* derived name */

void sceSifRemoveCmdHandler(int cid);

unsigned int isceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);

void sceSifAddCmdHandler(int cid, void (*fn)(), void *data);
int sceSifGetSreg(int reg);
void sceSifInitCmd(void);

unsigned int sceSifSendCmd(int cid, void *pkt, int pktsize, void *src, void *dest, int size);

void sceSifSetDChain(void);
int isceSifSetDma(sceSifDmaData *sdd, int len);

#endif /* SCE_LIBKERNL_SIFCMD_H */
