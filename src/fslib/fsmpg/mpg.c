/*
 * mpg.c: the movie player: its work area, its threads and the loop that feeds the decoders.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "mpg.h"

#include "sce/eekernel.h"
#include "sce/eeregs.h"
#include "sce/libdma.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/libmpeg.h"
#include "sce/string.h"
#include "copy2area.h"

#define ALIGN64(x) (((x) + 63) & ~63)

/* the pieces of the work area */
#define VIBUF_SECTORS 256
#define VIBUF_SIZE (VIBUF_SECTORS * 2048)
#define VIBUF_TAG_SIZE ((VIBUF_SECTORS + 4) * 16)
#define AUDIO_SIZE 0xc000
#define DIGITAL_SIZE (AUDIO_SIZE * 3)
#define AUDIO_IOP_SIZE 0x6000
#define MPEG_WORK_SIZE(w, h) ((w) * (h) * 9 / 2 + 10240)
#define READBUF_AREA 0x70040
#define VIDEO_STACK_SIZE 0x4000
#define DEF_STACK_SIZE 0x2000
#define TS_NUM 512
#define TS_SIZE (TS_NUM * 24)
#define DBUFF_SIZE 0x230
#define DRAW_PACKET_SIZE 0x90

/* the largest whole request to the reader */
#define READ_UNIT 0x10000

#define VOLUME_MAX 0x3fff

#define TAG_AREA(w, h) ((ALIGN64(((w) / 16 * (h) / 16 * 6 + 110) * 4) * 8 + 64) * 2)

typedef struct MpgMng {
    int prio;                       /* 0x000 */
    int dx;                         /* 0x004 */
    int dy;                         /* 0x008 */
    short mode;                     /* 0x00C, the GS output mode: 2 NTSC, 3 PAL */
    unsigned short isDigital;       /* 0x00E */
    char *image;                    /* 0x010 */
    char *tag;                      /* 0x014 */
    char *viData;                   /* 0x018 */
    long *viTag;                    /* 0x01C */
    char *audioBuff;                /* 0x020 */
    char *digitalBuff;              /* 0x024 */
    char *mpegWork;                 /* 0x028 */
    ReadBuf *readBuf;               /* 0x02C */
    char *videoStack;               /* 0x030 */
    char *defStack;                 /* 0x034 */
    TimeStamp *ts;                  /* 0x038 */
    VideoDec videoDec;              /* 0x040 */
    int dmacId;                     /* 0x0F0 */
    int intcId;                     /* 0x0F4 */
    AudioDec audioDec;              /* 0x0F8 */
    AudioDec digitalDec;            /* 0x16C */
    VoBuf voBuf;                    /* 0x1E0 */
    int videoTh;                    /* 0x1F4 */
    int defTh;                      /* 0x1F8 */
    int unk1FC;                     /* 0x1FC */
    int hasAudio;                   /* 0x200 */
    sceGsDBuff *dbuff;              /* 0x204 */
    unsigned long *fadeColor[2][2]; /* 0x208, by picture and field */

    union {
        unsigned long ul;
        unsigned char c[4]; /* red, green, blue, alpha */
    } color;                /* 0x218 */

    int unk220[2];
    int fadeStart;             /* 0x228, the picture the fade starts at */
    int fadeFrames;            /* 0x22C */
    int isFading;              /* 0x230 */
    int volume;                /* 0x234 */
    MpgDrawPacket *drawPacket; /* 0x238 */
} MpgMng;

extern int _gp;

int g_MPG_MAX_WIDTH;
int g_MPG_MAX_HEIGHT;
int g_MPG_DISP_WIDTH;
int g_MPG_DISP_HEIGHT;

static MpgMng *s_pMpgMng = 0;
static int s_isInit = 0;
static void (*s_pfCallback)(int frame) = 0;
static void (*s_pfVSyncCallback)(int frame) = 0;

static void _updateFadeColor(void);
static void _initAll(void);

void mpg_CallRegisteredFunc(int frame)
{
    if (s_pfCallback) {
        s_pfCallback(frame);
    }
}

void mpg_RegisterCallBack(void (*func)(int frame))
{
    s_pfCallback = func;
}

void mpg_CallRegisteredVSyncIntrFunc(int frame)
{
    if (s_pfVSyncCallback) {
        s_pfVSyncCallback(frame);
    }
}

unsigned long **mpg_GetFadeColorPtr(int index, int field)
{
    return s_isInit ? &s_pMpgMng->fadeColor[index][field] : 0;
}

