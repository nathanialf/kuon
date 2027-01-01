/*
 * voBuf.c: the ring of decoded pictures between the video decoder and the display.
 * The image has no debug record of this file: the functions carry the image's names, the
 * rest (file, types, members, parameters, macros, isEmpty, isFull) is derived.
 */
#include "voBuf.h"

#include "sce/eekernel.h"

static int isFull(VoBuf *f)
{
    return f->count == f->size;
}

static int isEmpty(VoBuf *f)
{
    return f->count == 0;
}

void voBufCreate(VoBuf *f, char *data, char *tag, int size)
{
    int i;

    f->data = data;
    f->tag = tag;
    f->size = size;
    f->count = 0;
    f->write = 0;
    for (i = 0; i < size; i++) {
        *(int *)(f->tag + i * MPG_TAG_SIZE) = VO_STATE_EMPTY;
    }
}

void voBufDelete(VoBuf *f) {}

void voBufReset(VoBuf *f)
{
    f->count = 0;
    f->write = 0;
}

int voBufIsFull(VoBuf *f)
{
    return f->count == f->size;
}

void voBufIncCount(VoBuf *f)
{
    DIntr();
    *(int *)(f->tag + f->write * MPG_TAG_SIZE) = VO_STATE_READY;
    f->count++;
    f->write = (f->write + 1) % f->size;
    EIntr();
}

char *voBufGetData(VoBuf *f)
{
    return isFull(f) ? 0 : f->data + f->write * MPG_IMAGE_SIZE;
}

int *voBufGetTag(VoBuf *f)
{
    return isEmpty(f) ? 0
                      : (int *)(f->tag + (f->write - f->count + f->size) % f->size * MPG_TAG_SIZE);
}

void voBufDecCount(VoBuf *f)
{
    if (f->count > 0) {
        f->count--;
    }
}
