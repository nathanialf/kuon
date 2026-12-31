#include "GameFunc.h"
#ifdef VERSION_PAL
#include "FsFont.h"
#endif
#include "../KuonMsg.h"
#include "../Main.h"
#include "../Pad.h"
#include "MGFont.h"
#include "MGInit.h"
#include "MGMsg.h"
#include "MGPad.h"
#include "MiniGame.h"

static void MGTopMenuText(void);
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
    MGTopMenuText,               /* 0 */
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
        return (char *)KnMsgMng_GetMsgStr(300377);
    case 2:
        return (char *)KnMsgMng_GetMsgStr(300378);
    case 3:
        return (char *)KnMsgMng_GetMsgStr(300379);
    case 4:
        return (char *)KnMsgMng_GetMsgStr(300380);
    case 5:
        return (char *)KnMsgMng_GetMsgStr(300381);
    case 6:
        return (char *)KnMsgMng_GetMsgStr(300382);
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








static void MGTopMenuText(void)
{



    unsigned char *MenuPos = GetMenuPos();
#ifdef VERSION_PAL
    unsigned short *lpMsg;
    float Width;
    float Height;
#endif
















#ifdef VERSION_PAL
    lpMsg = KnMsgMng_GetMsgStr(100551);
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, lpMsg, 0);
    MGFontPrintXYSclColShadow(480.0f - Width, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
                              (FONT_COLOR){0, 0, 0, 127}, (char *)lpMsg);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(350.0f, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
#else
    MGFontPrintXYSclColShadow(330.0f, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
#endif
                              (FONT_COLOR){0, 0, 0, 127}, (char *)KnMsgMng_GetMsgStr(100551));
#endif




}








static void MGMainMenuText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    unsigned char *MenuPos = GetMenuPos();
#ifdef VERSION_PAL
    unsigned short *lpMsg;
    float Width;
    float Height;
#endif


    if (*MenuPos == 1 && CheckPadEnable(1) == 0)
    {
        MGFontPrintXYSclColShadow(48.0f, 379.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300300));





        MGFontPrintXYSclColShadow(48.0f, 401.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300301));





    }





































#ifdef VERSION_PAL
    lpMsg = KnMsgMng_GetMsgStr(100551);
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, lpMsg, 0);
    MGFontPrintXYSclColShadow(480.0f - Width, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
                              (FONT_COLOR){0, 0, 0, 127}, (char *)lpMsg);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(350.0f, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
#else
    MGFontPrintXYSclColShadow(330.0f, 30.0f, 0.8f, 0.8f, (FONT_COLOR){127, 127, 127, 127},
#endif
                              (FONT_COLOR){0, 0, 0, 127}, (char *)KnMsgMng_GetMsgStr(100551));
#endif





}




























static void MGOrderPlayerText0(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif



#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif











    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdOrderSerMsg);







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MGOrderPlayerText1(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif













    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MGOrderPlayerText2(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif













    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







}







static void MGOrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));










    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MGOrderCPUText1(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif













    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][1], (char *)gsHdPlayerName[0][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));







}







static void MGOrderCPUText2(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif













    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][1], (char *)gsHdPlayerName[0][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));






}







static void MGOrderCPUText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif



#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));





}








static void MGOrderLastView(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif




#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#else
    MGFontPrintXYSclColShadow(56.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[0][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[0][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(408.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(395.0f, 105.0f, 0.6f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[0][1]);
#endif











    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);







    if (pDie[0] == pDie[1])
    {

        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderRetryMsg);





    }
    else if (pDie[0] > pDie[1])
    {

        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[0][0]);





    }

    else
    {
        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[0][1]);





    }
}







static void MGDiceThrowPlayer(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MGDiceThrowPlayer1(void)
{
    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







}







static void MGChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);






}







static void MGChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][0], (char *)gsHdPlayerName[0][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiDice);






}








static void MGDiceThrowCPU(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[0][1], (char *)gsHdPlayerName[0][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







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
    char tmp[256];



    MGFontPrintXYSclColShadow(45.0f, 300.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              (char *)gsScoreMsg[0][0]);






    FsFontReplaceText(tmp, gsScoreMsg[0][1], (char *)pWinNum[0]);
    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, FontCol, ShadowCol, tmp);







    FsFontReplaceText(tmp, gsScoreMsg[0][2], (char *)pWinNum[1]);
    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, FontCol, ShadowCol, tmp);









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
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif

