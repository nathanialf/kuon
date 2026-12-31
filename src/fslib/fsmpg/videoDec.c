/*
 * videoDec.c: the video decoder: libmpeg's handle fed from the video-in ring, a picture at a time.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "videoDec.h"

#include "copy2area.h"
#include "disp.h"
#include "mpg.h"
#include "voBuf.h"

static int decBs0(VideoDec *vd);
static int mpegError(sceMpeg *mp, void *cbdata, void *anydata);
static int mpegNodata(sceMpeg *mp, void *cbdata, void *anydata);
static int mpegStopDMA(sceMpeg *mp, void *cbdata, void *anydata);
static int mpegRestartDMA(sceMpeg *mp, void *cbdata, void *anydata);
static int mpegTS(sceMpeg *mp, void *cbdata, void *anydata);

int videoDecCreate(VideoDec *vd, void *mpegWork, int mpegWorkSize, char *data, long *tag, int n,
                   TimeStamp *ts, int tsN)
{
    sceMpegCreate(&vd->mpeg, mpegWork, mpegWorkSize);
    sceMpegAddCallback(&vd->mpeg, 0, mpegError, 0);
    sceMpegAddCallback(&vd->mpeg, 1, mpegNodata, 0);
    sceMpegAddCallback(&vd->mpeg, 2, mpegStopDMA, 0);
    sceMpegAddCallback(&vd->mpeg, 3, mpegRestartDMA, 0);
    sceMpegAddCallback(&vd->mpeg, 5, mpegTS, 0);
    vd->state = VD_STATE_NORMAL;
    viBufCreate(&vd->vibuf, data, tag, n, ts, tsN);
    return 1;
}

int videoDecSetStream(VideoDec *vd, int strType, int ch, sceMpegCallback handler, void *data)
{
    sceMpegAddStrCallback(&vd->mpeg, (unsigned char)strType, ch, handler, data);
    return 1;
}

void videoDecBeginPut(VideoDec *vd, char **ptr0, int *len0, char **ptr1, int *len1)
{
    viBufBeginPut(&vd->vibuf, ptr0, len0, ptr1, len1);
}

void videoDecEndPut(VideoDec *vd, int size)
{
    viBufEndPut(&vd->vibuf, size);
}

int videoDecDelete(VideoDec *vd)
{
    viBufDelete(&vd->vibuf);
    sceMpegDelete(&vd->mpeg);
    return 1;
}

void videoDecAbort(VideoDec *vd)
{
    vd->state = VD_STATE_ABORT;
}

int videoDecGetState(VideoDec *vd)
{
    return vd->state;
}

int videoDecPutTs(VideoDec *vd, long pts, long dts, char *start, int len)
{
    TimeStamp ts;

    ts.pts = pts;
    ts.dts = dts;
    ts.pos = start - vd->vibuf.data;
    ts.len = len;
    return viBufPutTs(&mpg_GetVideoDec()->vibuf, &ts);
}

int videoDecFlush(VideoDec *vd)
{
    char *ptr0;
    char *ptr1;
    unsigned char seqEnd[4] = {0x00, 0x00, 0x01, 0xb7};
    int len0;
    int len1;
    int len;

    videoDecBeginPut(vd, &ptr0, &len0, &ptr1, &len1);
    if (len0 + len1 < 4) {
        return 0;
    }
    len = copy2area((char *)UNCACHED((int)ptr0), len0, (char *)UNCACHED((int)ptr1), len1,
                    (char *)seqEnd, 4, 0, 0);
    videoDecEndPut(mpg_GetVideoDec(), len);
    viBufFlush(&vd->vibuf);
    if (vd->state == VD_STATE_NORMAL) {
        vd->state = VD_STATE_FLUSH;
    }
    return 1;
}

int videoDecIsFlushed(VideoDec *vd)
{
    int ret = 0;

    if (!viBufCount(&vd->vibuf)) {
        if (sceMpegIsRefBuffEmpty(&vd->mpeg)) {
            ret = 1;
        }
    }
    return ret;
}

void videoDecMain(void *arg)
{
    VideoDec *vd = arg;

    viBufReset(&vd->vibuf);
    voBufReset(mpg_GetVoBuff());
    decBs0(vd);
    while (mpg_GetVoBuff()->count) {}
    vd->state = VD_STATE_END;
}

/* decode the stream picture by picture into the video-out ring */
static int decBs0(VideoDec *vd)
{
    int ret = 1;
    char *data;
    VoBuf *vo;
    int i;
    int width;
    int height;

    while (!sceMpegIsEnd(&vd->mpeg)) {
        if (videoDecGetState(vd) == VD_STATE_ABORT) {
            ret = -1;
            break;
        }
        while (!(data = voBufGetData(mpg_GetVoBuff()))) {
            mpg_SwitchThread();
        }
        sceMpegGetPicture(&vd->mpeg, (unsigned int)data,
                          g_MPG_MAX_WIDTH / 16 * g_MPG_MAX_HEIGHT / 16);
        if (vd->mpeg.frameCount == 0) {
            width = vd->mpeg.width;
            height = vd->mpeg.height;
            vo = mpg_GetVoBuff();
            for (i = 0; i < vo->size; i++) {
                setImageTag(mpg_GetVoBuff()->tag + i * MPG_TAG_SIZE + MPG_TAG_HEAD,
                            vo->data + i * MPG_IMAGE_SIZE, 0, width, height,
                            mpg_GetFadeColorPtr(i, 0));
                setImageTag(
                    mpg_GetVoBuff()->tag + i * MPG_TAG_SIZE + MPG_PACKET_WORDS * 4 + MPG_TAG_HEAD,
                    vo->data + i * MPG_IMAGE_SIZE, 1, width, height, mpg_GetFadeColorPtr(i, 1));
            }
        }
        voBufIncCount(mpg_GetVoBuff());
        mpg_CallRegisteredFunc(g_mpg_vblankCount >> 1);
        mpg_SwitchThread();
    }
    sceMpegReset(&vd->mpeg);
    return ret;
}

static int mpegError(sceMpeg *mp, void *cbdata, void *anydata)
{
    return 1;
}

static int mpegNodata(sceMpeg *mp, void *cbdata, void *anydata)
{
    VideoDec *vd = mpg_GetVideoDec();

    mpg_SwitchThread();
    viBufAddDMA(&vd->vibuf);
    return 1;
}

static int mpegStopDMA(sceMpeg *mp, void *cbdata, void *anydata)
{
    viBufStopDMA(&mpg_GetVideoDec()->vibuf);
    return 1;
}

static int mpegRestartDMA(sceMpeg *mp, void *cbdata, void *anydata)
{
    viBufRestartDMA(&mpg_GetVideoDec()->vibuf);
    return 1;
}

/* libmpeg's time stamp callback record */
typedef struct CbTimeStamp {
    int type;
    long pts; /* 0x08 */
    long dts; /* 0x10 */
} CbTimeStamp;

static int mpegTS(sceMpeg *mp, void *cbdata, void *anydata)
{
    CbTimeStamp *cbts = cbdata;
    TimeStamp ts;

    viBufGetTs(&mpg_GetVideoDec()->vibuf, &ts);
    cbts->pts = ts.pts;
    cbts->dts = ts.dts;
    return 1;
}
