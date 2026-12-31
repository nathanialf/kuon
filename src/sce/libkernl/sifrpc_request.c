/* libkernl.a(sifrpc.o), second part: the answers to the IOP's requests, and
 * binding a client */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <libkernl_internal.h>
#include <libkernl_timer.h>
#include <sifrpc_internal.h>

/* the clocks until an answer the SIF did not take is sent again */
#define RPC_RETRY 2048 /* derived name */

/* the timer alarm that sends an answer again until the SIF takes it */
static long _alarm_rdata(int id, unsigned long target, unsigned long now, void *arg)
{
    int *rend = arg;

    return isceSifSendCmd(0x80000008, rend, 0x40, (void *)rend[9], (void *)rend[10], rend[11])
               ? 0
               : RPC_RETRY;
}

/* The answer to an IOP's request for EE data is built word by word: the
   ROM orders the copies of the request's words and the stores of the
   answer's as one integer alias set, which typed packet records do not
   reproduce. */
void _request_rdata(void *pkt, void *data)
{
    int *req = pkt;
    int *rend;
    int paddr;
    int client;

    if (req[4] & 4) {
        rend = _sceRpcGetFPacket2(data, (unsigned int)req[4] >> 16);
    } else {
        rend = _sceRpcGetFPacket(data);
    }
    paddr = req[5];
    client = req[7];
    rend[5] = paddr;
    rend[7] = client;
    rend[8] = 0x8000000C;
    rend[9] = req[8];
    rend[10] = req[9];
    rend[11] = req[10];
    if (isceSifSendCmd(0x80000008, rend, 0x40, (void *)req[8], (void *)req[9], req[10]) == 0) {
        iSetTimerAlarm(RPC_RETRY, _alarm_rdata, rend);
    }
}

int sceSifGetOtherData(sceSifReceiveData *rd, void *src, void *dest, int size, int mode)
{
    /* the request fields the SIF command callback reads back (see
       _request_end): written through a volatile view of the record, as
       sceSifCallRpc writes its four */
    volatile sceSifReceiveData *vrd = rd;
    SifRpcOtherDataPkt *pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    vrd->pkt = pkt;
    vrd->pid = pid;
    pkt->src = src;
    pkt->dest = dest;
    pkt->size = size;
    pkt->rpch.pktAddr = pkt;
    pkt->receive = rd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        rd->sema = CreateSema(&buf);
        if (rd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(rd->sema);
            return -2;
        }
        WaitSema(rd->sema);
        DeleteSema(rd->sema);
        return 0;
    }
    rd->sema = -1;
    if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

static void *_search_svdata(unsigned int sid, SifRpcData *rd)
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

static long _alarm_bind(int id, unsigned long target, unsigned long now, void *arg)
{
    return isceSifSendCmd(0x80000008, arg, 0x40, 0, 0, 0) ? 0 : RPC_RETRY;
}

/* the bind answer is built word by word, as _request_rdata's is, and the
   server record's buffer word is read the same way */
void _request_bind(void *pkt, void *data)
{
    int *req = pkt;
    int *rend = _sceRpcGetFPacket(data);
    int paddr = req[5];
    int client = req[7];
    int *sv;

    rend[7] = client;
    rend[5] = paddr;
    rend[8] = 0x80000009;
    sv = _search_svdata(req[8], data);
    if (sv == 0) {
        rend[9] = 0;
        rend[10] = 0;
    } else {
        rend[9] = (int)sv;
        rend[10] = sv[2];
    }
    if (isceSifSendCmd(0x80000008, rend, 0x40, 0, 0, 0) == 0) {
        iSetTimerAlarm(RPC_RETRY, _alarm_bind, rend);
    }
}

int sceSifBindRpc(sceSifRpcClientData *cd, unsigned int sid, int mode)
{
    /* the request fields the SIF command callback reads back (see
       _request_end): written through a volatile view of the client record,
       as sceSifCallRpc writes its four */
    volatile sceSifRpcClientData *vcd = cd;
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
    vcd->pkt = pkt;
    vcd->pid = pid;
    pkt->sid = sid;
    pkt->rpch.pktAddr = pkt;
    pkt->client = cd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        cd->sema = CreateSema(&buf);
        if (cd->sema < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(cd->sema);
            return -2;
        }
        WaitSema(cd->sema);
        DeleteSema(cd->sema);
        return 0;
    }
    cd->sema = -1;
    if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

/* The call request is queued on its server word by word: the ROM orders
   every load and store here (the packet's words, the server record's
   request words, the queue's start and end) as one integer alias set. */
void _request_call(void *pkt, void *data)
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
