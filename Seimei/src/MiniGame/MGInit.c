/*
 * MGInit.c
 *
 * What each scene of the board game sets up when it starts.
 */
#include "MGInit.h"
#include "../Anim.h"
#include "../Camera.h"
#include "../Draw.h"
#include "../DrawMng.h"
#include "../Main.h"
#include "../KuonMsg.h"
#include "../Model.h"
#include "GameFunc.h"
#include "MGAnime.h"
#include "MGMsg.h"
#include "MGPad.h"
#include "TMKSpriteInit.h"
#include "sce/stdlib.h"
#define TABLE_NUM 24 /* derived name */


static void MGInitGameStart(void);
static void MGInitTopPageMainFade(void);
static void MGInitOrder0(void);
static void MGInitOrder(void);
static void MGInitOrderCPU(void);
static void MGInitOrderThrow(void);
static void MGInitMainGame(void);
static void MGInitMainGameCPU(void);
static void MGInitDiceThrow(void);
static void MGInitResultAnime1(void);
static void MGInitResultAnime2(void);
static void MGInitResultAnime3(void);
static void MGInitDiceTutorialThrow(void);
static void MGInitReturnTopPageMainFade(void);
static void MGInitTopPageTutorialFade(void);
static void MGTutorialTextMode(void);
static void MGTutorialMode(void);
static void MGInitMovePieceFadeMode(void);
static void MGInitReturnTopPageTutorialFade(void);
static void MGInitComplsionFade(void);
static void MGInit2PMode2POrder(void);
static void MGInit2PModeResultAnime1(void);
static void MGInit2PModeResultAnime2(void);
static void MGInit2PModeResultAnime3(void);
static void MGInit2PModeTopPageMainFade(void);
static void MGInitGoTitle(void);
static void MGInitGoTMKMenuFromTopFade(void);
static void MGInitTMKMenu(void);
static void MGInitGoTopMenuFromTMKFade(void);
static void MGInitGoSGHMenuFromTopFade(void);
static void MGInitSGHMenu(void);
static void MGInitGoTopMenuFromSGHFade(void);
static void MGInitGoSGHMenuFade(void);

/* By GAME_ST.sceneNo. */
void (*g_MGInitFuncTbl[77])(void) = {
    MGInitGameStart,                 /* 0 */
    MGInitGoTMKMenuFromTopFade,      /* 1 */
    MGInitTMKMenu,                   /* 2 */
    MGInitGoTopMenuFromTMKFade,      /* 3 */
    MGInitGoSGHMenuFromTopFade,      /* 4 */
    MGInitSGHMenu,                   /* 5 */
    MGInitGoTopMenuFromSGHFade,      /* 6 */
    MGInitTopPageMainFade,           /* 7 */
    MGInitOrder0,                    /* 8 */
    MGInitOrder,                     /* 9 */
    MGInitOrderThrow,                /* 10 */
    0,                               /* 11 */
    MGInitOrderCPU,                  /* 12 */
    MGInitOrderThrow,                /* 13 */
    0,                               /* 14 */
    0,                               /* 15 */
    MGInitMainGame,                  /* 16 */
    MGInitDiceThrow,                 /* 17 */
    0,                               /* 18 */
    0,                               /* 19 */
    0,                               /* 20 */
    MGInitMainGameCPU,               /* 21 */
    MGInitDiceThrow,                 /* 22 */
    0,                               /* 23 */
    0,                               /* 24 */
    0,                               /* 25 */
    MGInitResultAnime1,              /* 26 */
    MGInitResultAnime2,              /* 27 */
    MGInitResultAnime3,              /* 28 */
    0,                               /* 29 */
    MGInitReturnTopPageMainFade,     /* 30 */
    MGInitTopPageTutorialFade,       /* 31 */
    MGTutorialTextMode,              /* 32 */
    0,                               /* 33 */
    0,                               /* 34 */
    MGTutorialMode,                  /* 35 */
    MGInitDiceTutorialThrow,         /* 36 */
    0,                               /* 37 */
    0,                               /* 38 */
    0,                               /* 39 */
    MGInitMovePieceFadeMode,         /* 40 */
    MGTutorialTextMode,              /* 41 */
    0,                               /* 42 */
    MGInitReturnTopPageTutorialFade, /* 43 */
    MGInitComplsionFade,             /* 44 */
    MGInit2PModeTopPageMainFade,     /* 45 */
    MGInitOrder0,                    /* 46 */
    MGInitOrder,                     /* 47 */
    MGInitOrderThrow,                /* 48 */
    MGInit2PMode2POrder,             /* 49 */
    MGInitOrder,                     /* 50 */
    MGInitOrderThrow,                /* 51 */
    0,                               /* 52 */
    0,                               /* 53 */
    MGInitMainGame,                  /* 54 */
    MGInitDiceThrow,                 /* 55 */
    0,                               /* 56 */
    0,                               /* 57 */
    0,                               /* 58 */
    MGInitMainGame,                  /* 59 */
    MGInitDiceThrow,                 /* 60 */
    0,                               /* 61 */
    0,                               /* 62 */
    0,                               /* 63 */
    MGInit2PModeResultAnime1,        /* 64 */
    MGInit2PModeResultAnime2,        /* 65 */
    MGInit2PModeResultAnime3,        /* 66 */
    0,                               /* 67 */
    MGInitReturnTopPageMainFade,     /* 68 */
    MGInitGoTitle,                   /* 69 */
    MGInitTopPageMainFade,           /* 70 */
    MGInitTopPageMainFade,           /* 71 */
    MGInitTopPageMainFade,           /* 72 */
    0,                               /* 73 */
    0,                               /* 74 */
    0,                               /* 75 */
    MGInitGoSGHMenuFade,             /* 76 */
};

