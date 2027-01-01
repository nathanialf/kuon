/*
 * viBuf.c: the ring the video stream waits in, and the DMA chain that feeds the IPU from it.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros, the static helpers but viBufModifyPts) is
 * derived.
 */
#include "viBuf.h"

#include "sce/eekernel.h"
#include "sce/eeregs.h"

#define VIBUF_SECTOR 2048

/* the physical address of a pointer, and its uncached accelerated alias */
#define PHYS(p) ((unsigned int)(p) & 0x0fffffff)
#define UNCACHED(p) (PHYS(p) | 0x20000000)

#define DMA_ID_REFE 0
#define DMA_ID_NEXT 2
#define DMA_ID_REF 3

/* a source chain tag: the address, the tag's id and the quadword count */
static void _setTag(long *tag, int index, unsigned long addr, unsigned int id,
                    unsigned int qwc) /* derived name */
{
    tag[index * 2] = (addr << 32) | ((long)id << 28) | qwc;
}

static void _setD3Chcr(unsigned int val) /* derived name */
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D3_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

static void _setD4Chcr(unsigned int val) /* derived name */
{
    DIntr();
    *D_ENABLEW = *D_ENABLER | 0x10000;
    *D4_CHCR = val;
    *D_ENABLEW = *D_ENABLER & ~0x10000;
    EIntr();
}

/* the sector a DMA address is in; the end of the chain is the start of the
   ring */
static int getSector(ViBuf *f, unsigned int madr) /* derived name */
{
    if (madr == PHYS(f->tag + (f->n + 1) * 2)) {
        return 0;
    }
    return (madr - (unsigned int)f->data) / VIBUF_SECTOR;
}

/* the address of a sector of the ring */
static unsigned int getMadr(ViBuf *f, int sector) /* derived name */
{
    return (unsigned int)f->data + sector * VIBUF_SECTOR;
}

/* whether a position of the ring is among the bytes a stamp covers */
static int isCovered(int pos, TimeStamp *ts, int size) /* derived name */
{
    return (pos + size - ts->pos) % size < ts->len;
}

static int viBufModifyPts(ViBuf *f, TimeStamp *ts)
{
    int read = (f->tsWrite - f->tsCount + f->tsN) % f->tsN;
    int size = f->n * VIBUF_SECTOR;
    int ok = 1;
    TimeStamp *t;
    int len;

    if (f->tsCount > 0) {
        while (ok) {
            t = f->ts + read;
            if (t->len == 0 || ts->len == 0) {
                break;
            }
            if (isCovered(t->pos, ts, size)) {
                len = ts->pos + ts->len - t->pos;
                len = len < t->len ? len : t->len;
                t->pos = (t->pos + len) % size;
                t->len -= len;
                if (t->len == 0) {
                    if (t->pts >= 0) {
                        t->pts = -1;
                        t->dts = -1;
                        t->pos = 0;
                        t->len = 0;
                    }
                    f->tsCount = f->tsCount - 1 < 0 ? 0 : f->tsCount - 1;
                }
            } else {
                ok = 0;
            }
            read = (read + 1) % f->tsN;
        }
    }
    return 0;
}

int viBufCreate(ViBuf *f, char *data, long *tag, int n, TimeStamp *ts, int tsN)
{
    struct SemaParam sem;

    f->data = data;
    f->tag = (long *)UNCACHED(tag);
    f->n = n;
    f->buffSize = n * VIBUF_SECTOR;
    f->ts = ts;
    f->tsN = tsN;
    sem.initCount = 1;
    sem.maxCount = 1;
    f->sema = CreateSema(&sem);
    viBufReset(f);
    f->totalBytes = 0;
    return 1;
}

int viBufReset(ViBuf *f)
{
    int i;

    f->dmaStart = 0;
    f->dmaN = 0;
    f->readBytes = 0;
    f->isActive = 1;
    f->tsCount = 0;
    f->tsWrite = 0;
    for (i = 0; i < f->tsN; i++) {
        f->ts[i].pts = -1;
        f->ts[i].dts = -1;
        f->ts[i].pos = 0;
        f->ts[i].len = 0;
    }
    for (i = 0; i < f->n; i++) {
        _setTag(f->tag, i, PHYS(f->data + i * VIBUF_SECTOR), DMA_ID_REF, 128);
    }
    _setTag(f->tag, i, PHYS(f->tag), DMA_ID_NEXT, 0);

    *D4_QWC = 0;
    *D4_MADR = PHYS(f->data);
    *D4_TADR = PHYS(f->tag);
    _setD4Chcr(5);
    return 1;
}

