/* libkernl.a(sifrpc.o), first part: the start and the packet slots */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <libkernl_internal.h>
#include <sifrpc_internal.h>

/* set once sceSifInitRpc has run, cleared by sceSifExitRpc */
static int _sceSifInitCheck = 0;

/* the .bss, in link order: the 32 64-byte command packets, the
   32 receive-data slots and the 32 client slots sceSifInitRpc hands the
   record (each table a cache line per entry, and 64-aligned for the SIF DMA),
   then the record itself. */
static SifRpcPkt _packet_buffer[32] __attribute__((aligned(64)));

static int _free_buffer[512] __attribute__((aligned(64)));

static int _free_buffer2[512] __attribute__((aligned(64)));

SifRpcData _data_table;

void sceSifInitRpc(int mode)
{
    SifCmdHeader *hdr;

    DIntr();
    if (_sceSifInitCheck != 0) {
        EIntr();
        return;
    }
    _sceSifInitCheck = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    _data_table.pkt_table = (void *)((unsigned int)_packet_buffer | 0x20000000);
    _data_table.pkt_table_len = 32;
    _data_table.unused1 = 0;
    _data_table.unused2 = 0;
    _data_table.rdata_table = (unsigned char *)((unsigned int)_free_buffer | 0x20000000);
    _data_table.rdata_table_len = 32;
    _data_table.client_table = (unsigned char *)((unsigned int)_free_buffer2 | 0x20000000);
    _data_table.client_table_len = 32;
    _data_table.rdata_table_idx = 0;
    _data_table.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &_data_table);
    sceSifAddCmdHandler(0x80000009, _request_bind, &_data_table);
    sceSifAddCmdHandler(0x8000000A, _request_call, &_data_table);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &_data_table);
    EIntr();
    if (sceSifGetReg(0x80000002) != 0) {
        return;
    }
    hdr = &_packet_buffer[1].rpch.header;
    hdr->opt = 1;
    sceSifSendCmd(0x80000002, hdr, 0x10, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {}
    sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    _sceSifInitCheck = 0;
}

void *_sceRpcGetPacket(SifRpcData *rd)
{
    SifRpcPkt *p;
    int i;
    int sid;

    DIntr();
    p = rd->pkt_table;
    for (i = 0; i < rd->pkt_table_len; i++) {
        if ((p->rpch.recId & 1) == 0) {
            p->rpch.recId = (i << 16) | 5;
            ++rd->pid;
            if (rd->pid == 1) {
                ++rd->pid;
                sid = 1;
            } else {
                sid = rd->pid;
            }
            p->rpch.pktAddr = p;
            p->rpch.rpcId = sid;
            EIntr();
            return p;
        }
        p++;
    }
    EIntr();
    return 0;
}

void _sceRpcFreePacket(void *pkt)
{
    SifRpcPkt *p = pkt;
    p->rpch.rpcId = 0;
    p->rpch.recId &= 0xFFFFFFFE;
}

void *_sceRpcGetFPacket(SifRpcData *rd)
{
    int rem = rd->rdata_table_idx % rd->rdata_table_len;
    void *ret = rd->rdata_table + rem * 64;
    rd->rdata_table_idx = rem + 1;
    return ret;
}

void *_sceRpcGetFPacket2(SifRpcData *rd, int rid)
{
    if (rid < 0) {
        goto err;
    }
    if (rid < rd->client_table_len) {
        goto elem;
    }
err:
    return _sceRpcGetFPacket(rd);
elem:
    return rd->client_table + rid * 64;
}