VideoDec *mpg_GetVideoDec(void)
{
    return s_isInit ? &s_pMpgMng->videoDec : 0;
}

AudioDec *mpg_GetAudioDec(void)
{
    return s_isInit ? &s_pMpgMng->audioDec : 0;
}

AudioDec *mpg_GetDigitalAudioDec(void)
{
    if (!s_isInit) {
        return 0;
    }
    return s_pMpgMng->isDigital ? &s_pMpgMng->digitalDec : 0;
}

sceGsDBuff *mpg_GetDBuff(void)
{
    return s_isInit ? s_pMpgMng->dbuff : 0;
}

VoBuf *mpg_GetVoBuff(void)
{
    return s_isInit ? &s_pMpgMng->voBuf : 0;
}

static void _updateFadeColor(void)
{
    int i;
    int n;

    if (s_pMpgMng->isFading) {
        if (s_pMpgMng->fadeFrames == 0) {
            s_pMpgMng->color.c[3] = 128;
            for (i = 0; i < 2; i++) {
                if (s_pMpgMng->fadeColor[i][0] && s_pMpgMng->fadeColor[i][1]) {
                    *s_pMpgMng->fadeColor[i][0] = s_pMpgMng->color.ul;
                    *s_pMpgMng->fadeColor[i][1] = s_pMpgMng->color.ul;
                }
            }
            mpg_audioDecChangeVolume(0);
        } else {
            n = s_pMpgMng->videoDec.mpeg.frameCount - s_pMpgMng->fadeStart;
            if (n < 0) {
                n = 0;
            }
            s_pMpgMng->color.c[3] = n * 128 / s_pMpgMng->fadeFrames;
            for (i = 0; i < 2; i++) {
                if (s_pMpgMng->fadeColor[i][0] && s_pMpgMng->fadeColor[i][1]) {
                    *s_pMpgMng->fadeColor[i][0] = s_pMpgMng->color.ul;
                    *s_pMpgMng->fadeColor[i][1] = s_pMpgMng->color.ul;
                }
            }
            mpg_audioDecChangeVolume(s_pMpgMng->volume * (s_pMpgMng->fadeFrames - n) /
                                     s_pMpgMng->fadeFrames);
        }
    }
}

void mpg_SetDefPrio(int prio)
{
    if (s_isInit && s_pMpgMng->defTh == -1 && s_pMpgMng->videoTh == -1) {
        s_pMpgMng->prio = prio;
    }
}

int mpg_GetRequiredBufferSize(int mode, int isDigital)
{
    int size = 0;
    int width;
    int height;
    int image;
    int tag;
    int work;

    if ((unsigned short)mode == 2) {
        width = 640;
        height = 448;
        image = ALIGN64(width * height * 8);
        tag = ALIGN64(TAG_AREA(width, height));
        work = ALIGN64(MPEG_WORK_SIZE(width, height));
        size = 64 + sizeof(MpgMng) + image + tag + VIBUF_SIZE + VIBUF_TAG_SIZE + AUDIO_SIZE + work +
               READBUF_AREA + VIDEO_STACK_SIZE + DEF_STACK_SIZE + TS_SIZE + DBUFF_SIZE +
               DRAW_PACKET_SIZE;
        if (isDigital) {
            size += DIGITAL_SIZE;
        }
    } else if ((unsigned short)mode == 3) {
        width = 640;
        height = 544;
        image = ALIGN64(width * height * 8);
        tag = ALIGN64(TAG_AREA(width, height));
        work = ALIGN64(MPEG_WORK_SIZE(width, height));
        size = 64 + sizeof(MpgMng) + image + tag + VIBUF_SIZE + VIBUF_TAG_SIZE + AUDIO_SIZE + work +
               READBUF_AREA + VIDEO_STACK_SIZE + DEF_STACK_SIZE + TS_SIZE + DBUFF_SIZE +
               DRAW_PACKET_SIZE;
        if (isDigital) {
            size += DIGITAL_SIZE;
        }
    }
    return size;
}

