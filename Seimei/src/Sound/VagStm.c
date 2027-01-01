#include "VagStm.h"
#include "Anim.h"
#include "Binder.h"
#include "Cdvd.h"
#include "DrawMng.h"
#include "Main.h"
#include "Model.h"
#include "Pad.h"
#include "Snd.h"
#include "SndVoice.h"
#include "String.h"
#include "fsmfstrm.h"
#include "../../../src/fslib/fssdivag/fssdivag.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdio.h"
#include "sce/string.h"

#define PI 3.14159265f              /* derived name */
#define VAGSTM_VOL_MAX 0x3fff       /* derived name */
#define VAGSTM_PAN_FRONT 256        /* derived name */
#define VAGSTM_ANG_STEP (PI / 8.0f) /* derived name */

/* Brings an angle back into -PI to PI.  Derived name. */
#define WRAP_ANGLE(ang)                                                                            \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

VAGSTMMNG VagStmMng[VAGSTM_MAX];

/* what fssdivagGetTrackStat returns (derived names) */
enum {
    FSSDIVAG_STAT_STOP = 0,
    FSSDIVAG_STAT_READY = 3,
    FSSDIVAG_STAT_PAUSE = 5,
    FSSDIVAG_STAT_END = 6
};

static int UseVoiceTrack = 0;

/* The names of the streams and the file that plays: the link removed these variables. Their
   names, their types and that they had initialisers are .debug's, the values are in no image
   (docs/FINISHING.md, F19). */
char *s_strVagFiles[1044] = {0};
static int s_CurFile = 0;

static int BgmVol;
static int VoiceVol;

static void VagStmStartCallBack(int track);
static void VagStmEndCallBack(int track);
static void UpdateVagStmFade(unsigned char track);
static void UpdateVagStm3D(unsigned char track);
static void UpdateVolumePack(void);
static void SetTrackVolume(unsigned char track); /* derived name */
static void ReservePlay(unsigned char track);    /* derived name */
















































void InitVagStm(void)
{
    unsigned int i;


    fssdivagInit();

    fssdivagSetPacket(4096);

    fssdivagSetSpuMemory(0x1e0000, 0x10000);

    fssdivagSetCoreVoice(40);




    fssdivagSetDmaChannel(1);


    fssdivagSetPlayStartCallBack(VagStmStartCallBack);
    fssdivagSetPlayEndCallBack(VagStmEndCallBack);


    fssdivagSetMasterVolume(VAGSTM_VOL_MAX, VAGSTM_VOL_MAX);


    BgmVol = VAGSTM_VOL_MAX;
    VoiceVol = VAGSTM_VOL_MAX;


    memset(VagStmMng, 0, sizeof(VagStmMng));
    for (i = 0; i < VAGSTM_MAX; i++) {
        if (i == VAGSTM_TRACK_BGM || i == VAGSTM_TRACK_GENERAL) {
            VagStmMng[i].Channel = 2;
            continue;
        }
        VagStmMng[i].Channel = 1;

    }
}












static void VagStmStartCallBack(int track) {}












static void VagStmEndCallBack(int track) {}






