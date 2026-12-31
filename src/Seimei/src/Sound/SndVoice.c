#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stddef.h"
#include "sce/stdlib.h"
#include "sce/string.h"
#include "fslibsdsynth.h"
#include "fslibvu0.h"
#include "DrawMng.h"
#include "File.h"
#include "Memory.h"
#include "Snd.h"
#include "SndVoice.h"

#define SND_VOICE_MAX 64        /* derived name */
#define SND_NO_VOICE 81         /* what the play functions return on failure; derived name */
#define SND_NO_SE 0xffff        /* derived name */
#define SND_RAND_SE_BASE 10000  /* ids from here on name a group of sounds; derived name */
#define SND_RAND_SE_MAX 8192    /* derived name */
#define SND_RAND_SE_GROUP_NUM 7 /* derived name */
#define SND_PITCH_MAX 16383     /* derived name */
#define SND_MONO_PAN -256       /* derived name */
#define SND_SPU2_PITCH(freq) (4096.0f / 48000.0f * (float)(freq)) /* derived name */
#define SND_PI 3.14159265f                                        /* derived name */

#define SND_IS_VOICE(id) ((id) >= 0 && (id) < SND_VOICE_MAX) /* derived name */

/* brings x into lo <= x < hi, which are step apart; derived name */
#define SND_WRAP(x, lo, hi, step)                                                                  \
    {                                                                                              \
        while ((x) < (lo))                                                                         \
            (x) += (step);                                                                         \
        while ((x) >= (hi))                                                                        \
            (x) -= (step);                                                                         \
    }

/* job of a voice */
enum { SND_JOB_2D, SND_JOB_3D }; /* derived names */

/* type of a voice */
enum { SND_TYPE_ONESHOT, SND_TYPE_LOOP }; /* derived names */

/* type of a fade */
enum { SND_FADE_NONE, SND_FADE_IN, SND_FADE_OUT, SND_FADE_STOP }; /* derived names */

typedef struct {
    unsigned short usNumber;
    unsigned short ausSe[SND_RAND_SE_GROUP_NUM];
} SND_SE_GROUP; /* derived name */

SND_ROLLOFF g_RollOffType = SND_ROLLOFF_MINDISTANCE;
float g_fSndScaleFactor = 1.0f;
float g_fSndDefDistMin = 3.0f;
static int s_curPack = 0;
static SND_SE_GROUP *s_aSeGroup = NULL;
static int s_iSeGroupNum = 0;
static unsigned char *s_aucGrpLastOn = NULL;
static int s_iNextVoice = 0;
static float s_fDistScale = 1.0f;
static float s_fLoopSndVolumeScale = 1.0f;

static SND_VOICE s_aVoice[SND_VOICE_MAX];
static SND_VOICE_FADE_ST s_aFadeInfo[SND_VOICE_MAX] __attribute__((aligned(64)));
static struct SE_STR_SUR_PACK surPack[SND_VOICE_MAX];

static void _StreamOff(int vid);
static void _Proc2D(SND_VOICE *pVoice);
static void _Proc3D(SND_VOICE *pVoice);
static void _FadeProc(int iVoiceHandle);
static void _AddSurPack(SND_VOICE *pVoice, int iVoiceHandle); /* derived name */
static void _Pan(SND_VOICE *pVoice);
static int _SeKick_Assemble(SND_VOICE *pInVoice);
static SND_BANK_PARAM *_GetBankParam(int SeKind, int iProg); /* derived name */
static void _CalcPitch(SND_VOICE *pVoice);
static int _GetSeGroupNo(int iSndId); /* derived name */
static int _GetBankInfo(int *pBankNo, int *pBankInId, int iSndId);
static SND_VOICE *_GetFreeVoice(int *iVoiceMngIdPtr);

/* stops a stream (derived name) */
static void _StreamOff(int vid)
{
    if (SND_IS_VOICE(vid)) {
        fssdsynthSeStreamOff(vid);
    }
}

void SND_VoiceInitMng(void)
{
    memset(s_aVoice, 0, sizeof(s_aVoice));
}

