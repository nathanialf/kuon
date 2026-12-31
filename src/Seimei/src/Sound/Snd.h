/*
 * Snd.h: declarations of Snd.c. The image does not name the header; its name is derived from the
 * source file's.
 */
#ifndef SND_H
#define SND_H

#include "sce/libvu0.h"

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

typedef enum {
    SND_MODE_MONO,
    SND_MODE_STEREO,
    SND_MODE_SURROUND,
    SND_MODE_MAX
} SND_MODE; /* derived name */

typedef enum {
    SND_VOLKIND_MASTER,
    SND_VOLKIND_BGM,
    SND_VOLKIND_SQ,
    SND_VOLKIND_SE,
    SND_VOLKIND_MAX
} SND_VOLKIND; /* derived name */

typedef enum {
    SND_REVERB_SQSONG,
    SND_REVERB_SECORE0,
    SND_REVERB_SECORE1,
    SND_REVERB_PAUSE0,
    SND_REVERB_PAUSE1,
    SND_REVERB_RESERV5,
    SND_REVERB_RESERV6,
    SND_REVERB_RESERV7,
    SND_REVERB_HANDLE_MAX
} SND_REVERB; /* derived name */

#define SND_SQSONG_MAX 4  /* derived name */
#define SND_BANK_MAX 16   /* derived name */
#define SND_SE_ID_MAX 128 /* derived name */

/*
 * A debug message, compiled out. The text of the messages is not in the image; that there were such
 * statements is read from it: the compiler's numbers count else blocks without code (PlayBgmVagStm,
 * SetVagMasterVolume and others), and the lines they stood on are free. Derived name.
 */
#define DEBUG_PRINT() ((void)0)

#define SND_DEBUG 0 /* whether SND_CHECK reports; derived name */

/*
 * Checks a condition, reports the failure in a debug build and returns. Derived names. The image
 * shows a macro: _GetBankInfo and SND_LoadSecFromFile have a line row for each check where only a
 * loop or block around the test gives one; the compiler's numbers count 12 more per check than for a
 * plain if; and SND_SetMode, SND_SqStop, _Proc2D and _Proc3D are called, not expanded, because each
 * check holds that many statements. What it reports is not known.
 */
#define SND_CHECK(expr, ret)                                                                       \
    do {                                                                                           \
        if (!(expr)) {                                                                             \
            if (SND_DEBUG) {                                                                       \
                DEBUG_PRINT();                                                                     \
                DEBUG_PRINT();                                                                     \
                DEBUG_PRINT();                                                                     \
                DEBUG_PRINT();                                                                     \
            }                                                                                      \
            return ret;                                                                            \
        }                                                                                          \
    } while (0)
#define SND_CHECK_VOID(expr) SND_CHECK(expr, )

/* derived name */
#define SND_CLAMP(x, lo, hi)                                                                       \
    {                                                                                              \
        if ((x) < (lo))                                                                            \
            (x) = (lo);                                                                            \
        if ((x) > (hi))                                                                            \
            (x) = (hi);                                                                            \
    }
#define SND_ARRAY_NUM(a) (sizeof(a) / sizeof((a)[0])) /* derived name */

typedef struct {
    sceVu0FVECTOR *fvListenerPosPtr;
    sceVu0FVECTOR *fvListenerAngPtr;
    sceVu0FMATRIX *fmListenerMatPtr;
} SND_LISTENER; /* derived name */

typedef struct {
    float panlim;
    float zofs;
    char dopp;
    char pad[3];
    float range;
    char reserved[16];
} SND_PARAM; /* derived name */

typedef struct {
    signed short sCalcedVol;
    char bid;
    char sid;
    char PlayId;
    char reserv[3];
    int sq_fade;
    int sq_vol;
} SND_SQSONG; /* derived name */

typedef struct {
    unsigned short usFreq;
    unsigned char ucLoop;
    char cDmy[1];
} SND_BANK_PARAM; /* derived name */

typedef struct {
    unsigned int uiProgNum;
    char cDmy[12];
    SND_BANK_PARAM aParam[128];
} SND_BANK_INFO; /* derived name */

/* The alignment is read from the image: g_pSndMng stands on 16 bytes behind a gap. */
typedef struct {
    SND_LISTENER Listener;
    SND_PARAM Param;
    SND_MODE SndMode;
    unsigned char bfMasterVolume : 1;
    unsigned char bfReserv : 7;
    unsigned char ucMasterVolume;
    unsigned char ucBgmVolume;
    unsigned char ucSqVolume;
    unsigned char ucSeVolume;
    unsigned short usVolumeFadeOutFrame;
    char rid[SND_REVERB_HANDLE_MAX];
    unsigned short ucVoiceCnt;
    int Handle[SE_KIND_MAX];
    SND_SQSONG aSqSong[SND_SQSONG_MAX];
    unsigned char calloff;
    SND_BANK_INFO aBankInfo[SE_KIND_MAX];
    unsigned short aaIdTable[SE_KIND_MAX][SND_SE_ID_MAX];
    unsigned int uiUseVoiceNum;
} SND_MNG __attribute__((aligned(16))); /* derived name */

extern SND_MNG *g_pSndMng;
extern int g_SndProcCounter;
extern int g_SndProcCounterMax;
extern int g_SndProcDcacheMiss;
extern int g_SndProcDcacheMissMax;

int SND_Init(void);
int SND_InitLoad(void);
void SND_RebootSpu2(void);
int SND_Update(void);
void SND_SetMode(SND_MODE mode);
void SND_RemoveSound(void);
void SND_RemoveSec(SE_KIND SeKind);
void SND_SetVol(SND_VOLKIND SndVolume, unsigned char ucVol);
unsigned char SND_GetVol(SND_VOLKIND SndVolume);
int SND_LoadSecFromFile(SE_KIND SeKind, char *pFileName);
int SND_LoadSecFromFileInMemory(SE_KIND SeKind, void *pSec);
sceVu0FMATRIX *SND_GetListenerMatPtr(void);
void SND_ReleaseBunk(void);

#endif /* SND_H */
