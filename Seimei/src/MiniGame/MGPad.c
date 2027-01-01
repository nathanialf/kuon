#include "MGPad.h"
#include "../Anim.h"
#include "../Main.h"
#include "../Model.h"
#include "../Pad.h"
#include "MGAnime.h"
#include "MGInit.h"
#include "MiniGame.h"
#include "TMKSpriteInit.h"




static void PadTopMenu(void);
static void PadTMKGameMenu(void);
static void PadSGHGameMenu(void);
static void PadTopMenuMainFadeTimer(void);
static void PadOrderPlayer0(void);
static void PadOrderPlayer(void);
static void PadOrderPlayer1(void);
static void PadOrderCPU(void);
static void PadOrderCPU1(void);
static void PadViewOrder(void);
static void PadDiceThrowPlayer(void);
static void PadChoisePiecePlayer(void);
static void PadChoiseDiePlayer(void);
static void PadDiceThrowCPU(void);
static void PadChoisePieceCPU(void);
static void PadChoiseDieCPU(void);
static void PadViewResultAnime1(void);
static void PadViewResultAnime2(void);
static void PadViewResultAnime3(void);
static void PadViewResult(void);
static void PadReturnTopMenuMainFadeTimer(void);
static void PadCpmplsionCheck(void);
static void PadComplsionCtrl(void);
static void PadTopMenuTutorialFadeTimer(void);
static void PadTutorialText1(void);
static void PadTutorialText2(void);
static void PadTutorialText3(void);
static void PadTutorialThrow1(void);
static void PadTutorialChoicePiece(void);
static void PadTutorialChoiceDie(void);
static void PadTutorialMovePieceFade(void);
static void PadTutorialText4(void);
static void PadTutorialOnmoreMenu(void);
static void PadReturnTopMenuTutorialFadeTimer(void);
static void PadComplsionFadeTimer(void);
static void Pad2PModeMenuMainFadeTimer(void);
static void Pad2PMode1POrderPlayer0(void);
static void Pad2PMode1POrderPlayer(void);
static void Pad2PMode1POrderPlayer1(void);
static void Pad2PMode2POrderPlayer(void);
static void Pad2PMode2POrderPlayer1(void);
static void Pad2PModeViewOrder(void);
static void Pad2PMode1PDiceThrowPlayer(void);
static void Pad2PMode1PChoisePiecePlayer(void);
static void Pad2PMode1PChoiseDiePlayer(void);
static void Pad2PMode2PDiceThrowPlayer(void);
static void Pad2PMode2PChoisePiecePlayer(void);
static void Pad2PMode2PChoiseDiePlayer(void);
static void Pad2PModeViewResultAnime1(void);
static void Pad2PModeViewResultAnime2(void);
static void Pad2PModeViewResultAnime3(void);
static void Pad2PModeViewResult(void);
static void PadGoTitleFade(void);
static void PadTMKMenuFromTopMenuFadeTimer(void);
static void PadSGHMenuFromTopMenuFadeTimer(void);
static void PadTopMenuFromTMKMenuFadeTimer(void);
static void PadTopMenuFromSGHMenuFadeTimer(void);
static void PadGoSGHJitsugiFade(void);
static void PadGoSGHShigiFade(void);
static void PadGoSGHTaisenFade(void);
static void PadGoSGHMenuFade(void);

/* By GAME_ST.sceneNo. */
static void (*g_MGPadFuncTbl[77])(void) = {
    PadTopMenu,                        /* 0 */
    PadTMKMenuFromTopMenuFadeTimer,    /* 1 */
    PadTMKGameMenu,                    /* 2 */
    PadTopMenuFromTMKMenuFadeTimer,    /* 3 */
    PadSGHMenuFromTopMenuFadeTimer,    /* 4 */
    PadSGHGameMenu,                    /* 5 */
    PadTopMenuFromSGHMenuFadeTimer,    /* 6 */
    PadTopMenuMainFadeTimer,           /* 7 */
    PadOrderPlayer0,                   /* 8 */
    PadOrderPlayer,                    /* 9 */
    0,                                 /* 10 */
    PadOrderPlayer1,                   /* 11 */
    PadOrderCPU,                       /* 12 */
    0,                                 /* 13 */
    PadOrderCPU1,                      /* 14 */
    PadViewOrder,                      /* 15 */
    PadDiceThrowPlayer,                /* 16 */
    0,                                 /* 17 */
    PadChoisePiecePlayer,              /* 18 */
    PadChoiseDiePlayer,                /* 19 */
    0,                                 /* 20 */
    PadDiceThrowCPU,                   /* 21 */
    0,                                 /* 22 */
    PadChoisePieceCPU,                 /* 23 */
    PadChoiseDieCPU,                   /* 24 */
    0,                                 /* 25 */
    PadViewResultAnime1,               /* 26 */
    PadViewResultAnime2,               /* 27 */
    PadViewResultAnime3,               /* 28 */
    PadViewResult,                     /* 29 */
    PadReturnTopMenuMainFadeTimer,     /* 30 */
    PadTopMenuTutorialFadeTimer,       /* 31 */
    PadTutorialText1,                  /* 32 */
    PadTutorialText2,                  /* 33 */
    PadTutorialText3,                  /* 34 */
    PadTutorialThrow1,                 /* 35 */
    0,                                 /* 36 */
    PadTutorialChoicePiece,            /* 37 */
    PadTutorialChoiceDie,              /* 38 */
    0,                                 /* 39 */
    PadTutorialMovePieceFade,          /* 40 */
    PadTutorialText4,                  /* 41 */
    PadTutorialOnmoreMenu,             /* 42 */
    PadReturnTopMenuTutorialFadeTimer, /* 43 */
    PadComplsionFadeTimer,             /* 44 */
    Pad2PModeMenuMainFadeTimer,        /* 45 */
    Pad2PMode1POrderPlayer0,           /* 46 */
    Pad2PMode1POrderPlayer,            /* 47 */
    0,                                 /* 48 */
    Pad2PMode1POrderPlayer1,           /* 49 */
    Pad2PMode2POrderPlayer,            /* 50 */
    0,                                 /* 51 */
    Pad2PMode2POrderPlayer1,           /* 52 */
    Pad2PModeViewOrder,                /* 53 */
    Pad2PMode1PDiceThrowPlayer,        /* 54 */
    0,                                 /* 55 */
    Pad2PMode1PChoisePiecePlayer,      /* 56 */
    Pad2PMode1PChoiseDiePlayer,        /* 57 */
    0,                                 /* 58 */
    Pad2PMode2PDiceThrowPlayer,        /* 59 */
    0,                                 /* 60 */
    Pad2PMode2PChoisePiecePlayer,      /* 61 */
    Pad2PMode2PChoiseDiePlayer,        /* 62 */
    0,                                 /* 63 */
    Pad2PModeViewResultAnime1,         /* 64 */
    Pad2PModeViewResultAnime2,         /* 65 */
    Pad2PModeViewResultAnime3,         /* 66 */
    Pad2PModeViewResult,               /* 67 */
    PadReturnTopMenuMainFadeTimer,     /* 68 */
    PadGoTitleFade,                    /* 69 */
    PadGoSGHJitsugiFade,               /* 70 */
    PadGoSGHShigiFade,                 /* 71 */
    PadGoSGHTaisenFade,                /* 72 */
    0,                                 /* 73 */
    0,                                 /* 74 */
    0,                                 /* 75 */
    PadGoSGHMenuFade,                  /* 76 */
};

