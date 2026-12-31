#include "MiniGame.h"
#include "../Anim.h"
#include "../DrawMng.h"
#include "../Main.h"
#include "../Model.h"
#include "../PointLight.h"
#include "../SandEffect.h"
#include "../Sound/VagStm.h"
#include "Dizzy.h"
#include "Draw.h"
#include "GameFunc.h"
#include "MGAnime.h"
#include "MGFont.h"
#include "MGInit.h"
#include "MGLoad.h"
#include "MGPad.h"
#include "TMKSpriteInit.h"
#include "sce/eekernel.h"
#include "sce/eestruct.h"
#include "sce/libgraph.h"
#include "Filter.h"
#include "Game.h"
#include "KuonMsg.h"
#include "Mirror.h"
#include "Snd.h"
#include "TexEffect.h"
#include "TmpMenu.h"
#include "sghMain.h"
#include "sce/libvu0.h"

#define MDL_NUM 770   /* derived name */
#define MDL_TOP 48    /* derived name: the first model the minigame moves and draws */
#define MDL_PIECE 161 /* derived name: the first of the thirty pieces */
#define MDL_DICE 211  /* derived name: the first of the two dice */
#define PIECE_NUM 30  /* derived name */
#define DICE_NUM 2    /* derived name */

/* MGPRCSTATUS.ctrlID */
#define CTRL_MENU 0 /* derived name */
#define CTRL_TMK 1  /* derived name */
#define CTRL_SGH 2  /* derived name */

static MG_SPRITE_DRAW g_stSpriteDraw;
static MGPIECETBL g_PieceTable[24];
static unsigned char g_DiceNum[2];
static MGPRCSTATUS g_PrcStatus;

#ifndef VERSION_JPN
/* The messages of the sugoroku screen (sgh/sghMsg.c). */
unsigned short **gsHdOrderSerMsg;
unsigned short **gsHdPlayerName[2][2];
unsigned short **gsHdNowPlayerMsg[2][2];
unsigned short **gsOrderEndMsg[2][2];
unsigned short **gsOrderRetryMsg;
unsigned short **gsHelpTurnRestMsg;
unsigned short **gsScoreMsg[2][3];
unsigned short **gsReplayMsg[3];
unsigned short **gsGameEndMsg[3];
unsigned short **gsHelpKakunin;
unsigned short **gsHelpDiceCast;
unsigned short **gsHelpChoiKoma;
unsigned short **gsHelpChoiDice;
#endif

static void MenuFunc(void);
static void TMKFunc(void);



























MGPRCSTATUS *GetMGPrcStatus(void)
{
    return &g_PrcStatus;
}






MG_SPRITE_DRAW *GetSpriteDraw(void)
{
    return &g_stSpriteDraw;
}







MGPIECETBL *GetPieceTable(void)
{
    return g_PieceTable;
}







unsigned char *GetDiceNum(void)
{
    return g_DiceNum;
}



















void InitMiniGameData(void)
{

    MG_SPRITE_DRAW TextureInfo = {0};
    sceVu0FVECTOR col = {0};
    sceVu0FVECTOR pos = {0.8f, 10.0f, 0.0f, 1.0f};




    GameSt.ControlMode = 0;
    GameSt.Pause = 0;


    InitMirror();


    InitSandEffect();


    InitTextureScroll();


    InitDizzyFilter();





    InitTVEffect();


    KnMsgMng_MsgAllClear();

    TmpMenuMng_SetUDBlackDraw(&g_TmpMenuMng, TMP_MENU__UDDRAW_ORDER__OFF_FORCE);


    GameSt.PeepMask = 0;







    InitPointLight();


    MGInitPieceTbl(g_PieceTable);


    MGInitMdlInfo();


    MGInitCamData();


    MGLoadSetTexId(&TextureInfo);


    MGInitTexInfo(&g_stSpriteDraw, &TextureInfo);


    GameSt.sceneNo = 0;


    SND_SetMode(2);


    MGInitTopMenu();


    GameSt.ControlMode = 0;


    SetPointLightOn(3, col, 10.0f);
    UpdatePointLightPos(3, pos);








}






void ResetMiniGameData(void)
{

    MGInitCamData();


    MGInitControl();


    g_PrcStatus.ctrlID = CTRL_MENU;
    g_PrcStatus.sgmodeID = 0;
}


















int MiniGameLoop(void)
{

    SetLoopOutFlag(0);


    while (1)
    {
        if (GetLoopOutFlag())
            break;
        switch (g_PrcStatus.ctrlID)
        {
        case CTRL_MENU:






            if (CheckVagStmFade(5))
                SetVagStmFade(5, 0, 15);
            else
                PlayGeneralVagStm(2);



            MenuFunc();





            SetVagStmFade(5, 1, 15);


            break;



        case CTRL_TMK:
            if (CheckVagStmFade(0))
                SetVagStmFade(0, 0, 15);
            else
                PlayBgmVagStm(0, 1);



            TMKFunc();




            SetVagStmFade(0, 1, 15);



            break;



        case CTRL_SGH:
            if (CheckVagStmFade(0))
                SetVagStmFade(0, 0, 15);
            else
                PlayBgmVagStm(0, 1);







            sghMainLoop();


            GameSt.sceneNo = 76;
            g_PrcStatus.ctrlID = CTRL_MENU;
            MGInitControl();




            SetVagStmFade(0, 1, 15);






            break;
        }
    }






    MGFreeMdlInfo();

    return 0;
}







