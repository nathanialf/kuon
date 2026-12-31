/*
 * src/fslib/fsmpg/readBuf.h
 *
 * The ring the stream file is read into and the demuxer drains.  The type,
 * field and macro names are derived.
 */

#ifndef READBUF_H
#define READBUF_H

#define READBUF_SIZE 0x70000

typedef struct ReadBuf {
    unsigned char data[READBUF_SIZE];
    int put;   /* 0x70000, where the next read lands */
    int count; /* 0x70004, the bytes read and not yet demuxed */
    int size;  /* 0x70008 */
} ReadBuf;

void readBufCreate(ReadBuf *f);
void readBufDelete(ReadBuf *f);
int readBufBeginPut(ReadBuf *f, unsigned char **ptr);
int readBufEndPut(ReadBuf *f, int size);
int readBufBeginGet(ReadBuf *f, unsigned char **ptr);
int readBufEndGet(ReadBuf *f, int size);

#endif /* READBUF_H */