static unsigned char g_AIType;
static unsigned char g_WinNum[2];
static unsigned char g_WinFlag;





























unsigned char GetAIType(void)
{
    return g_AIType;
}







unsigned char *GetWinNum(void)
{
    return g_WinNum;
}








void SetWinNumAdd(unsigned char Side)
{
    g_WinNum[Side]++;
    if (g_WinNum[Side] > 99) { g_WinNum[Side] = 99; }
}







unsigned char GetWinFlag(void)
{
    return g_WinFlag;
}







void SetWinFlag(unsigned char flag)
{
    g_WinFlag = flag;
}







void MGInitControl(void)
{

    if (g_MGInitFuncTbl[GameSt.sceneNo] == 0)
    {
        return;
    }


    g_MGInitFuncTbl[GameSt.sceneNo]();
}







void MGInitTexInfo(MG_SPRITE_DRAW *lpSprite, MG_SPRITE_DRAW *lpTextureInfo)
{
    int i;


    MG_SPRITE_INFO a_table[SPRITE_NUM] = {
#include "MGInit/MGInitTexInfo.a_table.inc"
    };




























































































































































    for (i = 0; i < SPRITE_NUM; i++)
    {
        lpSprite->a_sprite[i] = a_table[i];
    }
#ifdef VERSION_PAL
    if (GameSt.TextLanguage == TEXT_GERMAN)
    {
        MG_SPRITE_INFO a_tableG[12] = {
#include "MGInit/MGInitTexInfo.a_tableG.inc"
        };

        for (i = 0; i < 12; i++)
        {
            lpSprite->a_sprite[i + 89] = a_tableG[i];
        }
    }
#endif
}