void SND_VoiceOffAll(void)
{
    int i;
    SND_VOICE *pVoice = s_aVoice;

    for (i = 0; i < SND_VOICE_MAX; i++, pVoice++) {
        if (pVoice->on > 0) {
            _StreamOff(pVoice->vid);
        }
    }

    memset(s_aVoice, 0, sizeof(s_aVoice));
}

void SND_VoiceFadeOffAll(void)
{
    int i = SND_VOICE_MAX;
    SND_VOICE_FADE_ST *pFade = s_aFadeInfo;
    SND_VOICE *pVoice = s_aVoice;

    while (i--) {
        if (pVoice->on > 0) {
            pFade->type = SND_FADE_STOP;
        }

        pFade++;
        pVoice++;
    }
}

void SND_VoiceOffSeKind(SE_KIND SeKind)
{
    int i;
    SND_VOICE *pVoice = s_aVoice;

    for (i = 0; i < SND_VOICE_MAX; i++, pVoice++) {
        if (pVoice->on > 0) {
            if (pVoice->SeKind == SeKind) {
                SND_Stop(i);
            }
        }
    }
}

static void _Proc2D(SND_VOICE *pVoice)
{
    SND_CHECK_VOID(pVoice != NULL);

    switch (pVoice->type) {
    case SND_TYPE_LOOP:
        break;
    default:
        if (pVoice->flm > 10) {
            if (fssdsynthGetSeState(pVoice->vid) == 0) {
                _StreamOff(pVoice->vid);
                pVoice->on = -1;
                return;
            }
        }
        break;
    }
}

static void _Proc3D(SND_VOICE *pVoice)
{
    SND_CHECK_VOID(pVoice != NULL);

    switch (pVoice->type) {
    case SND_TYPE_LOOP:
        break;
    default:
        if (pVoice->flm > 10) {
            if (fssdsynthGetSeState(pVoice->vid) == 0) {
                _StreamOff(pVoice->vid);
                pVoice->on = -1;
                return;
            }
        }
        break;
    }

    _Pan(pVoice);
}

static void _FadeProc(int iVoiceHandle)
{
    SND_VOICE_FADE_ST *pFade = &s_aFadeInfo[iVoiceHandle];

    switch (pFade->type) {
    case SND_FADE_IN:
        pFade->scale += 0.016667f;
        if (pFade->scale > 1.0f) {
            pFade->scale = 1.0f;
            pFade->type = SND_FADE_NONE;
        }
        break;
    case SND_FADE_OUT:
        pFade->scale -= 0.016667f;
        if (pFade->scale < 0.0f) {
            pFade->scale = 0.0f;
            pFade->type = SND_FADE_NONE;
        }
        break;
    case SND_FADE_STOP:
        pFade->scale -= 0.066667f;
        if (pFade->scale < 0.0f) {
            pFade->scale = 0.0f;
            pFade->type = SND_FADE_NONE;

            _StreamOff(s_aVoice[iVoiceHandle].vid);
            s_aVoice[iVoiceHandle].on = -1;
        }
        break;
    case SND_FADE_NONE:
        break;
    }
}

void SND_VoiceProc(void)
{
    int i;
    SND_VOICE *pVoice;

    s_curPack = 0;
    g_pSndMng->uiUseVoiceNum = 0;

    for (i = 0, pVoice = s_aVoice; i < SND_VOICE_MAX; i++, pVoice++) {
        if (pVoice->on <= 0) {
            pVoice->on = 0;
            continue;
        }

        g_pSndMng->uiUseVoiceNum++;

        switch (pVoice->job) {
        case SND_JOB_2D:
            _Proc2D(pVoice);
            break;
        case SND_JOB_3D:
            _Proc3D(pVoice);
            break;
        }

        _FadeProc(i);

        if (pVoice->on > 0) {
            _AddSurPack(pVoice, i);

            pVoice->flm++;
        }
    }

    if (s_curPack > 0) {
        fssdsynthPackSeStreamSurroundOn(-1, s_curPack, surPack);
    }

    g_pSndMng->ucVoiceCnt = 0;
}

