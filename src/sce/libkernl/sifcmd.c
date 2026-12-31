/* libkernl.a(sifcmd.o) */

#include <eekernel.h>
#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>
#include <eeregs.h>
#include <libkernl_internal.h>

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

/* one entry of a command handler table: the function, the data pointer it is
   handed and the gp it runs under */
typedef struct { /* field names derived */
    void (*fn)();
    void *data;
    unsigned int gp; /* the gp it was added under */
} SifCmdEntry;       /* derived name */

/* The SIF command data record (systbl/nsys
   and usrtbl/nusr are what sceSifSetSysCmdBuffer and sceSifSetCmdBuffer swap). */
typedef struct {   /* field names derived */
    void *sendbuf; /* the uncached alias of _pckt_buffer, its address OR 0x20000000 */
    void *ackbuf;  /* the same for _send_buffer */
    void *iopbuf;  /* the IOP's buffer address, read from and written to a SIF register */
    SifCmdEntry *systbl;
    int nsys;
    SifCmdEntry *usrtbl;
    int nusr;
    int *sreg;
} SifCmdData; /* derived name */

typedef int quad __attribute__((mode(TI)));

static int _sceSifCmdIntrHdlr(int channel);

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

/* the member's .bss: the uncached send and ack buffers and the init packet on
   64-byte DMA lines, the DMAC handler id, the command data record, the system
   handler table (at least 16-byte aligned) and the software registers */
static int _pckt_buffer[32] __attribute__((aligned(64)));

static int _send_buffer[16] __attribute__((aligned(64)));

static int _csdata[5] __attribute__((aligned(64)));

static int sif0_handleid;

static SifCmdData _data_table;

static SifCmdEntry _sys_buffer[32] __attribute__((aligned(16)));

static int soft_reg[32];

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
    return &_data_table;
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
    _data_table.sendbuf = (void *)((int)_pckt_buffer | 0x20000000);
    _data_table.ackbuf = (void *)((int)_send_buffer | 0x20000000);
    _data_table.iopbuf = 0;
    _data_table.systbl = _sys_buffer;
    _data_table.nsys = 0x20;
    _data_table.usrtbl = 0;
    _data_table.nusr = 0;
    _data_table.sreg = soft_reg;
    /* Both loops count up with the one i, which ends at 32 for the DMAC
       status write below. */
    for (i = 0; i < 32; i++) {
        _sys_buffer[i].fn = 0;
        _sys_buffer[i].data = 0;
    }
    for (i = 0; i < 32; i++) {
        soft_reg[i] = 0;
    }
    (_sys_buffer)[0].fn = _change_addr;
    (_sys_buffer)[0].data = &_data_table;
    (_sys_buffer)[1].fn = _set_sreg;
    (_sys_buffer)[1].data = &_data_table;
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
    _data_table.iopbuf = (void *)sceSifGetReg(0x80000000);
    if (_data_table.iopbuf != 0) {
        _csdata[4] = (int)_pckt_buffer;
        sceSifSendCmd(0x80000000, _csdata, 0x14, 0, 0, 0);
        return;
    }
    while ((sceSifGetReg(4) & 0x20000) == 0) {
        ;
    }
    _data_table.iopbuf = (void *)sceSifGetReg(2);
    sceSifSetReg(0x80000000, (int)_data_table.iopbuf);
    sceSifSetReg(0x80000001, (int)&_data_table);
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
    SifCmdEntry *old = _data_table.usrtbl;
    _data_table.usrtbl = tbl;
    _data_table.nusr = n;
    return old;
}

SifCmdEntry *sceSifSetSysCmdBuffer(SifCmdEntry *tbl, int n)
{
    SifCmdEntry *old = _data_table.systbl;
    _data_table.systbl = tbl;
    _data_table.nsys = n;
    return old;
}

/* the gp register, which handlers run under the value of the module that
   registered them */
static inline unsigned int GetGp(void) /* derived name */
{
    unsigned int gp;

    __asm__ __volatile__("move %0, $28" : "=r"(gp) : : "memory");
    return gp;
}

static inline unsigned int SetGp(unsigned int gp) /* derived name */
{
    unsigned int old = GetGp();

    __asm__ __volatile__("move $28, %0" : : "r"(gp) : "memory");
    return old;
}

/* a negative id is a system command's */
#define SYSTEM_CMD 0x80000000