static unsigned char g_ChoisePiecePos;
static unsigned char g_ChoiseDiePos;
static unsigned char g_TimerFrameNum;
static unsigned char g_MenuPos;
static unsigned char g_LoopOutFlag;


























































void SetLoopOutFlag(unsigned char Flag)
{
    g_LoopOutFlag = Flag;
}







unsigned char GetLoopOutFlag(void)
{
    return g_LoopOutFlag;
}








unsigned char *GetChoisePiecePos(void)
{
    return &g_ChoisePiecePos;
}







unsigned char *GetChoiseDiePos(void)
{
    return &g_ChoiseDiePos;
}


















void SetTimerFrameNum(unsigned char FrameNum)
{
    g_TimerFrameNum = FrameNum;
}






/* The difference of the two dice. */
static unsigned char GetSubNum(unsigned char Num0, unsigned char Num1) /* derived name */
{
    if (Num0 > Num1)
    {
        return Num0 - Num1;
    }
    else
    {
        return Num1 - Num0;
    }
}



unsigned char *GetMenuPos(void)
{
    return &g_MenuPos;
}







void SetMenuPos(unsigned char pos)
{
    g_MenuPos = pos;
}







void SetPieceAnimeMovePos(unsigned int PieceID)
{
    MGPIECEANIME *pAnimeInfo = GetPieceAnimeInfo();

    if (pAnimeInfo[PieceID].direction == 1)
    {
        g_ChoisePiecePos++;
    }
    else
    {
        g_ChoisePiecePos--;
    }
}







void SetChoisePiecePosSearch(unsigned char mode)
{
    const MGPIECETBL *pTable;

    pTable = GetPieceTable();
    g_ChoisePiecePos = mode * 12;

    while (pTable[g_ChoisePiecePos].PieceNum == 0)
    {
        g_ChoisePiecePos++;
    }
}


















void MGPadCtrl(void)
{

    PadUpdate();
















    if (GameSt.ControlMode == 0)
    {

        if (g_MGPadFuncTbl[GameSt.sceneNo] == 0)
        {

            PadCpmplsionCheck();

            return;
        }



        g_MGPadFuncTbl[GameSt.sceneNo]();

        if (GetMGPrcStatus()->ctrlID == CTRL_MENU)
        {
            return;
        }










        PadCpmplsionCheck();
    }


    else if (GameSt.ControlMode == 1)
    {
        PadComplsionCtrl();
    }
}







static void PadTopMenu(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();



    GetAnalogPad(lpPad, &Stick);

    if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1 ||
        lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {
        SND_Play2D(5005, 127, 0);

        switch (g_MenuPos)
        {
        case 0:
            g_MenuPos = 1;
            break;
        case 1:
            g_MenuPos = 0;

            break;

        default:
            g_MenuPos = 0;
            break;
        }


        MGTopMenuChoise(g_MenuPos);
    }



    if (lpPad->edge.bit.Rright)
    {

        SND_Play2D(5008, 127, 0);


        if (g_MenuPos == 0)
        {
            GameSt.sceneNo = 1;
            MGInitControl();
        }


        if (g_MenuPos == 1)
        {
            GameSt.sceneNo = 4;
            MGInitControl();
        }
    }



    if (lpPad->edge.bit.Rdown)
    {

        GameSt.sceneNo = 69;
        MGInitControl();
    }
}








static void PadTMKGameMenu(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();


    if (g_MenuPos == 1 && CheckPadEnable(1) == 0)
    {
        MGDrawSetMenuHelpWnd(1);
    }
    else
    {
        MGDrawSetMenuHelpWnd(0);
    }


    GetAnalogPad(lpPad, &Stick);

    if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5005, 127, 0);

        switch (g_MenuPos)
        {
        case 0:
            g_MenuPos = 1;
            break;
        case 2:
            g_MenuPos = 0;

            break;

        case 1:
            g_MenuPos = 2;
            break;

        default:
            g_MenuPos = 0;
            break;
        }


        MGTMKMenuChoise(g_MenuPos);
    }

    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5005, 127, 0);

        switch (g_MenuPos)
        {
        case 0:
            g_MenuPos = 2;
            break;
        case 2:
            g_MenuPos = 1;

            break;
        case 1:
            g_MenuPos = 0;

            break;

        default:
            g_MenuPos = 0;
            break;
        }


        MGTMKMenuChoise(g_MenuPos);
    }



    if (lpPad->edge.bit.Rright)
    {

        if (g_MenuPos == 1 && CheckPadEnable(1) == 0) { return; }


        SND_Play2D(5008, 127, 0);


        if (g_MenuPos == 0)
        {
            GameSt.sceneNo = 7;
            MGInitControl();
        }


        if (g_MenuPos == 2)
        {
            GameSt.sceneNo = 31;
            MGInitControl();
        }


        if (g_MenuPos == 1)
        {
            GameSt.sceneNo = 45;
            MGInitControl();
        }

        return;
    }


    if (lpPad->edge.bit.Rdown)
    {

        GameSt.sceneNo = 3;
        MGInitControl();
    }

}







