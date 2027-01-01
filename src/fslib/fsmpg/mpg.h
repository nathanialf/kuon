/*
 * src/fslib/fsmpg/mpg.h
 *
 * The movie player: its work area, its threads and the main loop.  The file,
 * type, field and parameter names are derived.
 */

#ifndef MPG_H
#define MPG_H

#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libmpeg.h"
#include "sce/libpkt.h"
#include "audioDec.h"
#include "disp.h"
#include "readBuf.h"
#include "videoDec.h"
#include "voBuf.h"

/* the packet that sends a draw environment again after a picture */
typedef struct {
    unsigned long giftag[2];
    sceGsDrawEnv draw;
} MpgDrawPacket;

/* libmpeg's stream callback record: one packet of the program stream */
typedef struct {
    int type;              /* 0x00 */
    unsigned char *header; /* 0x04 */
    unsigned char *data;   /* 0x08, in the read ring */
    unsigned int len;      /* 0x0C */
    long pts;              /* 0x10 */
    long dts;              /* 0x18 */
} MpgCbStr;

extern int g_MPG_DISP_WIDTH;
extern int g_MPG_DISP_HEIGHT;

int mpg_videoCallback(sceMpeg *mp, void *cbdata, void *anydata);
int mpg_pcmCallback(sceMpeg *mp, void *cbdata, void *anydata);
int mpg_dataCallback(sceMpeg *mp, void *cbdata, void *anydata);
void mpg_CallRegisteredFunc(int frame);
void mpg_RegisterCallBack(void (*func)(int frame));
void mpg_CallRegisteredVSyncIntrFunc(int frame);
unsigned long **mpg_GetFadeColorPtr(int index, int field);
VideoDec *mpg_GetVideoDec(void);
AudioDec *mpg_GetAudioDec(void);
AudioDec *mpg_GetDigitalAudioDec(void);
sceGsDBuff *mpg_GetDBuff(void);
VoBuf *mpg_GetVoBuff(void);
void mpg_SetDefPrio(int prio);
int mpg_GetRequiredBufferSize(int mode, int isDigital);

int mpg_InitPss(void *buff, int size, int mode, unsigned int color, unsigned int volume, int dx,
                int dy, int isDigital);

void mpg_QuitPss(void);
int mpg_PlayPss(int size, int (*read)(unsigned char *buff, int size), int (*isQuit)(void));
void mpg_ChangeDrawEnv(int frame);
void mpg_SwitchThread(void);

#endif /* MPG_H */
