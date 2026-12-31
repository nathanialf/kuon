/* libkernl.a(sifrpc.o), last part: the queues and the server loop */
#include <eekernel.h>
#include <sifcmd.h>
#include <sifrpc.h>
#include <libkernl_internal.h>
#include <sifrpc_internal.h>

int sceSifCheckStatRpc(sceSifRpcClientData *cd)
{
    SifRpcPkt *p = cd->pkt;
    if (p == 0)
        goto ret0;
    if (cd->pid != p->rpch.rpcId)
        goto ret0;
    if (p->rpch.recId & 1)
        goto ret1;
ret0:
    return 0;
ret1:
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
    sceSifServeData *v;
    DIntr();
    p = qd->start;
    if (p == 0) {
        qd->active = 0;
        goto after;
    }
    v = p->next;
    qd->active = 1;
    qd->start = v;
after:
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
        while (sceSifSendCmd(0x80000008, pkt, 0x40, rec, sd->receive, size) == 0) {
            ;
        }
        return;
    }
    pkt->rpch.rpcId = 0;
    i = 0;
    pkt->rpch.recId = 0;
    if (size > 0) {
        dmat[0].src = (unsigned int)rec;
        dmat[0].dest = (unsigned int)sd->receive;
        dmat[0].size = size;
        dmat[0].u.attr = 0;
        i = 1;
    }
    dmat[i].src = (unsigned int)pkt;
    dmat[i].dest = (unsigned int)sd->paddr;
    dmat[i].size = 0x40;
    dmat[i].u.attr = 0;
    i++;
    do {
        r = sceSifSetDma(dmat, i);
        if (r != 0) {
            break;
        }
        for (j = 0x100000; j != -1; j--) {
            ;
        }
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