static void _Pan(SND_VOICE *pVoice)
{
    float (*fmListenerMatPtr)[4][4] = SND_GetListenerMatPtr();
    float fvToListener[4];
    float fToListenerDist;
    float fVolume = 0.0f;
    float fFovCoef;
    float fDistMax = pVoice->fDistMax * s_fDistScale;
    float fVoiceVol = pVoice->sVolume;

    SND_CHECK_VOID(pVoice != NULL);
    SND_CHECK_VOID(fmListenerMatPtr != NULL);
    SND_CHECK_VOID(pVoice->pPos != NULL);

    fsvu0_ApplyMatrix(fvToListener, *fmListenerMatPtr, *pVoice->pPos);

    fFovCoef = atanf(0.5f * lpDrawMng->fov);
    if (fFovCoef != 0.0f) {
        fvToListener[0] /= fFovCoef;
    }

    fToListenerDist = sqrtf(sceVu0InnerProduct(fvToListener, fvToListener));
    fToListenerDist *= g_fSndScaleFactor;
    fToListenerDist *= fFovCoef;

    if (pVoice->type == SND_TYPE_LOOP) {
        fVoiceVol *= s_fLoopSndVolumeScale;
    }

    if (fToListenerDist <= pVoice->fDistMin) {
        fVolume = fVoiceVol;
    } else {
        if (g_RollOffType == SND_ROLLOFF_MINDISTANCE) {
            float fMin = pVoice->fDistMin;
            float fMax = fDistMax;
            float fCoef;

            if (fMin < 1.0f) {
                fMin = 1.0f;
            }
            if (fMax < 1.0f) {
                fMax = 1.0f;
            }

            if (fToListenerDist >= fMax) {
                fCoef = fMin / fMax;
            } else {
                if (fToListenerDist != 0.0f) {
                    fCoef = fMin / fToListenerDist;
                } else {
                    fCoef = 1.0f;
                }
            }

            fVolume = fVoiceVol * powf(fCoef, 1.0f);
        } else {
            if (g_RollOffType == SND_ROLLOFF_SQAREDISTANCE) {
                if (fToListenerDist >= fDistMax) {
                    fVolume = 0.0f;
                } else {
                    float fCoef;

                    fCoef =
                        (fToListenerDist - pVoice->fDistMin) / (fDistMax - pVoice->fDistMin) - 1.0f;
                    fVolume = fCoef * (fVoiceVol * fCoef);
                }
            } else {
                if (g_RollOffType == SND_ROLLOFF_LINEAR) {
                    if (fToListenerDist >= fDistMax) {
                        fVolume = 0.0f;
                    } else {
                        fVolume = fVoiceVol * (1.0f - (fToListenerDist - pVoice->fDistMin) /
                                                          (fDistMax - pVoice->fDistMin));
                    }
                }
            }
        }
    }

    pVoice->sCalcedVolume = fVolume;
    pVoice->sCalcedVolume =
        (unsigned char)(127.0f *
                        ((float)pVoice->sCalcedVolume * (float)g_pSndMng->ucSeVolume / 127.0f) /
                        127.0f);
    SND_CLAMP(pVoice->sCalcedVolume, 0, 127);

    if (g_pSndMng->SndMode == SND_MODE_MONO) {
        pVoice->sPan = SND_MONO_PAN;
        return;
    } else {
        float fPan;
        float fAngY;

        fAngY = atan2f(fvToListener[0], fvToListener[2]);

        if (pVoice->flm == 0) {
            SND_WRAP(fAngY, -SND_PI, SND_PI, 2.0f * SND_PI);
            pVoice->fAngleNoClip = fAngY;
        }
        SND_WRAP(fAngY, 0.0f, 2.0f * SND_PI, 2.0f * SND_PI);
        fAngY -= pVoice->fAngleNoClip;
        SND_WRAP(fAngY, -SND_PI, SND_PI, 2.0f * SND_PI);
        SND_CLAMP(fAngY, -SND_PI / 8.0f, SND_PI / 8.0f);
        pVoice->fAngleNoClip += fAngY;

        fPan = 1024.0f * ((SND_PI / 2.0f + pVoice->fAngleNoClip) / (2.0f * SND_PI));
        SND_WRAP(fPan, -2048.0f, 2048.0f, 4096.0f);
        pVoice->sPan = fPan;

        if (g_pSndMng->SndMode == SND_MODE_STEREO) {
            while (pVoice->sPan < -512)
                pVoice->sPan += 1024;
            while (pVoice->sPan >= 512)
                pVoice->sPan -= 1024;
            pVoice->sPan = -(pVoice->sPan < 0 ? -pVoice->sPan : pVoice->sPan);
        } else {
            pVoice->sPan = -pVoice->sPan;
        }
    }
}