void MGInitMdlInfo(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
    unsigned char komaNum;




    /* the dice */
    SetMdlMng(lpMdlMng, &MdlData[0]);
    lpMdlMng++;


    SetMdlMng(lpMdlMng, &MdlData[0]);

    /* the pieces */
    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP];
    for (komaNum = 0; komaNum < PLAYER_PIECE_NUM; komaNum++)
    {
        SetMdlMng(lpMdlMng, &MdlData[1]);
        lpMdlMng++;
    }


    for (komaNum = 0; komaNum < PLAYER_PIECE_NUM; komaNum++)
    {
        SetMdlMng(lpMdlMng, &MdlData[2]);
        lpMdlMng++;
    }

    /* their shadows */
    lpMdlMng = &MdlMng[SHADOW_MDLMNG_TOP];
    for (komaNum = 0; komaNum < PIECE_NUM; komaNum++)
    {
        SetMdlMng(lpMdlMng, &MdlData[6]);
        lpMdlMng++;
    }

    /* the markers */
    lpMdlMng = &MdlMng[MARKER_MDLMNG_TOP];
    SetMdlMng(lpMdlMng, &MdlData[3]);
    lpMdlMng++;
    SetMdlMng(lpMdlMng, &MdlData[3]);

    /* the fans of the result */
    lpMdlMng = &MdlMng[FAN_MDLMNG_TOP];
    SetMdlMng(lpMdlMng, &MdlData[4]);
    lpMdlMng++;
    SetMdlMng(lpMdlMng, &MdlData[5]);

    /* the board */
    lpMdlMng = &MdlMng[BOARD_MDLMNG];
    SetMdlMng(lpMdlMng, &MdlData[76]);
    lpMdlMng->Pos[1] = 0.0f;
    lpMdlMng->Scl[0] *= 7.5f;
    lpMdlMng->Scl[2] *= 5.0f;
}








void MGFreeMdlInfo(void)
{
    FreeAllMdlMng();
}







void MGInitCamData(void)
{
    sceVu0FVECTOR camPos = {0.0f, -1.6f, -1.5f, 1.0f};
    sceVu0FVECTOR camAng = {-0.9010764f, 0.0f, 0.0f, 1.0f};


    InitCamera();
    SetCameraPos(camPos);
    SetCameraAng(camAng);
    lpDrawMng->fov = 1.1f;
    DrawSetViewRange();
}







void MGInitPieceTbl(MGPIECETBL *pPieceTable)
{
    MGPIECETBL *pTable;
    unsigned char TableNum;
    unsigned char TablePos;
    unsigned char PieceListNum;
    float aPosX[12];
    float aPosY[4];
    float aPosZ[4];
    unsigned char count;
    unsigned char countY; /* derived name */
    unsigned char countZ;






    for (count = 0; count < sizeof(aPosX) / sizeof(float); count++)
    {
        aPosX[count] = 0.68f + -0.124f * count;

    }


    for (count = 0; count < sizeof(aPosY) / sizeof(float); count++)
    {
        aPosY[count] = -0.015f + -0.027f * count;

    }


    for (count = 0; count < sizeof(aPosZ) / sizeof(float); count++)
    {
        aPosZ[count] = -0.17f + -0.1f * count;
    }


    for (TableNum = 0; TableNum < 2; TableNum++)
    {
        for (TablePos = 0; TablePos < 12; TablePos++)
        {
            countY = 0;
            countZ = 0;

            pTable = &pPieceTable[TablePos + TableNum * 12];
            pTable->PieceNum = 0;
            for (PieceListNum = 0; PieceListNum < 16; PieceListNum++)
            {
                pTable->PieceID[PieceListNum] = 255;
                pTable->PiecePos[PieceListNum][0] = aPosX[TablePos];
                pTable->PiecePos[PieceListNum][1] = aPosY[countY];
                pTable->PiecePos[PieceListNum][2] = TableNum == 0 ? -aPosZ[countZ] - 0.02f : aPosZ[countZ] - 0.02f;
                countZ++;
                if (countZ == 4)
                {
                    countY++;
                    countZ = 0;
                }
            }
        }
    }
}