static void PadSGHGameMenu(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();


    if (g_MenuPos == 1 && CheckPadEnable(1) == 0)
    {
        MGDrawSetMenuHelpWnd(1);
    }
    else
    {
        MGDrawSetMenuHelpWnd(0);
    }


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5005, 127, 0);

        switch (g_MenuPos)
        {
        case 0:
            g_MenuPos = 1;
            break;
        case 2:
            g_MenuPos = 0;

            break;

        case 1:
            g_MenuPos = 2;
            break;

        default:
            g_MenuPos = 0;
            break;
        }


        MGTMKMenuChoise(g_MenuPos);
    }

    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5005, 127, 0);

        switch (g_MenuPos)
        {
        case 0:
            g_MenuPos = 2;
            break;
        case 2:
            g_MenuPos = 1;

            break;
        case 1:
            g_MenuPos = 0;

            break;

        default:
            g_MenuPos = 0;
            break;
        }


        MGTMKMenuChoise(g_MenuPos);
    }



    if (lpPad->edge.bit.Rright)
    {

        if (g_MenuPos == 1 && CheckPadEnable(1) == 0) { return; }


        SND_Play2D(5008, 127, 0);


        if (g_MenuPos == 0)
        {
            GameSt.sceneNo = 70;
            MGInitControl();
        }


        if (g_MenuPos == 1)
        {
            GameSt.sceneNo = 72;
            MGInitControl();
        }


        if (g_MenuPos == 2)
        {
            GameSt.sceneNo = 71;
            MGInitControl();
        }
    }


    if (lpPad->edge.bit.Rdown)
    {

        GameSt.sceneNo = 6;
        MGInitControl();
    }

}








static void PadTopMenuMainFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {











        GameSt.sceneNo = 8;
        MGInitControl();
    }
}







static void PadOrderPlayer0(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 9;
        MGInitControl();
    }
}







static void PadOrderPlayer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 10;
        MGInitControl();
    }
}







static void PadOrderPlayer1(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;



    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 12;
        MGInitControl();
    }
}







static void PadOrderCPU(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    g_TimerFrameNum--;


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 13;
        MGInitControl();
    }
}







static void PadOrderCPU1(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);




    GameSt.sceneNo = 15;
    MGInitControl();

}







static void PadViewOrder(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned char *pDie = GetDiceNum();
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        if (pDie[0] == pDie[1])
        {
            GameSt.sceneNo = 8;
        }
        else if (pDie[0] > pDie[1])
        {
            GameSt.sceneNo = 16;
        }
        else
        {
            GameSt.sceneNo = 21;
            MGDiceAnimeStart(2, 2);
        }
        MGInitControl();
    }
}







static void PadDiceThrowPlayer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 17;
        MGInitControl();
    }
}







static void PadChoisePiecePlayer(void)
{
    const MGPIECETBL *pTable = GetPieceTable();
    PADDATA *lpPad = lpPadData[GameSt.padport];

    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */

    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    unsigned short Stick;
    int PieceNum; /* derived name */



    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos++;
        if (g_ChoisePiecePos == 23)
        {
            g_ChoisePiecePos = 12;
        }

        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
            if (g_ChoisePiecePos == 23)
            {
                g_ChoisePiecePos = 12;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

    }

    else if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos--;
        if (g_ChoisePiecePos == 11)
        {
            g_ChoisePiecePos = 22;
        }
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos--;
            if (g_ChoisePiecePos == 11)
            {
                g_ChoisePiecePos = 22;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);
    }


    if (lpPad->edge.bit.Rright)
    {
        MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
        struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
        struct _mdlmng *pMdlMngDie; /* derived name */
        unsigned char MovePlace;


        SND_Play2D(5005, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]], 1, 0.0f);
        GameSt.sceneNo = 19;


        if (pDieAnime[0].num > 0)
        {
            g_ChoiseDiePos = 0;
        }
        else
        {
            g_ChoiseDiePos = 1;
        }
        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }
}







static void PadChoiseDiePlayer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    int PieceNum; /* derived name */
    unsigned int PieceID;
    MGPIECETBL *pTable = GetPieceTable();
    struct _mdlmng *pMdlMngPiece;
    struct _mdlmng *pMdlMngDie;
    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */
    struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
    unsigned char MovePlace;



    GetAnalogPad(lpPad, &Stick);

    pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1 ||
        lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {
        SND_Play2D(5000, 127, 0);

        pMdlMngDie->Alpha = 0.3f;

        g_ChoiseDiePos++;
        if (g_ChoiseDiePos == 2)
        {
            g_ChoiseDiePos = 0;
        }
        while (pDieAnimeInfo[g_ChoiseDiePos].num == 0)
        {
            g_ChoiseDiePos++;
            if (g_ChoiseDiePos == 2)
            {
                g_ChoiseDiePos = 0;
            }
        }

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }


    if (lpPad->edge.bit.Rright && pMdlMngDie->Alpha == 1.0f)
    {
        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        PieceID = pTable[g_ChoisePiecePos].PieceID[PieceNum];


        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + PieceID], 0, 0.0f);
        MGPieceSelectAnimeExit(PieceID);

        MGPieceMoveAnimeFirstInit(g_ChoiseDiePos, PieceID);
        MGPieceMoveAnimeInit(PieceID);

        SetDieAnimeInfoNum(g_ChoiseDiePos, 0);
        GameSt.sceneNo = 20;
        return;
    }



    if (lpPad->edge.bit.Rdown)
    {

        SND_Play2D(5001, 127, 0);


        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]];

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 0.3f;

        ChangeAnimParam(pMdlMngPiece, 0, 0.0f);
        pMdlMngPiece->Ang[0] = 0.0f;
        pMdlMngPiece->Ang[1] = DEG2RAD(-90.0f);
        pMdlMngPiece->Ang[2] = 0.0f;
        GameSt.sceneNo = 18;


        pMdlMngPieceMove->bErase = 1;
    }
}