int SetUpVagStm(char *fname, unsigned char track, int stream)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; /* derived name */
    char FullPath[128];
    int TrackStat;
    int PlayReserveFlag = 0; unsigned int lsn;
    unsigned int size;
    char TmpStr[128];
    switch (lpVagMng->State) {
    case VAGSTM_STATE_NONE:
        break;
    case VAGSTM_STATE_RESERVE:
        PlayReserveFlag = 1;
        break;

    default:
        return 0;
    }


    TrackStat = fssdivagGetTrackStat(track);


    if (TrackStat != FSSDIVAG_STAT_STOP)
    {
        if (lpVagMng->NextState != VAGSTM_STATE_RESERVE) {
            strcpy((char *)lpVagMng->FileName, fname);
            lpVagMng->StmIndex = stream;
            lpVagMng->State = VAGSTM_STATE_RESERVE;
            lpVagMng->NextState = VAGSTM_STATE_RESERVE;

            lpVagMng->FadeReserve = 0;
            lpVagMng->Timer = 0;
        }
        return 0;
    }


    lpVagMng->FadeReserve = 0;
    lpVagMng->Timer = 0;







    strcpy(TmpStr, fname);

    StringCorrectPath4Disc(TmpStr, 0);

    strcpy(FullPath, SearchFileName(TmpStr));


    GetAllBindInfo(FullPath, &lsn, &size);
    if (size == 0)

        return 0;


    if (!fsmfstrm_AttachSector(stream, lsn, size, 48))

        return 0;






















    fssdivagReserveSetup(track, stream);


    strcpy((char *)lpVagMng->FileName, FullPath);
    lpVagMng->StmIndex = stream;
    lpVagMng->State = VAGSTM_STATE_SETUP;


    switch (track) {
    case VAGSTM_TRACK_BGM:
        lpVagMng->MaxVol = BgmVol;
        lpVagMng->Vol = BgmVol;
        break;
    case VAGSTM_TRACK_GENERAL:
        lpVagMng->MaxVol = BgmVol;
        lpVagMng->Vol = BgmVol;
        lpVagMng->Channel = 2;
        break;
    case VAGSTM_TRACK_VOICE:
    case VAGSTM_TRACK_VOICE + 1:
    case VAGSTM_TRACK_VOICE + 2:
    case VAGSTM_TRACK_VOICE + 3:
        lpVagMng->MaxVol = VoiceVol;
        lpVagMng->Vol = VoiceVol;
        break;
    default:

        lpVagMng->MaxVol = 0;
        lpVagMng->Vol = 0;
        break;
    }
    lpVagMng->DistRate = 1.0f;
    lpVagMng->Pan = 0;
    lpVagMng->LastPan = 0;
    lpVagMng->Frame = 0;

    SetTrackVolume(track);





    if (PlayReserveFlag) ReservePlay(track);

    return 1;
}

/* starts a track once it is set up (derived name) */
static void ReservePlay(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];

    switch (lpVagMng->State)
    {
    case VAGSTM_STATE_NONE:
    case VAGSTM_STATE_PLAY:
        return;
    }
    lpVagMng->State = VAGSTM_STATE_PLAY_RESERVE;
}
















void PlayVagStm(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; /* derived name */
    int TrackStat;


    switch (lpVagMng->State) {
    case VAGSTM_STATE_NONE:

        return;

    case VAGSTM_STATE_RESERVE:
        return;

    case VAGSTM_STATE_PLAY:
        return;
    }


    TrackStat = fssdivagGetTrackStat(track);


    if (TrackStat != FSSDIVAG_STAT_READY && TrackStat != FSSDIVAG_STAT_PAUSE)






        return;


    if (TrackStat != FSSDIVAG_STAT_PAUSE)
    {
        lpVagMng->Channel = fssdivagGetChNum(track);
    }




    fssdivagPlay(track);
    lpVagMng->State = VAGSTM_STATE_PLAY;


    SetTrackVolume(track);




    if (lpVagMng->FadeReserve) {
        SetVagStmFade(track, lpVagMng->FadeType, lpVagMng->Timer);
    }
    else
    {
        lpVagMng->Timer = 0;
    }
}






void StopVagStm(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];



    switch (lpVagMng->State)
    {
    case VAGSTM_STATE_NONE:
        return;
    case VAGSTM_STATE_STOP:
        if (fssdivagGetTrackStat(track) != FSSDIVAG_STAT_STOP)
        {

            return;
        }



        break;
    }
    if (lpVagMng->State != VAGSTM_STATE_STOP)
    {

        fssdivagStop(track);

        lpVagMng->State = VAGSTM_STATE_STOP;
        return; }
    else { DEBUG_PRINT(); }


    fsmfstrm_DetachFileSector(lpVagMng->StmIndex);



    if (lpVagMng->NextState == VAGSTM_STATE_RESERVE) {
        lpVagMng->State = VAGSTM_STATE_RESERVE;
        lpVagMng->NextState = VAGSTM_STATE_NONE;
        return; }

    lpVagMng->State = VAGSTM_STATE_NONE;
    lpVagMng->b3DStm = 0;
    memset(lpVagMng->FileName, 0, sizeof(lpVagMng->FileName));



}






