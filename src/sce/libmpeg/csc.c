/* libmpeg.a(csc.o): the IPU colour space conversion and its DMA feeders. */
#include <libmpeg.h>
#include <libmpeg_internal.h>
#include <eeregs.h>
#include <eekernel.h>

/* a conversion of more than 1023 macroblocks, run in chunks of 1023: what
 * _ch3dmaCSC, the fromIPU channel's handler, starts the next chunk from */
typedef struct {        /* field names derived */
    volatile int count; /* 0x00 chunks done, volatile: the handler counts, _doCSC2 polls */
    int error;          /* 0x04 the channel was still busy */
    int rest;           /* 0x08 macroblocks left */
    int addr;           /* 0x0C the next chunk's destination */
    int chunks;         /* 0x10 */
} CscState;             /* derived name */

/* the reference image _ch4dma, the toIPU channel's handler, feeds the
 * conversion from */
typedef struct { /* field names derived */
    int qwc;     /* 0x00 quadwords left */
    int addr;    /* 0x04 */
} StoreState;    /* derived name */

static void _doCSC(MpegSys *p, int addr, int n)
{
    sceMpegCbData cbdata;
    int on;

    while (*IPU_CTRL < 0) {}
    on = DIntr();
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = n << 6;
    *D3_CHCR = 0x100;
    if (on) {
        EIntr();
    }
    _sendIpuCommand(p, n | 0x70000000);
    cbdata.type = sceMpegCbBackground;
    _dispatchMpegCallback(p->mp, &cbdata);
    /* volatile: the DMAC clears the channel's start bit; read unsigned */
    while ((*(volatile unsigned int *)D3_CHCR >> 8) & 1) {}
    while (*IPU_CTRL < 0) {}
}

static int _ch3dmaCSC(int channel, void *arg, void *addr)
{
    CscState *csc = arg;

    *D_STAT = 8;
    csc->count++;
    if (*D3_QWC != 0 || (*D3_CHCR & 0x100) != 0) {
        csc->error = 1;
        __asm__ __volatile__("sync");
        __asm__ __volatile__("ei");
        return 0;
    }
    if (csc->count < csc->chunks - 1) {
        *D3_MADR = csc->addr;
        *D3_QWC = 0xFFC0;
        *D3_CHCR = 0x100;
        *IPU_CMD = 0x700003FF;
        csc->addr = (csc->addr + 0xFFC00) & 0x0FFFFFFF;
    } else if (csc->count == csc->chunks - 1) {
        csc->rest -= csc->count * 1023;
        *D3_MADR = csc->addr;
        *D3_QWC = csc->rest << 6;
        *D3_CHCR = 0x100;
        *IPU_CMD = csc->rest | 0x70000000;
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

/* More than 1023 macroblocks: the first chunk is started here and the rest by
 * _ch3dmaCSC. */
static void _doCSC2(MpegSys *p, int addr, int n)
{
    sceMpegCbData cbdata;
    CscState csc;
    int id;
    int on;
    int mbs = 1023; /* the first chunk, in macroblocks */

    csc.chunks = n / mbs + 1;
    csc.rest = n;
    csc.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    csc.error = 0;
    csc.count = 0;
    while (*IPU_CTRL < 0) {}
    id = AddDmacHandler2(3, _ch3dmaCSC, 0, &csc);
    *D_STAT = 8;
    EnableDmac(3);
    on = DIntr();
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = mbs << 6;
    *D3_CHCR = 0x100;
    if (on) {
        EIntr();
    }
    *IPU_CMD = mbs | 0x70000000;
    cbdata.type = sceMpegCbBackground;
    _dispatchMpegCallback(p->mp, &cbdata);
    while (csc.count < csc.chunks) {}
    if (csc.error != 0) {
        _Error(p, "CSC handler error\n");
    }
    while (*IPU_CTRL < 0) {}
    DisableDmac(3);
    RemoveDmacHandler(3, id);
}

static int _ch4dma(int channel, void *arg, void *addr)
{
    StoreState *store = arg;

    *D_STAT = 0x10;
    if (store->qwc == 0) {
        __asm__ __volatile__("sync");
        __asm__ __volatile__("ei");
        return 1;
    }
    if ((unsigned int)store->qwc > 0xFFFF) {
        *D4_MADR = store->addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
        store->addr = (store->addr + 0xFFFF0) & 0x0FFFFFFF;
        store->qwc -= 0xFFFF;
    } else {
        *D4_MADR = store->addr;
        *D4_QWC = store->qwc;
        *D4_CHCR = 0x101;
        store->qwc = 0;
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}

void _csc_storeRefImage(MpegSys *p, RefImage *img)
{
    sceMpegCbData cbdata;
    StoreState store;
    int n = img->widthMB * img->heightMB;
    int id;
    int on;

    cbdata.type = sceMpegCbStopDMA;
    _dispatchMpegCallback(p->mp, &cbdata);
    if (*IPU_CTRL & 0x4000) {
        *IPU_CTRL = 0x40000000;
    }
    while (*IPU_CTRL < 0) {}
    _sendIpuCommand(p, 0);
    while (*IPU_CTRL < 0) {}
    store.addr = img->buf & 0x0FFFFFFF;
    store.qwc = n * 24;
    if ((unsigned int)store.qwc > 0xFFFF) {
        id = AddDmacHandler2(4, _ch4dma, 0, &store);
        *D_STAT = 0x10;
        EnableDmac(4);
        on = DIntr();
        *D4_MADR = store.addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
        if (on) {
            EIntr();
        }
        store.addr = (store.addr + 0xFFFF0) & 0x0FFFFFFF;
        store.qwc -= 0xFFFF;
        if (n < 1024) {
            _doCSC(p, p->imageBuff, n);
        } else {
            _doCSC2(p, p->imageBuff, n);
        }
        DisableDmac(4);
        RemoveDmacHandler(4, id);
    } else {
        on = DIntr();
        *D4_MADR = img->buf & 0x0FFFFFFF;
        *D4_QWC = store.qwc;
        *D4_CHCR = 0x101;
        if (on) {
            EIntr();
        }
        store.qwc = 0;
        if (n < 1024) {
            _doCSC(p, p->imageBuff, n);
        } else {
            _doCSC2(p, p->imageBuff, n);
        }
    }
    cbdata.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(p->mp, &cbdata);
}