int mpg_InitPss(void *buff, int size, int mode, unsigned int color, unsigned int volume, int dx,
                int dy, int isDigital)
{
    char *p;

    if (s_isInit) {
        return 1;
    }
    if ((unsigned short)mode == 3) {
        g_MPG_DISP_WIDTH = g_MPG_MAX_WIDTH = 640;
        g_MPG_DISP_HEIGHT = g_MPG_MAX_HEIGHT = 544;
    } else if ((unsigned short)mode == 2) {
        g_MPG_DISP_WIDTH = g_MPG_MAX_WIDTH = 640;
        g_MPG_DISP_HEIGHT = g_MPG_MAX_HEIGHT = 448;
    } else {
        return 0;
    }
    if (!buff) {
        return 0;
    }
    if (size < mpg_GetRequiredBufferSize(mode, isDigital)) {
        return 0;
    }

    p = (char *)ALIGN64((int)buff);
    s_pMpgMng = (MpgMng *)p;
    p += sizeof(MpgMng);
    s_pMpgMng->image = p;
    p += ALIGN64(g_MPG_MAX_WIDTH * g_MPG_MAX_HEIGHT * 8);
    s_pMpgMng->tag = p;
    p += ALIGN64(MPG_TAG_SIZE * 2);
    s_pMpgMng->viData = p;
    s_pMpgMng->viTag = (long *)(p + VIBUF_SIZE);
    s_pMpgMng->audioBuff = p + VIBUF_SIZE + VIBUF_TAG_SIZE;
    p += VIBUF_SIZE + VIBUF_TAG_SIZE + AUDIO_SIZE;
    if (isDigital) {
        s_pMpgMng->digitalBuff = p;
        p += DIGITAL_SIZE;
    }
    s_pMpgMng->mpegWork = p;
    p += ALIGN64(MPEG_WORK_SIZE(g_MPG_MAX_WIDTH, g_MPG_MAX_HEIGHT));
    s_pMpgMng->readBuf = (ReadBuf *)p;
    s_pMpgMng->videoStack = p + READBUF_AREA;
    s_pMpgMng->defStack = p + READBUF_AREA + VIDEO_STACK_SIZE;
    s_pMpgMng->ts = (TimeStamp *)(p + READBUF_AREA + VIDEO_STACK_SIZE + DEF_STACK_SIZE);
    s_pMpgMng->dbuff =
        (sceGsDBuff *)(p + READBUF_AREA + VIDEO_STACK_SIZE + DEF_STACK_SIZE + TS_SIZE);
    s_pMpgMng->drawPacket = (MpgDrawPacket *)(p + READBUF_AREA + VIDEO_STACK_SIZE + DEF_STACK_SIZE +
                                              TS_SIZE + DBUFF_SIZE);

    s_pMpgMng->defTh = -1;
    s_pMpgMng->videoTh = -1;
    s_pMpgMng->mode = mode;
    s_pMpgMng->fadeStart = 0;
    s_pMpgMng->fadeFrames = 0;
    s_pMpgMng->isFading = 0;
    s_pMpgMng->color.ul = color;
    s_pMpgMng->volume = volume > VOLUME_MAX ? VOLUME_MAX : volume;
    s_pMpgMng->dx = dx;
    s_pMpgMng->dy = dy;
    s_pMpgMng->prio = 1;
    s_pMpgMng->isDigital = isDigital;
    s_pMpgMng->hasAudio = 1;
    s_isInit = 1;

    sceGsResetPath();
    sceDmaReset(1);
    sceGsSyncV(0);
    sceGsResetGraph(0, 1, s_pMpgMng->mode, 0);
    clearGsMem(s_pMpgMng->tag, 0, 0, 0, g_MPG_DISP_WIDTH, g_MPG_DISP_HEIGHT);
    sceGsSetDefDBuff(s_pMpgMng->dbuff, 0, g_MPG_DISP_WIDTH, g_MPG_DISP_HEIGHT, 0, 0, 0);
    s_pMpgMng->dbuff->disp[1].dispfb.FBP =
        ((g_MPG_MAX_WIDTH + 63) & 0xffffffc0) * ((g_MPG_MAX_HEIGHT + 31) & 0xffffffe0) / 2048;
    s_pMpgMng->dbuff->disp[0].display.DX +=
        (unsigned short)(s_pMpgMng->dx * s_pMpgMng->dbuff->disp[0].display.MAGH);
    s_pMpgMng->dbuff->disp[0].display.DY += s_pMpgMng->dy;
    s_pMpgMng->dbuff->disp[1].display.DX +=
        (unsigned short)(s_pMpgMng->dx * s_pMpgMng->dbuff->disp[1].display.MAGH);
    s_pMpgMng->dbuff->disp[1].display.DY += s_pMpgMng->dy;
    s_pMpgMng->dbuff->draw0.frame1.FBP =
        ((g_MPG_MAX_WIDTH + 63) & 0xffffffc0) * ((g_MPG_MAX_HEIGHT + 31) & 0xffffffe0) / 2048;
    s_pMpgMng->dbuff->draw0.zbuf1.ZMSK = 1;
    s_pMpgMng->dbuff->draw1.zbuf1.ZMSK = 1;
    s_pMpgMng->drawPacket->giftag[0] = 0x1000000000008008;
    s_pMpgMng->drawPacket->giftag[1] = 14;
    s_pMpgMng->fadeColor[0][0] = 0;
    s_pMpgMng->fadeColor[0][1] = 0;
    s_pMpgMng->fadeColor[1][0] = 0;
    s_pMpgMng->fadeColor[1][1] = 0;
    FlushCache(0);
    return 1;
}

