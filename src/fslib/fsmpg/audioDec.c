/*
 * audioDec.c: the audio stream: the ring the demuxer fills here and its way to the SPU2's ring.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "audioDec.h"

#include "sce/eekernel.h"
#include "sce/libsdr.h"
#include "sce/sifrpc.h"
#include "sce/string.h"

#define SD_ADDR(x) ((x) & 0x00ffffff)

#define UNIT_SIZE 1024 /* derived name */
#define ZERO_SIZE 2048 /* derived name */

static int _sendToIOP2area(char *pd0, int d0, char *pd1, int d1, char *ps0, int s0, char *ps1,
                           int s1);
static int _sendToIOP2areaAC3(AudioDec *ad, char *pd0, int d0, char *pd1, int d1, char *ps0, int s0,
                              char *ps1, int s1);

static void _sendToIOP(char *dst, char *src, int size) /* derived name */
{
    sceSifDmaData dma;
    int id;

    if (size > 0) {
        dma.src = (unsigned int)src;
        dma.dest = (unsigned int)dst;
        dma.size = size;
        dma.u.attr = 0;
        FlushCache(0);
        id = sceSifSetDma(&dma, 1);
        while (sceSifDmaStat(id) >= 0) {}
    }
}

int mpg_audioDecCreate(AudioDec *ad, char *data, int size, char *data1, int iopBuffSize, int isAC3)
{
    ad->state = AU_STATE_INIT;
    ad->type = isAC3 ? AU_TYPE_AC3 : AU_TYPE_PCM;
    ad->core = !isAC3;
    ad->hdrCount = 0;
    ad->data = data;
    ad->put = 0;
    ad->count = 0;
    ad->size = size;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->data1 = data1;
    ad->data1Count = 0;
    ad->iopBuffSize = iopBuffSize;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
    ad->iopBuff = sceSifAllocSysMemory(0, iopBuffSize, 0);
    if (!ad->iopBuff) {
        return 0;
    }
    ad->iopZero = sceSifAllocSysMemory(0, ZERO_SIZE, 0);
    if (!ad->iopZero) {
        return 0;
    }
    memset(data, 0, ZERO_SIZE);
    _sendToIOP((char *)ad->iopZero, data, ZERO_SIZE);
    if (ad->type == AU_TYPE_PCM) {
        sceSdRemote(1, rSdVoiceTrans, ad->core, SD_TRANS_MODE_WRITE, ad->iopZero, 0x4800,
                    ZERO_SIZE);
    } else {
        sceSdRemote(1, rSdVoiceTrans, ad->core, SD_TRANS_MODE_WRITE, ad->iopZero, 0x4000,
                    ZERO_SIZE);
    }
    sceSdRemote(1, rSdVoiceTransStatus, ad->core, 0);
    mpg_audioDecChangeVolume(ad->volume);
    if (isAC3) {
        sceSdRemote(1, rSdSetParam, SD_P_BVOLL, 0);
        sceSdRemote(1, rSdSetParam, SD_P_BVOLR, 0);
        sceSdRemote(1, rSdSetCoreAttr, SD_C_SPDIF_MODE,
                    SD_SPDIF_MEDIA_DVD | SD_SPDIF_COPY_PROHIBIT | SD_SPDIF_OUT_BITSTREAM);
    }
    return 1;
}

int mpg_audioDecDelete(AudioDec *ad)
{
    sceSifFreeIopHeap(ad->iopBuff);
    sceSifFreeIopHeap(ad->iopZero);
    mpg_audioDecChangeVolume(0);
    if (ad->type == AU_TYPE_AC3) {
        sceSdRemote(1, rSdSetCoreAttr, SD_C_SPDIF_MODE, SD_SPDIF_MEDIA_DVD);
    }
    while (sceSdRemote(1, rSdVoiceTransStatus, ad->core, 0) == 0) {}
    return 1;
}

void mpg_audioDecStart(AudioDec *ad)
{
    if (ad->type == AU_TYPE_PCM) {
        sceSdRemote(1, rSdSetParam, SD_P_BVOLL | SD_CORE_1, 0x7fff);
        sceSdRemote(1, rSdSetParam, SD_P_BVOLR | SD_CORE_1, 0x7fff);
    }
    sceSdRemote(1, rSdBlockTrans, ad->core, SD_BLOCK_LOOP | SD_TRANS_MODE_WRITE_FROM, ad->iopBuff,
                ad->iopBuffSize / UNIT_SIZE * UNIT_SIZE, ad->iopBuff + ad->iopPausePos);
    ad->state = AU_STATE_PLAY;
}

