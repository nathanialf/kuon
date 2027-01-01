/*
 * sce/libsdr.h
 *
 * Declarations of the sound driver's remote library, under the public name
 * of the PS2 SDK header for it (libsdr.h).  Nothing here is copied from an SDK
 * header.
 */
#ifndef SCE_LIBSDR_LIBSDR_H
#define SCE_LIBSDR_LIBSDR_H

/* the commands of sceSdRemote, under the public names of the SDK's sdrcmd.h; no
   image has them (derived names) */
#define rSdSetParam 0x8010
#define rSdSetCoreAttr 0x8070
#define rSdVoiceTrans 0x80d0
#define rSdBlockTrans 0x80e0
#define rSdVoiceTransStatus 0x80f0
#define rSdBlockTransStatus 0x8100

/* cores, registers, transfer modes, S/PDIF modes and reverb types, under the
   public names of libsd's documentation */
#define SD_CORE_0 0
#define SD_CORE_1 1

#define SD_P_MVOLL 0x0980
#define SD_P_MVOLR 0x0a80
#define SD_P_EVOLL 0x0b80
#define SD_P_EVOLR 0x0c80
#define SD_P_BVOLL 0x0f80
#define SD_P_BVOLR 0x1080

#define SD_TRANS_MODE_WRITE 0
#define SD_TRANS_MODE_STOP 2
#define SD_TRANS_MODE_WRITE_FROM 3
#define SD_BLOCK_LOOP 0x10

#define SD_REV_MODE_OFF 0
#define SD_REV_MODE_STUDIO_C 4

#define SD_C_SPDIF_MODE 0x0a
#define SD_SPDIF_OUT_BITSTREAM 1
#define SD_SPDIF_COPY_PROHIBIT 0x80
#define SD_SPDIF_MEDIA_DVD 0x0800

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