static int _SeKick_Assemble(SND_VOICE *pInVoice)
{
    SND_VOICE *pVoice;
    int iVoiceMngId;
    int SeKind;
    int smartSS;
    SND_BANK_INFO *pBankInfo;
    SND_BANK_PARAM *pParam;
    SND_VOICE_FADE_ST *pFade;

    SND_CHECK(pInVoice != NULL, SND_NO_VOICE);
    SND_CHECK(pInVoice->usSndId != SND_NO_SE, SND_NO_VOICE);

    if (_GetBankInfo(&SeKind, &smartSS, pInVoice->usSndId) == -1) {
        return SND_NO_VOICE;
    }

    pBankInfo = &g_pSndMng->aBankInfo[SeKind];
    pParam = &pBankInfo->aParam[smartSS];
    SND_CHECK(0 <= smartSS && smartSS <= pBankInfo->uiProgNum, SND_NO_VOICE);

    pVoice = _GetFreeVoice(&iVoiceMngId);
    SND_CHECK(pVoice != NULL, SND_NO_VOICE);

    pVoice->job = pInVoice->job;
    pVoice->SeKind = SeKind;
    pVoice->flm = 0;
    pVoice->type = pParam->ucLoop ? SND_TYPE_LOOP : SND_TYPE_ONESHOT;
    pVoice->sVolume = pInVoice->sVolume;
    pVoice->BankId = g_pSndMng->Handle[SeKind];
    pVoice->bd_prog = smartSS;
    SND_CHECK(0 <= pVoice->BankId && pVoice->BankId <= SND_BANK_MAX - 1, SND_NO_VOICE);
    pVoice->p_bend = pInVoice->p_bend;

    pFade = &s_aFadeInfo[iVoiceMngId];
    pFade->type = SND_FADE_NONE;
    pFade->scale = 1.0f;

    if (pInVoice->type != SND_TYPE_LOOP) {
        g_pSndMng->ucVoiceCnt++;
        if (g_pSndMng->ucVoiceCnt >= SE_KIND_MAX) {
            return SND_NO_VOICE;
        }
    }

    _CalcPitch(pVoice);

    switch (pVoice->job) {
    case SND_JOB_2D:
        pVoice->sCalcedVolume =
            (unsigned char)(127.0f *
                            ((float)pInVoice->sVolume * (float)g_pSndMng->ucSeVolume / 127.0f) /
                            127.0f);
        pVoice->sPan = SND_MONO_PAN;
        pVoice->vid = fssdsynthSeStreamOn(iVoiceMngId, pVoice->BankId, 0, pVoice->bd_prog, 60,
                                          pVoice->sCalcedVolume, 63, pVoice->p_bend);
        if (pVoice->vid < 0) {
            return SND_NO_VOICE;
        }
        pVoice->on = 1;
        break;
    case SND_JOB_3D:
        pVoice->pPos = pInVoice->pPos;
        if (pVoice->pPos == NULL) {
            fsvu0_CopyVectorF(pVoice->Pos, pInVoice->Pos);
            pVoice->pPos = &pVoice->Pos;
        }
        pVoice->fDistMax = pInVoice->fDistMax;
        pVoice->fDistMin = g_fSndDefDistMin;
        _Pan(pVoice);
        pVoice->vid = fssdsynthSeStreamOn_forSurround(iVoiceMngId, pVoice->BankId, 0,
                                                      pVoice->bd_prog, 60, pVoice->p_bend);
        if (pVoice->vid < 0) {
            return SND_NO_VOICE;
        }
        pVoice->on = 1;
        break;
    }

    return iVoiceMngId;
}

int SND_Play2D(int iSndId, signed short sVol, signed short sPitch)
{
    SND_VOICE Voice;

    SND_CHECK(!g_pSndMng->calloff, SND_NO_VOICE);

    Voice.job = SND_JOB_2D;
    Voice.sVolume = sVol;
    Voice.usSndId = iSndId;
    Voice.p_bend = sPitch;

    return _SeKick_Assemble(&Voice);
}

