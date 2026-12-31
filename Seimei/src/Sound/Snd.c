#include "sce/libpc.h"
#include "sce/libsdr.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"
#include "fslibsd.h"
#include "fslibsdsynth.h"
#include "DrawMng.h"
#include "File.h"
#include "Memory.h"
#include "Snd.h"
#include "SndReverb.h"
#include "SndSq.h"
#include "SndVoice.h"
#include "VagStm.h"

#define SND_FILE_BLOCK_NUM 8 /* derived name */

/* the head of a sound file (.sec) */
typedef struct {
    int bgmid;
    int bgmtype;
    int boffs[SND_FILE_BLOCK_NUM];
    int bsize[SND_FILE_BLOCK_NUM];
    int iNum;
    char reserved[52];
} SEC_HEAD; /* derived name */

typedef struct {
    char cPort;
    char cBank;
    char cDmy[14];
    void *pHd;
    unsigned int uiHdSize;
    void *pBd;
    unsigned int uiBdSize;
} SE_DATA; /* derived name */

/* the sample chunks of a sound bank's head */
typedef struct {
    unsigned int Creator;
    unsigned int Type;
    unsigned int chunkSize;
    unsigned int maxVagInfoNumber;
    unsigned int vagInfoOffsetAddr[0];
} VAG_INFO_CHUNK; /* derived name */

typedef struct {
    unsigned int vagOffsetAddr;
    unsigned short vagSampleRate;
    unsigned char vagAttribute;
    unsigned char dmy;
} VAG_INFO_PARAM; /* derived name */

#define SND_IS_BANK(id) ((id) >= 0 && (id) < FSSD_SYNTH_BANK_MAX) /* derived name */

static int *s_pSec = NULL;
SND_MNG *g_pSndMng = NULL;
int g_SndProcCounter = 0;
int g_SndProcCounterMax = 0;
int g_SndProcDcacheMiss = 0;
int g_SndProcDcacheMissMax = 0;
SND_MNG SoundManageData;

static void _ClearIdTable(SE_KIND SeKind);
static void _RemoveBank(SE_KIND SeKind);
static void _AllSeOff(void);
static void MakeBankInfo(SE_KIND SeKind, void *pHd);
static int _TransBankData_EE2SPU(SE_DATA *pSeData);

static void _SetListener(sceVu0FVECTOR *fvPosPtr, sceVu0FVECTOR *fvAngPtr,
                         sceVu0FMATRIX *fmMatPtr) /* derived name */
{
    g_pSndMng->Listener.fvListenerPosPtr = fvPosPtr;
    g_pSndMng->Listener.fvListenerAngPtr = fvAngPtr;
    g_pSndMng->Listener.fmListenerMatPtr = fmMatPtr;
}



int SND_Init(void)
{
    int ii;

    SND_CHECK(g_pSndMng == NULL, -1);

    g_pSndMng = &SoundManageData;
    memset(g_pSndMng, 0, sizeof(SND_MNG));


    sceSdRemoteInit();


    if (fssdIsInited()) { fssdCleanup(); }
    fssdInit();


    fssdsynthInit();
    fssdsynthAddSpu2MemoryBlock(0, 0x5010, 0x1daf70);
    fssdsynthAddSpu2MemoryBlock(1, 0x1f0000, 0x9020);
    fssdsynthAssociateSpu2MemBlockIdWithPort(0, 0xffff);
    fssdsynthAssociateSpu2MemBlockIdWithPort(1, 0x20);


    fssdsynthSetCoreAttr(SD_C_SPDIF_MODE, SD_SPDIF_MEDIA_DVD);


    for (ii = 0; ii < SE_KIND_MAX; ii++) {
        _ClearIdTable(ii);
    }


    SND_VoiceInitMng();


    SND_SqInit();







    g_pSndMng->Param.panlim = 20.0f;
    g_pSndMng->Param.zofs = 0.0f;
    g_pSndMng->Param.dopp = 1;
    g_pSndMng->Param.range = 1.0f;
    g_pSndMng->calloff = 0;
    g_pSndMng->ucVoiceCnt = 0;


    SND_SetVol(SND_VOLKIND_MASTER, 127);
    SND_SetVol(SND_VOLKIND_BGM, 127);
    SND_SetVol(SND_VOLKIND_SQ, 127);
    SND_SetVol(SND_VOLKIND_SE, 127);


    g_pSndMng->usVolumeFadeOutFrame = 30;


    for (ii = 0; ii < SND_ARRAY_NUM(g_pSndMng->Handle); ii++) {
        g_pSndMng->Handle[ii] = -1;
    }


    memset(g_pSndMng->aBankInfo, 0, sizeof(g_pSndMng->aBankInfo));


    SND_InitReverb();

    fssdsynthSystemStart();
    fssdsynthSetMVolume(16383);


    fssdsynthSetStereo();
    for (ii = 0; ii < SND_ARRAY_NUM(g_pSndMng->Handle); ii++) {
        fssdsynthDefineSeStream(HSYN_PORT_SE_0 + ii, 0);
    }

    SND_SetMode(SND_MODE_SURROUND);


    _SetListener(&lpDrawMng->camPos, &lpDrawMng->camAng, &lpDrawMng->wvMat);

    return 0;
}