#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[0], 0);
    MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsGameEndMsg[0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(146.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(156.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsGameEndMsg[0]);
#endif






    if (*MenuPos == 0)
    {
#ifdef VERSION_PAL
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[1], 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 220.0f, 0.8f, 0.8f, YesCol, ShadowCol,
                                  (char *)gsGameEndMsg[1]);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(244.0f, 220.0f, 0.8f, 0.8f, YesCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(236.0f, 220.0f, 0.8f, 0.8f, YesCol, ShadowCol,
#endif
                                  (char *)gsGameEndMsg[1]);
#endif






#ifdef VERSION_PAL
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[2], 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsGameEndMsg[2]);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(229.0f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(240.0f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#endif
                                  (char *)gsGameEndMsg[2]);
#endif





    }
    else if (*MenuPos == 1)
    {
#ifdef VERSION_PAL
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[1], 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)gsGameEndMsg[1]);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(244.0f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(236.0f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#endif
                                  (char *)gsGameEndMsg[1]);
#endif






#ifdef VERSION_PAL
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[2], 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 245.0f, 0.8f, 0.8f, NoCol, ShadowCol,
                                  (char *)gsGameEndMsg[2]);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(229.0f, 245.0f, 0.8f, 0.8f, NoCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(240.0f, 245.0f, 0.8f, 0.8f, NoCol, ShadowCol,
#endif
                                  (char *)gsGameEndMsg[2]);
#endif





    }
}

































static void MGTutorialText1View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300317));
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300318));
    MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300320));
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300321));
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300322));
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300323));
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300324));







}







static void MGTutorialText2View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300326));
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300327));
    MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300328));
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300329));
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300330));
    MGFontPrintXYSclColShadow(64.0f, 244.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300331));
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300332));
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300333));
#else
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300329));


#ifdef VERSION_PAL
    if (GameSt.TextLanguage != TEXT_ENGLISH)
    {
        MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300330));
        MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300331));
        MGFontPrintXYSclColShadow(64.0f, 244.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300332));
        MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300333));
        return;
    }
#endif
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300330));
    MGFontPrintXYSclColShadow(64.0f, 244.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300331));
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300332));
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300333));
    MGFontPrintXYSclColShadow(64.0f, 328.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300334));
#endif
}







static void MGTutorialText3View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300335));
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300336));
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300337));
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300338));
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300339));
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300340));
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300341));
    MGFontPrintXYSclColShadow(64.0f, 356.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300342));
#else
#ifdef VERSION_PAL
    if (GameSt.TextLanguage != TEXT_ENGLISH)
    {
        MGFontPrintXYSclColShadow(64.0f, 132.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300337));
    }
#endif
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300338));
#ifdef VERSION_PAL
    if (GameSt.TextLanguage != TEXT_ENGLISH)
    {
        MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)KnMsgMng_GetMsgStr(300339));
    }
#endif
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300340));
    MGFontPrintXYSclColShadow(64.0f, 244.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300341));
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300342));
#endif







}







static void MGTutorialThrowText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300344));

    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300345));
}











static void MGTutorialThrowNowText(void) {}







static void MGTutorialChoisePiece(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300350));

    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300351));
}







static void MGTutorialChoiseDie(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};


    MGFontPrintXYSclColShadow(64.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)KnMsgMng_GetMsgStr(300347));

    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300348));
}







static void MGTutorialText4View(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};

    MGFontPrintXYSclColShadow(64.0f, 76.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300353));
    MGFontPrintXYSclColShadow(64.0f, 104.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300354));
    MGFontPrintXYSclColShadow(64.0f, 160.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300355));
    MGFontPrintXYSclColShadow(64.0f, 188.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300356));
    MGFontPrintXYSclColShadow(64.0f, 216.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300357));
    MGFontPrintXYSclColShadow(64.0f, 272.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300358));
    MGFontPrintXYSclColShadow(64.0f, 300.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300359));
    MGFontPrintXYSclColShadow(64.0f, 328.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300360));
    MGFontPrintXYSclColShadow(64.0f, 356.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)KnMsgMng_GetMsgStr(300361));
}







static void MGTutorialOnmoreText(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    FONT_COLOR ChoiceCol = {255, 153, 0, 128};
    FONT_COLOR UnchoiceCol = {255, 255, 255, 48};

    unsigned char *MenuPos = GetMenuPos();
#ifdef VERSION_PAL
    unsigned short *lpMsg;
    float Width;
    float Height;
#endif


#ifdef VERSION_PAL
    lpMsg = KnMsgMng_GetMsgStr(300363);
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, lpMsg, 0);
    MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)lpMsg);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(86.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(168.0f, 175.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)KnMsgMng_GetMsgStr(300363));
