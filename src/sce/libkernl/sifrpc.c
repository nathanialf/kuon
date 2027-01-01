/* libkernl.a(sifrpc.o) */

#include <eekernel.h>
#include <sifrpc.h>
#include <string.h>
#include <sifcmd.h>
#include <libkernl_internal.h>
#include <libkernl_timer.h>
#include <gpreg.h>

/* the clocks until an answer the SIF did not take is sent again */
#define RPC_RETRY 2048 /* derived name */

static void _request_end(void *pkt, void *data);
static void _request_rdata(void *pkt, void *data);
static void _request_bind(void *pkt, void *data);
static void _request_call(void *pkt, void *data);

/* set once sceSifInitRpc has run, cleared by sceSifExitRpc */
static int _sceSifInitCheck = 0;

/* The words every RPC packet carries after the command header. */
typedef struct {          /* field names derived */
    SifCmdHeader header;  /* 0x00 */
    int recId;            /* 0x10, the slot index << 16 | 5; bit 0 marks the slot taken */
    unsigned int pktAddr; /* 0x14, the packet's own address on the sending side */
    int rpcId;            /* 0x18 */
} SifRpcPktHeader;        /* derived name */

/* a 64-byte packet slot: the header, then the command's own words (the
   records below) */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    char body[36];
} SifRpcPkt; /* derived name */

/* the bind request */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    unsigned int client; /* 0x1C */
    unsigned int sid;    /* 0x20 */
} SifRpcBindPkt;         /* derived name */

/* the request for data from the other side */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    unsigned int receive; /* 0x1C, the requester's record */
    unsigned int src;     /* 0x20 */
    unsigned int dest;    /* 0x24 */
    int size;             /* 0x28 */
} SifRpcOtherDataPkt;     /* derived name */

/* An address of the other processor is a number in these records, one of our
   own a pointer.  The client's record, whose types are the public header's,
   has pointers for both: its serve, buff and gp go through a number's
   address where the compiler would else take them for unrelated to these. */

/* the answer that finishes our request: cid is the request's command, and a
   bind answer carries the server's record and buffers */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    sceSifRpcClientData *client; /* 0x1C */
    unsigned int cid;            /* 0x20 */
    unsigned int server;         /* 0x24 */
    unsigned int buff;           /* 0x28 */
    unsigned int cbuff;          /* 0x2C */
} SifRpcRendPkt;                 /* derived name */

/* the same as we send it for a bind */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    unsigned int client; /* 0x1C */
    unsigned int cid;    /* 0x20 */
    void *server;        /* 0x24, our sceSifServeData */
    void *buff;          /* 0x28 */
    void *cbuff;         /* 0x2C */
} SifRpcBindEndPkt;      /* derived name */

/* the answer to a request for data; the alarm that sends it again reads the
   transfer back from it */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    unsigned int receive; /* 0x1C */
    unsigned int cid;     /* 0x20 */
    unsigned int src;     /* 0x24 */
    unsigned int dest;    /* 0x28 */
    int size;             /* 0x2C */
} SifRpcRdataEndPkt;      /* derived name */

/* the call */
typedef struct { /* field names derived */
    SifRpcPktHeader rpch;
    unsigned int client;  /* 0x1C */
    unsigned int fno;     /* 0x20 */
    int ssize;            /* 0x24 */
    unsigned int receive; /* 0x28 */
    int rsize;            /* 0x2C */
    int rmode;            /* 0x30 */
    unsigned int server;  /* 0x34 */
} SifRpcCallPkt;          /* derived name */

/* the state of the RPC */
typedef struct { /* field names derived */
    int pid;
    void *pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    unsigned char *rdata_table;
    int rdata_table_len;
    unsigned char *client_table;
    int client_table_len;
    int rdata_table_idx;
    sceSifQueueData *active_queue;
} SifRpcData; /* derived name */

/* the command packets, the receive slots and the client slots, a cache line
   each, 64-byte aligned for the SIF DMA */
static SifRpcPkt _packet_buffer[32] __attribute__((aligned(64)));

static int _free_buffer[512] __attribute__((aligned(64)));

static int _free_buffer2[512] __attribute__((aligned(64)));

static SifRpcData _data_table;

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
    sceSifSendCmd(0x80000002, hdr, 16, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {}
    sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    _sceSifInitCheck = 0;
}

