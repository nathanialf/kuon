/*
 * mpgCallback.c: the demultiplexer's callbacks: a stream's bytes go into its decoder's ring.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "mpg.h"

#include "sce/libmpeg.h"
#include "copy2area.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int mpg_videoCallback(sceMpeg *mp, void *cbdata, void *anydata)
{
    sceMpegCbDataStr *cb = cbdata;
    ReadBuf *rb = anydata;
    int first;
    int rest;
    char *area0;
    char *area1;
    int n;
    unsigned char *data;
    char *ptr0;
    char *ptr1;
    int len0;
    int len1;

    data = cb->data;
    first = MIN(rb->data + rb->size - data, cb->len);
    rest = cb->len - first;
    videoDecBeginPut(mpg_GetVideoDec(), &ptr0, &len0, &ptr1, &len1);
    area0 = (char *)UNCACHED((int)ptr0);
    area1 = (char *)UNCACHED((int)ptr1);
    n = copy2area(area0, len0, area1, len1, (char *)data, first, (char *)rb->data, rest);
    if (n > 0) {
        videoDecPutTs(mpg_GetVideoDec(), cb->pts, cb->dts, ptr0, n);
    }
    videoDecEndPut(mpg_GetVideoDec(), n);
    return n > 0;
}

int mpg_pcmCallback(sceMpeg *mp, void *cbdata, void *anydata)
{
    sceMpegCbDataStr *cb = cbdata;
    ReadBuf *rb = anydata;
    unsigned char *data;
    int len;
    int first;
    int rest;
    char *ptr0;
    char *ptr1;
    int len0;
    int len1;
    int n;

    data = cb->data + 4;
    if (data >= rb->data + rb->size) {
        data -= rb->size;
    }
    len = cb->len - 4;
    first = MIN(rb->data + rb->size - data, len);
    rest = len - first;
    mpg_audioDecBeginPut(mpg_GetAudioDec(), &ptr0, &len0, &ptr1, &len1);
    n = copy2area(ptr0, len0, ptr1, len1, (char *)data, first, (char *)rb->data, rest);
    mpg_audioDecEndPut(mpg_GetAudioDec(), n);
    return n > 0;
}

int mpg_dataCallback(sceMpeg *mp, void *cbdata, void *anydata)
{
    sceMpegCbDataStr *cb = cbdata;
    ReadBuf *rb = anydata;
    AudioDec *ad;
    unsigned char *data;
    int len;
    int first;
    int rest;
    char *ptr0;
    char *ptr1;
    int len0;
    int len1;
    int n;

    data = cb->data + 4;
    if (data >= rb->data + rb->size) {
        data -= rb->size;
    }
    len = cb->len - 4;
    first = MIN(rb->data + rb->size - data, len);
    rest = len - first;
    ad = mpg_GetDigitalAudioDec();
    if (ad) {
        mpg_audioDecBeginPut(ad, &ptr0, &len0, &ptr1, &len1);
        n = copy2area(ptr0, len0, ptr1, len1, (char *)data, first, (char *)rb->data, rest);
        mpg_audioDecEndPut(ad, n);
    }
    if (ad) {
        return n > 0;
    }
    return 1;
}
