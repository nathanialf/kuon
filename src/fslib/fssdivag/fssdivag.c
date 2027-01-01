/*
 * fssdivag.c: the EE side of the IOP driver that plays VAG streams.
 * The image has no debug record of this file: its name, its types, their members and its macros are derived.
 */
#include "fssdivag.h"
#include "../fsmfstrm/fsmfstrm.h"
#include "../../../Seimei/fslib/lib/fslibsd.h"
#include "sce/string.h"

/* the driver's number among the sound modules */
#define SDIVAG_MODULE 10

typedef struct {
    int iResult;
    int iValue;
} SDIVAG_SETUP_RESULT;

typedef struct {
    SDIVAG_SETUP_RESULT result[SDIVAG_TRACK_MAX];
    unsigned char ucStat[SDIVAG_TRACK_MAX];
} SDIVAG_STAT_PACK;

typedef struct {
    short sTrack;
    short sCh;
    short sLeftVol;
    short sRightVol;
} SDIVAG_VOL;

typedef struct {
    int iNum;
    SDIVAG_VOL vol[SDIVAG_SURROUND_MAX];
} SDIVAG_SURROUND_VOL_PACK;

/* 16384 * sin(90 degrees * n / 127), no more than 16383 */
static short s_SinTable[128] = {
    0,     202,   405,   607,   810,   1012,  1214,  1416,  1618,  1820,  2021,  2222,  2422,
    2623,  2822,  3022,  3221,  3419,  3617,  3814,  4011,  4207,  4403,  4598,  4792,  4985,
    5178,  5370,  5561,  5751,  5940,  6129,  6316,  6503,  6688,  6873,  7056,  7238,  7420,
    7600,  7779,  7956,  8133,  8308,  8482,  8655,  8826,  8996,  9165,  9332,  9498,  9663,
    9825,  9987,  10147, 10305, 10462, 10617, 10770, 10922, 11073, 11221, 11368, 11513, 11656,
    11798, 11937, 12075, 12211, 12345, 12478, 12608, 12737, 12863, 12988, 13110, 13231, 13349,
    13466, 13580, 13692, 13802, 13911, 14017, 14120, 14222, 14322, 14419, 14514, 14607, 14698,
    14786, 14872, 14956, 15038, 15117, 15194, 15268, 15341, 15411, 15478, 15544, 15606, 15667,
    15725, 15781, 15834, 15885, 15933, 15979, 16023, 16064, 16102, 16138, 16172, 16203, 16232,
    16258, 16282, 16303, 16322, 16338, 16352, 16363, 16372, 16378, 16382, 16383,
};
static int s_iRpcEeToIopRet = 0;
static void (*s_pfPlayStartCB)(int) = 0;
static void (*s_pfPlayEndCB)(int) = 0;
static SDIVAG_SURROUND_VOL_PACK s_SurroundVol;
static SDIVAG_STAT_PACK s_StatPack;

static void *_IopToEeRpcDispatch(unsigned int uiFno, void *pData, int iSize, int *piRetSize)
{
    switch (uiFno & 0x0fff0000) {
    case 0x01000000:
        if (s_pfPlayStartCB && ((int *)pData)[0]) {
            s_pfPlayStartCB(((int *)pData)[0]);
        }
        if (s_pfPlayEndCB && ((int *)pData)[1]) {
            s_pfPlayEndCB(((int *)pData)[1]);
        }
        s_iRpcEeToIopRet = 0;
        break;
    }
    *piRetSize = sizeof(s_iRpcEeToIopRet);
    return &s_iRpcEeToIopRet;
}

static short _Sinf(int theta)
{
    int idx;
    int step;

    while (theta > 2048) {
        theta -= 2048;
    }
    while (theta < 0) {
        theta += 2048;
    }
    idx = (theta & 511) >> 2;
    step = 4 - (theta & 511) % 4;
    switch (theta >> 9) {
    case 0:
        if (idx <= 126) {
            return s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4;
        }
        return s_SinTable[127];
    case 1:
        if (idx > 0) {
            return s_SinTable[127 - idx] +
                   step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4;
        }
        return s_SinTable[127];
    case 2:
        if (idx <= 126) {
            return -(s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4);
        }
        return -s_SinTable[127];
    case 3:
        if (idx > 0) {
            return -(s_SinTable[127 - idx] +
                     step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4);
        }
        return -s_SinTable[127];
    }
    return 0;
}