void PauseVagStm(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];


    switch (lpVagMng->State)
    {
    case VAGSTM_STATE_NONE:
        return;
    case VAGSTM_STATE_PAUSE:
        if (fssdivagGetTrackStat(track) != FSSDIVAG_STAT_PAUSE)
        {
            DEBUG_PRINT();
            return; }
        else
        {
            DEBUG_PRINT(); }
        break;
    }

    if (lpVagMng->State != VAGSTM_STATE_PAUSE)
    {
        fssdivagPause(track);
        lpVagMng->State = VAGSTM_STATE_PAUSE;
        return; }
    else { DEBUG_PRINT(); }


}






void UpdateVagStm(void)
{
    VAGSTMMNG *lpVagMng = VagStmMng;
    int i;
    int Result;
    int Stat;

    fssdivagUpdateTrackStat();


    for (i = 0; i < VAGSTM_MAX; i++, lpVagMng++)
    {
        switch (lpVagMng->State) {
        case VAGSTM_STATE_RESERVE:
            Result = fssdivagGetReserveSetupResult(i);

            SetUpVagStm((char *)lpVagMng->FileName, i, lpVagMng->StmIndex);
            break;
        case VAGSTM_STATE_PLAY_RESERVE:
            Result = fssdivagGetReserveSetupResult(i);

            if (Result == 0)
            {
                StopVagStm(i);
                break;
            }

            PlayVagStm(i);
            break;
        default:
            break;
        }

        UpdateVagStmFade(i);


        UpdateVagStm3D(i);


        Stat = fssdivagGetTrackStat(i);
        switch (Stat) {
        case FSSDIVAG_STAT_STOP:
            if (lpVagMng->State == VAGSTM_STATE_STOP)



                StopVagStm(i);


            break;
        case FSSDIVAG_STAT_END:

            if (lpVagMng->State != VAGSTM_STATE_NONE)



                StopVagStm(i);


            break;
        }
    }



    UpdateVolumePack();

}






int SetVagStmFade(unsigned char track, unsigned char type, int timer)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; /* derived name */


    if (timer <= 0) timer = 1;

    if (lpVagMng->State == VAGSTM_STATE_PLAY)
    {
        if (lpVagMng->FadeType == VAGSTM_FADE_STOP && lpVagMng->Timer > 0 &&
            (type == VAGSTM_FADE_PAUSE || type == VAGSTM_FADE_OUT || type == VAGSTM_FADE_STOP))


            return 1;
    }


    lpVagMng->FadeType = type;
    lpVagMng->Timer = timer;

    if (lpVagMng->State != VAGSTM_STATE_PLAY) {
        if (type == VAGSTM_FADE_IN || type == VAGSTM_FADE_RESTART || type == VAGSTM_FADE_PLAY)
        {



            lpVagMng->FadeReserve = 1;
        }
        else
        {
            if (lpVagMng->State == VAGSTM_STATE_PLAY_RESERVE)
            {
                if (type == VAGSTM_FADE_PAUSE)
                {
                    PauseVagStm(track);
                    return 1;
                }
                if (type == VAGSTM_FADE_OUT)
                {
                    lpVagMng->Vol = 0;
                    return 1;
                }
                if (type == VAGSTM_FADE_STOP)
                {
                    StopVagStm(track);
                    return 1;
                }
            }


            lpVagMng->FadeReserve = 0;
            lpVagMng->Timer = 0;

            if (lpVagMng->State == VAGSTM_STATE_PAUSE && type == VAGSTM_FADE_STOP)
            {

                StopVagStm(track);
                return 1;
            }

            if (lpVagMng->State == VAGSTM_STATE_NONE ||
                (lpVagMng->State == VAGSTM_STATE_PAUSE && type == VAGSTM_FADE_PAUSE))


                return 1;


            return 0;
        }

        if (type == VAGSTM_FADE_RESTART && lpVagMng->State == VAGSTM_STATE_PAUSE)
        {

            PlayVagStm(track);
        }

        return 1;
    }


    switch (type) {
    case VAGSTM_FADE_IN:
    case VAGSTM_FADE_RESTART:
    case VAGSTM_FADE_PLAY:
        lpVagMng->Vol = 0;
        lpVagMng->VolStep = lpVagMng->MaxVol / timer + 1;

        break;
    case VAGSTM_FADE_STOP:
    case VAGSTM_FADE_PAUSE:
    case VAGSTM_FADE_OUT:
        lpVagMng->Vol = lpVagMng->MaxVol;
        lpVagMng->VolStep = lpVagMng->MaxVol / timer + 1;

        break;
    }


    SetTrackVolume(track);

    return 1;
}






