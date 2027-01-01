#include "sghMain.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Main.h"
#include "Sound/VagStm.h"
#include "sce/eekernel.h"
#include "sgh.h"
#include "sghDraw.h"
#include "sghMode.h"
#include "sghMsg.h"
#include "sghPad.h"

static void sghInitGameInfo(void) /* derived name */
{
    SGHINFO *pInfo = sghGetGameInfo();

    pInfo->ctrlID = SGH_CTRL_PLAY;
    pInfo->modeID = 0;
    pInfo->dbgID = 0;
    pInfo->gameID = 0;
    pInfo->anWin_num[0] = 0;
    pInfo->anWin_num[1] = 0;
}

static int sghIsEnd(void) /* derived name */
{
    if (sghGetGameInfo()->ctrlID == SGH_CTRL_END)
    {
        return 1;
    }
    return 0;
}













int sghMainLoop(void)
{

    int BgmStat = CheckVagStmState(5);
    int bBgmOn = 0;
    if (BgmStat == 1 || BgmStat == 2 || BgmStat == 3 || BgmStat == 4)
    {



        bBgmOn = 1;
    }




    sghInitGameInfo();





    while (1)
    {
        if (!bBgmOn)
        {
            if (CheckVagStmState(5) == 0)
            {
                PlayGeneralVagStm(1);
                bBgmOn = 1;
            }
        }


        ClearTime();
        GameSt.SystemCounter++;

        KickMdlPacket();


        sghMode_Execute();


        if (sghIsEnd())
        {
            break;
        }
        sghPad_Execute();


        DrawCalcView();







        sghDraw();

        sghMsg_Execute();



        SND_Update();














        DrawFrameFilter();

        DrawSynch();
        lpDrawMng->frameTime = GetTime();
        FlushCache(0);

    }

    return 1;
}
