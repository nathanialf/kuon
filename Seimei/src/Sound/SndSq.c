#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "sce/stddef.h"
#include "fslibsdsynth.h"
#include "File.h"
#include "Memory.h"
#include "Snd.h"
#include "SndSq.h"

#define SND_IS_SQ_PORT(Port)                                                                       \
    (HSYN_PORT_SQBGM <= (Port) && (Port) <= HSYN_PORT_SQBGM3) /* derived name */
#define SND_SQ_FILE_NUM 3                                     /* derived name */
#define SND_SQ_VOLUME_MAX 127                                 /* derived name */
#define SND_SQ_FADE_STEP 2                                    /* derived name */

typedef struct {
    char appname[4];
    unsigned int filesize;
    unsigned int filenum;
    unsigned short alignsize;
    unsigned char dummy1[2];
} BIND_HEAD; /* derived name */

typedef struct {
    unsigned int dataOffset;
    unsigned int filesize;
} BIND_FILE_INFO; /* derived name */

typedef struct {
    unsigned char sq_now;
    unsigned char ucVolMaster[SND_SQSONG_MAX];
    unsigned char ucVol[SND_SQSONG_MAX];
} SND_SQ_MNG; /* derived name */

typedef enum {
    _PREPARE_STATUS_BANKSYNC,
    _PREPARE_STATUS_ADDSQ,
    _PREPARE_STATUS_ADDSQ1,
    _PREPARE_STATUS_ADDSQ1_SYNC,
    _PREPARE_STATUS_ADDSQ2,
    _PREPARE_STATUS_ADDSQ2_SYNC,
    _PREPARE_STATUS_ADDSQ3,
    _PREPARE_STATUS_ADDSQ3_SYNC,
    _PREPARE_STATUS_END
} PREPARE_STATUS; /* derived name */

static void *s_pSqReadAddr = NULL;
static SND_SQ_MNG s_Mng = {0, {127, 127, 127, 127}, {127, 127, 127, 127}};
static BIND_FILE_INFO *s_pFileInfo[SND_SQ_FILE_NUM] = {NULL, NULL, NULL};
static PREPARE_STATUS s_PrepareStatus = _PREPARE_STATUS_END;

static void _VolSet(SND_PORT Port);

void SND_SqInit(void)
{
    int i;
    SND_SQSONG *pSqSong;
































































    s_Mng.sq_now = 0;


    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->aSqSong); i++) {

        pSqSong = &g_pSndMng->aSqSong[i];

        pSqSong->sid = -1;
        pSqSong->bid = -1;
        pSqSong->PlayId = 0;
        pSqSong->sq_fade = 0;
        pSqSong->sq_vol = SND_SQ_VOLUME_MAX;
        pSqSong->sCalcedVol = 32767;
    }

    s_Mng.ucVolMaster[0] = s_Mng.ucVolMaster[1] = s_Mng.ucVolMaster[2] = s_Mng.ucVolMaster[3] =
        SND_SQ_VOLUME_MAX;


    s_Mng.ucVol[0] = s_Mng.ucVol[1] = s_Mng.ucVol[2] = s_Mng.ucVol[3] = SND_SQ_VOLUME_MAX;



}










void SND_SqPrepare(void)
{
    BIND_HEAD *pHead = s_pSqReadAddr;
    unsigned int i;


    if (pHead == NULL)
        return;

    if (g_pSndMng == NULL) {
        s_PrepareStatus = _PREPARE_STATUS_END;
        return;
    }


    if (pHead->filenum != SND_SQ_FILE_NUM) {
        s_PrepareStatus = _PREPARE_STATUS_END;
        return;
    }

    for (i = 0; i < pHead->filenum; i++) {
        if (i == 0)
            s_pFileInfo[i] = (BIND_FILE_INFO *)((char *)pHead + sizeof(BIND_HEAD));
        else
            s_pFileInfo[i] = s_pFileInfo[i - 1] + 1;

        s_pFileInfo[i]->dataOffset += (unsigned int)pHead;
    }


    g_pSndMng->aSqSong[0].bid =
        fssdsynthAddBankFromEE2(0, (char *)s_pFileInfo[0]->dataOffset, s_pFileInfo[0]->filesize,
                                (char *)s_pFileInfo[1]->dataOffset, s_pFileInfo[1]->filesize, 0);






    if (g_pSndMng->aSqSong[0].bid < 0 || g_pSndMng->aSqSong[0].bid >= FSSD_SYNTH_BANK_MAX) {
        s_PrepareStatus = _PREPARE_STATUS_END;
        return;
    }


    s_Mng.sq_now = 0;

    s_PrepareStatus = _PREPARE_STATUS_BANKSYNC;
}









