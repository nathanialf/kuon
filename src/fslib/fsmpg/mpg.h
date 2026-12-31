/*
 * src/fslib/fsmpg/mpg.h
 *
 * The movie player: its work area, its threads and the main loop.  The file,
 * type, field and parameter names are derived.
 */

#ifndef MPG_H
#define MPG_H

#include "sce/eestruct.h"
#include "sce/libmpeg.h"
#include "sce/libpkt.h"
#include "audioDec.h"
#include "disp.h"
#include "readBuf.h"
#include "videoDec.h"
#include "voBuf.h"

typedef struct {
    unsigned int FBP : 9;
    unsigned int FBW : 6;
    unsigned int PSM : 5;
    unsigned int pad20 : 12;
    unsigned int DBX : 11;
    unsigned int DBY : 11;
    unsigned int pad54 : 10;
} MpgDispfb;

typedef struct {
    unsigned int DX : 12;
    unsigned int DY : 11;
    unsigned int MAGH : 4;
    unsigned int MAGV : 2;
    unsigned int pad29 : 3;
    unsigned int DW : 12;
    unsigned int DH : 11;
    unsigned int pad55 : 9;
} MpgDisplay;

typedef struct {
    unsigned long pmode;
    unsigned long smode2;
    MpgDispfb dispfb;
    MpgDisplay display;
    unsigned long bgcolor;
} MpgDispEnv;

typedef struct {
    sceGsFrame frame1;
    unsigned long frame1addr;
    sceGsZbuf zbuf1;
    unsigned long zbuf1addr;
    unsigned long xyoffset1;
    unsigned long xyoffset1addr;
    unsigned long rest[10];
} MpgDrawEnv;

/* a GIF tag, by field and as the quadword it is */
typedef union {
    sceGifTag tag;
    u_long128 q;
} MpgGifTag;

/* libgraph's double buffer (sceGsDBuff), by register field */
typedef struct {
    MpgDispEnv disp[2]; /* 0x000 */
    MpgGifTag giftag0;  /* 0x050 */
    MpgDrawEnv draw0;   /* 0x060 */
    unsigned long clear0[12];
    MpgGifTag giftag1; /* 0x140 */
    MpgDrawEnv draw1;  /* 0x150 */
    unsigned long clear1[12];
} MpgDBuff;

/* the packet that sends a draw environment again after a picture */
typedef struct {
    unsigned long giftag[2];
    MpgDrawEnv draw;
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
MpgDBuff *mpg_GetDBuff(void);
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