static short _Cosf(int theta)
{
    int idx;
    int step;

    theta += 512;
    while (theta > 2048) {
        theta -= 2048;
    }
    while (theta < 0) {
        theta += 2048;
    }
    idx = (theta & 511) >> 2;
    step = 4 - (theta & 511) % 4;
    switch (theta >> 9) {
    case 0:
        if (idx <= 126) {
            return s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4;
        }
        return s_SinTable[127];
    case 1:
        if (idx > 0) {
            return s_SinTable[127 - idx] +
                   step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4;
        }
        return s_SinTable[127];
    case 2:
        if (idx <= 126) {
            return -(s_SinTable[idx + 1] + step * (s_SinTable[idx] - s_SinTable[idx + 1]) / 4);
        }
        return -s_SinTable[127];
    case 3:
        if (idx > 0) {
            return -(s_SinTable[127 - idx] +
                     step * (s_SinTable[128 - idx] - s_SinTable[127 - idx]) / 4);
        }
        return -s_SinTable[127];
    }
    return 0;
}

int fssdivagInit(void)
{
    if (!fssdCallRpcVoid(SDIVAG_MODULE, 1, 0x10000)) {
        return 0;
    }
    fssdRegister(SDIVAG_MODULE, _IopToEeRpcDispatch);
    fssdRequireIopToEeRpc();
    return 1;
}

int fssdivagReserveSetup(int iTrack, int iStream)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x40000, iTrack, fsmfstrm_GetIopIndex(iStream));
}

int fssdivagGetReserveSetupResult(int iTrack)
{
    if (iTrack < 0 || iTrack >= SDIVAG_TRACK_MAX) {
        return 0;
    }
    if (s_StatPack.result[iTrack].iResult != -1) {
        return -1;
    }
    return s_StatPack.result[iTrack].iValue;
}

int fssdivagSetPacket(int iPacket)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x50000, iPacket);
}

int fssdivagSetSpuMemory(int iAddr, int iSize)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x60000, iAddr, iSize);
}

int fssdivagPlay(int iTrack)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x70000, iTrack);
}

int fssdivagStop(int iTrack)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x80000, iTrack);
}

int fssdivagPause(int iTrack)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x90000, iTrack);
}

int fssdivagGetChNum(int iTrack)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0xc0000, iTrack);
}

int fssdivagSetChVolume(int iTrack, int iCh, unsigned short usLeftVol, unsigned short usRightVol)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0xa0000, iTrack, iCh, usLeftVol, usRightVol);
}

int fssdivagSetMasterVolume(unsigned short usLeftVol, unsigned short usRightVol)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0xb0000, usLeftVol, usRightVol);
}

int fssdivagSetVolumePack(struct _SDIVAG_SURROUND_VOL_SET *pVolSet, int iNum)
{
    static int Vol_l;
    static int Vol_r;
    int i;
    SDIVAG_VOL *pVol;
    int iVol;
    int iPan;
    struct _SDIVAG_SURROUND_VOL_SET *pSet;

    if (iNum > SDIVAG_SURROUND_MAX) {
        iNum = SDIVAG_SURROUND_MAX;
    }
    s_SurroundVol.iNum = iNum;
    for (i = 0; i < iNum; i++) {
        pSet = &pVolSet[i];
        pVol = &s_SurroundVol.vol[i];
        iPan = pSet->sPan;
        iVol = pSet->sVol;
        if (iPan > 2047) {
            iPan = 2047;
        }
        if (iPan < 0) {
            iPan = 0;
        }
        Vol_l = iVol * _Cosf(iPan) / 16383;
        Vol_r = iVol * _Sinf(iPan) / 16383;
        pVol->sLeftVol = Vol_l;
        pVol->sRightVol = Vol_r;
        pVol->sTrack = pSet->sTrack;
        pVol->sCh = pSet->sCh;
    }
    return fssdCallRpcStruct(SDIVAG_MODULE, 0, iNum * sizeof(SDIVAG_VOL) + sizeof(int), sizeof(int),
                             0xd0000, &s_SurroundVol);
}

void fssdivagUpdateTrackStat(void)
{
    fssdCallRpcStruct(SDIVAG_MODULE, 1, 0, sizeof(s_StatPack), 0xe0000, 0);
    memcpy(&s_StatPack, fssdGetCalledRpcResult(), sizeof(s_StatPack));
}

int fssdivagGetTrackStat(int iTrack)
{
    if (iTrack < 0 || iTrack >= SDIVAG_TRACK_MAX) {
        return -1;
    }
    return s_StatPack.ucStat[iTrack];
}

int fssdivagSetCoreVoice(int iCoreVoice)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0xf0000, iCoreVoice);
}

int fssdivagSetTrackReverb(int iTrack, int iIsOn)
{
    return fssdCallRpc(SDIVAG_MODULE, 0, 0x140000, iTrack, iIsOn);
}

int fssdivagSetDmaChannel(int iChannel)
{
    return fssdCallRpc(SDIVAG_MODULE, 1, 0x100000, iChannel);
}

void fssdivagSetPlayStartCallBack(void (*pFunc)(int))
{
    s_pfPlayStartCB = pFunc;
}

void fssdivagSetPlayEndCallBack(void (*pFunc)(int))
{
    s_pfPlayEndCB = pFunc;
}
