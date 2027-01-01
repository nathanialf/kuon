/*
 * fssdivag.h: declarations of fssdivag.c (name, types, members and macros derived).
 * struct _SDIVAG_SURROUND_VOL_SET is recorded by the game file that fills it, Sound/VagStm.c.
 */
#pragma once

#define SDIVAG_TRACK_MAX 8
#define SDIVAG_SURROUND_MAX 16

/* the volume and pan of one channel of a track */
struct _SDIVAG_SURROUND_VOL_SET {
    short sTrack;
    short sCh;
    short sVol;
    short sPan;
};

int fssdivagInit(void);
int fssdivagReserveSetup(int iTrack, int iStream);
int fssdivagGetReserveSetupResult(int iTrack);
int fssdivagSetPacket(int iPacket);
int fssdivagSetSpuMemory(int iAddr, int iSize);
int fssdivagPlay(int iTrack);
int fssdivagStop(int iTrack);
int fssdivagPause(int iTrack);
int fssdivagGetChNum(int iTrack);
int fssdivagSetChVolume(int iTrack, int iCh, unsigned short usLeftVol, unsigned short usRightVol);
int fssdivagSetMasterVolume(unsigned short usLeftVol, unsigned short usRightVol);
int fssdivagSetVolumePack(struct _SDIVAG_SURROUND_VOL_SET *pVolSet, int iNum);
void fssdivagUpdateTrackStat(void);
int fssdivagGetTrackStat(int iTrack);
int fssdivagSetCoreVoice(int iCoreVoice);
int fssdivagSetTrackReverb(int iTrack, int iIsOn);
int fssdivagSetDmaChannel(int iChannel);
void fssdivagSetPlayStartCallBack(void (*pFunc)(int));
void fssdivagSetPlayEndCallBack(void (*pFunc)(int));
