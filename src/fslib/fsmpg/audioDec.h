/*
 * src/fslib/fsmpg/audioDec.h
 *
 * The audio stream: collected from the demuxer into a ring here, sent on to
 * a ring the SPU2 plays from on the IOP.  The type, field and enumerator
 * names are derived.
 */

#ifndef AUDIODEC_H
#define AUDIODEC_H

/* the kind of stream */
enum { AU_TYPE_PCM, AU_TYPE_AC3 };

enum { AU_STATE_INIT, AU_STATE_PRESET, AU_STATE_PLAY, AU_STATE_PAUSE };

/* the headers a stream starts with */
#define AU_HDR_SIZE 40     /* derived name */
#define AU_HDR_SIZE_AC3 44 /* derived name */

typedef struct AudioDec {
    int state;                 /* 0x00 */
    int type;                  /* 0x04 */
    int core;                  /* 0x08 */
    char hdr[AU_HDR_SIZE_AC3]; /* 0x0C */
    unsigned int hdrCount;     /* 0x38 */
    char *data;                /* 0x3C, the ring here */
    int put;                   /* 0x40 */
    int count;                 /* 0x44 */
    int size;                  /* 0x48 */
    int totalBytes;            /* 0x4C */
    char *data1;               /* 0x50, where a digital stream is padded */
    int data1Count;            /* 0x54 */
    int iopBuff;               /* 0x58, the ring on the IOP */
    int iopBuffSize;           /* 0x5C */
    int iopLastPos;            /* 0x60 */
    int iopPausePos;           /* 0x64 */
    int totalBytesSent;        /* 0x68 */
    int iopZero;               /* 0x6C, 2048 bytes of silence */
    int volume;                /* 0x70 */
} AudioDec;

int mpg_audioDecCreate(AudioDec *ad, char *data, int size, char *data1, int iopBuffSize, int isAC3);
int mpg_audioDecDelete(AudioDec *ad);
void mpg_audioDecStart(AudioDec *ad);
void mpg_audioDecReset(AudioDec *ad);
void mpg_audioDecBeginPut(AudioDec *ad, char **ptr0, int *len0, char **ptr1, int *len1);
void mpg_audioDecEndPut(AudioDec *ad, int size);
int mpg_audioDecIsPreset(AudioDec *ad);
int mpg_audioDecSendToIOP(AudioDec *ad);
void mpg_audioDecChangeVolume(int volume);

#endif /* AUDIODEC_H */