void mpg_QuitPss(void)
{
    s_isInit = 0;
}

static void _termAll(void) /* derived name */
{
    readBufDelete(s_pMpgMng->readBuf);
    voBufDelete(&s_pMpgMng->voBuf);
    TerminateThread(s_pMpgMng->videoTh);
    DeleteThread(s_pMpgMng->videoTh);
    TerminateThread(s_pMpgMng->defTh);
    DeleteThread(s_pMpgMng->defTh);
    DisableDmac(2);
    RemoveDmacHandler(2, s_pMpgMng->dmacId);
    DisableIntc(2);
    RemoveIntcHandler(2, s_pMpgMng->intcId);
    videoDecDelete(&s_pMpgMng->videoDec);
    mpg_audioDecDelete(&s_pMpgMng->audioDec);
    if (s_pMpgMng->isDigital) {
        mpg_audioDecDelete(&s_pMpgMng->digitalDec);
    }
}

static int _isAudioPreset(void) /* derived name */
{
    if (s_pMpgMng->hasAudio) {
        if (s_pMpgMng->isDigital) {
            return mpg_audioDecIsPreset(&s_pMpgMng->audioDec) &&
                   mpg_audioDecIsPreset(&s_pMpgMng->digitalDec);
        }
        return mpg_audioDecIsPreset(&s_pMpgMng->audioDec);
    }
    return 1;
}

static void _startAudio(void) /* derived name */
{
    if (s_pMpgMng->hasAudio) {
        mpg_audioDecStart(&s_pMpgMng->audioDec);
        if (s_pMpgMng->isDigital) {
            mpg_audioDecStart(&s_pMpgMng->digitalDec);
        }
    }
}

static void _resetAudio(void) /* derived name */
{
    if (s_pMpgMng->hasAudio) {
        mpg_audioDecReset(&s_pMpgMng->audioDec);
        if (s_pMpgMng->isDigital) {
            mpg_audioDecReset(&s_pMpgMng->digitalDec);
        }
    }
}

int mpg_PlayPss(int size, int (*read)(unsigned char *buff, int size), int (*isQuit)(void))
{
    unsigned char *putPtr;
    unsigned char *getPtr;
    int isStarted = 0;
    int isAborted = 0;
    int readLeft = size;
    int playLeft = size;
    int space;
    int len;
    int got;
    int used;
    VideoDec *vd;
    ReadBuf *rb;

    if (s_isInit && read) {
        _initAll();
        rb = s_pMpgMng->readBuf;
        vd = &s_pMpgMng->videoDec;
        while (playLeft > 4 && videoDecGetState(vd) != VD_STATE_END) {
            if (isQuit) {
                if (s_pMpgMng->fadeColor[0][0] && s_pMpgMng->fadeColor[1][0]) {
                    if (!s_pMpgMng->isFading & isQuit()) {
                        s_pMpgMng->isFading = 1;
                        s_pMpgMng->fadeStart = s_pMpgMng->videoDec.mpeg.frameCount;
                    }
                }
                if (s_pMpgMng->isFading &&
                    s_pMpgMng->fadeStart + s_pMpgMng->fadeFrames <
                        s_pMpgMng->videoDec.mpeg.frameCount &&
                    !isAborted) {
                    videoDecAbort(&s_pMpgMng->videoDec);
                    isAborted = 1;
                }
            }
            _updateFadeColor();

            space = readBufBeginPut(rb, &putPtr);
            if (readLeft > 0 && space >= READ_UNIT) {
                got = read(putPtr, READ_UNIT);
                if (got == 0) {
                    videoDecAbort(&s_pMpgMng->videoDec);
                    break;
                }
                readBufEndPut(rb, got);
                readLeft -= got;
            }
            mpg_SwitchThread();

            len = readBufBeginGet(rb, &getPtr);
            if (len > 0) {
                used = sceMpegDemuxPssRing(&vd->mpeg, getPtr, len, (int)rb->data, rb->size);
                readBufEndGet(rb, used);
                playLeft -= used;
            }
            mpg_audioDecSendToIOP(&s_pMpgMng->audioDec);
            if (s_pMpgMng->isDigital) {
                mpg_audioDecSendToIOP(&s_pMpgMng->digitalDec);
            }
            if (!isStarted && voBufIsFull(&s_pMpgMng->voBuf) && _isAudioPreset()) {
                startDisplay(1);
                _startAudio();
                isStarted = 1;
            }
        }
        while (!videoDecFlush(vd)) {
            mpg_SwitchThread();
        }
        while (!videoDecIsFlushed(vd) && videoDecGetState(vd) != VD_STATE_END) {
            mpg_SwitchThread();
        }
        endDisplay();
        _resetAudio();
        _termAll();
        return 1;
    }
    _termAll();
    return 0;
}

