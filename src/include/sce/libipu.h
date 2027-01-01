/*
 * sce/libipu.h
 *
 * The library's declarations, under the public name of the header for them
 * (libipu.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBIPU_LIBIPU_H
#define SCE_LIBIPU_LIBIPU_H

/* what sceIpuStopDMA saves and sceIpuRestartDMA puts back: the IPU's input
 * channel (D4) and output channel (D3) registers, the bit position and the
 * control word; the fields are named after the registers they hold */
typedef struct { /* field names derived */
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;

void sceIpuStopDMA(sceIpuDmaEnv *env);
void sceIpuInit(void);
void sceIpuRestartDMA(sceIpuDmaEnv *env);
int sceIpuSync(int mode, unsigned short timeout);

#endif /* SCE_LIBIPU_LIBIPU_H */
