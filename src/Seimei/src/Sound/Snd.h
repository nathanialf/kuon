/*
 * Snd.h: declarations of Snd.c. The image does not name the header; its name is derived from the
 * source file's.
 */
#ifndef SND_H
#define SND_H

typedef enum {
    SE_KIND_0,
    SE_KIND_1,
    SE_KIND_2,
    SE_KIND_3,
    SE_KIND_4,
    SE_KIND_5,
    SE_KIND_6,
    SE_KIND_7,
    SE_KIND_8,
    SE_KIND_9,
    SE_KIND_10,
    SE_KIND_11,
    SE_KIND_MAX
} SE_KIND; /* derived name */

int SND_LoadSecFromFile(SE_KIND SeKind, char *pFileName);
void SND_RemoveSec(SE_KIND SeKind);
#endif