int SND_InitLoad(void)
{




    SND_LoadRandSeFromFile("sound\\kuon.segprj");
    return 0;
}














void SND_RebootSpu2(void) {}
























int SND_Update(void)
{
    int control;
    unsigned short usVolume;

    control = SCE_PC_U0 | SCE_PC0_CPU_CYCLE;
    control |= SCE_PC_U1 | SCE_PC1_DCACHE_MISS;
    control |= SCE_PC_CTE;
    scePcStart(control, 0, 0);



    if (g_pSndMng->bfMasterVolume) {
        usVolume = g_pSndMng->ucMasterVolume;

        usVolume *= 129;
        fssdsynthSetMVolume(usVolume);

        g_pSndMng->bfMasterVolume = 0;
    }


    SND_SqManageProc();


    g_pSndMng->ucVoiceCnt = 0;
    SND_VoiceProc();
    fssdsynthSeFlush();
    fssdsynthUpdateSeState();






    SND_ReverbProc();


    UpdateVagStm();


    scePcStop();

    fssdsynthUpdateVoiceInfo();

    asm volatile("mfpc %0, 0" : "=r"(g_SndProcCounter));
    if (g_SndProcCounterMax < g_SndProcCounter) { g_SndProcCounterMax = g_SndProcCounter; }
    asm volatile("mfpc %0, 1" : "=r"(g_SndProcDcacheMiss));
    if (g_SndProcDcacheMissMax < g_SndProcDcacheMiss) { g_SndProcDcacheMissMax = g_SndProcDcacheMiss; }






    return 0;
}






void SND_SetMode(SND_MODE mode)
{
    SND_CHECK_VOID(g_pSndMng != NULL);
    SND_CHECK_VOID(SND_MODE_MONO <= mode && mode <= SND_MODE_SURROUND);

    g_pSndMng->SndMode = mode;
}







void SND_RemoveSound(void)
{
    int i;
    unsigned short sVol;



    for (i = 0; i < g_pSndMng->usVolumeFadeOutFrame; i++) {

        sVol = 16383 / g_pSndMng->usVolumeFadeOutFrame * (g_pSndMng->usVolumeFadeOutFrame - i);




        fssdSetMasterVolume(0, sVol, sVol);
        fssdSetMasterVolume(1, sVol, sVol);
        sceGsSyncV(0);
    }








    for (i = HSYN_PORT_SQBGM; i <= HSYN_PORT_SQBGM3; i++) {
        SND_SqStop(i);
    }


    _AllSeOff();


    SND_SetReverbOff();


    for (i = SE_KIND_2; i < SE_KIND_MAX; i++) {


        _ClearIdTable(i);
        _RemoveBank(i);
    }


    SND_VoiceInitMng();


    fssdSetMasterVolume(0, 16383, 16383);
    fssdSetMasterVolume(1, 16383, 16383);
}

































































void SND_RemoveSec(SE_KIND SeKind)
{


    SND_VoiceOffSeKind(SeKind);
    fssdsynthSeFlush();


    fssdsynthPortSoundOff((unsigned int)SeKind + HSYN_PORT_SE_0);
    fssdsynthSeFlush();

    _ClearIdTable(SeKind);
    _RemoveBank(SeKind);
}








void SND_SetVol(SND_VOLKIND SndVolume, unsigned char ucVol)
{
    if (g_pSndMng) {

        SND_CLAMP(ucVol, 0, 127)

        switch (SndVolume) {

        case SND_VOLKIND_MASTER:
            g_pSndMng->ucMasterVolume = ucVol;
            g_pSndMng->bfMasterVolume = 1;
            break;
        case SND_VOLKIND_BGM:
            g_pSndMng->ucBgmVolume = ucVol;
            break;
        case SND_VOLKIND_SQ:
            g_pSndMng->ucSqVolume = ucVol;
            break;
        case SND_VOLKIND_SE:
            g_pSndMng->ucSeVolume = ucVol;


            break;
        }
    }
}







unsigned char SND_GetVol(SND_VOLKIND SndVolume)
{
    unsigned char ucVolume = 127;

    SND_CHECK(g_pSndMng != NULL, 127);

    switch (SndVolume) {

    case SND_VOLKIND_MASTER:
        ucVolume = g_pSndMng->ucMasterVolume;
        break;
    case SND_VOLKIND_BGM:
        ucVolume = g_pSndMng->ucBgmVolume;
        break;
    case SND_VOLKIND_SQ:
        ucVolume = g_pSndMng->ucSqVolume;
        break;
    case SND_VOLKIND_SE:
        ucVolume = g_pSndMng->ucSeVolume;



        break;
    }

    return ucVolume;
}