void mpg_audioDecReset(AudioDec *ad)
{
    ad->state = AU_STATE_PAUSE;
    sceSdRemote(1, rSdSetParam, SD_P_BVOLL | SD_CORE_1, 0);
    sceSdRemote(1, rSdSetParam, SD_P_BVOLR | SD_CORE_1, 0);
    ad->iopPausePos =
        SD_ADDR(sceSdRemote(1, rSdBlockTrans, ad->core, SD_TRANS_MODE_STOP, 0, 0)) - ad->iopBuff;
    if (ad->type == AU_TYPE_PCM) {
        sceSdRemote(1, rSdVoiceTrans, ad->core, SD_TRANS_MODE_WRITE, ad->iopZero, 0x4800,
                    ZERO_SIZE);
    } else {
        sceSdRemote(1, rSdVoiceTrans, ad->core, SD_TRANS_MODE_WRITE, ad->iopZero, 0x4000,
                    ZERO_SIZE);
    }
    ad->state = AU_STATE_INIT;
    ad->type = AU_TYPE_PCM;
    ad->hdrCount = 0;
    ad->put = 0;
    ad->count = 0;
    ad->totalBytes = 0;
    ad->totalBytesSent = 0;
    ad->iopLastPos = 0;
    ad->iopPausePos = 0;
}

void mpg_audioDecBeginPut(AudioDec *ad, char **ptr0, int *len0, char **ptr1, int *len1)
{
    int space;

    if (ad->state == AU_STATE_INIT) {
        if (ad->type == AU_TYPE_PCM) {
            *ptr0 = (char *)&ad->hdr + ad->hdrCount;
            *len0 = AU_HDR_SIZE - ad->hdrCount;
            *ptr1 = ad->data;
            *len1 = ad->size;
        } else {
            *ptr0 = (char *)&ad->hdr + ad->hdrCount;
            *len0 = AU_HDR_SIZE_AC3 - ad->hdrCount;
            *ptr1 = ad->data;
            *len1 = ad->size;
        }
        return;
    }
    space = ad->size - ad->count;
    if (ad->size - ad->put >= space) {
        *ptr0 = ad->data + ad->put;
        *len0 = space;
        *ptr1 = 0;
        *len1 = 0;
    } else {
        *ptr0 = ad->data + ad->put;
        *len0 = ad->size - ad->put;
        *ptr1 = ad->data;
        *len1 = space - (ad->size - ad->put);
    }
}

void mpg_audioDecEndPut(AudioDec *ad, int size)
{
    int len;
    unsigned int room;

    if (ad->state == AU_STATE_INIT) {
        if (ad->type == AU_TYPE_PCM) {
            room = AU_HDR_SIZE - ad->hdrCount;
            len = size < room ? size : room;
            ad->hdrCount += len;
            if (ad->hdrCount >= AU_HDR_SIZE) {
                ad->state = AU_STATE_PRESET;
            }
            size -= len;
        } else {
            room = AU_HDR_SIZE_AC3 - ad->hdrCount;
            len = size < room ? size : room;
            ad->hdrCount += len;
            if (ad->hdrCount >= AU_HDR_SIZE_AC3) {
                ad->state = AU_STATE_PRESET;
            }
            size -= len;
        }
    }
    ad->put = (ad->put + size) % ad->size;
    ad->count += size;
    ad->totalBytes += size;
}

int mpg_audioDecIsPreset(AudioDec *ad)
{
    return ad->totalBytesSent >= ad->iopBuffSize;
}

int mpg_audioDecSendToIOP(AudioDec *ad)
{
    char *pd0;
    char *pd1;
    char *ps0;
    char *ps1;
    int d0;
    int d1;
    int s0;
    int s1;
    int count;
    int pos;
    int space;
    int last;
    int sent = 0;

    switch (ad->state) {
    case AU_STATE_INIT:
        return 0;
    case AU_STATE_PRESET:
        pd0 = (char *)ad->iopBuff + ad->totalBytesSent % ad->iopBuffSize;
        d0 = ad->iopBuffSize - ad->totalBytesSent;
        pd1 = 0;
        d1 = 0;
        break;
    case AU_STATE_PLAY:
        pos = SD_ADDR(sceSdRemote(1, rSdBlockTransStatus, ad->core)) - ad->iopBuff;
        last = ad->iopLastPos;
        space = (pos + ad->iopBuffSize - last - UNIT_SIZE) % ad->iopBuffSize;
        space &= ~(UNIT_SIZE - 1);
        if (ad->iopBuffSize - last >= space) {
            pd0 = (char *)ad->iopBuff + last;
            d0 = space;
            pd1 = 0;
            d1 = 0;
        } else {
            pd0 = (char *)ad->iopBuff + last;
            d0 = ad->iopBuffSize - last;
            pd1 = (char *)ad->iopBuff;
            d1 = space - d0;
        }
        break;
    case AU_STATE_PAUSE:
        return 0;
    }

    ps0 = ad->data + (ad->put - ad->count + ad->size) % ad->size;
    count = ad->count & ~(UNIT_SIZE - 1);
    s0 = ad->data + ad->size - ps0;
    s0 = s0 < count ? s0 : count;
    ps1 = ad->data;
    s1 = count - s0;

    if (ad->type == AU_TYPE_PCM) {
        if (d0 + d1 >= UNIT_SIZE && s0 + s1 >= UNIT_SIZE) {
            sent = _sendToIOP2area(pd0, d0, pd1, d1, ps0, s0, ps1, s1);
        }
    } else {
        if (d0 + d1 >= UNIT_SIZE && (s0 + s1) * 2 >= UNIT_SIZE) {
            sent = _sendToIOP2areaAC3(ad, pd0, d0, pd1, d1, ps0, s0, ps1, s1);
        }
    }

    ad->count -= sent;
    if (ad->type == AU_TYPE_AC3) {
        sent *= 2;
    }
    ad->totalBytesSent += sent;
    ad->iopLastPos = (ad->iopLastPos + sent) % ad->iopBuffSize;
    return sent;
}

