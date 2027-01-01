/*
 * src/fslib/fsmpg/videoDec.h
 *
 * The video decoder: libmpeg's record, the video-in ring that feeds it and
 * its state.  The type, field and enumerator names are derived.
 */

#ifndef VIDEODEC_H
#define VIDEODEC_H

#include "sce/libmpeg.h"
#include "viBuf.h"

enum { VD_STATE_NORMAL, VD_STATE_ABORT, VD_STATE_FLUSH, VD_STATE_END };

typedef struct VideoDec {
    sceMpeg mpeg; /* 0x00 */
    ViBuf vibuf;  /* 0x48 */
    int state;    /* 0xA8 */
} VideoDec;

int videoDecCreate(VideoDec *vd, void *mpegWork, int mpegWorkSize, char *data, long *tag, int n,
                   TimeStamp *ts, int tsN);
int videoDecSetStream(VideoDec *vd, int strType, int ch, sceMpegCallback handler, void *data);
void videoDecBeginPut(VideoDec *vd, char **ptr0, int *len0, char **ptr1, int *len1);
void videoDecEndPut(VideoDec *vd, int size);
int videoDecDelete(VideoDec *vd);
void videoDecAbort(VideoDec *vd);
int videoDecGetState(VideoDec *vd);
int videoDecPutTs(VideoDec *vd, long pts, long dts, char *start, int len);
int videoDecFlush(VideoDec *vd);
int videoDecIsFlushed(VideoDec *vd);
void videoDecMain(void *vd);

#endif /* VIDEODEC_H */