int SND_LoadSecFromFile(SE_KIND SeKind, char *pFileName)
{
    static void *pDmy[SE_KIND_MAX];


    SND_CHECK(pFileName != NULL, -1);
    SND_CHECK(SeKind < SE_KIND_MAX, -1);


    SND_CHECK(g_pSndMng->Handle[SeKind] == -1, -1);







    pDmy[SeKind] = (void *)-1;
    FileRead(pFileName, -1, (unsigned char **)&pDmy[SeKind], 0, SeKind, FILETYPE_SEC, 64);


    return 0;
}
















int SND_LoadSecFromFileInMemory(SE_KIND SeKind, void *pSec)
{
    SE_DATA SeData = {SeKind + HSYN_PORT_SE_0};
    SEC_HEAD *pSecHead;
    unsigned short *pIdTable;





    pSecHead = pSec;

    s_pSec = pSec;


    SND_CHECK(pSec != NULL, -1);
    SND_CHECK(SeKind < SE_KIND_MAX, -1);
    SND_CHECK(pSecHead != NULL, -1);



    if (SND_IS_BANK(g_pSndMng->Handle[SeKind])) {
        _RemoveBank(SeKind);
    }


    SeData.uiHdSize = pSecHead->bsize[0];
    SND_CHECK(SeData.uiHdSize != 0, -1);
    SeData.uiBdSize = pSecHead->bsize[1];
    SND_CHECK(SeData.uiBdSize != 0, -1);


    SeData.pHd = (char *)pSecHead + pSecHead->boffs[0];
    SeData.pBd = (char *)pSecHead + pSecHead->boffs[1];

    g_pSndMng->Handle[SeKind] = _TransBankData_EE2SPU(&SeData);
    SND_CHECK(g_pSndMng->Handle[SeKind] >= 0, -1);

    MakeBankInfo(SeKind, SeData.pHd);


    _ClearIdTable(SeKind);

    pIdTable = (unsigned short *)((char *)pSecHead + pSecHead->boffs[2]);
    if (pIdTable) {
        memcpy(g_pSndMng->aaIdTable[SeKind], pIdTable, pSecHead->iNum * sizeof(unsigned short));
    }


    return 0;
}























static void MakeBankInfo(SE_KIND SeKind, void *pHd)
{
    VAG_INFO_CHUNK *pVagInfo;


    SND_BANK_INFO *pBankInfo = &g_pSndMng->aBankInfo[SeKind];
    SND_BANK_PARAM *pParam;
    int i;
    VAG_INFO_PARAM *pVagParam;
    SND_CHECK_VOID(pHd != NULL);


    memset(pBankInfo, 0, sizeof(SND_BANK_INFO));



    /* the sample chunk's offset in the bank's head */
    pVagInfo = (VAG_INFO_CHUNK *)((char *)pHd + *(unsigned int *)((char *)pHd + 48));


    pBankInfo->uiProgNum = pVagInfo->maxVagInfoNumber;

    for (i = 0, pParam = pBankInfo->aParam; i <= pVagInfo->maxVagInfoNumber; i++, pParam++) {

        pVagParam = (VAG_INFO_PARAM *)((char *)pVagInfo + pVagInfo->vagInfoOffsetAddr[i]);


        pParam->usFreq = pVagParam->vagSampleRate;


        if (pVagParam->vagAttribute == 0) {
            pParam->ucLoop = 0; } else

            pParam->ucLoop = 1;
    }
}

static int _TransBankData_EE2SPU(SE_DATA *pSeData)
{
    int iMngId;

























    iMngId = fssdsynthAddBankFromEE2(pSeData->cPort, pSeData->pHd, pSeData->uiHdSize, pSeData->pBd,
                                     pSeData->uiBdSize, pSeData->cBank);
    /*
     * The report of a failed transfer. The image shows it by its size only: the function is called
     * where a shorter one is expanded, and the compiler's numbers have room for one if.
     */
    if (iMngId < 0) {
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
        DEBUG_PRINT();
    }

    return iMngId;
}

static void _ClearIdTable(SE_KIND SeKind) /* derived name */
{
    int i;

    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->aaIdTable[SeKind]); i++) {
        g_pSndMng->aaIdTable[SeKind][i] = 0xffff;
    }
}

static void _RemoveBank(SE_KIND SeKind) /* derived name */
{
    if (SeKind < SE_KIND_MAX && SND_IS_BANK(g_pSndMng->Handle[SeKind])) {
        fssdsynthRemoveBank(g_pSndMng->Handle[SeKind]);
        g_pSndMng->Handle[SeKind] = -1;
    }
}

static void _AllSeOff(void) /* derived name */
{
    int i;

    SND_VoiceOffAll();
    fssdsynthSeFlush();
    sceGsSyncV(0);
    for (i = 0; i < SE_KIND_MAX; i++) {
        fssdsynthPortSoundOff(HSYN_PORT_SE_0 + i);
    }
    fssdsynthSeFlush();
}













sceVu0FMATRIX *SND_GetListenerMatPtr(void)
{
    return g_pSndMng->Listener.fmListenerMatPtr;
}





























void SND_ReleaseBunk(void)
{
    if (s_pSec) {

        MemFree(s_pSec);
        s_pSec = NULL;
    }
}
