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
    HSYN_PORT_SQBGM3,
    HSYN_PORT_SE_0,
    HSYN_PORT_SE_1,
    HSYN_PORT_SE_2,
    HSYN_PORT_SE_3,
    HSYN_PORT_SE_4,
    HSYN_PORT_SE_5,
    HSYN_PORT_SE_6,
    HSYN_PORT_SE_7,
    HSYN_PORT_SE_8,
    HSYN_PORT_SE_9,
    HSYN_PORT_SE_10,
    HSYN_PORT_SE_11,
    HSYN_PORT_MAX
} SND_PORT; /* derived name */

typedef enum {
    SND_SQSONG_FADE_OUT,
    SND_SQSONG_FADE_OUT_STATE_QUO,
    SND_SQSONG_FADE_IN,
    SND_SQSONG_FADE_STATE_QUO
} SND_SQSONG_FADE; /* derived name */

void SND_SqInit(void);
void SND_SqPrepare(void);
int SND_SqPrepareStatus(void);
void SND_SqRemove(void);
void SND_SqStop(SND_PORT Port);
void SND_SqManageProc(void);
int SND_SqPlay(SND_PORT Port, int iBlockNum);
void SND_SqSetVolume(int iVolume);
void SND_SqFadeStart(SND_PORT Port, SND_SQSONG_FADE Fade);
void SND_SqVolSetValue(SND_PORT Port, int iVol);
void SND_SqLoadSqFromFile(char *pFileName);

#endif /* SNDSQ_H */
