#include "GameFunc.h"
#include "../KuonMsg.h"
#include "../Main.h"
#include "../Pad.h"
#include "MGFont.h"
#include "MGInit.h"
#include "MGMsg.h"
#include "MGPad.h"
#include "MiniGame.h"

static void MGMainMenuText(void);
static void MGOrderPlayerText0(void);
static void MGOrderPlayerText1(void);
static void MGOrderPlayerText2(void);
static void MGOrderPlayerText3(void);
static void MGOrderCPUText1(void);
static void MGOrderCPUText2(void);
static void MGOrderCPUText3(void);
static void MGOrderLastView(void);
static void MGDiceThrowPlayer(void);
static void MGDiceThrowPlayer1(void);
static void MGChoisePiecePlayer(void);
static void MGChoiseDiePlayer(void);
static void MGDiceThrowCPU(void);
static void MGViewResult(void);
static void MGTutorialText1View(void);
static void MGTutorialText2View(void);
static void MGTutorialText3View(void);
static void MGTutorialThrowText(void);
static void MGTutorialThrowNowText(void);
static void MGTutorialChoisePiece(void);
static void MGTutorialChoiseDie(void);
static void MGTutorialText4View(void);
static void MGTutorialOnmoreText(void);
static void MGTutorialMenuText(FONT_COLOR MenuCol, FONT_COLOR AgainCol, FONT_COLOR ShadowCol);
static void MG2PModeOrderPlayerText0(void);
static void MG2PMode1POrderPlayerText1(void);
static void MG2PMode1POrderPlayerText2(void);
static void MG2PMode1POrderPlayerText3(void);
static void MG2PMode2POrderPlayerText1(void);
static void MG2PMode2POrderPlayerText2(void);
static void MG2PMode2POrderPlayerText3(void);
static void MG2PModeOrderLastView(void);
static void MG2PMode1PDiceThrowPlayer(void);
static void MG2PMode1PDiceThrowPlayer1(void);
static void MG2PMode1PChoisePiecePlayer(void);
static void MG2PMode1PChoiseDiePlayer(void);
static void MG2PMode2PDiceThrowPlayer(void);
static void MG2PMode2PDiceThrowPlayer1(void);
static void MG2PMode2PChoisePiecePlayer(void);
static void MG2PMode2PChoiseDiePlayer(void);
static void MG2PModeViewResult(void);

/* By GAME_ST.sceneNo. */
static void (*g_MGTextFuncTbl[77])(void) = {
    0,                           /* 0 */
    0,                           /* 1 */
    MGMainMenuText,              /* 2 */
    0,                           /* 3 */
    0,                           /* 4 */
    MGMainMenuText,              /* 5 */
    0,                           /* 6 */
    0,                           /* 7 */
    MGOrderPlayerText0,          /* 8 */
    MGOrderPlayerText1,          /* 9 */
    MGOrderPlayerText2,          /* 10 */
    MGOrderPlayerText3,          /* 11 */
    MGOrderCPUText1,             /* 12 */
    MGOrderCPUText2,             /* 13 */
    MGOrderCPUText3,             /* 14 */
    MGOrderLastView,             /* 15 */
    MGDiceThrowPlayer,           /* 16 */
    MGDiceThrowPlayer1,          /* 17 */
    MGChoisePiecePlayer,         /* 18 */
    MGChoiseDiePlayer,           /* 19 */
    MGDiceThrowPlayer1,          /* 20 */
    MGDiceThrowCPU,              /* 21 */
    MGDiceThrowCPU,              /* 22 */
    MGDiceThrowCPU,              /* 23 */
    MGDiceThrowCPU,              /* 24 */
    MGDiceThrowCPU,              /* 25 */
    0,                           /* 26 */
    0,                           /* 27 */
    0,                           /* 28 */
    MGViewResult,                /* 29 */
    0,                           /* 30 */
    0,                           /* 31 */
    MGTutorialText1View,         /* 32 */
    MGTutorialText2View,         /* 33 */
    MGTutorialText3View,         /* 34 */
    MGTutorialThrowText,         /* 35 */
    MGTutorialThrowNowText,      /* 36 */
    MGTutorialChoisePiece,       /* 37 */
    MGTutorialChoiseDie,         /* 38 */
    MGTutorialThrowNowText,      /* 39 */
    0,                           /* 40 */
    MGTutorialText4View,         /* 41 */
    MGTutorialOnmoreText,        /* 42 */
    0,                           /* 43 */
    0,                           /* 44 */
    0,                           /* 45 */
    MG2PModeOrderPlayerText0,    /* 46 */
    MG2PMode1POrderPlayerText1,  /* 47 */
    MG2PMode1POrderPlayerText2,  /* 48 */
    MG2PMode1POrderPlayerText3,  /* 49 */
    MG2PMode2POrderPlayerText1,  /* 50 */
    MG2PMode2POrderPlayerText2,  /* 51 */
    MG2PMode2POrderPlayerText3,  /* 52 */
    MG2PModeOrderLastView,       /* 53 */
    MG2PMode1PDiceThrowPlayer,   /* 54 */
    MG2PMode1PDiceThrowPlayer1,  /* 55 */
    MG2PMode1PChoisePiecePlayer, /* 56 */
    MG2PMode1PChoiseDiePlayer,   /* 57 */
    MG2PMode1PDiceThrowPlayer1,  /* 58 */
    MG2PMode2PDiceThrowPlayer,   /* 59 */
    MG2PMode2PDiceThrowPlayer1,  /* 60 */
    MG2PMode2PChoisePiecePlayer, /* 61 */
    MG2PMode2PChoiseDiePlayer,   /* 62 */
    MG2PMode2PDiceThrowPlayer1,  /* 63 */
    0,                           /* 64 */
    0,                           /* 65 */
    0,                           /* 66 */
    MG2PModeViewResult,          /* 67 */
    0,                           /* 68 */
    0,                           /* 69 */
    0,                           /* 70 */
    0,                           /* 71 */
    0,                           /* 72 */
    0,                           /* 73 */
    0,                           /* 74 */
    0,                           /* 75 */
    0,                           /* 76 */
};