int SND_SqPrepareStatus(void)
{ FSSD_SYNTH_TRANSBANK TransBank; int iNum; SND_SQSONG *pSqSong; int iSqAddrOnIopMemory;
    if (s_PrepareStatus == _PREPARE_STATUS_END) {


        if (s_pSqReadAddr) {
            MemFree(s_pSqReadAddr);
            s_pSqReadAddr = NULL;
        }

        return 0;
    }

    switch (s_PrepareStatus) {

    case _PREPARE_STATUS_BANKSYNC:

        TransBank = fssdsynthTransBankStatus();
        if (TransBank == FSSD_SYNTH_TRANSBANK_EXECUTE) break;
        if (TransBank == FSSD_SYNTH_TRANSBANK_ERROR) {
            s_PrepareStatus = _PREPARE_STATUS_END;

            break;
        }
        s_PrepareStatus++;
        break;



    case _PREPARE_STATUS_ADDSQ:
        g_pSndMng->aSqSong[0].sid =
            fssdsynthAddSqFromEE(0, g_pSndMng->aSqSong[0].bid, (char *)s_pFileInfo[2]->dataOffset,
                                 s_pFileInfo[2]->filesize);




        if (!FSSD_SYNTH_IS_SQ(g_pSndMng->aSqSong[0].sid)) {

            s_PrepareStatus = _PREPARE_STATUS_END;
            break;
        }

        s_PrepareStatus++;
        break;



    case _PREPARE_STATUS_ADDSQ1:
    case _PREPARE_STATUS_ADDSQ2:
    case _PREPARE_STATUS_ADDSQ3:
        iNum = (int)(unsigned int)s_PrepareStatus / 2;
        pSqSong = &g_pSndMng->aSqSong[iNum];


        iSqAddrOnIopMemory = fssdsynthGetSqAddrOnIopMemory(g_pSndMng->aSqSong[0].sid);
        if (iSqAddrOnIopMemory == 0) {

            s_PrepareStatus = _PREPARE_STATUS_END;
            break;
        }


        pSqSong->sid = fssdsynthAddSqFromIOP(iNum, g_pSndMng->aSqSong[0].bid,
                                             (char *)iSqAddrOnIopMemory, s_pFileInfo[2]->filesize);






        if (!FSSD_SYNTH_IS_SQ(pSqSong->sid)) {

            s_PrepareStatus = _PREPARE_STATUS_END;
            break;
        }

        s_PrepareStatus++;
        break;


    case _PREPARE_STATUS_ADDSQ1_SYNC:
    case _PREPARE_STATUS_ADDSQ2_SYNC:
    case _PREPARE_STATUS_ADDSQ3_SYNC:
        if (fssdsynthSifTransSync())
            if (fssdsynthGetTransStatus(0))
                s_PrepareStatus++;
        break;
    }

    return 1;
}
























void SND_SqRemove(void)
{
    int i;

    if (g_pSndMng == NULL)
        return;

    for (i = HSYN_PORT_SQBGM; i <= HSYN_PORT_SQBGM3; i++) {
        SND_SqStop(i);
    }


    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->aSqSong); i++) {
        if (FSSD_SYNTH_IS_SQ(g_pSndMng->aSqSong[i].sid)) {
            if (i == 0) {
                fssdsynthRemoveSq(g_pSndMng->aSqSong[i].sid);
                sceGsSyncV(0);
                sceGsSyncV(0);
            } else
                fssdsynthRemoveSqNoRelease(g_pSndMng->aSqSong[i].sid);
        }
    }


    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->aSqSong); i++) {
        if (g_pSndMng->aSqSong[i].bid >= 0 && g_pSndMng->aSqSong[i].bid < FSSD_SYNTH_BANK_MAX) {
            fssdsynthRemoveBank(g_pSndMng->aSqSong[i].bid);
            sceGsSyncV(0);
            sceGsSyncV(0); }
    }


    SND_SqInit();
}






void SND_SqStop(SND_PORT Port)
{
    unsigned char ucWork = 1;

    SND_CHECK_VOID(SND_IS_SQ_PORT(Port));


    SND_CHECK_VOID(FSSD_SYNTH_IS_SQ(g_pSndMng->aSqSong[Port].sid));

    ucWork <<= Port;
    if (ucWork & s_Mng.sq_now) {
        fssdsynthStopSq(g_pSndMng->aSqSong[Port].sid);
        s_Mng.sq_now &= ~ucWork;
    }
}