void viBufBeginPut(ViBuf *f, char **ptr0, int *len0, char **ptr1, int *len1)
{
    int pos;
    int room;
    int start;
    int space;

    WaitSema(f->sema);
    pos = (f->dmaStart + f->dmaN) * VIBUF_SECTOR;
    /* two sectors are kept between the writer and the DMA */
    room = (f->n - 2 - f->dmaN) * VIBUF_SECTOR;
    start = (pos + f->readBytes) % f->buffSize;
    space = room - f->readBytes;
    if (f->buffSize - start >= space) {
        *ptr0 = f->data + start;
        *len0 = space;
        *ptr1 = 0;
        *len1 = 0;
    } else {
        *ptr0 = f->data + start;
        *len0 = f->buffSize - start;
        *ptr1 = f->data;
        *len1 = space - (f->buffSize - start);
    }
    SignalSema(f->sema);
}

void viBufEndPut(ViBuf *f, int size)
{
    WaitSema(f->sema);
    f->readBytes += size;
    f->totalBytes += size;
    SignalSema(f->sema);
}

int viBufAddDMA(ViBuf *f)
{
    unsigned int chcr;
    unsigned long tag;
    int consumed;
    int index;
    int num;
    int last;
    int i;
    int isNewData = 0;

    WaitSema(f->sema);
    if (f->isActive == 0) {
        SignalSema(f->sema);
        return 0;
    }

    _setD4Chcr(5);
    chcr = *D4_CHCR;

    index = getSector(f, *D4_MADR);
    consumed = (index + f->n - f->dmaStart) % f->n;
    f->dmaStart = (f->dmaStart + consumed) % f->n;
    f->dmaN -= consumed;

    index = (f->dmaStart + f->dmaN) % f->n;
    num = f->readBytes / VIBUF_SECTOR;
    f->readBytes %= VIBUF_SECTOR;

    if (num > 0) {
        last = (f->dmaStart + f->dmaN - 1 + f->n) % f->n;
        _setTag(f->tag, last, (unsigned int)(f->data + last * VIBUF_SECTOR), DMA_ID_REF, 128);
        isNewData = 1;
    }
    for (i = 0; i < num; i++) {
        tag = (unsigned long)(unsigned int)(f->data + index * VIBUF_SECTOR) << 32;
        f->tag[index * 2] =
            tag | ((unsigned long)(unsigned int)(i == num - 1 ? DMA_ID_REFE : DMA_ID_REF) << 28) |
            128;
        index = (index + 1) % f->n;
    }
    f->dmaN += num;

    if (f->dmaN) {
        if (isNewData) {
            chcr = (chcr & 0x0fffffff) | (DMA_ID_REF << 28);
        }
        _setD4Chcr(chcr | 0x100);
    }
    SignalSema(f->sema);
    return 1;
}

int viBufStopDMA(ViBuf *f)
{
    WaitSema(f->sema);
    f->isActive = 0;

    _setD4Chcr(5);
    f->inMadr = *D4_MADR;
    f->inTadr = *D4_TADR;
    f->inQwc = *D4_QWC;
    f->inChcr = *D4_CHCR;

    while (*IPU_CTRL & 0xf0) {}

    _setD3Chcr(0);
    f->outMadr = *D3_MADR;
    f->outQwc = *D3_QWC;
    f->outChcr = *D3_CHCR;
    f->ipuBp = *IPU_BP;
    f->ipuCtrl = *IPU_CTRL;

    SignalSema(f->sema);
    return 1;
}