int SND_Play3DPoint(int iSndId, signed short sVol, signed short sPitch, float *Pos, float fDist)
{
    SND_VOICE Voice;

    SND_CHECK(!g_pSndMng->calloff, SND_NO_VOICE);
    SND_CHECK(Pos != NULL, SND_NO_VOICE);

    Voice.job = SND_JOB_3D;
    Voice.sVolume = sVol;
    Voice.usSndId = iSndId;
    Voice.pPos = NULL;
    fsvu0_CopyVectorF(Voice.Pos, Pos);
    Voice.fDistMax = fDist;
    Voice.p_bend = sPitch;

    return _SeKick_Assemble(&Voice);
}

int SND_Play3D(int iSndId, signed short sVol, signed short sPitch, float (*pPos)[4], float fDist)
{
    SND_VOICE Voice;

    SND_CHECK(!g_pSndMng->calloff, SND_NO_VOICE);
    SND_CHECK(pPos != NULL, SND_NO_VOICE);

    Voice.job = SND_JOB_3D;
    Voice.sVolume = sVol;
    Voice.usSndId = iSndId;
    Voice.pPos = pPos;
    Voice.fDistMax = fDist;
    Voice.p_bend = sPitch;

    return _SeKick_Assemble(&Voice);
}

void SND_Stop(int iVoiceHandle)
{
    SND_VOICE *pVoice;

    SND_CHECK_VOID(SND_IS_VOICE(iVoiceHandle));

    pVoice = &s_aVoice[iVoiceHandle];

    if (pVoice->on > 0) {
        pVoice->on = -1;
        pVoice->flm = 0;

        _StreamOff(pVoice->vid);
    }
}

void SND_FadeStop(int iVoiceHandle)
{
    SND_VOICE_FADE_ST *pFade;

    SND_CHECK_VOID(SND_IS_VOICE(iVoiceHandle));

    pFade = &s_aFadeInfo[iVoiceHandle];

    if (s_aVoice[iVoiceHandle].on > 0) {
        pFade->type = SND_FADE_STOP;
    }
}

/* adds a voice to the pack that goes to the driver (derived name) */
static void _AddSurPack(SND_VOICE *pVoice, int iVoiceHandle)
{
    surPack[s_curPack].vol = pVoice->sCalcedVolume * s_aFadeInfo[iVoiceHandle].scale;
    surPack[s_curPack].pan = pVoice->sPan;
    surPack[s_curPack].id = iVoiceHandle;
    if (s_aFadeInfo[iVoiceHandle].type == SND_FADE_NONE)
        surPack[s_curPack].update = !(pVoice->job == SND_JOB_2D && pVoice->type != SND_TYPE_LOOP);
    else
        surPack[s_curPack].update = 1;
    s_curPack++;
}

static SND_BANK_PARAM *_GetBankParam(int SeKind, int iProg)
{
    SND_BANK_INFO *pBankInfo = &g_pSndMng->aBankInfo[SeKind];

    return &pBankInfo->aParam[iProg];
}

static void _CalcPitch(SND_VOICE *pVoice)
{
    float fBasePitch;
    float fRate;

    fBasePitch = SND_SPU2_PITCH(_GetBankParam(pVoice->SeKind, pVoice->bd_prog)->usFreq);

    if (pVoice->p_bend != 0) {
        fRate = pVoice->p_bend / 1200.0f;

        SND_CLAMP(fRate, -2.0f, 2.0f);

        if (fRate < 0.0f) {
            pVoice->p_bend = fBasePitch / powf(2.0f, fRate < 0.0f ? -fRate : fRate);
        } else {
            pVoice->p_bend = fBasePitch * powf(2.0f, fRate < 0.0f ? -fRate : fRate);
        }
    } else {
        pVoice->p_bend = fBasePitch;
    }

    SND_CLAMP(pVoice->p_bend, 0, SND_PITCH_MAX);
}

static int _GetSeGroupNo(int iSndId)
{
    return iSndId - SND_RAND_SE_BASE;
}