static void UpdateVagStmFade(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];

    if (lpVagMng->Timer == 0)
        return;

    if (lpVagMng->State != VAGSTM_STATE_PLAY)
        return;

    lpVagMng->Timer--;


    switch (lpVagMng->FadeType) {
    case VAGSTM_FADE_IN:
    case VAGSTM_FADE_RESTART:
    case VAGSTM_FADE_PLAY:
        lpVagMng->Vol += lpVagMng->VolStep;
        if (lpVagMng->Vol > lpVagMng->MaxVol)
        {
            lpVagMng->Vol = lpVagMng->MaxVol;
            lpVagMng->FadeType = VAGSTM_FADE_NONE;
            lpVagMng->Timer = 0;
            lpVagMng->FadeReserve = 0;
        }

        break;
    case VAGSTM_FADE_STOP:
        lpVagMng->Vol -= lpVagMng->VolStep;
        if (lpVagMng->Vol < 0) lpVagMng->Vol = 0;
        if (lpVagMng->Timer == 0)
        {
            StopVagStm(track);
            lpVagMng->FadeType = VAGSTM_FADE_NONE;
            lpVagMng->FadeReserve = 0;
        }

        break;
    case VAGSTM_FADE_PAUSE:
        lpVagMng->Vol -= lpVagMng->VolStep;
        if (lpVagMng->Vol < 0) lpVagMng->Vol = 0;
        if (lpVagMng->Timer == 0)
        {
            PauseVagStm(track);
            lpVagMng->FadeType = VAGSTM_FADE_NONE;
            lpVagMng->FadeReserve = 0;
        }

        break;
    case VAGSTM_FADE_OUT:
        lpVagMng->Vol -= lpVagMng->VolStep;
        if (lpVagMng->Vol < 0) lpVagMng->Vol = 0;
        if (lpVagMng->Timer == 0)
        {
            lpVagMng->FadeType = VAGSTM_FADE_NONE;
            lpVagMng->FadeReserve = 0;
        }

        break;
    }

    if (!lpVagMng->b3DStm)
        SetTrackVolume((unsigned char)track);
}

int CheckVagStmFade(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; /* derived name */






    return lpVagMng->Timer != 0;

}






void SetVagMasterVolume(unsigned char Type, unsigned short Vol)
{
    unsigned int i;
    if (Type == 0) BgmVol = Vol;
    else if (Type == 1) VoiceVol = Vol;

    VagStmMng[VAGSTM_TRACK_BGM].MaxVol = BgmVol;
    VagStmMng[VAGSTM_TRACK_GENERAL].MaxVol = BgmVol;
    VagStmMng[VAGSTM_TRACK_VOICE].MaxVol = VoiceVol;
    VagStmMng[VAGSTM_TRACK_VOICE + 1].MaxVol = VoiceVol;
    VagStmMng[VAGSTM_TRACK_VOICE + 2].MaxVol = VoiceVol;
    VagStmMng[VAGSTM_TRACK_VOICE + 3].MaxVol = VoiceVol;
    for (i = 0; i < VAGSTM_MAX; i++)
    {
        VagStmMng[i].Vol = VagStmMng[i].MaxVol;
        if (!VagStmMng[i].b3DStm)
            SetTrackVolume(i);
    }
}






unsigned short GetVagMasterVolume(unsigned char Type)
{
    if (Type == 0) return BgmVol;
    if (Type == 1) return VoiceVol;

    return 0;
}

/* sends a track's volume to its channels (derived name) */
static void SetTrackVolume(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];
    unsigned short VolL;
    unsigned short VolR;

    if (lpVagMng->Channel == 2)
    {
        VolL = lpVagMng->Vol * lpVagMng->DistRate;
        VolR = lpVagMng->Vol * lpVagMng->DistRate;
        if (g_pSndMng->SndMode != SND_MODE_MONO)
        {
            fssdivagSetChVolume(track, 0, VolL, 0);
            fssdivagSetChVolume(track, 1, 0, VolR);
        }
        else
        {
            fssdivagSetChVolume(track, 0, VolL, VolR);
            fssdivagSetChVolume(track, 1, VolL, VolR);
        }
    }
    else if (lpVagMng->Channel == 1)
    {
        VolL = lpVagMng->Vol * lpVagMng->DistRate;
        fssdivagSetChVolume(track, 0, VolL, VolL);
    }
}