int viBufRestartDMA(ViBuf *f)
{
    unsigned int bp;
    unsigned int fifo;
    unsigned int madr;
    unsigned int qwc;
    unsigned int tadr;
    unsigned int chcr;
    int id;
    int index;
    int now;

    WaitSema(f->sema);
    bp = f->ipuBp & 0x7f;
    fifo = ((f->ipuBp >> 16) & 3) + ((f->ipuBp >> 8) & 0xf);
    madr = f->inMadr - fifo * 16;
    qwc = f->inQwc + fifo;
    tadr = f->inTadr;
    chcr = f->inChcr | 0x100;

    if (madr < (unsigned int)f->data) {
        qwc = ((unsigned int)f->data - madr) / 16;
        madr += f->n * VIBUF_SECTOR;
        tadr = PHYS(f->tag);
        id = (f->inMadr == (unsigned int)f->data || f->inMadr == getMadr(f, f->n)) ? DMA_ID_REFE
                                                                                   : DMA_ID_REF;
        chcr = (f->inChcr & 0x0fffffff) | (id << 28) | 0x100;
        if (0 > (f->n - f->dmaStart) % f->n || (f->n - f->dmaStart) % f->n >= f->dmaN) {
            f->dmaStart = f->n - 1;
            f->dmaN++;
        }
    } else {
        now = getSector(f, f->inMadr);
        index = getSector(f, madr);
        if (now != index) {
            tadr = PHYS(f->tag + now * 2);
            qwc = (getMadr(f, now) - madr) / 16;
            id = ((unsigned int)f->data +
                      (f->inMadr - (unsigned int)f->data) % (f->n * VIBUF_SECTOR) ==
                  getMadr(f, (f->dmaStart + f->dmaN) % f->n))
                     ? DMA_ID_REFE
                     : DMA_ID_REF;
            chcr = (f->inChcr & 0x0fffffff) | (id << 28) | 0x100;
            if (0 > (index + f->n - f->dmaStart) % f->n ||
                (index + f->n - f->dmaStart) % f->n >= f->dmaN) {
                f->dmaStart = index;
                f->dmaN++;
            }
        }
    }

    if (f->outMadr && f->outQwc) {
        *D3_MADR = f->outMadr;
        *D3_QWC = f->outQwc;
        _setD3Chcr(f->outChcr | 0x100);
    }
    if (f->dmaN) {
        while (*IPU_CTRL < 0) {}
        *IPU_CMD = bp;
        while (*IPU_CTRL < 0) {}
    }
    *D4_MADR = madr;
    *D4_TADR = tadr;
    *D4_QWC = qwc;
    if (f->dmaN) {
        _setD4Chcr(chcr);
    }
    *IPU_CTRL = f->ipuCtrl;
    f->isActive = 1;
    SignalSema(f->sema);
    return 1;
}

int viBufDelete(ViBuf *f)
{
    _setD4Chcr(5);
    *D4_QWC = 0;
    *D4_MADR = 0;
    *D4_TADR = 0;
    DeleteSema(f->sema);
    return 1;
}

int viBufCount(ViBuf *f)
{
    int ret;

    WaitSema(f->sema);
    ret = f->dmaN * VIBUF_SECTOR + f->readBytes;
    SignalSema(f->sema);
    return ret;
}

void viBufFlush(ViBuf *f)
{
    WaitSema(f->sema);
    f->readBytes = (f->readBytes + VIBUF_SECTOR - 1) & ~(VIBUF_SECTOR - 1);
    SignalSema(f->sema);
}

int viBufPutTs(ViBuf *f, TimeStamp *ts)
{
    int ret = 0;

    WaitSema(f->sema);
    if (f->tsCount < f->tsN) {
        viBufModifyPts(f, ts);
        if (ts->pts >= 0 || ts->dts >= 0) {
            f->ts[f->tsWrite].pts = ts->pts;
            f->ts[f->tsWrite].dts = ts->dts;
            f->ts[f->tsWrite].pos = ts->pos;
            f->ts[f->tsWrite].len = ts->len;
            f->tsCount++;
            f->tsWrite = (f->tsWrite + 1) % f->tsN;
        }
        ret = 1;
    }
    SignalSema(f->sema);
    return ret;
}

int viBufGetTs(ViBuf *f, TimeStamp *ts)
{
    unsigned int madr = *D4_MADR;
    unsigned int bp = *IPU_BP;
    int isEnd = 0;
    int bitPos;
    int size;
    int read;
    int pos;
    int count;
    int write;
    int i;

    WaitSema(f->sema);
    bitPos = f->ipuBp & 0x7f;
    size = f->n * VIBUF_SECTOR;
    read = madr - (((bp >> 16) & 3) + ((bp >> 8) & 0xf)) * 16;
    ts->pts = -1;
    ts->dts = -1;
    pos = (read + (bitPos >> 3) + size - (unsigned int)f->data) % size;
    count = f->tsCount;
    write = f->tsWrite;
    for (i = 0; i < count && !isEnd; i++) {
        read = (write - count + f->tsN + i) % f->tsN;
        if (isCovered(pos, &f->ts[read], size)) {
            ts->pts = f->ts[read].pts;
            ts->dts = f->ts[read].dts;
            f->ts[read].pts = -1;
            f->ts[read].dts = -1;
            isEnd = 1;
            f->tsCount -= f->tsCount > 1 ? 1 : f->tsCount;
        }
    }
    SignalSema(f->sema);
    return 1;
}
