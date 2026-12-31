/*
 * sce/libsdr/libsdr.h
 *
 * Declarations of the sound driver's remote library, under the public name
 * of the PS2 SDK header for it (libsdr.h).  Each one is the signature of the
 * member that defines the symbol in sce/.  Nothing here is copied from an
 * SDK header.
 *
 * Only what this tree uses is declared.
 */
#ifndef SCE_LIBSDR_LIBSDR_H
#define SCE_LIBSDR_LIBSDR_H

int sceSdRemoteInit(void);
int sceSdTransToIOP(unsigned int src, unsigned int dest, int size, int block);
void (*sceSdCallBack(void (*func)(void *)))(void *);
int sceSdRemote(int block, ...);

/* the handlers of the SPU2's two transfer interrupts and of its own, each
   with its argument and the gp it was given under */
extern int _sce_sdr_transIntr0Hdr;
extern int _sce_sdr_transIntr1Hdr;
extern int _sce_sdr_spu2IntrHdr;
extern int _sce_sdr_transIntr0Arg;
extern int _sce_sdr_transIntr1Arg;
extern int _sce_sdr_spu2IntrArg;
extern unsigned int _sce_sdr_transIntr0Gp;
extern unsigned int _sce_sdr_transIntr1Gp;
extern unsigned int _sce_sdr_spu2IntrGp;

#endif /* SCE_LIBSDR_LIBSDR_H */
