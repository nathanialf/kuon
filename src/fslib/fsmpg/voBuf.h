/*
 * src/fslib/fsmpg/voBuf.h
 *
 * The video-out ring: the decoded pictures and, for each, the DMA packets
 * that send it to the GS.  The type, field and macro names are derived.
 */

#ifndef VOBUF_H
#define VOBUF_H

/* one field's transfer packet for the largest picture, in words: six
   quadwords a macroblock and the 110 around them, in whole cache lines */
#define MPG_PACKET_WORDS (((g_MPG_MAX_WIDTH / 16 * g_MPG_MAX_HEIGHT / 16 * 6 + 110) * 4 + 63) & ~63)

/* the picture's display state, in a cache line of its own */
#define MPG_TAG_HEAD 64

#define VO_STATE_EMPTY 0
#define VO_STATE_READY 2 /* decoded and to be shown */

/* one picture's tag block: the state and a packet for each field */
#define MPG_TAG_SIZE (MPG_PACKET_WORDS * 2 * 4 + MPG_TAG_HEAD)

/* one decoded picture, 32 bits a pixel */
#define MPG_IMAGE_SIZE (g_MPG_MAX_WIDTH * g_MPG_MAX_HEIGHT * 4)

typedef struct VoBuf {
    char *data; /* 0x00, the pictures */
    char *tag;  /* 0x04, their tag blocks */
    /* volatile: the decoder thread and handler_endimage, an interrupt handler, share both */
    volatile int write; /* 0x08, the slot the decoder fills next */
    /* volatile: handler_endimage takes one off when a picture is sent */
    volatile int count; /* 0x0C, the slots decoded and not yet shown */
    int size;           /* 0x10 */
} VoBuf;

extern int g_MPG_MAX_WIDTH;
extern int g_MPG_MAX_HEIGHT;

void voBufCreate(VoBuf *f, char *data, char *tag, int size);
void voBufDelete(VoBuf *f);
void voBufReset(VoBuf *f);
int voBufIsFull(VoBuf *f);
void voBufIncCount(VoBuf *f);
char *voBufGetData(VoBuf *f);
int *voBufGetTag(VoBuf *f);
void voBufDecCount(VoBuf *f);

#endif /* VOBUF_H */
