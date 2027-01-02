#include "MultiStm.h"
#include "sce/libcdvd.h"
#include "sce/string.h"
#include "Sound/VagStm.h"
#include "fsmfstrm.h"

typedef struct {
    int InfoIndex;
} STM_MNG; /* derived name */

static STM_MNG StmMng[7];
static char StmThreadBuf[2048] __attribute__((aligned(64)));

static void StmReadEndCallBack(int StmIndex);
static void StmReadErrCallBack(int StmIndex, int Error);


















void InitMultiStm(void)
{
    int i;
    CdRMode CdRMode = {0};


    memset(StmMng, 0, sizeof(StmMng));


    fsmfstrm_Init();


    fsmfstrm_ThreadInit(StmThreadBuf, sizeof(StmThreadBuf), 48);


    fsmfstrm_DmaInit();

    fsmfstrm_AllocDmaBuffer(32 * 1024);


    fsmfstrm_SetReadEndCallBack(StmReadEndCallBack);
    fsmfstrm_SetReadErrorCallBack(StmReadErrCallBack);


    fsmfstrm_SetReadPacketSize(64 * 1024);

    for (i = 0; i < 7; i++)
    {
        StmMng[i].InfoIndex = fsmfstrm_AllocStream(64 * 1024);


        fsmfstrm_SetReloadSize(StmMng[i].InfoIndex, 32 * 1024);



        fsmfstrm_SetCdRMode(StmMng[i].InfoIndex, &CdRMode);
    }


    CdRMode.spindlctrl = 1;
    fsmfstrm_SetCdRMode(StmMng[0].InfoIndex, &CdRMode);
    fsmfstrm_SetReloadSize(StmMng[0].InfoIndex, 64 * 1024);
}






static void StmReadEndCallBack(int StmIndex)
{

    fsmfstrm_FreeStreamBuffer(StmIndex);

    fsmfstrm_DetachFileSector(StmIndex);


}






static void StmReadErrCallBack(int StmIndex, int Error)
{



    if (StmIndex > 0 && StmIndex < 7)
    {
        if (Error == SCECdErTRMOPN)
        {
            SetVagStmFade(0, VAGSTM_FADE_OUT, 10);
            SetVagStmFade(1, VAGSTM_FADE_OUT, 10);
            SetVagStmFade(2, VAGSTM_FADE_OUT, 10);
            SetVagStmFade(3, VAGSTM_FADE_OUT, 10);
            SetVagStmFade(4, VAGSTM_FADE_OUT, 10);
            SetVagStmFade(5, VAGSTM_FADE_OUT, 10);
        }
        else
        {
            SetVagStmFade(0, VAGSTM_FADE_PLAY, 60);
            SetVagStmFade(1, VAGSTM_FADE_PLAY, 60);
            SetVagStmFade(2, VAGSTM_FADE_PLAY, 60);
            SetVagStmFade(3, VAGSTM_FADE_PLAY, 60);
            SetVagStmFade(4, VAGSTM_FADE_PLAY, 60);
            SetVagStmFade(5, VAGSTM_FADE_PLAY, 60);
        }
    }
}