static void PadDiceThrowCPU(void)
{



    g_TimerFrameNum--;


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 22;
        MGInitControl();
    }
}







static void PadChoisePieceCPU(void)
{

    MGPIECETBL *pTable = GetPieceTable();
    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */


    switch (GetAIType())
    {
    case 0:



        g_ChoiseDiePos = 255;
        g_ChoisePiecePos = 255;
        GameSt.sceneNo = 24;


        if (pDieAnimeInfo[0].num > 0)
        {
            if (pTable[11 - pDieAnimeInfo[0].num].PieceNum > 0)
            {
                g_ChoiseDiePos = 0;
                g_ChoisePiecePos = 11 - pDieAnimeInfo[0].num;
                break;
            }
        }

        if (pDieAnimeInfo[1].num > 0)
        {
            if (pTable[11 - pDieAnimeInfo[1].num].PieceNum > 0)
            {
                g_ChoiseDiePos = 1;
                g_ChoisePiecePos = 11 - pDieAnimeInfo[1].num;
                break;
            }
        }


        if (pDieAnimeInfo[0].num > 0 && pDieAnimeInfo[1].num > 0)
        {
            unsigned char AddDieNum = pDieAnimeInfo[0].num + pDieAnimeInfo[1].num;
            /* derived name */ unsigned char SubDieNum =
                GetSubNum(pDieAnimeInfo[0].num, pDieAnimeInfo[1].num);

            if (AddDieNum < 12)
            {
                if (pTable[11 - AddDieNum].PieceNum > 0)
                {

                    g_ChoisePiecePos = 11 - AddDieNum; g_ChoiseDiePos = 0;
                    break;
                }
            }

            if (SubDieNum > 0)
            {
                if (pTable[11 - SubDieNum].PieceNum > 0)
                {
                    g_ChoiseDiePos = (pDieAnimeInfo[0].num > pDieAnimeInfo[1].num) ? 0 : 1;
                    g_ChoisePiecePos = 11 - SubDieNum;
                    break;
                }
            }
        }


        if (pDieAnimeInfo[0].num > 0)
        {
            g_ChoiseDiePos = 0;
        }

        else
        {
            g_ChoiseDiePos = 1;
        }

        g_ChoisePiecePos = 0;
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
        }

        break;

    case 1:
    {
        unsigned char loop;
        unsigned char MovePlace; /* derived name */

        g_ChoiseDiePos = 255;
        g_ChoisePiecePos = 255;
        GameSt.sceneNo = 24;


        if (pDieAnimeInfo[0].num > 0)
        {
            if (pTable[11 - pDieAnimeInfo[0].num].PieceNum > 0)
            {
                g_ChoiseDiePos = 0;
                g_ChoisePiecePos = 11 - pDieAnimeInfo[0].num;
                break;
            }
        }

        if (pDieAnimeInfo[1].num > 0)
        {
            if (pTable[11 - pDieAnimeInfo[1].num].PieceNum > 0)
            {
                g_ChoiseDiePos = 1;
                g_ChoisePiecePos = 11 - pDieAnimeInfo[1].num;
                break;
            }
        }


        if (pDieAnimeInfo[0].num > 0 && pDieAnimeInfo[1].num > 0)
        {
            unsigned char AddDieNum = pDieAnimeInfo[0].num + pDieAnimeInfo[1].num;
            /* derived name */ unsigned char SubDieNum =
                GetSubNum(pDieAnimeInfo[0].num, pDieAnimeInfo[1].num);

            if (AddDieNum < 12)
            {
                if (pTable[11 - AddDieNum].PieceNum > 0)
                {

                    g_ChoisePiecePos = 11 - AddDieNum; g_ChoiseDiePos = 0;
                    break;
                }
            }

            if (SubDieNum > 0)
            {
                if (pTable[11 - SubDieNum].PieceNum > 0)
                {
                    g_ChoiseDiePos = (pDieAnimeInfo[0].num > pDieAnimeInfo[1].num) ? 0 : 1;
                    g_ChoisePiecePos = 11 - SubDieNum;
                    break;
                }
            }
        }


        if (pDieAnimeInfo[0].num > 0)
        {
            g_ChoiseDiePos = 0;

            for (loop = 0; loop < 11; loop++) { if (loop + pDieAnimeInfo[0].num < 11) MovePlace = loop + pDieAnimeInfo[0].num;
                else
                    MovePlace = 11 - (loop + pDieAnimeInfo[0].num - 11);
                if (pTable[MovePlace].PieceNum == 0 && pTable[loop].PieceNum > 0)
                {
                    g_ChoisePiecePos = loop;
                    return;
                }
            }
        }

        else
        {
            g_ChoiseDiePos = 1;

            for (loop = 0; loop < 11; loop++) { if (loop + pDieAnimeInfo[1].num < 11) MovePlace = loop + pDieAnimeInfo[1].num;
                else
                    MovePlace = 11 - (loop + pDieAnimeInfo[1].num - 11);
                if (pTable[MovePlace].PieceNum == 0 && pTable[loop].PieceNum > 0)
                {
                    g_ChoisePiecePos = loop;
                    return;
                }
            }
        }

        g_ChoisePiecePos = 0;
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
        }
        break;
    }
    }
}