static void *_sceRpcGetPacket(SifRpcData *rd)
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
            p->rpch.pktAddr = (unsigned int)p;
            p->rpch.rpcId = sid;
            EIntr();
            return p;
        }
        p++;
    }
    EIntr();
    return 0;
}

static void _sceRpcFreePacket(void *pkt)
{
    SifRpcPkt *p = pkt;
    p->rpch.rpcId = 0;
    p->rpch.recId &= 0xFFFFFFFE;
}

static void *_sceRpcGetFPacket(SifRpcData *rd)
{
    int rem = rd->rdata_table_idx % rd->rdata_table_len;
    void *ret = rd->rdata_table + rem * 64;
    rd->rdata_table_idx = rem + 1;
    return ret;
}

static void *_sceRpcGetFPacket2(SifRpcData *rd, int rid)
{
    if (rid < 0 || rid >= rd->client_table_len) {
        return _sceRpcGetFPacket(rd);
    }
    return rd->client_table + rid * 64;
}

static void _request_end(void *pkt, void *data)
{
    SifRpcRendPkt *rend = pkt;
    sceSifRpcClientData *c;
    int gp;

    switch (rend->cid) {
    case 0x8000000A:
        c = rend->client;
        if (c->func != 0) {
            gp = SetGp((int)c->gp);
            c->func(c->para);
            SetGp(gp);
        }
        break;
    case 0x80000009:
        c = rend->client;
        *(unsigned int *)&c->serve = rend->server;
        c->buff = (void *)rend->buff;
        break;
    /* nothing to finish for an RDATA reply, but the case is present */
    case 0x8000000C:
        break;
    }
    c = rend->client;
    if (c->rpcd.tid >= 0) {
        iSignalSema(c->rpcd.tid);
    }
    _sceRpcFreePacket(c->rpcd.paddr);
    c->rpcd.paddr = 0;
}

/* the timer alarm that sends an answer again until the SIF takes it */
static long _alarm_rdata(int id, unsigned long target, unsigned long now, void *arg, void *addr)
{
    SifRpcRdataEndPkt *rend = arg;

    return isceSifSendCmd(0x80000008, rend, 64, (void *)rend->src, (void *)rend->dest, rend->size)
               ? 0
               : RPC_RETRY;
}