void SND_SqManageProc(void)
{
    int i;
    int flag;
    SND_SQSONG *pSqSong;
    if (g_pSndMng == NULL)
        return;


    if (s_Mng.sq_now == 0)
        return;
    flag = fssdsynthCheckSqEosAll();

    for (i = 0; i < SND_ARRAY_NUM(g_pSndMng->aSqSong); i++) {


        pSqSong = &g_pSndMng->aSqSong[i];

        if (pSqSong->sid < 0) continue;
        if (!(s_Mng.sq_now & (1 << i)))
            continue;

        _VolSet(i);

        if (!(s_Mng.sq_now & (1 << i)))
            continue;

        if (flag & (1 << i))
            continue;


        SND_SqStop(i);
        SND_SqPlay(i, pSqSong->PlayId);





    }
}









int SND_SqPlay(SND_PORT Port, int iBlockNum)
{
    SND_SQSONG *pSqSong = &g_pSndMng->aSqSong[Port];

    SND_CHECK(g_pSndMng != NULL, 1);
    SND_CHECK(SND_IS_SQ_PORT(Port), 1);

    if (fssdsynthPlaySq(pSqSong->sid, iBlockNum, 1) == 0) {

        s_Mng.sq_now |= 1 << (int)Port;


        pSqSong->PlayId = iBlockNum;


        pSqSong->sq_vol = s_Mng.ucVol[Port] = s_Mng.ucVolMaster[Port];

        pSqSong->sq_fade = 0;
        pSqSong->sCalcedVol = 32767;

        _VolSet(Port);

        return 0;
    }

    return 1;
}







void SND_SqSetVolume(int iVolume)
{
    SND_CLAMP(iVolume, 0, SND_SQ_VOLUME_MAX)

    g_pSndMng->ucSqVolume = iVolume;
}









void SND_SqFadeStart(SND_PORT Port, SND_SQSONG_FADE Fade)
{
    int iFadeNum = SND_SQ_FADE_STEP;

    SND_CHECK_VOID(g_pSndMng != NULL);
    SND_CHECK_VOID(SND_IS_SQ_PORT(Port));

    if (s_Mng.sq_now & (1 << Port)) {
        switch (Fade) {

        case SND_SQSONG_FADE_OUT:
            s_Mng.ucVol[Port] = 1;
            iFadeNum *= -1;
            break;
        case SND_SQSONG_FADE_IN:
            g_pSndMng->aSqSong[Port].sq_vol = 1;
            s_Mng.ucVol[Port] = s_Mng.ucVolMaster[Port];
            break;
        default:
            return;
        }
        g_pSndMng->aSqSong[Port].sq_fade = iFadeNum;
    }
}








static void _VolSet(SND_PORT Port)
{
    SND_SQSONG *pSqSong = &g_pSndMng->aSqSong[Port];
    signed short sCalcedVol;
    SND_CHECK_VOID(g_pSndMng != NULL);
    SND_CHECK_VOID(SND_IS_SQ_PORT(Port));


    if (s_Mng.sq_now & (1 << Port)) {


        if (pSqSong->sq_vol > s_Mng.ucVol[Port]) {
            pSqSong->sq_vol -= SND_SQ_FADE_STEP;
            if (pSqSong->sq_vol < s_Mng.ucVol[Port])


                pSqSong->sq_vol = s_Mng.ucVol[Port];
        } else {
            if (pSqSong->sq_vol < s_Mng.ucVol[Port]) {
                pSqSong->sq_vol += SND_SQ_FADE_STEP;
                if (pSqSong->sq_vol > s_Mng.ucVol[Port]) pSqSong->sq_vol = s_Mng.ucVol[Port];
            }


        }



        sCalcedVol = (unsigned char)(127.0f * ((float)pSqSong->sq_vol * (float)g_pSndMng->ucSqVolume / 127.0f) /
                                     127.0f);
        if (pSqSong->sCalcedVol != sCalcedVol) {
            pSqSong->sCalcedVol = sCalcedVol;
            fssdsynthSqVolume(pSqSong->sid, pSqSong->sCalcedVol); }
    }

}









void SND_SqVolSetValue(SND_PORT Port, int iVol)
{
    SND_CHECK_VOID(g_pSndMng != NULL);
    SND_CHECK_VOID(SND_IS_SQ_PORT(Port));

    if (s_Mng.sq_now & (1 << Port)) {

        s_Mng.ucVol[Port] = s_Mng.ucVolMaster[Port] = iVol;
    }
}























void SND_SqLoadSqFromFile(char *pFileName)
{

    if (pFileName) {


        FileRead(pFileName, -1, (unsigned char **)&s_pSqReadAddr, 0, 0, FILETYPE_SQ, 64);
    }







}