static void PadChoiseDieCPU(void)
{
    int PieceNum; /* derived name */
    unsigned int PieceID;

    MGPIECETBL *pTable = GetPieceTable();

    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */
    struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP];
    struct _mdlmng *pMdlMngDie; /* derived name */
    unsigned char MovePlace;


    MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
    if (MovePlace > 11)
    {
        MovePlace = 11 - (MovePlace - 11);
    }

    PieceNum = pTable[MovePlace].PieceNum;
    pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
    pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
    pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
    pMdlMngPieceMove->bErase = 0;

    pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
    pMdlMngDie->Alpha = 1.0f;

    PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
    PieceID = pTable[g_ChoisePiecePos].PieceID[PieceNum];

    MGPieceMoveAnimeFirstInit(g_ChoiseDiePos, PieceID);
    MGPieceMoveAnimeInit(PieceID);

    SetDieAnimeInfoNum(g_ChoiseDiePos, 0);
    GameSt.sceneNo = 25;

}







static void PadViewResultAnime1(void)
{

    g_TimerFrameNum--;


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 27;
        MGInitControl();
    }
}







static void PadViewResultAnime2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 28;
        MGInitControl();
    }
}







static void PadViewResultAnime3(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 29;
        MGInitControl();
    }
}







static void PadViewResult(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Lup)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos--;
        if (g_MenuPos == 255)
        {
            g_MenuPos = 1;
        }
    }
    if (lpPad->edge.bit.Ldown)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos++;
        if (g_MenuPos == 2)
        {
            g_MenuPos = 0;
        }
    }


    if (lpPad->edge.bit.Rright)
    {
        if (g_MenuPos == 0)
        {
            GameSt.sceneNo = 8;
            MGInitControl();
        }
        else if (g_MenuPos == 1)
        {
            GameSt.sceneNo = 30;
            MGInitControl();
        }
    }
}







static void PadReturnTopMenuMainFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 2;
        MGInitTopMenu();
        MGInitControl();
    }
}








static void PadCpmplsionCheck(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;

    if (GameSt.sceneNo == 0 || GameSt.sceneNo == 7 || GameSt.sceneNo == 40 ||
        GameSt.sceneNo == 42 || GameSt.sceneNo == 43 || GameSt.sceneNo == 44 ||
        GameSt.sceneNo == 45 || GameSt.sceneNo == 26 || GameSt.sceneNo == 27 ||
        GameSt.sceneNo == 28 || GameSt.sceneNo == 29 || GameSt.sceneNo == 30 ||
        GameSt.sceneNo == 31 || GameSt.sceneNo == 67 || GameSt.sceneNo == 68 ||
        GameSt.sceneNo == 69 || GameSt.sceneNo == 70 || GetMGPrcStatus()->ctrlID == CTRL_MENU)
    {



        return;
    }


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.start)
    {

        GameSt.ControlMode = 1;
        MGInitComplsion();
        g_MenuPos = 1;
    }
}







static void PadComplsionCtrl(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.start)
    {

        GameSt.ControlMode = 0;

        if (GameSt.sceneNo < 16 || (GameSt.sceneNo < 54 && GameSt.sceneNo > 45))
        {


            MGInitOrderPlay();
        }
        else if (GameSt.sceneNo < 29 || (GameSt.sceneNo < 77 && GameSt.sceneNo >= 54))
        {


            MGInitMainPlay();
        }
        else if (GameSt.sceneNo == 32 || GameSt.sceneNo == 33 || GameSt.sceneNo == 34 ||
                 GameSt.sceneNo == 41)
        {

            MGInitTutorialTextView();
        }

        else
        {
            MGInitTutorialView();
        }
    }


    if (lpPad->edge.bit.Lup)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos--;
        if (g_MenuPos == 255)
        {
            g_MenuPos = 1;
        }
    }

    if (lpPad->edge.bit.Ldown)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos++;
        if (g_MenuPos == 2)
        {
            g_MenuPos = 0;
        }
    }


    if (lpPad->edge.bit.Rright)
    {

        GameSt.ControlMode = 0;

        if (GameSt.sceneNo < 16 || (GameSt.sceneNo < 54 && GameSt.sceneNo > 45))
        {


            MGInitOrderPlay();
        }
        else if (GameSt.sceneNo < 29 || (GameSt.sceneNo < 77 && GameSt.sceneNo >= 54))
        {


            MGInitMainPlay();
        }
        else if (GameSt.sceneNo == 32 || GameSt.sceneNo == 33 || GameSt.sceneNo == 34 ||
                 GameSt.sceneNo == 41)
        {

            MGInitTutorialTextView();
        }

        else
        {
            MGInitTutorialView();
        }


        if (g_MenuPos == 0)
        {

            SND_Play2D(5009, 127, 0);

            GameSt.sceneNo = 44;
            MGInitControl();
        }
    }
}







static void PadTopMenuTutorialFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {








        GameSt.sceneNo = 32;
        MGInitControl();
    }
}








static void PadTutorialText1(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 33;
        MGInitControl();
    }
}







static void PadTutorialText2(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 34;
        MGInitControl();
    }
}







static void PadTutorialText3(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 35;
        MGInitControl();
    }
}







static void PadTutorialThrow1(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 36;
        MGInitControl();
    }
}







static void PadTutorialChoicePiece(void)
{
    const MGPIECETBL *pTable = GetPieceTable();
    PADDATA *lpPad = lpPadData[GameSt.padport];

    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */

    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    unsigned short Stick;
    int PieceNum; /* derived name */



    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos++;
        if (g_ChoisePiecePos == 23)
        {
            g_ChoisePiecePos = 12;
        }

        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
            if (g_ChoisePiecePos == 23)
            {
                g_ChoisePiecePos = 12;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

    }

    else if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos--;
        if (g_ChoisePiecePos == 11)
        {
            g_ChoisePiecePos = 22;
        }
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos--;
            if (g_ChoisePiecePos == 11)
            {
                g_ChoisePiecePos = 22;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);
    }


    if (lpPad->edge.bit.Rright)
    {
        MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
        struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP];
        struct _mdlmng *pMdlMngDie; /* derived name */
        unsigned char MovePlace;


        SND_Play2D(5005, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]], 1, 0.0f);
        GameSt.sceneNo = 38;


        if (pDieAnime[0].num > 0)
        {
            g_ChoiseDiePos = 0;
        }
        else
        {
            g_ChoiseDiePos = 1;
        }
        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }
}







