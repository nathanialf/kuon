/*
 * SndVoice.h: declarations of SndVoice.c. The image does not name the header; its name is derived
 * from the source file's.
 */
#ifndef SNDVOICE_H
#define SNDVOICE_H

#include "Snd.h"

#define SND_NO_VOICE 81 /* what the play functions return on failure; derived name */

typedef enum {
    SND_ROLLOFF_LINEAR,
    SND_ROLLOFF_MINDISTANCE,
    SND_ROLLOFF_SQAREDISTANCE,
    SND_ROLLOFF_MAX
} SND_ROLLOFF; /* derived name */

typedef struct {
    char on;
    char job;
    char type;
    char cDmy1[1];
    int SeKind;
    unsigned short usSndId;
    signed short BankId;
    signed short bd_prog;
    signed short vid;
    float fAngleNoClip;
    signed short sVolume;
    signed short sCalcedVolume;
    signed short sPan;
    signed short bend;
    signed short p_bend;
    signed short sDmy3[1];
    sceVu0FVECTOR Pos;
    sceVu0FVECTOR *pPos;
    float fDistMax;
    float fDistMin;
    int flm;
} SND_VOICE; /* derived name */

struct _tagSND_VOICE_FADE_ST {
    int type;
    float scale;
};

extern SND_ROLLOFF g_RollOffType;
extern float g_fSndScaleFactor;
extern float g_fSndDefDistMin;

void SND_VoiceInitMng(void);
void SND_VoiceOffAll(void);
void SND_VoiceFadeOffAll(void);
void SND_VoiceOffSeKind(SE_KIND SeKind);
void SND_VoiceProc(void);
int SND_Play2D(int iSndId, signed short sVol, signed short sPitch);
int SND_Play3DPoint(int iSndId, signed short sVol, signed short sPitch, float *Pos, float fDist);
int SND_Play3D(int iSndId, signed short sVol, signed short sPitch, sceVu0FVECTOR *pPos,
               float fDist);
void SND_Stop(int iVoiceHandle);
void SND_FadeStop(int iVoiceHandle);
int SND_LoadRandSeFromFile(char *pFileName);
int SND_LoadRandSeFromFileInMemory(void *pRandSe);
void SND_SetLoopSeVolumeScale(float scale);

#endif /* SNDVOICE_H */
