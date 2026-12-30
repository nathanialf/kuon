/*
 * SndSq.h: declarations of SndSq.c. The image does not name the header; its name is derived from
 * the source file's.
 */
#ifndef SNDSQ_H
#define SNDSQ_H

typedef enum {
    HSYN_PORT_SQBGM,
    HSYN_PORT_SQBGM1,
    HSYN_PORT_SQBGM2,
    HSYN_PORT_SQBGM3
} SND_PORT; /* derived name */

typedef enum {
    SND_SQSONG_FADE_OUT,
    SND_SQSONG_FADE_OUT_STATE_QUO,
    SND_SQSONG_FADE_IN,
    SND_SQSONG_FADE_STATE_QUO
} SND_SQSONG_FADE; /* derived name */

void SND_SqLoadSqFromFile(char *pFileName);
void SND_SqFadeStart(SND_PORT Port, SND_SQSONG_FADE Fade);
int SND_SqPlay(SND_PORT Port, int iBlockNum);
void SND_SqRemove(void);
#endif