static void MGInitGameStart(void)
{ MGPIECETBL *pPieceTable; MGPIECETBL *pTable; MGPIECEANIME *pPieceAnime; MGDIEANIME *pDieAnime; struct _mdlmng *lpMdlMng;
    unsigned char TablePos;
    unsigned char PieceNum;
    unsigned char *MenuPos;
    MG_SPRITE_DRAW *lpSprite;
#ifndef VERSION_JPN
    gsHdOrderSerMsg = (unsigned short **)KnMsgMng_GetMsgStr(300402);

    gsHdPlayerName[0][0] = (unsigned short **)KnMsgMng_GetMsgStr(300403);
    gsHdPlayerName[0][1] = (unsigned short **)KnMsgMng_GetMsgStr(300404);
    gsHdPlayerName[1][0] = (unsigned short **)KnMsgMng_GetMsgStr(300405);
    gsHdPlayerName[1][1] = (unsigned short **)KnMsgMng_GetMsgStr(300406);


    gsHdNowPlayerMsg[0][0] = (unsigned short **)KnMsgMng_GetMsgStr(300407);
    gsHdNowPlayerMsg[0][1] = (unsigned short **)KnMsgMng_GetMsgStr(300408);
    gsHdNowPlayerMsg[1][0] = (unsigned short **)KnMsgMng_GetMsgStr(300409);
    gsHdNowPlayerMsg[1][1] = (unsigned short **)KnMsgMng_GetMsgStr(300410);





    gsOrderEndMsg[0][0] = (unsigned short **)KnMsgMng_GetMsgStr(300411);
    gsOrderEndMsg[0][1] = (unsigned short **)KnMsgMng_GetMsgStr(300412);
    gsOrderEndMsg[1][0] = (unsigned short **)KnMsgMng_GetMsgStr(300413);
    gsOrderEndMsg[1][1] = (unsigned short **)KnMsgMng_GetMsgStr(300414);

    gsOrderRetryMsg = (unsigned short **)KnMsgMng_GetMsgStr(300415);

    gsHelpTurnRestMsg = (unsigned short **)KnMsgMng_GetMsgStr(300416);



    gsScoreMsg[0][0] = (unsigned short **)KnMsgMng_GetMsgStr(300417);
    gsScoreMsg[0][1] = (unsigned short **)KnMsgMng_GetMsgStr(300418);
    gsScoreMsg[0][2] = (unsigned short **)KnMsgMng_GetMsgStr(300419);
    gsScoreMsg[1][0] = (unsigned short **)KnMsgMng_GetMsgStr(300420);
    gsScoreMsg[1][1] = (unsigned short **)KnMsgMng_GetMsgStr(300421);
    gsScoreMsg[1][2] = (unsigned short **)KnMsgMng_GetMsgStr(300422);

    gsReplayMsg[0] = (unsigned short **)KnMsgMng_GetMsgStr(300423);
    gsReplayMsg[1] = (unsigned short **)KnMsgMng_GetMsgStr(300424);
    gsReplayMsg[2] = (unsigned short **)KnMsgMng_GetMsgStr(300425);

    gsGameEndMsg[0] = (unsigned short **)KnMsgMng_GetMsgStr(300426);
    gsGameEndMsg[1] = (unsigned short **)KnMsgMng_GetMsgStr(300427);
    gsGameEndMsg[2] = (unsigned short **)KnMsgMng_GetMsgStr(300428);

    gsHelpKakunin = (unsigned short **)KnMsgMng_GetMsgStr(300429);

    gsHelpDiceCast = (unsigned short **)KnMsgMng_GetMsgStr(300430);

    gsHelpChoiKoma = (unsigned short **)KnMsgMng_GetMsgStr(300431);

    gsHelpChoiDice = (unsigned short **)KnMsgMng_GetMsgStr(300432);
#endif




    pPieceTable = GetPieceTable();

    pPieceAnime = GetPieceAnimeInfo();
    pDieAnime = GetDieAnimeInfo();




    MenuPos = GetMenuPos();
    lpSprite = GetSpriteDraw();


    *MenuPos = 0;








    for (TablePos = 0; TablePos < TABLE_NUM; TablePos++)
    {
        pPieceTable[TablePos].PieceNum = 0;
    }


    pDieAnime[0].IndexAnim = 0;
    pDieAnime[1].IndexAnim = 0;


    for (PieceNum = 0; PieceNum < PIECE_NUM; PieceNum++)
    {
        pPieceAnime[PieceNum].IndexAnim = 0;
    }



    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP];
    pTable = &pPieceTable[0];

    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {
        pTable->PieceID[PieceNum] = PieceNum;
        pTable->PieceNum++;


        lpMdlMng->Pos[0] = pTable->PiecePos[PieceNum][0];
        lpMdlMng->Pos[1] = pTable->PiecePos[PieceNum][1];
        lpMdlMng->Pos[2] = pTable->PiecePos[PieceNum][2];



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;

        lpMdlMng->bErase = 0;



        ChangeAnimParam(lpMdlMng, 0, 0.0f);


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP + PLAYER_PIECE_NUM];
    pTable = &pPieceTable[12];

    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {
        pTable->PieceID[PieceNum] = PieceNum + 15;
        pTable->PieceNum++;


        lpMdlMng->Pos[0] = pTable->PiecePos[PieceNum][0];
        lpMdlMng->Pos[1] = pTable->PiecePos[PieceNum][1];
        lpMdlMng->Pos[2] = pTable->PiecePos[PieceNum][2];



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;


        ChangeAnimParam(lpMdlMng, 0, 0.0f);


        lpMdlMng->bErase = 0;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;

        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[MARKER_MDLMNG_TOP];


    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Alpha = 0.18f;


        lpMdlMng->bErase = 1;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }



    lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];

    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->bErase = 1;
        lpMdlMng->Scl[0] = 1.0f;
        lpMdlMng->Scl[1] = 1.0f;
        lpMdlMng->Scl[2] = 1.0f;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }



    lpMdlMng = &MdlMng[FAN_MDLMNG_TOP];
    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->Pos[1] = -0.7f;
        lpMdlMng->Pos[2] = -1.0f;
        lpMdlMng->Ang[0] = -0.9010764f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;
        lpMdlMng->bErase = 1;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }













    g_AIType = rand() % 2;


    g_WinNum[0] = 0;
    g_WinNum[1] = 0;


    InitCatchUpMode();


    MGInitTopMenu();


    SetMenuPos(0);


    MGTopMenuChoise(*GetMenuPos());

}