void PlayBgmVagStm(int sceneNo, int id)
{
    char filename[128];



#if !defined(VERSION_KOR) && !defined(VERSION_JPN)
    if (GameSt.VoiceLanguage == VOICE_ENGLISH && sceneNo == 0 && id == 10)
        sprintf(filename, "vag/a%02d%02de.adx", sceneNo, id);
    else
#endif
        sprintf(filename, "vag/a%02d%02d.adx", sceneNo, id);





    if (SetUpVagStm(filename, VAGSTM_TRACK_BGM, 1))
    {
        ReservePlay(VAGSTM_TRACK_BGM);
    }




}






int PlayVoiceVagStm(int id)
{
    char filename[128];
    VAGSTMMNG *lpVagMng = &VagStmMng[VAGSTM_TRACK_VOICE + UseVoiceTrack];
    int track;
    int Track;


#if defined(VERSION_KOR) || defined(VERSION_JPN)
    sprintf(filename, "vag/v%06d.adx", id);
#else
    if (GameSt.VoiceLanguage == VOICE_JAPANESE)
        sprintf(filename, "vag/v%06d.adx", id);
    else
        sprintf(filename, "vag/v%06de.adx", id);
#endif





    if (lpVagMng->State != VAGSTM_STATE_NONE)
    {
        for (Track = 0; Track < VAGSTM_VOICE_MAX; Track++) {
            lpVagMng = &VagStmMng[VAGSTM_TRACK_VOICE + Track];
            if (lpVagMng->State == VAGSTM_STATE_NONE) {
                UseVoiceTrack = Track;
                break;
            }
        }
    }


    track = VAGSTM_TRACK_VOICE + UseVoiceTrack;



    if (SetUpVagStm(filename, track, UseVoiceTrack + 2))
    {
        ReservePlay(track);
    }








    UseVoiceTrack = (UseVoiceTrack + 1) % VAGSTM_VOICE_MAX;

    return track;
}






void PlayGeneralVagStm(int id)
{
    char filename[128];



    sprintf(filename, "vag/a%04d.adx", id);


    if (SetUpVagStm(filename, VAGSTM_TRACK_GENERAL, 6))
    {
        ReservePlay(VAGSTM_TRACK_GENERAL);
    }




}






void SetVagStm3D(unsigned char track, float *Pos, float MaxDist, struct _mdlmng *lpMdlMng)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track];

    if (lpVagMng->State == VAGSTM_STATE_NONE)
        return;



    lpVagMng->b3DStm = 1;
    lpVagMng->lpMdlMng = lpMdlMng;
    if (lpVagMng->lpMdlMng) {
        if (lpMdlMng->lpMi3Head && ((MI3HEAD *)lpMdlMng->lpMi3Head)->ObjectNum > 1)
        {
            sceVu0CopyVector(lpVagMng->Pos, lpMdlMng->lpObjMat[1][3]);
        }
        else {
            sceVu0CopyVector(lpVagMng->Pos, lpMdlMng->Pos);
        }
    }
    else {
        sceVu0CopyVector(lpVagMng->Pos, Pos);
    }
    lpVagMng->MaxDist = MaxDist;
}