void sceSifAddCmdHandler(int cid, void (*fn)(), void *data)
{
    if (cid < 0) {
        _data_table.systbl[cid & ~SYSTEM_CMD].fn = fn;
        _data_table.systbl[cid & ~SYSTEM_CMD].data = data;
        _data_table.systbl[cid & ~SYSTEM_CMD].gp = GetGp();
    } else {
        _data_table.usrtbl[cid].fn = fn;
        _data_table.usrtbl[cid].data = data;
        _data_table.usrtbl[cid].gp = GetGp();
    }
}

void sceSifRemoveCmdHandler(int cid)
{
    if (cid < 0) {
        _data_table.systbl[cid & ~SYSTEM_CMD].fn = 0;
    } else {
        _data_table.usrtbl[cid].fn = 0;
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
    dmat[count].dest = (unsigned int)_data_table.iopbuf;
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

static int _sceSifCmdIntrHdlr(int channel)
{
    quad buf[7];
    SifCmdData *cd = &_data_table;
    quad *pkt;
    int n; /* the packet's bytes, then its quadwords, then the command */
    int i;
    void (*fn)();
    quad *s;

    pkt = (quad *)cd->sendbuf;
    /* volatile: the IOP writes the packet by DMA */
    n = *(volatile unsigned char *)pkt;
    if (n == 0) {
        return 0;
    }
    n = (n + 15) / 16;
    /* volatile: 0 tells the IOP that the buffer is free */
    *(volatile unsigned char *)pkt = 0;
    s = pkt;
    for (i = 0; i < n; i++) {
        buf[i] = *s++;
    }
    isceSifSetDChain();
    /* volatile as the buffer it was copied from is */
    if ((int)((volatile SifCmdHeader *)buf)->cid < 0) {
        /* volatile: the same */
        n = ((volatile SifCmdHeader *)buf)->cid & ~SYSTEM_CMD;
        if (n < cd->nsys && (fn = cd->systbl[n].fn) != 0) {
            unsigned int gp = SetGp(cd->systbl[n].gp);
            fn(buf, cd->systbl[n].data);
            SetGp(gp);
        }
    } else {
        /* volatile: the same */
        n = ((volatile SifCmdHeader *)buf)->cid;
        if (n < cd->nusr && (fn = cd->usrtbl[n].fn) != 0) {
            unsigned int gp = SetGp(cd->usrtbl[n].gp);
            fn(buf, cd->usrtbl[n].data);
            SetGp(gp);
        }
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

/* writes the cache lines that hold size bytes from addr back to memory, one
   at a time up to a multiple of eight and then eight at a time */
void sceSifWriteBackDCache(void *addr, int size)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lui $25, 0xffff\n"
                         "ori $25, $25, 0xffc0\n"
                         "blez $5, last\n"
                         "addu $10, $4, $5\n"
                         "and $8, $4, $25\n"
                         "addiu $10, $10, -1\n"
                         "and $9, $10, $25\n"
                         "subu $10, $9, $8\n"
                         "srl $11, $10, 6\n"
                         "addiu $11, $11, 1\n"
                         "andi $9, $11, 7\n"
                         "beqz $9, eight\n"
                         "srl $10, $11, 3\n"
                         "loop1:\n"
                         "sync\n"
                         "cache 0x18, 0($8)\n"
                         "sync\n"
                         "nop\n"
                         "addiu $9, $9, -1\n"
                         "bgtz $9, loop1\n"
                         "addiu $8, $8, 64\n"
                         "eight:\n"
                         "beqz $10, last\n"
                         "loop8:\n"
                         "addiu $10, $10, -1\n"
                         "sync\n"
                         "cache 0x18, 0($8)\n"
                         "sync\n"
                         "cache 0x18, 64($8)\n"
                         "sync\n"
                         "cache 0x18, 128($8)\n"
                         "sync\n"
                         "cache 0x18, 192($8)\n"
                         "sync\n"
                         "cache 0x18, 256($8)\n"
                         "sync\n"
                         "cache 0x18, 320($8)\n"
                         "sync\n"
                         "cache 0x18, 384($8)\n"
                         "sync\n"
                         "cache 0x18, 448($8)\n"
                         "sync\n"
                         "bgtz $10, loop8\n"
                         "addiu $8, $8, 512\n"
                         "last:\n"
                         "jr $31\n"
                         "nop");
}
