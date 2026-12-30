/* libkernl.a(tty.o) */
#include <eekernel.h>
#include <libkernl_internal.h>

/* the receive queue: a 16-byte header (the ring's size, the bytes queued,
   the read and write pointers) and the ring */
typedef struct { /* field names derived */
    int size;
    int count;
    char *rp;
    char *wp;
    char buf[256];
} TtyQueue; /* derived name */

/* the tty socket record sceTtyInit hands DECI2 for sceTtyHandler.  The four
   header words are volatile: the handler writes them from interrupt level
   while sceTtyWrite and sceTtyInit poll them.  The buffer and queue pointers
   below them are plain.  The names are ours. */
typedef struct {       /* field names derived */
    volatile int s;    /* 0x00 the DECI2 socket */
    volatile int wlen; /* 0x04 bytes left to send */
    volatile int rlen; /* 0x08 bytes received into rbuf */
    volatile int busy; /* 0x0C set while a send is outstanding */
    char *wbuf;        /* 0x10 */
    char *rbuf;        /* 0x14 */
    TtyQueue *q;       /* 0x18 the receive queue */
} TtyRec;              /* derived name */

/* the DECI2 socket record, then the send and receive packets (320 bytes each,
   64-aligned for the DECI2 transfer) */
static TtyRec tinfo;

static char wbuf[320] __attribute__((aligned(64)));

static char rbuf[320] __attribute__((aligned(64)));

static void *QueueInit(int size)
{
    static TtyQueue q;

    q.size = size;
    q.count = 0;
    q.wp = q.buf;
    q.rp = q.buf;
    return &q;
}

static void QueuePeekWriteDone(TtyQueue *q)
{
    int count = q->count + 1;
    char *wp = q->wp + 1;
    int cap = q->size;
    q->count = count;
    cap += 0x10;
    {
        char *end = (char *)q + cap;
        q->wp = wp;
        if (wp == end) {
            q->wp = q->buf;
        }
    }
}

static void QueuePeekReadDone(TtyQueue *q)
{
    q->count--;
    q->rp++;
    if (q->rp == (char *)q + (q->size + 0x10)) {
        q->rp = q->buf;
    }
}

static void sceTtyHandler(int event, int param, void *opt)
{
    TtyRec *tty = opt;
    int n;
    int i;
    char *hdr;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if (320 < (unsigned int)(tty->rlen + param)) {
                kprintf("TTY: packet size larger than expect\n");
            }
            i = sceDeci2ExRecv(tty->s, tty->rbuf + tty->rlen, (unsigned short)param);
            if (i < 0) {
                kprintf("TTY: receive error");
            }
            tty->rlen = tty->rlen + i;
            return;
        }
        hdr = tty->rbuf;
        for (i = 12; i < *(unsigned short *)hdr; i++) {
            *tty->q->wp = tty->rbuf[i];
            QueuePeekWriteDone(tty->q);
        }
        tty->rlen = 0;
        return;

    case 3:
        n = sceDeci2ExSend(tty->s, tty->wbuf, (unsigned short)tty->wlen);
        if (n < 0) {
            kprintf("TTY: send err %d\n", n);
            break;
        }
        tty->wbuf = tty->wbuf + n;
        tty->wlen = tty->wlen - n;
        return;

    case 4:
        if (tty->wlen != 0) {
            kprintf("TTY: err ti->wlen=%08x\n", tty->wlen);
        }
        break;

    default:
        return;
    }
    tty->busy = 0;
}

int sceTtyWrite(const char *buf, int len)
{
    char *hdr;
    char *out;
    int n = 0;
    int i = 0;
    int eie;

    if (tinfo.busy != 0) {
        return -1;
    }
    eie = DIntr();
    tinfo.busy = 1;
    /* the send buffer is addressed through the uncached accelerated window */
    hdr = (char *)((unsigned int)wbuf | 0x20000000);
    tinfo.wbuf = hdr;
    out = hdr + 12;
    while (len-- != 0) {
        if (*buf == '\n') {
            *out = '\r';
            n++;
            out++;
            if (n >= 256) {
                break;
            }
        }
        *out = *buf;
        n++;
        buf++;
        out++;
        i++;
        if (n >= 256) {
            break;
        }
    }
    tinfo.wlen = n + 12;
    *(short *)hdr = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.s, hdr[7]) < 0) {
        tinfo.busy = 0;
        if (eie) {
            EIntr();
        }
        return -1;
    }
    while (tinfo.busy != 0) {
        sceDeci2Poll(tinfo.s);
    }
    if (eie) {
        EIntr();
    }
    return i;
}

int sceTtyRead(void *buf, int size)
{
    int i;
    char *p;

    for (i = 0; i < size; i++) {
        p = (char *)buf + i;
        /* the queue's count, which the tty handler raises from interrupt
           level */
        while (((volatile TtyQueue *)tinfo.q)->count == 0) {}
        *p = *tinfo.q->rp;
        QueuePeekReadDone(tinfo.q);
        if (*p == '\n' || *p == '\r') {
            return i + 1;
        }
    }
    return i;
}

int sceTtyInit(void)
{
    char *snd;
    char *rcv;

    FlushCache(0);
    tinfo.s = sceDeci2Open(0x210, &tinfo, sceTtyHandler);
    if (tinfo.s < 0) {
        return 0;
    }
    tinfo.busy = 0;
    rcv = (char *)((unsigned int)rbuf | 0x20000000);
    snd = (char *)((unsigned int)wbuf | 0x20000000);
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    tinfo.rbuf = rcv;
    tinfo.wbuf = snd;
    *(short *)(snd + 4) = 0x210;
    snd[6] = 'E';
    snd[7] = 'H';
    *(short *)(snd + 2) = 0;
    *(int *)(snd + 8) = 0;
    tinfo.q = QueueInit(256);
    return 1;
}