static void MenuFunc(void)
{ int BgmStat;
    int bBgmOn;
    BgmStat = CheckVagStmState(5);
    bBgmOn = 0;
    if (BgmStat == 1 || BgmStat == 2 || BgmStat == 3 || BgmStat == 4)
    {



        bBgmOn = 1;
    }

    while (1)
    {
        ClearTime();
        GameSt.SystemCounter++;


        if (!bBgmOn)
        {
            if (CheckVagStmState(5) == 0)
            {
                PlayGeneralVagStm(2);
                bBgmOn = 1;
            }
        }


        KickMdlPacket();


        MGPadCtrl();


        if (GetLoopOutFlag())
        {
            break; }
        if (GameSt.sceneNo == 8 || GameSt.sceneNo == 32 || GameSt.sceneNo == 46)
        {


            g_PrcStatus.ctrlID = CTRL_TMK;
            break;
        }


        if (GameSt.sceneNo == 73 || GameSt.sceneNo == 75 || GameSt.sceneNo == 74)
        {


            g_PrcStatus.ctrlID = CTRL_SGH;
            g_PrcStatus.sgmodeID = GameSt.sceneNo - 73;
            break;
        }













        DrawBackSprite(&g_stSpriteDraw);


        DrawSprite(&g_stSpriteDraw);


        SND_Update();


        MGFontDrawBegin(0);
        if (GameSt.ControlMode == 1)
        {

            MGComplsionText();
        }
        else
        {
            MGTextControl();
        }
        MGFontDrawEnd();












        DrawFrameFilter();

        DrawSynch();

        lpDrawMng->frameTime = GetTime();

        FlushCache(0);
    }

}







static void TMKFunc(void)
{
    struct _mdlmng *lpMdlMng;
    unsigned char count;
    unsigned char firsttimeflag = 0;
    int BgmStat;
    int bBgmOn;
    BgmStat = CheckVagStmState(5);
    bBgmOn = 0;
    if (BgmStat == 1 || BgmStat == 2 || BgmStat == 3 || BgmStat == 4)
    {



        bBgmOn = 1;
    }

    GameSt.ControlMode = 0;


    while (1)
    {
        ClearTime();
        GameSt.SystemCounter++;


        if (!bBgmOn)
        {
            if (CheckVagStmState(5) == 0)
            {
                PlayGeneralVagStm(1);
                bBgmOn = 1;
            }
        }


        KickMdlPacket();


        if (firsttimeflag == 1) MGPadCtrl();
        else firsttimeflag = 1;


        if (GetLoopOutFlag())
        {
            break; }
        if (GameSt.sceneNo == 43 || GameSt.sceneNo == 44 || GameSt.sceneNo == 30 ||
            GameSt.sceneNo == 68)
        {
            g_PrcStatus.ctrlID = CTRL_MENU;



            break;
        }


        DrawCalcView();









        DrawBackSprite(&g_stSpriteDraw);


        for (lpMdlMng = &MdlMng[MDL_TOP]; lpMdlMng != &MdlMng[MDL_NUM]; lpMdlMng++)
        {
            if (!lpMdlMng->bUse)
            {
                continue; }
            if (GameSt.ControlMode != 1)
            {

                MasterMove(lpMdlMng);
                PlayMi3(lpMdlMng);


                MGDieAnimMain(lpMdlMng);


                MGPieceAnimeMain(lpMdlMng);
            }


            if (GameSt.sceneNo != 0 && GameSt.sceneNo != 7 && GameSt.sceneNo != 31 &&
                GameSt.sceneNo != 30 && GameSt.sceneNo != 43 && GameSt.sceneNo != 44 &&
                GameSt.sceneNo != 45 && GameSt.sceneNo != 68 && GameSt.sceneNo != 69 &&
                GameSt.sceneNo != 1 && GameSt.sceneNo != 2 && GameSt.sceneNo != 3 &&
                GameSt.sceneNo != 4 && GameSt.sceneNo != 5 && GameSt.sceneNo != 6)
            {




                if (CheckDrawModel(lpMdlMng))
                    DrawModel(lpMdlMng);
            }
        }


        for (count = 0; count < PIECE_NUM; count++)
        {
            GetPieceAnimeInfo();



            MGDrawShadow(&MdlMng[MDL_PIECE + count]);

        }


        for (count = 0; count < DICE_NUM; count++)
        {

            MGDrawShadow(&MdlMng[MDL_DICE + count]);
        }


        DrawSprite(&g_stSpriteDraw);


        SND_Update();


        MGFontDrawBegin(0);
        if (GameSt.ControlMode == 1)
        {

            MGComplsionText();
        }
        else
        {
            MGTextControl();
        }
        MGFontDrawEnd();












        DrawFrameFilter();

        DrawSynch();

        lpDrawMng->frameTime = GetTime();

        FlushCache(0);
    }
}