static char *MGGetDiceMsg(unsigned char num) /* derived name */
{
    switch (num)
    {
    case 1:
        return "１";
    case 2:
        return "２";
    case 3:
        return "３";
    case 4:
        return "４";
    case 5:
        return "５";
    case 6:
        return "６";
    default:
        return "\0";
    }
}



























void MGTextControl(void)
{

    if (g_MGTextFuncTbl[GameSt.sceneNo] == 0)
    {
        return;
    }


    g_MGTextFuncTbl[GameSt.sceneNo]();
}
















static void MGMainMenuText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    unsigned char *MenuPos = GetMenuPos();


    if (*MenuPos == 1 && CheckPadEnable(1) == 0)
    {
        MGFontPrintXYSclColShadow(48.0f, 379.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  "　　コントローラ端子２にコントローラが");





        MGFontPrintXYSclColShadow(48.0f, 401.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  "　　ささっていません。");





    }










































}




























static void MGOrderPlayerText0(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);











    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdOrderSerMsg);







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MGOrderPlayerText1(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);













    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MGOrderPlayerText2(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);













    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);







}







static void MGOrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));










    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MGOrderCPUText1(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);













    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][1], gsHdPlayerName[0][1]);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));







}







static void MGOrderCPUText2(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);













    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][1], gsHdPlayerName[0][1]);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));






}







static void MGOrderCPUText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));





}








static void MGOrderLastView(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};




    MGFontPrintXYSclColShadow(46.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);







    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);







    if (pDie[0] == pDie[1])
    {

        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderRetryMsg);





    }
    else if (pDie[0] > pDie[1])
    {

        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[0][0]);





    }

    else
    {
        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[0][1]);





    }
}







static void MGDiceThrowPlayer(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MGDiceThrowPlayer1(void)
{
    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);







}







static void MGChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);






}







static void MGChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][0], gsHdPlayerName[0][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiDice);






}








static void MGDiceThrowCPU(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[0][1], gsHdPlayerName[0][1]);







}

/*
 * Derived. The link removed this function (docs/DECISIONS.md, "Link-removed functions"): the debug
 * information has one char[256] more than there are variables of that type. Lines 984 to 1034 are
 * free, and the compiler's numbers are short between MGDiceThrowCPU and MGViewResult. Each of
 * these has the one use that lists it; the form of the uses and the name are derived, and what the
 * function did is not known.
 */
static void MGDiceThrowCPU1(void) /* derived name */
{
    char tmp[256] = {0};
}






