static void PadTutorialChoiceDie(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    int PieceNum; /* derived name */
    unsigned int PieceID;
    MGPIECETBL *pTable = GetPieceTable();
    struct _mdlmng *pMdlMngPiece;
    struct _mdlmng *pMdlMngDie;
    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */
    struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP];
    unsigned char MovePlace;



    GetAnalogPad(lpPad, &Stick);

    pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1 ||
        lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {
        SND_Play2D(5000, 127, 0);

        pMdlMngDie->Alpha = 0.3f;

        g_ChoiseDiePos++;
        if (g_ChoiseDiePos == 2)
        {
            g_ChoiseDiePos = 0;
        }
        while (pDieAnimeInfo[g_ChoiseDiePos].num == 0)
        {
            g_ChoiseDiePos++;
            if (g_ChoiseDiePos == 2)
            {
                g_ChoiseDiePos = 0;
            }
        }

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }


    if (lpPad->edge.bit.Rright && pMdlMngDie->Alpha == 1.0f)
    {
        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        PieceID = pTable[g_ChoisePiecePos].PieceID[PieceNum];


        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + PieceID], 0, 0.0f);
        MGPieceSelectAnimeExit(PieceID);

        MGPieceMoveAnimeFirstInit(g_ChoiseDiePos, PieceID);
        MGPieceMoveAnimeInit(PieceID);

        SetDieAnimeInfoNum(g_ChoiseDiePos, 0);
        GameSt.sceneNo = 39;
    }



    if (lpPad->edge.bit.Rdown)
    {

        SND_Play2D(5001, 127, 0);


        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]];

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 0.3f;

        ChangeAnimParam(pMdlMngPiece, 0, 0.0f);
        pMdlMngPiece->Ang[0] = 0.0f;
        pMdlMngPiece->Ang[1] = DEG2RAD(-90.0f);
        pMdlMngPiece->Ang[2] = 0.0f;
        GameSt.sceneNo = 37;


        pMdlMngPieceMove->bErase = 1;
    }
}







static void PadTutorialMovePieceFade(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 41;
        MGInitControl();
    }
}







static void PadTutorialText4(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 42;
        g_MenuPos = 0;
    }
}







static void PadTutorialOnmoreMenu(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Lup)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos--;
        if (g_MenuPos == 255)
        {
            g_MenuPos = 1;
        }
    }

    if (lpPad->edge.bit.Ldown)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos++;
        if (g_MenuPos == 2)
        {
            g_MenuPos = 0;
        }
    }


    if (lpPad->edge.bit.Rright)
    {

        if (g_MenuPos == 0)
        {

            SND_Play2D(5009, 127, 0);

            GameSt.sceneNo = 43;
            MGInitControl();
        }

        else if (g_MenuPos == 1)
        {

            SND_Play2D(5009, 127, 0);

            GameSt.sceneNo = 32;
            MGInitControl();
        }
    }
}







static void PadReturnTopMenuTutorialFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 2;
        MGInitTopMenu();
        MGInitControl();
    }
}







static void PadComplsionFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 2;
        MGInitTopMenu();
        MGInitControl();
    }
}







static void Pad2PModeMenuMainFadeTimer(void)
{
    PADDATA *lpPad0 = lpPadData[0];
    PADDATA *lpPad1 = lpPadData[1];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }




    GetAnalogPad(lpPad0, &Stick);
    GetAnalogPad(lpPad1, &Stick);


    if (g_TimerFrameNum <= 0)
    {








        GameSt.sceneNo = 46;
        MGInitControl();
    }
}







static void Pad2PMode1POrderPlayer0(void)
{
    PADDATA *lpPad0 = lpPadData[0];
    PADDATA *lpPad1 = lpPadData[1];
    unsigned short Stick;



    GetAnalogPad(lpPad0, &Stick);
    GetAnalogPad(lpPad1, &Stick);


    if (lpPad0->edge.bit.Rright || lpPad1->edge.bit.Rright)
    {
        GameSt.sceneNo = 47;
        MGInitControl();
    }
}







static void Pad2PMode1POrderPlayer(void)
{
    PADDATA *lpPad = lpPadData[0];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 48;
        MGInitControl();
    }
}







static void Pad2PMode1POrderPlayer1(void)
{
    PADDATA *lpPad = lpPadData[0];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 50;
        MGInitControl();
    }

}







static void Pad2PMode2POrderPlayer(void)
{
    PADDATA *lpPad = lpPadData[1];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 51;
        MGInitControl();
    }
}







static void Pad2PMode2POrderPlayer1(void)
{
    PADDATA *lpPad = lpPadData[1];
    unsigned short Stick;



    GetAnalogPad(lpPad, &Stick);




    GameSt.sceneNo = 53;
    MGInitControl();

}







static void Pad2PModeViewOrder(void)
{
    PADDATA *lpPad0 = lpPadData[0];
    PADDATA *lpPad1 = lpPadData[1];
    unsigned char *pDie = GetDiceNum();
    unsigned short Stick;


    GetAnalogPad(lpPad0, &Stick);
    GetAnalogPad(lpPad1, &Stick);


    if (lpPad0->edge.bit.Rright || lpPad1->edge.bit.Rright)
    {
        if (pDie[0] == pDie[1])
        {
            GameSt.sceneNo = 46;
        }
        else if (pDie[0] > pDie[1])
        {
            GameSt.sceneNo = 54;
        }
        else
        {
            GameSt.sceneNo = 59;
        }
        MGInitControl();
    }
}







