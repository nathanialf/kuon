/*
 * VagStm.h (header name derived: the image names only VagStm.c)
 */
#pragma once

#include "Model.h"

#define VAGSTM_MAX 6 /* derived name */

/* the tracks: a scene's music, four voices, the general one (derived names) */
enum {
    VAGSTM_TRACK_BGM = 0,
    VAGSTM_TRACK_VOICE = 1,
    VAGSTM_TRACK_GENERAL = 5,
    VAGSTM_VOICE_MAX = 4
};

/* a track's state (derived names) */
enum {
    VAGSTM_STATE_NONE = 0,
    VAGSTM_STATE_RESERVE = 1,
    VAGSTM_STATE_SETUP = 2,
    VAGSTM_STATE_PLAY_RESERVE = 3,
    VAGSTM_STATE_PLAY = 4,
    VAGSTM_STATE_PAUSE = 5,
    VAGSTM_STATE_STOP = 6
};

/* the fades of SetVagStmFade (derived names) */
enum {
    VAGSTM_FADE_IN = 0,
    VAGSTM_FADE_STOP = 1,
    VAGSTM_FADE_RESTART = 2,
    VAGSTM_FADE_PAUSE = 3,
    VAGSTM_FADE_PLAY = 4,
    VAGSTM_FADE_OUT = 5,
    VAGSTM_FADE_NONE = 6
};

/* a track */
typedef struct {
    sceVu0FVECTOR Pos;
    unsigned char FileName[128];
    int StmIndex;
    int State;
    int NextState;
    unsigned char FadeType;
    unsigned char FadeReserve;
    unsigned char b3DStm;
    unsigned char Channel;
    int Timer;
    int VolStep;
    int Vol;
    int MaxVol;
    float MaxDist;
    float NowDist;
    float DistRate;
    int Pan;
    int LastPan;
    float Ang;
    struct _mdlmng *lpMdlMng;
    int Frame;
} VAGSTMMNG; /* derived name */

extern VAGSTMMNG VagStmMng[VAGSTM_MAX];
extern int VoiceVol;
extern int BgmVol;

void InitVagStm(void);
int SetUpVagStm(char *fname, unsigned char track, int stream);
void PlayVagStm(unsigned char track);
void StopVagStm(unsigned char track);
void PauseVagStm(unsigned char track);
void UpdateVagStm(void);
int SetVagStmFade(unsigned char track, unsigned char type, int timer);
int CheckVagStmFade(unsigned char track);
void SetVagMasterVolume(unsigned char Type, unsigned short Vol);
unsigned short GetVagMasterVolume(unsigned char Type);
void PlayBgmVagStm(int sceneNo, int id);
int PlayVoiceVagStm(int id);
void PlayGeneralVagStm(int id);
void SetVagStm3D(unsigned char track, float *Pos, float MaxDist, struct _mdlmng *lpMdlMng);
int CheckVagStmState(unsigned char track);
void SetVagStmReverb(unsigned char track, int bOn);