static void MGViewResult(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    FONT_COLOR ChoiceCol = {255, 153, 0, 128};
    FONT_COLOR UnchoiceCol = {255, 255, 255, 48};

    unsigned char *pDie = GetDiceNum();
    unsigned char *pWinNum = GetWinNum();
    MGPIECETBL *pPieceTable = GetPieceTable();
    unsigned char *MenuPos = GetMenuPos();



    MGFontPrintXYSclColShadow(45.0f, 300.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              (char *)gsScoreMsg[0][0]);






    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              gsScoreMsg[0][1], pWinNum[0]);







    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              gsScoreMsg[0][2], pWinNum[1]);









    MGFontPrintXYSclColShadow(320.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsReplayMsg[0]);





    if (*MenuPos == 0)
    {
        MGFontPrintXYSclColShadow(320.0f, 328.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[1]);






        MGFontPrintXYSclColShadow(320.0f, 356.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[2]);





    }
    else if (*MenuPos == 1)
    {
        MGFontPrintXYSclColShadow(320.0f, 328.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[1]);






        MGFontPrintXYSclColShadow(320.0f, 356.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[2]);





    }

}


























































void MGComplsionText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    FONT_COLOR YesCol = {255, 153, 0, 128};
    FONT_COLOR NoCol = {255, 153, 0, 128};
    FONT_COLOR UnchoiceCol = {255, 255, 255, 48};

    unsigned char *MenuPos = GetMenuPos();

    MGFontPrintXYSclColShadow(116.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsGameEndMsg[0]);






    if (*MenuPos == 0)
    {
        MGFontPrintXYSclColShadow(236.0f, 220.0f, 0.8f, 0.8f, YesCol, ShadowCol,
                                  (char *)gsGameEndMsg[1]);






        MGFontPrintXYSclColShadow(229.0f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  gsGameEndMsg[2]);





    }
    else if (*MenuPos == 1)
    {
        MGFontPrintXYSclColShadow(236.0f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsGameEndMsg[1]);






        MGFontPrintXYSclColShadow(229.0f, 245.0f, 0.8f, 0.8f, NoCol, ShadowCol,
                                  gsGameEndMsg[2]);





    }
}

































static void MGTutorialText1View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "双六のルールの一つである");
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "「柳」は、");
    MGFontPrintXYSclColShadow(70.0f, 123.0f, 0.5f, 0.5f, FontCol, ShadowCol,
                              "つみかえ");
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "「白黒に分かれ、１５個のコマを");
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　全て先に自分の陣地に入れた");
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　方の勝ち」");
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "というものです。");
    MGFontPrintXYSclColShadow(64.0f, 328.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　これから順を追って説明します。");







}







static void MGTutorialText2View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "最初にサイを投げ、順番を決めます。");
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "出た目の大きい方が先手です。");
    MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "両者同じ目が出た場合は投げ直します。");
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "自分の番でサイを二つ投げ、");
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "サイ一つにつきコマを一つ選び、");
    MGFontPrintXYSclColShadow(64.0f, 244.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "目の数だけ進めます。");
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "連続して同じコマを選んでも");
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "構\いません。");
}







static void MGTutorialText3View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "②でサイを投げます。");
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "コマやサイを選択する場合、");
    MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "①を使用します。");
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "コマの選択は、③で決定を");
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "解除することが出来ます。　");
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "また、ゲーム中にＳＴＡＲＴボタンで、");
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "メニューに戻ることが出来ます。");
    MGFontPrintXYSclColShadow(64.0f, 356.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "では、実際にやってみましょう。");







}







static void MGTutorialThrowText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　　　　　　　　　　②でサイを振って下さい");
    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　　　　　　②サイを振る");
}











static void MGTutorialThrowNowText(void) {}







static void MGTutorialChoisePiece(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　　　　　　　　①と②でコマを選んで下さい");
    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　　　　①コマ選択  　②決定");
}







static void MGTutorialChoiseDie(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　　　　　　　　①と②でサイを選んで下さい");
    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　　①サイ選択  　②決定　③コマ選解除");
}







