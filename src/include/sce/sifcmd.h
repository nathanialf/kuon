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

struct sceSifDmaData;

/* the SIF command packet the EE sends to the IOP kernel to ask for a reset.
   psize is the byte count of the whole packet and dsize the DMA payload
   length; the packet is 16-byte aligned. */
/* the command id has its own type.  Only the zero member is known; the
   developers' list of command ids is not recoverable from this member. */
typedef enum { SIF_CMD_DIAG = 0 } SifCmdId; /* derived name */

typedef struct { /* field names derived */
    unsigned int psize : 8;
    unsigned int dsize : 24;
    void *dest;
    SifCmdId cid;
    unsigned int opt;
} SifCmdHeader; /* derived name */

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
int isceSifSetDma(struct sceSifDmaData *sdd, int len);

#endif /* SCE_LIBKERNL_SIFCMD_H */