static void MGInitTopPageMainFade(void)
{
    SetTimerFrameNum(128);
    MGInitTopMenuMainFade();








}







static void MGInitOrder0(void)
{
    MGTutorialTextMode();


    MGInitOrderPlay();
}







static void MGInitOrder(void)
{



    MGDiceAnimeStart(1, 1);


    MGInitOrderPlay();
}







static void MGInitOrderCPU(void)
{



    SetTimerFrameNum(20);


    MGDiceAnimeStart(1, 1);


    MGInitOrderPlay();
}








static void MGInitOrderThrow(void)
{
    MGDiceAnimeStart(1, 2);
}







static void MGInitMainGame(void)
{

    MGInitMainPlay();


    MGDiceAnimeStart(2, 1);
}







static void MGInitMainGameCPU(void)
{

    MGInitMainPlay();


    SetTimerFrameNum(20);


    MGDiceAnimeStart(2, 1);
}







static void MGInitDiceThrow(void)
{

    MGInitMainPlay();

    MGDiceAnimeStart(2, 2);
}







static void MGInitResultAnime1(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[FAN_MDLMNG_TOP + g_WinFlag];


    SetTimerFrameNum(80);

    lpMdlMng->bErase = 0;



    ChangeAnimParam(lpMdlMng, 3, 0.0f);
}







static void MGInitResultAnime2(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[FAN_MDLMNG_TOP + g_WinFlag];


    SetTimerFrameNum(128);


    ChangeAnimParam(lpMdlMng, 0, 0.0f);


    if (g_WinFlag == 0)
    {
        MGInitResultWinTexAniFade();
    }
    else if (g_WinFlag == 1)
    {
        MGInitResultLoseTexAniFade();
    }

}







static void MGInitResultAnime3(void)
{
    struct _mdlmng *lpMdlMng;
    unsigned char PieceNum;
    unsigned char *pMenuPos = GetMenuPos();


    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP];
    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {

        lpMdlMng->bErase = 1;

        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP + PLAYER_PIECE_NUM];
    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {

        lpMdlMng->bErase = 1;

        lpMdlMng++;
    }


    if (g_WinFlag == 0)
    {
        MGInitResultWinTexAniFade2();
    }
    else if (g_WinFlag == 1)
    {
        MGInitResultLoseTexAniFade2();
    }


    SetTimerFrameNum(128);


    *pMenuPos = 0;
}








static void MGInitDiceTutorialThrow(void)
{
    MGDiceAnimeStart(2, 2);
}