void mpg_audioDecChangeVolume(int volume)
{
    int core;

    for (core = 0; core < 2; core++) {
        sceSdRemote(1, rSdSetParam, core | SD_P_MVOLL, (unsigned int)volume);
        sceSdRemote(1, rSdSetParam, core | SD_P_MVOLR, (unsigned int)volume);
    }
}

static int _sendToIOP2area(char *pd0, int d0, char *pd1, int d1, char *ps0, int s0, char *ps1,
                           int s1)
{
    int diff;

    if (d0 + d1 < s0 + s1) {
        diff = s0 + s1 - (d0 + d1);
        if (diff >= s1) {
            s0 -= diff - s1;
            s1 = 0;
        } else {
            s1 -= diff;
        }
    }
    if (s0 >= d0) {
        _sendToIOP(pd0, ps0, d0);
        _sendToIOP(pd1, ps0 + d0, s0 - d0);
        _sendToIOP(pd1 + s0 - d0, ps1, s1);
    } else if (s1 >= d0 - s0) {
        _sendToIOP(pd0, ps0, s0);
        _sendToIOP(pd0 + s0, ps1, d0 - s0);
        _sendToIOP(pd1, ps1 + d0 - s0, s1 - (d0 - s0));
    } else {
        _sendToIOP(pd0, ps0, s0);
        _sendToIOP(pd0 + s0, ps1, s1);
    }
    return s0 + s1;
}

static int _sendToIOP2areaAC3(AudioDec *ad, char *pd0, int d0, char *pd1, int d1, char *ps0, int s0,
                              char *ps1, int s1)
{
    int diff;
    int i;
    int n;

    s0 = s0 * 2 / UNIT_SIZE;
    s0 *= UNIT_SIZE / 2;
    s1 = s1 * 2 / UNIT_SIZE;
    s1 *= UNIT_SIZE / 2;
    if (d0 + d1 < (s0 + s1) * 2) {
        diff = (s0 + s1) * 2 - (d0 + d1);
        if (diff >= s1 * 2) {
            s0 -= (diff - s1 * 2) / 2;
            s1 = 0;
        } else {
            s1 -= diff / 2;
        }
    }
    /* a digital stream is padded before it is sent: 512 bytes of it, then 512 of silence */
    ad->data1Count = 0;
    if (s0 * 2 >= d0) {
        n = d0 / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps0 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        n = (s0 * 2 - d0) / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps0 + d0 / 2 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        n = s1 * 2 / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps1 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        _sendToIOP(pd0, ad->data1, d0);
        _sendToIOP(pd1, ad->data1 + d0, s0 * 2 - d0);
        _sendToIOP(pd1 + s0 * 2 - d0, ad->data1 + s0 * 2, s1 * 2);
    } else if (s1 * 2 >= d0 - s0 * 2) {
        n = s0 * 2 / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps0 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        n = (d0 - s0 * 2) / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps1 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        n = (s1 * 2 - (d0 - s0 * 2)) / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps1 + (d0 / 2 - s0) + i * (UNIT_SIZE / 2),
                   UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        _sendToIOP(pd0, ad->data1, s0 * 2);
        _sendToIOP(pd0 + s0 * 2, ad->data1 + s0 * 2, d0 - s0 * 2);
        _sendToIOP(pd1, ad->data1 + d0, s1 * 2 - (d0 - s0 * 2));
    } else {
        n = s0 * 2 / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps0 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        n = s1 * 2 / UNIT_SIZE;
        for (i = 0; i < n; i++) {
            memcpy(ad->data1 + ad->data1Count, ps1 + i * (UNIT_SIZE / 2), UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
            memset(ad->data1 + ad->data1Count, 0, UNIT_SIZE / 2);
            ad->data1Count += UNIT_SIZE / 2;
        }
        _sendToIOP(pd0, ad->data1, s0 * 2);
        _sendToIOP(pd0 + s0 * 2, ad->data1 + s0 * 2, s1 * 2);
    }
    return s0 + s1;
}