static void _waitGif(void) /* derived name */
{
    while ((*D2_CHCR & 0x100) || (*GIF_STAT & 0xc00)) {}
}

void mpg_ChangeDrawEnv(int frame)
{
    if (!(frame & 1)) {
        memcpy(&s_pMpgMng->drawPacket->draw, &s_pMpgMng->dbuff->draw0, sizeof(sceGsDrawEnv));
    } else {
        memcpy(&s_pMpgMng->drawPacket->draw, &s_pMpgMng->dbuff->draw1, sizeof(sceGsDrawEnv));
    }
    FlushCache(0);
    _waitGif();
    sceGsPutDrawEnv(s_pMpgMng->drawPacket);
    _waitGif();
}

void mpg_SwitchThread(void)
{
    RotateThreadReadyQueue(s_pMpgMng->prio);
}

static void _initAll(void)
{
    struct ThreadParam param;

    *D_CTRL |= 3;
    *D_STAT = 4;
    readBufCreate(s_pMpgMng->readBuf);
    sceMpegInit();
    videoDecCreate(&s_pMpgMng->videoDec, s_pMpgMng->mpegWork,
                   MPEG_WORK_SIZE(g_MPG_MAX_WIDTH, g_MPG_MAX_HEIGHT), s_pMpgMng->viData,
                   s_pMpgMng->viTag, VIBUF_SECTORS, s_pMpgMng->ts, TS_NUM);
    s_pMpgMng->audioDec.volume = s_pMpgMng->volume;
    mpg_audioDecCreate(&s_pMpgMng->audioDec, s_pMpgMng->audioBuff, AUDIO_SIZE, 0, AUDIO_IOP_SIZE,
                       0);
    if (s_pMpgMng->isDigital) {
        s_pMpgMng->digitalDec.volume = s_pMpgMng->volume;
        mpg_audioDecCreate(&s_pMpgMng->digitalDec, s_pMpgMng->digitalBuff, AUDIO_SIZE,
                           s_pMpgMng->digitalBuff + AUDIO_SIZE, AUDIO_SIZE, 1);
    }
    videoDecSetStream(&s_pMpgMng->videoDec, 0, 0, mpg_videoCallback, s_pMpgMng->readBuf);
    if (s_pMpgMng->hasAudio) {
        videoDecSetStream(&s_pMpgMng->videoDec, 2, 0, mpg_pcmCallback, s_pMpgMng->readBuf);
        videoDecSetStream(&s_pMpgMng->videoDec, 4, 0, mpg_dataCallback, s_pMpgMng->readBuf);
    }
    voBufCreate(&s_pMpgMng->voBuf, (char *)UNCACHED((int)s_pMpgMng->image), s_pMpgMng->tag, 2);

    param.entry = mpg_DefMain;
    param.stack = s_pMpgMng->defStack;
    param.stackSize = DEF_STACK_SIZE;
    param.initPriority = s_pMpgMng->prio;
    param.gpReg = &_gp;
    param.option = 0;
    s_pMpgMng->defTh = CreateThread(&param);
    StartThread(s_pMpgMng->defTh, 0);

    param.entry = videoDecMain;
    param.stack = s_pMpgMng->videoStack;
    param.stackSize = VIDEO_STACK_SIZE;
    param.initPriority = s_pMpgMng->prio;
    param.gpReg = &_gp;
    param.option = 0;
    s_pMpgMng->videoTh = CreateThread(&param);
    StartThread(s_pMpgMng->videoTh, &s_pMpgMng->videoDec);

    s_pMpgMng->intcId = AddIntcHandler(2, vblankHandler, 0);
    EnableIntc(2);
    s_pMpgMng->dmacId = AddDmacHandler(2, handler_endimage, 0);
    EnableDmac(2);
}