#endif











    if (*MenuPos == 0)
    {

#ifdef VERSION_PAL
        lpMsg = KnMsgMng_GetMsgStr(300364);
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, lpMsg, 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 220.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)lpMsg);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(214.0f, 220.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(194.0f, 220.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
#endif
                                  (char *)KnMsgMng_GetMsgStr(300364));
#endif








#ifdef VERSION_PAL
        lpMsg = KnMsgMng_GetMsgStr(300365);
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, lpMsg, 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)lpMsg);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(169.0f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(180.0f, 245.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#endif
                                  (char *)KnMsgMng_GetMsgStr(300365));
#endif





    }
    else if (*MenuPos == 1)
    {

#ifdef VERSION_PAL
        lpMsg = KnMsgMng_GetMsgStr(300366);
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, lpMsg, 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
                                  (char *)lpMsg);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(214.0f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(194.0f, 220.0f, 0.8f, 0.8f, UnchoiceCol, ShadowCol,
#endif
                                  (char *)KnMsgMng_GetMsgStr(300366));
#endif








#ifdef VERSION_PAL
        lpMsg = KnMsgMng_GetMsgStr(300367);
        FsFontSetScale(0.8f, 0.8f);
        FsFontGetSize(&Width, &Height, lpMsg, 0);
        MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 245.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
                                  (char *)lpMsg);
#else
#ifdef VERSION_KOR
        MGFontPrintXYSclColShadow(169.0f, 245.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
#else
        MGFontPrintXYSclColShadow(180.0f, 245.0f, 0.8f, 0.8f, ChoiceCol, ShadowCol,
#endif
                                  (char *)KnMsgMng_GetMsgStr(300367));
#endif





    }
}
























































































































































static void MG2PModeOrderPlayerText0(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif



#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif







    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdOrderSerMsg);







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}







static void MG2PMode1POrderPlayerText1(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif









    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MG2PMode1POrderPlayerText2(void)
{
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif









    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







}







static void MG2PMode1POrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));










    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);






}










static void MG2PMode2POrderPlayerText1(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif









    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);








    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MG2PMode2POrderPlayerText2(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif
    char tmp[256];


#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif









    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));






}







static void MG2PMode2POrderPlayerText3(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif



#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));





}







static void MG2PModeOrderLastView(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128}, ShadowCol = {0, 0, 0, 128};
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif




#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][0], 0);
    MGFontPrintXYSclColShadow(74.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][0]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(64.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(52.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][0]);
#endif







#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[1][1], 0);
    MGFontPrintXYSclColShadow(426.0f - Width * 0.5f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHdPlayerName[1][1]);
#else
#ifdef VERSION_KOR
    MGFontPrintXYSclColShadow(416.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#else
    MGFontPrintXYSclColShadow(402.0f, 105.0f, 0.8f, 0.8f, FontCol, ShadowCol,
#endif
                              (char *)gsHdPlayerName[1][1]);
#endif







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol, MGGetDiceMsg(pDie[0]));








    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              MGGetDiceMsg(pDie[1]));







    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol, (char *)gsHelpKakunin);







    if (pDie[0] == pDie[1])
    {

        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderRetryMsg);





    }
    else if (pDie[0] > pDie[1])
    {

        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[1][0]);





    }

    else
    {
        MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                                  (char *)gsOrderEndMsg[1][1]);





    }
}







static void MG2PMode1PDiceThrowPlayer(void)
{
    unsigned char *pDie = GetDiceNum();
    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);






}







static void MG2PMode1PDiceThrowPlayer1(void)
{
    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







}







static void MG2PMode1PChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);






}







static void MG2PMode1PChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][0], (char *)gsHdPlayerName[1][0]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiDice);






}








static void MG2PMode2PDiceThrowPlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpDiceCast);





}







static void MG2PMode2PDiceThrowPlayer1(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);







}







static void MG2PMode2PChoisePiecePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);








    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, FontCol, ShadowCol,
                              (char *)gsHelpChoiKoma);





}







static void MG2PMode2PChoiseDiePlayer(void)
{

    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];



    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);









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
    unsigned char *pDie = GetDiceNum();

    FONT_COLOR FontCol = {255, 255, 255, 128};
    FONT_COLOR ShadowCol = {0, 0, 0, 128};
    char tmp[256];

    FsFontReplaceText(tmp, gsHdNowPlayerMsg[1][1], (char *)gsHdPlayerName[1][1]);
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, FontCol, ShadowCol, tmp);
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
    char tmp[256];



    MGFontPrintXYSclColShadow(45.0f, 300.0f, 1.0f, 1.0f, FontCol, ShadowCol,
                              (char *)gsScoreMsg[1][0]);






    FsFontReplaceText(tmp, gsScoreMsg[1][1], (char *)pWinNum[0]);
    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, FontCol, ShadowCol, tmp);







    FsFontReplaceText(tmp, gsScoreMsg[1][2], (char *)pWinNum[1]);
    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, FontCol, ShadowCol, tmp);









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