static int _GetBankInfo(int *pBankNo, int *pBankInId, int iSndId)
{
    int i;
    int SeKind;
    int iBreak = 0;

    SND_CHECK(pBankNo != NULL, -1);
    SND_CHECK(pBankInId != NULL, -1);

    if (iSndId >= SND_RAND_SE_BASE) {
        int idx;
        int iSeNum;

        SND_CHECK(0 <= _GetSeGroupNo(iSndId) && _GetSeGroupNo(iSndId) < s_iSeGroupNum, -1);

        for (iSeNum = 0; iSeNum < SND_RAND_SE_GROUP_NUM; iSeNum++) {
            if (s_aSeGroup[_GetSeGroupNo(iSndId)].ausSe[iSeNum] == SND_NO_SE) {
                break;
            }
        }
        SND_CHECK(iSeNum > 0, -1);

        idx = rand() % iSeNum;
        if (s_aucGrpLastOn[_GetSeGroupNo(iSndId)] == idx) {
            idx = (idx + 1) % iSeNum;
        }
        s_aucGrpLastOn[_GetSeGroupNo(iSndId)] = idx;
        iSndId = s_aSeGroup[_GetSeGroupNo(iSndId)].ausSe[idx];
    }

    for (SeKind = 0; SeKind < SE_KIND_MAX; SeKind++) {
        for (i = 0; i < SND_SE_ID_MAX; i++) {
            if (g_pSndMng->aaIdTable[SeKind][i] == SND_NO_SE) {
                break;
            }

            if (g_pSndMng->aaIdTable[SeKind][i] == iSndId) {
                iBreak = 1;
                break;
            }
        }
        if (iBreak) {
            break;
        }
    }

    SND_CHECK(0 <= SeKind && SeKind < SE_KIND_MAX, -1);

    *pBankNo = SeKind;
    *pBankInId = i;

    return 0;
}

static SND_VOICE *_GetFreeVoice(int *iVoiceMngIdPtr)
{
    SND_VOICE *pVoice;
    int i;

    pVoice = &s_aVoice[s_iNextVoice];

    for (i = s_iNextVoice; i < SND_VOICE_MAX; i++, pVoice++) {
        if (!pVoice->on) {
            s_iNextVoice++;
            if (s_iNextVoice >= SND_VOICE_MAX) {
                s_iNextVoice = 0;
            }
            if (iVoiceMngIdPtr) {
                *iVoiceMngIdPtr = i;
            }
            return pVoice;
        }
    }

    pVoice = s_aVoice;
    for (i = 0; i < s_iNextVoice; i++, pVoice++) {
        if (!pVoice->on) {
            s_iNextVoice++;
            if (s_iNextVoice >= SND_VOICE_MAX) {
                s_iNextVoice = 0;
            }
            if (iVoiceMngIdPtr) {
                *iVoiceMngIdPtr = i;
            }
            return pVoice;
        }
    }

    return NULL;
}

int SND_LoadRandSeFromFile(char *pFileName)
{
    if (pFileName == NULL) {
        return -1;
    } else {
        static void *pDmy;

        FileRead(pFileName, -1, (unsigned char **)&pDmy, 0, 0, 33, 0);

        return 0;
    }
}

int SND_LoadRandSeFromFileInMemory(void *pRandSe)
{
    int i;
    int cnt;
    SND_SE_GROUP *pSeGrp = pRandSe;

    SND_CHECK(pRandSe != NULL, -1);

    cnt = 0;
    for (i = 0; i < SND_RAND_SE_MAX; i++, pSeGrp++) {
        if (pSeGrp->ausSe[0] == SND_NO_SE) {
            break;
        }
        cnt++;
    }

    if (s_aSeGroup) {
        MemFree(s_aSeGroup);
    }
    if (s_aucGrpLastOn) {
        MemFree(s_aucGrpLastOn);
    } else {
        DEBUG_PRINT();
    }

    s_aSeGroup = MemAllocAlignReal(cnt * sizeof(SND_SE_GROUP), 16, (char *)__FUNCTION__, "");
    s_aucGrpLastOn = MemAllocReal(cnt, (char *)__FUNCTION__, "");
    memcpy(s_aSeGroup, pRandSe, cnt * sizeof(SND_SE_GROUP));

    s_iSeGroupNum = cnt;

    MemFree(pRandSe);

    return 0;
}

void SND_SetLoopSeVolumeScale(float scale)
{
    s_fLoopSndVolumeScale = scale;
}