static void MGInitReturnTopPageMainFade(void)
{
    unsigned char *pMenuPos = GetMenuPos();
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();

    *pMenuPos = 0;






    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());

    SetTimerFrameNum(128);

    MGInitReturnTopMenuMainFade();


    InitCatchUpMode();







}







static void MGInitTopPageTutorialFade(void)
{
    SetTimerFrameNum(158);
    MGInitTopMenuTutorialFade();








}







static void MGTutorialTextMode(void)
{
    MGPIECETBL *pPieceTable = GetPieceTable();
    MGPIECETBL *pTable;
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo();
    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    struct _mdlmng *lpMdlMng;
    unsigned char TablePos;
    unsigned char PieceNum;

    unsigned char *MenuPos = GetMenuPos();
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();


    *MenuPos = 0;








    for (TablePos = 0; TablePos < TABLE_NUM; TablePos++)
    {
        pPieceTable[TablePos].PieceNum = 0;
    }


    pDieAnime[0].IndexAnim = 0;
    pDieAnime[1].IndexAnim = 0;


    for (PieceNum = 0; PieceNum < PIECE_NUM; PieceNum++)
    {
        pPieceAnime[PieceNum].IndexAnim = 0;
    }



    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP];
    pTable = &pPieceTable[0];

    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {
        pTable->PieceID[PieceNum] = PieceNum;
        pTable->PieceNum++;


        lpMdlMng->Pos[0] = pTable->PiecePos[PieceNum][0];
        lpMdlMng->Pos[1] = pTable->PiecePos[PieceNum][1];
        lpMdlMng->Pos[2] = pTable->PiecePos[PieceNum][2];



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;


        ChangeAnimParam(lpMdlMng, 0, 0.0f);


        lpMdlMng->bErase = 0;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;

        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP + PLAYER_PIECE_NUM];
    pTable = &pPieceTable[12];

    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {
        pTable->PieceID[PieceNum] = PieceNum + 15;
        pTable->PieceNum++;


        lpMdlMng->Pos[0] = pTable->PiecePos[PieceNum][0];
        lpMdlMng->Pos[1] = pTable->PiecePos[PieceNum][1];
        lpMdlMng->Pos[2] = pTable->PiecePos[PieceNum][2];



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;


        ChangeAnimParam(lpMdlMng, 0, 0.0f);


        lpMdlMng->bErase = 0;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;

        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[MARKER_MDLMNG_TOP];


    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->Scl[0] = 2.3f;
        lpMdlMng->Scl[1] = 2.3f;
        lpMdlMng->Scl[2] = 2.3f;



        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;


        lpMdlMng->Alpha = 0.25f;


        lpMdlMng->bErase = 1;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }



    lpMdlMng = &MdlMng[FAN_MDLMNG_TOP];
    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->Pos[1] = -0.7f;
        lpMdlMng->Pos[2] = -1.0f;
        lpMdlMng->Ang[0] = -0.9010764f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;
        lpMdlMng->bErase = 1;
        lpMdlMng++;
    }



    lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];

    for (PieceNum = 0; PieceNum < 2; PieceNum++)
    {
        lpMdlMng->bErase = 1;
        lpMdlMng->Scl[0] = 1.0f;
        lpMdlMng->Scl[1] = 1.0f;
        lpMdlMng->Scl[2] = 1.0f;


        lpMdlMng->HitHigh = 0.0f;
        lpMdlMng->ShadowSize = 0.1f;
        lpMdlMng++;
    }



    MGInitTutorialTextView();
}







static void MGTutorialMode(void)
{

    MGInitTutorialView();


    MGDiceAnimeStart(2, 1);
}







static void MGInitMovePieceFadeMode(void)
{
    SetTimerFrameNum(128);
    MGInitMovePieceFade();
}







static void MGInitReturnTopPageTutorialFade(void)
{
    unsigned char *pMenuPos = GetMenuPos();
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();

    *pMenuPos = 0;






    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());

    SetTimerFrameNum(128);

    MGInitReturnTopMenuMainFade();








}








