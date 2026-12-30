/* libkernl.a(sifcmd.o), first part: the start, the end and the buffers */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <eeregs.h>
#include <libkernl_internal.h>
#include <sifcmd_internal.h>

/* the two system commands sceSifInitCmd installs handlers for: the IOP moving
   its command buffer, and the IOP setting one of the software registers */
typedef struct { /* field names derived */
    SifCmdHeader header;
    void *newaddr;      /* the IOP buffer address, the number iopbuf holds */
} SifCmdChangeAddrData; /* derived name */

typedef struct { /* field names derived */
    SifCmdHeader header;
    int rno;
    int value;
} SifCmdSRegData; /* derived name */

static void _set_sreg(void *pkt, void *data)
{
    SifCmdSRegData *sr = pkt;
    SifCmdData *cd = data;

    cd->sreg[sr->rno] = sr->value;
}

static void _change_addr(void *pkt, void *data)
{
    SifCmdChangeAddrData *ca = pkt;
    SifCmdData *cd = data;

    cd->iopbuf = ca->newaddr;
}

/* the member's .bss, defined here when the member is whole: the uncached send
   and ack buffers and the init packet on 64-byte DMA lines, the DMAC handler
   id, the system handler table and the software registers */
extern int _pckt_buffer[32];
extern int _send_buffer[16];
extern int _csdata[5];
extern int sif0_handleid;
extern SifCmdEntry _sys_buffer[32];
extern int soft_reg[32];

int sceSifGetSreg(int reg)
{
    return soft_reg[reg];
}

int sceSifSetSreg(int reg, int val)
{
    soft_reg[reg] = val;
    return val;
}

void *sceSifGetDataTable(void)
{
    return &sifcmd_data_table;
}

/* sifcmd.o's .data: set once sceSifInitCmd has run, cleared by sceSifExitCmd */
static int _cmd_init_check = 0;

void sceSifInitCmd(void)
{
    int i;

    DIntr();
    if (_cmd_init_check != 0) {
        EIntr();
        return;
    }
    _cmd_init_check = 1;
    sifcmd_data_table.sendbuf = (void *)((int)_pckt_buffer | 0x20000000);
    sifcmd_data_table.ackbuf = (void *)((int)_send_buffer | 0x20000000);
    sifcmd_data_table.iopbuf = 0;
    sifcmd_data_table.systbl = _sys_buffer;
    sifcmd_data_table.nsys = 0x20;
    sifcmd_data_table.usrtbl = 0;
    sifcmd_data_table.nusr = 0;
    sifcmd_data_table.sreg = soft_reg;
    /* Both loops count up with the one i, which ends at 32 for the DMAC
       status write below. */
    for (i = 0; i < 32; i++) {
        _sys_buffer[i].fn = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        soft_reg[i] = 0;
    }
    _sys_buffer[0].fn = _change_addr;
    _sys_buffer[0].data = &sifcmd_data_table;
    _sys_buffer[1].fn = _set_sreg;
    _sys_buffer[1].data = &sifcmd_data_table;
    EIntr();
    FlushCache(0);
    if (*D_STAT & 0x20) {
        *D_STAT = 0x20;
    }
    if ((*D5_CHCR & 0x100) == 0) {
        sceSifSetDChain();
    }
    sif0_handleid = AddDmacHandler(5, _sceSifCmdIntrHdlr, 0);
    EnableDmac(5);
    sifcmd_data_table.iopbuf = (void *)sceSifGetReg(0x80000000);
    if (sifcmd_data_table.iopbuf != 0) {
        _csdata[4] = (int)_pckt_buffer;
        sceSifSendCmd(0x80000000, _csdata, 0x14, 0, 0, 0);
        return;
    }
    while ((sceSifGetReg(4) & 0x20000) == 0) {
        ;
    }
    sifcmd_data_table.iopbuf = (void *)sceSifGetReg(2);
    sceSifSetReg(0x80000000, (int)sifcmd_data_table.iopbuf);
    sceSifSetReg(0x80000001, (int)&sifcmd_data_table);
    _csdata[4] = (int)_pckt_buffer;
    _csdata[3] = 0;
    sceSifSendCmd(0x80000002, _csdata, 0x14, 0, 0, 0);
}

void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, sif0_handleid);
    _cmd_init_check = 0;
}

SifCmdEntry *sceSifSetCmdBuffer(SifCmdEntry *tbl, int n)
{
    SifCmdEntry *old = sifcmd_data_table.usrtbl;
    sifcmd_data_table.usrtbl = tbl;
    sifcmd_data_table.nusr = n;
    return old;
}

SifCmdEntry *sceSifSetSysCmdBuffer(SifCmdEntry *tbl, int n)
{
    SifCmdEntry *old = sifcmd_data_table.systbl;
    sifcmd_data_table.systbl = tbl;
    sifcmd_data_table.nsys = n;
    return old;
}
