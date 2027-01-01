/* libgraph.a member graph018.o */
#include <eekernel.h>
#include <eeregs.h>
#include <eestruct.h>
#include <eetypes.h>
#include <libgraph.h>

#define VIF1_QFIFO ((volatile u_long128 *)VIF1_FIFO) /* derived name: volatile: hardware FIFO */

/* Every GIF FIFO access is volatile.  The local names, and whether the arms
   were written with a macro, are not known. */
int sceGsExecStoreImage(void *pkt, void *img)
{
    /* one VIF1 quadword: MSKPATH3 0 and three NOPs, which unmask PATH3 again */
    static unsigned int init_mp3[4] __attribute__((aligned(16))) = {0x06000000, 0, 0, 0};

    union { /* field names derived */
        u_long128 q;
        char c[16];
    } buf;

    unsigned int i = 0;
    int rem = 0;
    int n1;
    int n8;
    unsigned int imr;
    int psm;
    int w;
    int h;
    int nh;
    int len;
    int rest;
    int j;
    int extra = 0;

    n8 = 0;
    n1 = 0;
    nh = 0;
    w = ((sceGsStoreImage *)pkt)->trxreg.RRW;
    h = ((sceGsStoreImage *)pkt)->trxreg.RRH;
    psm = ((sceGsStoreImage *)pkt)->bitbltbuf.SPSM;

    switch (psm) {
    case 0:
    case 48:
        len = (w * h) << 2;
        rem = len & 0xF;
        n1 = (len >> 4) & 7;
        n8 = (len >> 4) & 0xFFFFFFF8;
        if (rem == 0) {
            nh = h;
            extra = 0;
        } else {
            nh = (h + 3) & 0x1FFC;
            rest = (w * nh) >> 2;
            rest = rest - n8 - n1;
            extra = rest - 1;
        }
        break;
    case 1:
    case 49:
        len = (w * h) * 3;
        rem = len & 0xF;
        n1 = (len >> 4) & 7;
        n8 = (len >> 4) & 0xFFFFFFF8;
        if (rem == 0) {
            nh = h;
            extra = 0;
        } else {
            nh = (h + 15) & 0x1FF0;
            rest = ((w * nh) * 3) >> 4;
            extra = rest - n8 - n1 - 1;
        }
        break;
    case 2:
    case 10:
    case 50:
    case 58:
        len = (w * h) << 1;
        rem = len & 0xF;
        n1 = (len >> 4) & 7;
        n8 = (len >> 4) & 0xFFFFFFF8;
        if (rem == 0) {
            nh = h;
            extra = 0;
        } else {
            nh = (h + 7) & 0xFFFFFFF8;
            rest = (w * nh) >> 3;
            rest = rest - n8 - n1;
            extra = rest - 1;
        }
        break;
    case 19:
    case 27:
        len = w * h;
        rem = len & 0xF;
        n1 = (len >> 4) & 7;
        n8 = (len >> 4) & 0xFFFFFFF8;
        if (rem == 0) {
            nh = h;
            extra = 0;
        } else {
            nh = (h + 7) & 0xFFFFFFF8;
            rest = (w * nh) >> 4;
            rest = rest - n8 - n1;
            extra = rest - 1;
        }
        break;
    case 20:
    case 36:
    case 44:
        len = (w * h) >> 1;
        rem = len & 0xF;
        n1 = (len >> 4) & 7;
        n8 = (len >> 4) & 0xFFFFFFF8;
        if (rem == 0) {
            nh = h;
            extra = 0;
        } else {
            nh = (h + 7) & 0xFFFFFFF8;
            rest = (w * nh) >> 5;
            rest = rest - n8 - n1;
            extra = rest - 1;
        }
        break;
    default:
        break;
    }

    if (rem != 0) {
        /* volatile: an uncached store, the DMAC reads the packet next */
        *(volatile unsigned long *)((unsigned int)&((sceGsStoreImage *)pkt)->trxreg | 0x20000000) =
            (unsigned long)((sceGsStoreImage *)pkt)->trxreg.RRW | ((unsigned long)nh << 32);
    }

    while (*D1_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }

    imr = GsPutIMR(GsGetIMR() | 0x200);

    *GS_CSR = 2;
    *D1_QWC = 7;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000) {
        *D1_MADR = ((unsigned int)pkt & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D1_MADR = (unsigned int)pkt & 0x0FFFFFFF;
    }
    *D1_CHCR = 0x101;
    while (*D1_CHCR & 0x100) {
        if (i++ > 0x1000000) {
            scePrintf("sceGsExecStoreImage: DMA Ch.1 does not terminate\r\n");
            return -1;
        }
    }

    while ((*GS_CSR & 2) == 0) {
        if (i++ > 0x1000000) {
            scePrintf("sceGsExecStoreImage: GS does not terminate\r\n");
            *VIF1_QFIFO = *(u_long128 *)init_mp3;
            return -1;
        }
    }

    *VIF1_STAT = 0x800000;
    *GS_BUSDIR = 1;

    if (n8 != 0) {
        *D1_QWC = n8;
        if (((unsigned int)img & 0x70000000) == 0x70000000) {
            *D1_MADR = ((unsigned int)img & 0x0FFFFFFF) | 0x80000000;
        } else {
            *D1_MADR = (unsigned int)img & 0x0FFFFFFF;
        }
        *D1_CHCR = 0x100;
        while (*D1_CHCR & 0x100) {
            if (i++ > 0x1000000) {
                scePrintf("sceGsExecStoreImage: DMA Ch.1 (GS->MEM) does not terminate\r\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
    }

    for (j = 0; j < n1; j++) {
        while ((*VIF1_STAT & 0x1F000000) == 0) {
            if (i++ > 0x1000000) {
                scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
        ((u_long128 *)img)[n8 + j] = *VIF1_QFIFO;
    }

    if (rem != 0) {
        while ((*VIF1_STAT & 0x1F000000) == 0) {
            if (i++ > 0x1000000) {
                scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                *GS_CSR = 0x100;
                *GS_BUSDIR = 0;
                *GIF_CTRL = 1;
                *VIF1_FBRST = 1;
                return -1;
            }
        }
        buf.q = *VIF1_QFIFO;
        for (j = 0; j < rem; j++) {
            *((char *)img + (n8 + n1) * 16 + j) = buf.c[j];
        }
        for (j = 0; j < extra; j++) {
            while ((*VIF1_STAT & 0x1F000000) == 0) {
                if (i++ > 0x1000000) {
                    scePrintf("sceGsExecStoreImage: Enough data does not reach VIF1\n");
                    *GS_CSR = 0x100;
                    *GS_BUSDIR = 0;
                    *GIF_CTRL = 1;
                    *VIF1_FBRST = 1;
                    return -1;
                }
            }
            buf.q = *VIF1_QFIFO;
        }
    }

    *VIF1_STAT = 0;
    *GS_BUSDIR = 0;
    GsPutIMR(imr);
    *GS_CSR = 2;
    *VIF1_QFIFO = *(u_long128 *)init_mp3;
    return 0;
}