static void _request_rdata(void *pkt, void *data)
{
    SifRpcOtherDataPkt *req = pkt;
    SifRpcRdataEndPkt *rend;
    unsigned int paddr;
    unsigned int receive;

    if (req->rpch.recId & 4) {
        rend = _sceRpcGetFPacket2(data, (unsigned int)req->rpch.recId >> 16);
    } else {
        rend = _sceRpcGetFPacket(data);
    }
    paddr = req->rpch.pktAddr;
    receive = req->receive;
    rend->rpch.pktAddr = paddr;
    rend->receive = receive;
    rend->cid = 0x8000000C;
    rend->src = req->src;
    rend->dest = req->dest;
    rend->size = req->size;
    if (isceSifSendCmd(0x80000008, rend, 64, (void *)req->src, (void *)req->dest, req->size) == 0) {
        iSetTimerAlarm(RPC_RETRY, _alarm_rdata, rend);
    }
}

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, int mode)
{
    SifRpcOtherDataPkt *pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    rd->rpcd.paddr = pkt;
    rd->rpcd.pid = pid;
    pkt->src = (unsigned int)src;
    pkt->dest = (unsigned int)dest;
    pkt->size = size;
    pkt->rpch.pktAddr = (unsigned int)pkt;
    pkt->receive = (unsigned int)rd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        rd->rpcd.tid = CreateSema(&buf);
        if (rd->rpcd.tid < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, pkt, 64, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(rd->rpcd.tid);
            return -2;
        }
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
        return 0;
    }
    rd->rpcd.tid = -1;
    if (sceSifSendCmd(0x8000000C, pkt, 64, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

static sceSifServeData *_search_svdata(unsigned int sid, SifRpcData *rd)
{
    sceSifQueueData *q;
    sceSifServeData *s;
    for (q = rd->active_queue; q != 0; q = q->next) {
        for (s = q->link; s != 0; s = s->link) {
            if (s->command == sid) {
                return s;
            }
        }
    }
    return 0;
}

static long _alarm_bind(int id, unsigned long target, unsigned long now, void *arg, void *addr)
{
    return isceSifSendCmd(0x80000008, arg, 64, 0, 0, 0) ? 0 : RPC_RETRY;
}

static void _request_bind(void *pkt, void *data)
{
    SifRpcBindPkt *req = pkt;
    SifRpcBindEndPkt *rend = _sceRpcGetFPacket(data);
    sceSifServeData *sd;
    unsigned int paddr;
    unsigned int client;

    paddr = req->rpch.pktAddr;
    client = req->client;
    rend->client = client;
    rend->rpch.pktAddr = paddr;
    rend->cid = 0x80000009;
    sd = _search_svdata(req->sid, data);
    if (sd == 0) {
        rend->server = 0;
        rend->buff = 0;
    } else {
        rend->server = sd;
        rend->buff = sd->buff;
    }
    if (isceSifSendCmd(0x80000008, rend, 64, 0, 0, 0) == 0) {
        iSetTimerAlarm(RPC_RETRY, _alarm_bind, rend);
    }
}

int sceSifBindRpc(sceSifRpcClientData *cd, unsigned int sid, int mode)
{
    SifRpcBindPkt *pkt;
    struct SemaParam buf;
    int pid;

    cd->command = 0;
    cd->serve = 0;
    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    cd->rpcd.paddr = pkt;
    cd->rpcd.pid = pid;
    pkt->sid = sid;
    pkt->rpch.pktAddr = (unsigned int)pkt;
    pkt->client = (unsigned int)cd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        cd->rpcd.tid = CreateSema(&buf);
        if (cd->rpcd.tid < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, pkt, 64, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(cd->rpcd.tid);
            return -2;
        }
        WaitSema(cd->rpcd.tid);
        DeleteSema(cd->rpcd.tid);
        return 0;
    }
    cd->rpcd.tid = -1;
    if (sceSifSendCmd(0x80000009, pkt, 64, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

/* queues a call on its server.  Words all: the base keeps the order of every
   load and store here, which the records' pointer members do not. */
static void _request_call(void *pkt, void *data)
{
    int *req = pkt;
    int *sd = (int *)req[13];
    int *q = (int *)sd[16];
    int *start = (int *)q[3];
    if (start == 0) {
        q[3] = (int)sd;
    } else {
        ((int *)q[4])[15] = (int)sd;
    }
    q[4] = (int)sd;
    {
        int paddr = req[5], client = req[7];
        sd[8] = paddr;
        sd[7] = client;
    }
    sd[9] = req[8];
    sd[3] = req[9];
    sd[10] = req[10];
    sd[11] = req[11];
    sd[12] = req[12];
    sd[13] = req[4];
    if (q[0] < 0) {
        return;
    }
    if (q[1] != 0) {
        return;
    }
    iWakeupThread(q[0]);
}

int sceSifCallRpc(sceSifRpcClientData *cd, unsigned int rpc_number, unsigned int mode,
                  void *sendbuf, int ssize, void *recvbuf, int rsize, sceSifEndFunc end_func,
                  void *end_param)
{
    SifRpcCallPkt *pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    cd->para = end_param;
    cd->rpcd.pid = pid;
    cd->rpcd.paddr = pkt;
    cd->func = end_func;
    *(unsigned int *)&cd->gp = GetGp();
    pkt->fno = rpc_number;
    pkt->ssize = ssize;
    pkt->receive = (unsigned int)recvbuf;
    pkt->rsize = rsize;
    pkt->rpch.pktAddr = (unsigned int)pkt;
    pkt->server = *(unsigned int *)&cd->serve;
    pkt->client = (unsigned int)cd;
    if ((mode & 2) == 0) {
        if (sendbuf == recvbuf) {
            sceSifWriteBackDCache(sendbuf, (ssize < rsize) ? rsize : ssize);
        } else {
            if (ssize > 0) {
                sceSifWriteBackDCache(sendbuf, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(recvbuf, rsize);
            }
        }
    }
    if (mode & 1) {
        if (end_func == 0) {
            pkt->rmode = 0;
        } else {
            pkt->rmode = 1;
        }
        cd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000A, pkt, 64, sendbuf, cd->buff, ssize) != 0) {
            return 0;
        }
        _sceRpcFreePacket(pkt);
        return -2;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    cd->rpcd.tid = CreateSema(&buf);
    if (cd->rpcd.tid < 0) {
        _sceRpcFreePacket(pkt);
        return -3;
    }
    pkt->rmode = 1;
    if (sceSifSendCmd(0x8000000A, pkt, 64, sendbuf, (void *)*(unsigned int *)&cd->buff, ssize) ==
        0) {
        DeleteSema(cd->rpcd.tid);
        _sceRpcFreePacket(pkt);
        return -2;
    }
    WaitSema(cd->rpcd.tid);
    DeleteSema(cd->rpcd.tid);
    return 0;
}

int sceSifCheckStatRpc(sceSifRpcClientData *cd)
{
    SifRpcPkt *p = cd->rpcd.paddr;

    if (p == 0 || cd->rpcd.pid != p->rpch.rpcId || (p->rpch.recId & 1) == 0) {
        return 0;
    }
    return 1;
}

void sceSifSetRpcQueue(sceSifQueueData *qd, int key)
{
    sceSifQueueData *q;

    DIntr();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    if (_data_table.active_queue == 0) {
        _data_table.active_queue = qd;
    } else {
        for (q = _data_table.active_queue; q->next != 0; q = q->next) {
            ;
        }
        q->next = qd;
    }
    EIntr();
}

void sceSifRegisterRpc(sceSifServeData *sd, unsigned int sid, sceSifRpcFunc func, void *buff,
                       sceSifRpcFunc cfunc, void *cbuff, sceSifQueueData *qd)
{
    sceSifServeData *q;

    DIntr();
    sd->next = 0;
    sd->link = 0;
    sd->command = sid;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (qd->link == 0) {
        qd->link = sd;
    } else {
        for (q = qd->link; q->link != 0; q = q->link) {
            ;
        }
        q->link = sd;
    }
    EIntr();
}

sceSifServeData *sceSifRemoveRpc(sceSifServeData *sd, sceSifQueueData *qd)
{
    sceSifServeData *q;
    DIntr();
    q = qd->link;
    if (q == sd) {
        qd->link = sd->link;
    } else {
        while (q != 0) {
            if (q->link == sd) {
                q->link = sd->link;
                break;
            }
            q = q->link;
        }
    }
    EIntr();
    return q;
}

sceSifQueueData *sceSifRemoveRpcQueue(sceSifQueueData *qd)
{
    sceSifQueueData *q;
    DIntr();
    q = _data_table.active_queue;
    if (q == qd) {
        _data_table.active_queue = qd->next;
    } else {
        while (q != 0) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}

sceSifServeData *sceSifGetNextRequest(sceSifQueueData *qd)
{
    sceSifServeData *p;

    DIntr();
    p = qd->start;
    if (p == 0) {
        qd->active = 0;
    } else {
        qd->active = 1;
        qd->start = p->next;
    }
    EIntr();
    return p;
}

void sceSifExecRequest(sceSifServeData *sd)
{
    int size = 0;
    void *rec;
    SifRpcRendPkt *pkt;
    int i;
    sceSifDmaData dmat[2];
    int j;
    int r;

    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec != 0) {
        size = sd->rsize;
    }
    if (sd->size > 0) {
        sceSifWriteBackDCache(sd->buff, sd->size);
    }
    if (size > 0) {
        sceSifWriteBackDCache(rec, size);
    }
    DIntr();
    if (sd->rid & 4) {
        pkt = _sceRpcGetFPacket2(&_data_table, sd->rid >> 16);
    } else {
        pkt = _sceRpcGetFPacket(&_data_table);
    }
    EIntr();
    pkt->cid = 0x8000000A;
    pkt->client = sd->client;
    if (sd->rmode != 0) {
        while (sceSifSendCmd(0x80000008, pkt, 64, rec, sd->receive, size) == 0) {
            ;
        }
        return;
    }
    pkt->rpch.rpcId = 0;
    i = 0;
    pkt->rpch.recId = 0;
    if (size > 0) {
        dmat[0].data = (unsigned int)rec;
        dmat[0].addr = (unsigned int)sd->receive;
        dmat[0].size = size;
        dmat[0].mode = 0;
        i = 1;
    }
    dmat[i].data = (unsigned int)pkt;
    dmat[i].addr = (unsigned int)sd->paddr;
    dmat[i].size = 64;
    dmat[i].mode = 0;
    i++;
    do {
        r = sceSifSetDma(dmat, i);
        if (r != 0) {
            break;
        }
        j = 0x100000;
        while (j--) {}
    } while (r == 0);
}

void sceSifRpcLoop(sceSifQueueData *qd)
{
    sceSifServeData *item;
    for (;;) {
        while ((item = sceSifGetNextRequest(qd)) != 0) {
            sceSifExecRequest(item);
        }
        SleepThread();
    }
}