static void Pad2PMode1PDiceThrowPlayer(void)
{
    PADDATA *lpPad = lpPadData[0];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 55;
        MGInitControl();
    }
}







static void Pad2PMode1PChoisePiecePlayer(void)
{
    const MGPIECETBL *pTable = GetPieceTable();
    PADDATA *lpPad = lpPadData[0];

    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */

    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    unsigned short Stick;
    int PieceNum; /* derived name */



    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos++;
        if (g_ChoisePiecePos == 23)
        {
            g_ChoisePiecePos = 12;
        }

        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
            if (g_ChoisePiecePos == 23)
            {
                g_ChoisePiecePos = 12;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

    }

    else if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos--;
        if (g_ChoisePiecePos == 11)
        {
            g_ChoisePiecePos = 22;
        }
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos--;
            if (g_ChoisePiecePos == 11)
            {
                g_ChoisePiecePos = 22;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);
    }


    if (lpPad->edge.bit.Rright)
    {
        MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
        struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
        struct _mdlmng *pMdlMngDie; /* derived name */
        unsigned char MovePlace;


        SND_Play2D(5005, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]], 1, 0.0f);
        GameSt.sceneNo = 57;


        if (pDieAnime[0].num > 0)
        {
            g_ChoiseDiePos = 0;
        }
        else
        {
            g_ChoiseDiePos = 1;
        }
        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }
}







static void Pad2PMode1PChoiseDiePlayer(void)
{
    PADDATA *lpPad = lpPadData[0];
    unsigned short Stick;
    int PieceNum; /* derived name */
    unsigned int PieceID;
    MGPIECETBL *pTable = GetPieceTable();
    struct _mdlmng *pMdlMngPiece;
    struct _mdlmng *pMdlMngDie;
    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */
    struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
    unsigned char MovePlace;



    GetAnalogPad(lpPad, &Stick);

    pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1 ||
        lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {
        SND_Play2D(5000, 127, 0);

        pMdlMngDie->Alpha = 0.3f;

        g_ChoiseDiePos++;
        if (g_ChoiseDiePos == 2)
        {
            g_ChoiseDiePos = 0;
        }
        while (pDieAnimeInfo[g_ChoiseDiePos].num == 0)
        {
            g_ChoiseDiePos++;
            if (g_ChoiseDiePos == 2)
            {
                g_ChoiseDiePos = 0;
            }
        }

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 23)
        {
            MovePlace = 23 - (MovePlace - 23);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }


    if (lpPad->edge.bit.Rright && pMdlMngDie->Alpha == 1.0f)
    {
        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        PieceID = pTable[g_ChoisePiecePos].PieceID[PieceNum];


        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + PieceID], 0, 0.0f);
        MGPieceSelectAnimeExit(PieceID);

        MGPieceMoveAnimeFirstInit(g_ChoiseDiePos, PieceID);
        MGPieceMoveAnimeInit(PieceID);

        SetDieAnimeInfoNum(g_ChoiseDiePos, 0);
        GameSt.sceneNo = 58;
        return;
    }



    if (lpPad->edge.bit.Rdown)
    {

        SND_Play2D(5001, 127, 0);


        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]];

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 0.3f;

        ChangeAnimParam(pMdlMngPiece, 0, 0.0f);
        pMdlMngPiece->Ang[0] = 0.0f;
        pMdlMngPiece->Ang[1] = DEG2RAD(-90.0f);
        pMdlMngPiece->Ang[2] = 0.0f;
        GameSt.sceneNo = 56;


        pMdlMngPieceMove->bErase = 1;
    }
}







static void Pad2PMode2PDiceThrowPlayer(void)
{
    PADDATA *lpPad = lpPadData[1];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Rright)
    {
        GameSt.sceneNo = 60;
        MGInitControl();
    }
}







static void Pad2PMode2PChoisePiecePlayer(void)
{
    const MGPIECETBL *pTable = GetPieceTable();
    PADDATA *lpPad = lpPadData[1];

    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */

    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    unsigned short Stick;
    int PieceNum; /* derived name */



    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos++;
        if (g_ChoisePiecePos == 11)
        {
            g_ChoisePiecePos = 0;
        }

        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos++;
            if (g_ChoisePiecePos == 11)
            {
                g_ChoisePiecePos = 0;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

    }

    else if (lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {

        SND_Play2D(5000, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeExit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);

        g_ChoisePiecePos--;
        if (g_ChoisePiecePos == 255)
        {
            g_ChoisePiecePos = 10;
        }
        while (pTable[g_ChoisePiecePos].PieceNum == 0)
        {
            g_ChoisePiecePos--;
            if (g_ChoisePiecePos == 255)
            {
                g_ChoisePiecePos = 10;
            }
        }




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        MGPieceSelectAnimeInit(pTable[g_ChoisePiecePos].PieceID[PieceNum]);
    }


    if (lpPad->edge.bit.Rright)
    {
        MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
        struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
        struct _mdlmng *pMdlMngDie; /* derived name */
        unsigned char MovePlace;


        SND_Play2D(5005, 127, 0);




        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]], 1, 0.0f);
        GameSt.sceneNo = 62;


        if (pDieAnime[0].num > 0)
        {
            g_ChoiseDiePos = 0;
        }
        else
        {
            g_ChoiseDiePos = 1;
        }
        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 11)
        {
            MovePlace = 11 - (MovePlace - 11);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }
}







