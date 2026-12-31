/*
 * readBuf.c: the ring the program stream is read into and demuxed from.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros) is derived.
 */
#include "readBuf.h"

void readBufCreate(ReadBuf *f)
{
    f->put = f->count = 0;
    f->size = READBUF_SIZE;
}

void readBufDelete(ReadBuf *f) {}

int readBufBeginPut(ReadBuf *f, unsigned char **ptr)
{
    int space = f->size - f->count;

    if (space) {
        *ptr = f->data + f->put;
    }
    return space;
}

int readBufEndPut(ReadBuf *f, int size)
{
    int size_ok = f->size - f->count < size ? f->size - f->count : size;

    f->put = (f->put + size_ok) % f->size;
    f->count += size_ok;
    return size_ok;
}

int readBufBeginGet(ReadBuf *f, unsigned char **ptr)
{
    if (f->count) {
        *ptr = f->data + (f->put - f->count + f->size) % f->size;
    }
    return f->count;
}

int readBufEndGet(ReadBuf *f, int size)
{
    int size_ok = f->count < size ? f->count : size;

    f->count -= size_ok;
    return size_ok;
}
