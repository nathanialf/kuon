/*
 * sce/libmpeg.h
 *
 * The library's declarations, under the public name of the header for them
 * (libmpeg.h).  Nothing here is copied from an SDK header.
 */
#ifndef SCE_LIBMPEG_LIBMPEG_H
#define SCE_LIBMPEG_LIBMPEG_H

/* the decoder handle sceMpegCreate registers: the picture size and count,
 * the two fields' time stamps and flags, and its internal record */
typedef struct { /* field names derived */
    int width, height, frameCount, pad0C;
    long long pts, dts;       /* 0x10, 0x18 */
    long long flags;          /* 0x20 */
    long long pts2nd, dts2nd; /* 0x28, 0x30 */
    long long flags2nd;       /* 0x38 */
    struct MpegSys *sys;      /* 0x40 */
} sceMpeg;

/* the kinds of stream sceMpegAddStrCallback takes, the first five */
typedef enum {
    sceMpegStrM2V,
    sceMpegStrIPU,
    sceMpegStrPCM,
    sceMpegStrADPCM,
    sceMpegStrDATA
} sceMpegStrType;

/* the kinds of callback the decoder makes; a demuxed stream packet is the last */
typedef enum {
    sceMpegCbError,
    sceMpegCbNodata,
    sceMpegCbStopDMA,
    sceMpegCbRestartDMA,
    sceMpegCbBackground,
    sceMpegCbTimeStamp,
    sceMpegCbStr
} sceMpegCbType;

/* what each is handed: an error's text, */
typedef struct { /* field names derived */
    sceMpegCbType type;
    char *errMessage; /* 0x04 */
} sceMpegCbDataError;

/* the time stamps a picture is to have, */
typedef struct {
    sceMpegCbType type;
    long long pts; /* 0x08 */
    long long dts; /* 0x10 */
} sceMpegCbDataTimeStamp;

/* and one packet of the program stream, in the ring it was read to */
typedef struct { /* field names derived */
    sceMpegCbType type;
    unsigned char *header; /* 0x04 */
    unsigned char *data;   /* 0x08 */
    unsigned int len;      /* 0x0C the data's */
    long long pts;         /* 0x10 */
    long long dts;         /* 0x18 */
} sceMpegCbDataStr;

typedef union { /* field names derived */
    sceMpegCbType type;
    sceMpegCbDataError error;
    sceMpegCbDataTimeStamp ts;
    sceMpegCbDataStr str;
} sceMpegCbData;

/* a callback sceMpegAddCallback registers: called with the handle, the
 * callback's data record (its first word the type) and the registered data */
typedef int (*sceMpegCallback)(sceMpeg *mp, void *cbdata, void *anyData);
sceMpegCallback sceMpegAddCallback(sceMpeg *mp, int type, sceMpegCallback func, void *data);
int sceMpegAddStrCallback(sceMpeg *mp, int type, int ch, sceMpegCallback func, void *data);
int sceMpegClearRefBuff(sceMpeg *mp);
int sceMpegCreate(sceMpeg *mp, void *buf, int size);
int sceMpegDelete(sceMpeg *m);
int sceMpegDemuxPss(sceMpeg *mp, void *buf, int size);
int sceMpegDemuxPssRing(sceMpeg *mp, void *buf, int size, int ring, int ringSize);
int sceMpegGetPicture(sceMpeg *mp, unsigned int buf, int size);
int sceMpegInit(void);
int sceMpegIsEnd(sceMpeg *mp);
int sceMpegIsRefBuffEmpty(sceMpeg *mp);
int sceMpegReset(sceMpeg *mp);

#endif /* SCE_LIBMPEG_LIBMPEG_H */