static void Pad2PMode2PChoiseDiePlayer(void)
{
    PADDATA *lpPad = lpPadData[1];
    unsigned short Stick;
    int PieceNum; /* derived name */
    unsigned int PieceID;
    MGPIECETBL *pTable = GetPieceTable();
    struct _mdlmng *pMdlMngPiece;
    struct _mdlmng *pMdlMngDie;
    MGDIEANIME *pDieAnimeInfo = GetDieAnimeInfo();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo(); /* derived name */
    struct _mdlmng *pMdlMngPieceMove = &MdlMng[MARKER_MDLMNG_TOP + 1];
    unsigned char MovePlace;



    GetAnalogPad(lpPad, &Stick);

    pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];


    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lleft || lpPad->edge.bit.L1 ||
        lpPad->edge.bit.Lup || lpPad->edge.bit.Lright || lpPad->edge.bit.R1)
    {
        SND_Play2D(5000, 127, 0);

        pMdlMngDie->Alpha = 0.3f;

        g_ChoiseDiePos++;
        if (g_ChoiseDiePos == 2)
        {
            g_ChoiseDiePos = 0;
        }
        while (pDieAnimeInfo[g_ChoiseDiePos].num == 0)
        {
            g_ChoiseDiePos++;
            if (g_ChoiseDiePos == 2)
            {
                g_ChoiseDiePos = 0;
            }
        }

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 1.0f;


        MovePlace = g_ChoisePiecePos + pDieAnimeInfo[g_ChoiseDiePos].num;
        if (MovePlace > 11)
        {
            MovePlace = 11 - (MovePlace - 11);
        }

        PieceNum = pTable[MovePlace].PieceNum;
        pMdlMngPieceMove->Pos[0] = pTable[MovePlace].PiecePos[PieceNum][0];
        pMdlMngPieceMove->Pos[1] = pTable[MovePlace].PiecePos[PieceNum][1];
        pMdlMngPieceMove->Pos[2] = pTable[MovePlace].PiecePos[PieceNum][2];
        pMdlMngPieceMove->bErase = 0;
    }


    if (lpPad->edge.bit.Rright && pMdlMngDie->Alpha == 1.0f)
    {
        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        PieceID = pTable[g_ChoisePiecePos].PieceID[PieceNum];


        ChangeAnimParam(&MdlMng[PIECE_MDLMNG_TOP + PieceID], 0, 0.0f);
        MGPieceSelectAnimeExit(PieceID);

        MGPieceMoveAnimeFirstInit(g_ChoiseDiePos, PieceID);
        MGPieceMoveAnimeInit(PieceID);

        SetDieAnimeInfoNum(g_ChoiseDiePos, 0);
        GameSt.sceneNo = 63;
        return;
    }


    if (lpPad->edge.bit.Rdown)
    {

        SND_Play2D(5001, 127, 0);


        PieceNum = pTable[g_ChoisePiecePos].PieceNum - 1;
        pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + pTable[g_ChoisePiecePos].PieceID[PieceNum]];

        pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + g_ChoiseDiePos];
        pMdlMngDie->Alpha = 0.3f;

        ChangeAnimParam(pMdlMngPiece, 0, 0.0f);
        pMdlMngPiece->Ang[0] = 0.0f;
        pMdlMngPiece->Ang[1] = DEG2RAD(-90.0f);
        pMdlMngPiece->Ang[2] = 0.0f;
        GameSt.sceneNo = 61;


        pMdlMngPieceMove->bErase = 1;
    }
}







static void Pad2PModeViewResultAnime1(void)
{

    g_TimerFrameNum--;


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 65;
        MGInitControl();
    }
}







static void Pad2PModeViewResultAnime2(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 66;
        MGInitControl();
    }
}







static void Pad2PModeViewResultAnime3(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 67;
        MGInitControl();
    }
}







static void Pad2PModeViewResult(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;


    GetAnalogPad(lpPad, &Stick);


    if (lpPad->edge.bit.Lup)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos--;
        if (g_MenuPos == 255)
        {
            g_MenuPos = 1;
        }
    }
    if (lpPad->edge.bit.Ldown)
    {

        SND_Play2D(5005, 127, 0);

        g_MenuPos++;
        if (g_MenuPos == 2)
        {
            g_MenuPos = 0;
        }
    }


    if (lpPad->edge.bit.Rright)
    {
        if (g_MenuPos == 0)
        {
            GameSt.sceneNo = 46;
            MGInitControl();
        }
        else if (g_MenuPos == 1)
        {
            GameSt.sceneNo = 68;
            MGInitControl();
        }
    }
}







static void PadGoTitleFade(void)
{
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    if (g_TimerFrameNum <= 0)
    {
        g_LoopOutFlag = 1;
    }
}







static void PadTMKMenuFromTopMenuFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 2;
        MGInitControl();
    }
}







static void PadSGHMenuFromTopMenuFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 5;
        MGInitControl();
    }
}







static void PadTopMenuFromTMKMenuFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 0;
        MGInitControl();
    }
}







static void PadTopMenuFromSGHMenuFadeTimer(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;


    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 0;
        MGInitControl();
    }
}







static void PadGoSGHJitsugiFade(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {









        GameSt.sceneNo = 73;
        MGInitControl();
    }
}







static void PadGoSGHShigiFade(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {









        GameSt.sceneNo = 75;
        MGInitControl();
    }
}







static void PadGoSGHTaisenFade(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {









        GameSt.sceneNo = 74;
        MGInitControl();
    }
}








static void PadGoSGHMenuFade(void)
{
    PADDATA *lpPad = lpPadData[GameSt.padport];
    unsigned short Stick;
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    int i;



    g_TimerFrameNum--;


    for (i = 0; i < SPRITE_NUM; i++)
    {
        if (lpSprite->a_sprite[i].draw_sw == 3)
        {
            if (lpSprite->a_sprite[i].anime_col[3] > 0)
            {
                lpSprite->a_sprite[i].anime_col[3]--;
            }
        }
        else if (lpSprite->a_sprite[i].draw_sw == 2)
        {
            if (lpSprite->a_sprite[i].anime_col[3] < lpSprite->a_sprite[i].col[3])
            {
                lpSprite->a_sprite[i].anime_col[3]++;
            }
        }
    }


    GetAnalogPad(lpPad, &Stick);


    if (g_TimerFrameNum <= 0)
    {
        GameSt.sceneNo = 5;
        MGInitTopMenu();
        MGInitControl();
    }
}