static void MGTutorialText4View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "一番端のマスには、ちょうどのサイの目が");
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "出なければ止まる事は出来ません。");
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "以上を繰り返して、先に全ての");
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "コマを反対側の端のマスに到達させた");
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "方の勝利となります。");
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "また、「対戦」では、");
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "コントローラ１が白");
    MGFontPrintXYSclColShadow(64.0f, 328.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "コントローラ２が黒");
    MGFontPrintXYSclColShadow(64.0f, 356.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "になります。");
}







static void MGTutorialOnmoreText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    FONT_COLOR ChoiceCol = {255, 153, 0, 128};
    FONT_COLOR UnchoiceCol = {255, 255, 255, 48};

    unsigned char *MenuPos = GetMenuPos();


    MGFontPrintXYSclColShadow(116.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              "　以上で「試戯」を終了します");











    if (*MenuPos == 0)
    {

        MGTutorialMenuText(ChoiceCol, UnchoiceCol, ShadowCol);













    }
    else if (*MenuPos == 1)
    {

        MGTutorialMenuText(UnchoiceCol, ChoiceCol, ShadowCol);













    }
}

static void MGTutorialMenuText(FONT_COLOR MenuCol, FONT_COLOR AgainCol,
                               FONT_COLOR ShadowCol) /* derived name */
{
        MGFontPrintXYSclColShadow(206.0f, 220.0f, 0.8f, 0.8f, MenuCol, ShadowCol,
                                  "メニューへ");
        MGFontPrintXYSclColShadow(169.0f, 245.0f, 0.8f, 0.8f, AgainCol, ShadowCol,
                                  "もう一度説明を聞く");
}























































































































































static void MG2PModeOrderPlayerText0(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);







    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdOrderSerMsg);







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MG2PMode1POrderPlayerText1(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MG2PMode1POrderPlayerText2(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);







}







static void MG2PMode1POrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));










    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}










static void MG2PMode2POrderPlayerText1(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);








    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MG2PMode2POrderPlayerText2(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));






}







static void MG2PMode2POrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));





}







static void MG2PModeOrderLastView(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};




    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);







    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);







    if (pDie[0] == pDie[1])
    {

        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderRetryMsg);





    }
    else if (pDie[0] > pDie[1])
    {

        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[1][0]);





    }

    else
    {
        MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[1][1]);





    }
}







static void MG2PMode1PDiceThrowPlayer(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MG2PMode1PDiceThrowPlayer1(void)
{
    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);







}







static void MG2PMode1PChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);






}







static void MG2PMode1PChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][0], gsHdPlayerName[1][0]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiDice);






}








static void MG2PMode2PDiceThrowPlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MG2PMode2PDiceThrowPlayer1(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);







}







static void MG2PMode2PChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);








    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);





}







static void MG2PMode2PChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};



    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiDice);






}

/*
 * Derived. The link removed this function: nothing refers to it. .debug names gsHdPlayerName and
 * gsHdNowPlayerMsg behind MG2PModeViewResult and before gsHelpChoiDice, which only a user of the two
 * between MG2PMode2PChoiseDiePlayer and MG2PModeViewResult gives. The body is the siblings'.
 */
static void MG2PMode2PDiceThrowPlayer2(void) /* derived name */
{


    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              gsHdNowPlayerMsg[1][1], gsHdPlayerName[1][1]);
}





















static void MG2PModeViewResult(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    FONT_COLOR ChoiceCol = {255, 153, 0, 128};
    FONT_COLOR UnchoiceCol = {255, 255, 255, 48};

    unsigned char *pDie = GetDiceNum();
    unsigned char *pWinNum = GetWinNum();
    MGPIECETBL *pPieceTable = GetPieceTable();
    unsigned char *MenuPos = GetMenuPos();



    MGFontPrintXYSclColShadow(45.0f, 300.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              (char *)gsScoreMsg[1][0]);






    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              gsScoreMsg[1][1], pWinNum[0]);







    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              gsScoreMsg[1][2], pWinNum[1]);









    MGFontPrintXYSclColShadow(320.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsReplayMsg[0]);





    if (*MenuPos == 0)
    {
        MGFontPrintXYSclColShadow(320.0f, 328.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[1]);






        MGFontPrintXYSclColShadow(320.0f, 356.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[2]);





    }
    else if (*MenuPos == 1)
    {
        MGFontPrintXYSclColShadow(320.0f, 328.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[1]);






        MGFontPrintXYSclColShadow(320.0f, 356.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)gsReplayMsg[2]);





    }
}