static void UpdateVagStm3D(unsigned char track)
{
    sceVu0FVECTOR Pos;
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; float Rate;
    float AngDist;
    float NowDist;
    float scrz;
    if (!lpVagMng->b3DStm) return;
    if (!lpVagMng->lpMdlMng->bUse)
        return;

    if (lpVagMng->lpMdlMng) {
        if (lpVagMng->lpMdlMng->lpMi3Head &&
            ((MI3HEAD *)lpVagMng->lpMdlMng->lpMi3Head)->ObjectNum > 1)
        {
            sceVu0CopyVector(lpVagMng->Pos, lpVagMng->lpMdlMng->lpObjMat[1][3]);
        }
        else {
            sceVu0CopyVector(lpVagMng->Pos, lpVagMng->lpMdlMng->Pos);
        }
    }

    sceVu0ApplyMatrix(Pos, lpDrawMng->wvMat, lpVagMng->Pos);


    scrz = atanf(0.5f * lpDrawMng->fov);
    if (scrz != 0.0f)
        Pos[0] /= scrz;


    NowDist = sqrtf(sceVu0InnerProduct(Pos, Pos));
    NowDist *= scrz;



    Rate = lpVagMng->MaxDist != 0.0f ? NowDist * g_fSndScaleFactor / lpVagMng->MaxDist : 0.0f;
    if (Rate > 1.0f) Rate = 1.0f;
    lpVagMng->DistRate = 1.0f - Rate;




    AngDist = atan2f(Pos[0], Pos[2]);

    if (lpVagMng->Frame == 0) lpVagMng->Ang = AngDist;

    AngDist -= lpVagMng->Ang;
    AngDist = WRAP_ANGLE(AngDist);
    if (AngDist < -VAGSTM_ANG_STEP) AngDist = -VAGSTM_ANG_STEP; if (AngDist > VAGSTM_ANG_STEP) AngDist = VAGSTM_ANG_STEP;

    lpVagMng->Ang += AngDist;
    lpVagMng->LastPan = lpVagMng->Pan;



    lpVagMng->Pan = 512.0f / PI * (PI / 2.0f + lpVagMng->Ang);


    if (g_pSndMng->SndMode == SND_MODE_MONO)
    {
        lpVagMng->Pan = VAGSTM_PAN_FRONT;
    }
    else {
        if (g_pSndMng->SndMode == SND_MODE_STEREO)
        {
            if (lpVagMng->Pan < 0) lpVagMng->Pan = -lpVagMng->Pan;
            while (lpVagMng->Pan >= 512) lpVagMng->Pan -= 1024;
            if (lpVagMng->Pan < 0) lpVagMng->Pan = -lpVagMng->Pan;
        }
    }
    lpVagMng->Frame++;
}






static void UpdateVolumePack(void)
{
    VAGSTMMNG *lpVagMng = VagStmMng;
    struct _SDIVAG_SURROUND_VOL_SET VolSet[VAGSTM_MAX * 2];
    struct _SDIVAG_SURROUND_VOL_SET *pVol = VolSet;
    unsigned int i;

    for (i = 0; i < VAGSTM_MAX; i++, lpVagMng++) {
        if (lpVagMng->b3DStm)
        {
            if (lpVagMng->Channel == 2)
            {
                pVol[0].sTrack = i;
                pVol[0].sCh = 0;
                pVol[0].sVol = lpVagMng->Vol * lpVagMng->DistRate;
                pVol[0].sPan = lpVagMng->Pan;

                pVol[1].sTrack = i;
                pVol[1].sCh = 1;
                pVol[1].sVol = lpVagMng->Vol * lpVagMng->DistRate;
                pVol[1].sPan = lpVagMng->Pan;
                pVol += 2;
            }
            else if (lpVagMng->Channel == 1) {
                pVol->sTrack = i;
                pVol->sCh = 0;
                pVol->sVol = lpVagMng->Vol * lpVagMng->DistRate;
                pVol->sPan = lpVagMng->Pan;
                pVol++;
            }
        }
    }


    fssdivagSetVolumePack(VolSet, pVol - VolSet);
}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information lists lpPadData, GameSt and Snd.c's four counters, the last of them first, as used
 * ahead of the variables of UpdateVagStm3D, so behind UpdateVolumePack, where 167 lines are free,
 * and nothing left here uses them. The arrays are types it has that no variable has. Each of these
 * has the one use that lists it; the form of the uses and the name are derived, and what the
 * function did is not known. s_strVagFiles and s_CurFile, which are listed for their initialisers
 * alone, may have been its too.
 */
PADDATA *TestVagStm(void) /* derived name */
{
    char *StateStr[7] = {0};
    char FileName[20] = {0};
    char Str[128] = {0};

    g_SndProcCounter = 0;
    g_SndProcCounterMax = 0;
    g_SndProcDcacheMiss = 0;
    g_SndProcDcacheMissMax = 0;
    return lpPadData[GameSt.padport];
}

int CheckVagStmState(unsigned char track)
{
    VAGSTMMNG *lpVagMng = &VagStmMng[track]; /* derived name */













































































































































    return lpVagMng->State;
}







void SetVagStmReverb(unsigned char track, int bOn)
{
    fssdivagSetTrackReverb(track, bOn);
}