static void MGInitComplsionFade(void)
{
    unsigned char *pMenuPos = GetMenuPos();
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();
    MGPIECEANIME *pPieceAnime = GetPieceAnimeInfo();
    MGDIEANIME *pDieAnime = GetDieAnimeInfo();
    unsigned char PieceNum;

    *pMenuPos = 0;






    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());


    SetTimerFrameNum(128);

    MGInitReturnTopMenuMainFade();



    pDieAnime[0].IndexAnim = 0;
    pDieAnime[1].IndexAnim = 0;


    for (PieceNum = 0; PieceNum < PIECE_NUM; PieceNum++)
    {
        pPieceAnime[PieceNum].IndexAnim = 0;
    }









}








static void MGInit2PMode2POrder(void)
{
    SetTimerFrameNum(25);
}







static void MGInit2PModeResultAnime1(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[FAN_MDLMNG_TOP];


    SetTimerFrameNum(80);

    lpMdlMng->bErase = 0;



    ChangeAnimParam(lpMdlMng, 3, 0.0f);
}







static void MGInit2PModeResultAnime2(void)
{
    struct _mdlmng *lpMdlMng = &MdlMng[FAN_MDLMNG_TOP];


    SetTimerFrameNum(128);


    ChangeAnimParam(lpMdlMng, 0, 0.0f);


    if (g_WinFlag == 0)
    {
        MGInit2PModeResultWinTexAniFade();
    }
    else if (g_WinFlag == 1)
    {
        MGInit2PModeResultLoseTexAniFade();
    }

}







static void MGInit2PModeResultAnime3(void)
{
    struct _mdlmng *lpMdlMng;
    unsigned char PieceNum;
    unsigned char *pMenuPos = GetMenuPos();


    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP];
    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {

        lpMdlMng->bErase = 1;

        lpMdlMng++;
    }

    lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP + PLAYER_PIECE_NUM];
    for (PieceNum = 0; PieceNum < PLAYER_PIECE_NUM; PieceNum++)
    {

        lpMdlMng->bErase = 1;

        lpMdlMng++;
    }


    if (g_WinFlag == 0)
    {
        MGInit2PModeResultWinTexAniFade2();
    }
    else if (g_WinFlag == 1)
    {
        MGInit2PModeResultLoseTexAniFade2();
    }


    SetTimerFrameNum(128);


    *pMenuPos = 0;
}







static void MGInit2PModeTopPageMainFade(void)
{
    SetTimerFrameNum(128);
    MGInitTopMenuMainFade();








}







static void MGInitGoTitle(void)
{
    SetTimerFrameNum(128);
    MGInitGoTitleFade();








}







static void MGInitGoTMKMenuFromTopFade(void)
{

    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());


    MGInitTMKMenuFromTopMenuFade();


    SetTimerFrameNum(128);
}







static void MGInitTMKMenu(void)
{

    MGInitTMKGameMenu();


    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());


    g_WinNum[0] = 0;
    g_WinNum[1] = 0;


}







static void MGInitGoTopMenuFromTMKFade(void)
{

    SetMenuPos(0);


    MGTopMenuChoise(*GetMenuPos());


    MGInitTopMenuFromGameMenuFade();


    SetTimerFrameNum(128);
}







static void MGInitGoSGHMenuFromTopFade(void)
{

    SetMenuPos(0);



    MGTMKMenuChoise(*GetMenuPos());

    MGInitSGHMenuFromTopMenuFade();


    SetTimerFrameNum(128);
}







static void MGInitSGHMenu(void)
{


    MGTutorialTextMode();


    MGInitSGHGameMemu();


    SetMenuPos(0);



    MGTMKMenuChoise(*GetMenuPos());
}







static void MGInitGoTopMenuFromSGHFade(void)
{

    SetMenuPos(0);


    MGTopMenuChoise(*GetMenuPos());


    MGInitTopMenuFromGameMenuFade();


    SetTimerFrameNum(128);
}







static void MGInitGoSGHMenuFade(void)
{
    unsigned char *pMenuPos = GetMenuPos();
    MG_SPRITE_DRAW *lpSprite = GetSpriteDraw();

    *pMenuPos = 0;


    SetMenuPos(0);


    MGTMKMenuChoise(*GetMenuPos());

    SetTimerFrameNum(128);

    MGInitReturnSGHMenuFade();


    InitCatchUpMode();








}
