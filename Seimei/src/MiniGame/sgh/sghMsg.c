#include "sghMsg.h"
#include "FsFont.h"
#include "KuonMsg.h"
#include "MGFont.h"
#include "MGMsg.h"
#include "MiniGame.h"
#include "sgh.h"
#include "sghDice.h"
#include "sghPad.h"
#include "stdarg.h"

#define SPOTS_NONE 255 /* derived name */

static void __sghMsg_PrintHeader(char *lpFormat, ...);
static void __sghMsg_PrintHelpWindow(char *lpFormat, ...);
static void __sghMsg_Top(void);
static void __sghMsg_OrderPlayer(void);
static void __sghMsg_OrderPlayerCast(void);
static void __sghMsg_OrderPlayerEnd(void);
static void __sghMsg_DiceCast(void);
static void __sghMsg_UserChoiceKoma(void);
static void __sghMsg_UserChoiceDice(void);
static void __sghMsg_KomaMoveInit(void);
static void __sghMsg_TurnRest(void);
static void __sghMsg_GameEnd(void);
static void PrintPause(void);

/* By SGHINFO.modeID. */
static void (*gSGH_MsgFnc[28])(void) = {
    0,
    __sghMsg_Top,
    0,
    __sghMsg_OrderPlayer,
    __sghMsg_OrderPlayerCast,
    __sghMsg_OrderPlayer,
    __sghMsg_OrderPlayerEnd,
    0,
    0,
    __sghMsg_DiceCast,
    0,
    0,
    0,
    __sghMsg_UserChoiceKoma,
    0,
    __sghMsg_UserChoiceDice,
    0,
    0,
    __sghMsg_TurnRest,
    __sghMsg_KomaMoveInit,
    0,
    0,
    0,
    0,
    0,
    __sghMsg_GameEnd,
    0,
    0,
};































































void sghMsg_Execute(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
#ifndef VERSION_JPN
    char tmp[256];
#endif

    if (pMGProcsts->sgmodeID == 2)
    {
        return;
    }


    FontDrawBegin(0);



    if (pGmInfo->ctrlID == 1)
    {
        PrintPause();
        FontDrawEnd();
        return;
    }


    switch (pGmInfo->modeID)
    {
    case 6:
        break;

    case 0:
    case 1:
    case 2:
    case 3:
        __sghMsg_PrintHeader((char *)gsHdOrderSerMsg);
        break;


    default:
#ifdef VERSION_JPN
        __sghMsg_PrintHeader(gsHdNowPlayerMsg[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID],
                             gsHdPlayerName[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID]);
#else
        FsFontReplaceText(tmp, gsHdNowPlayerMsg[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], (char *)gsHdPlayerName[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID]);
        __sghMsg_PrintHeader(tmp);
#endif
        break;
    }






    if (!gSGH_MsgFnc[pGmInfo->modeID])
    {
        FontDrawEnd();
        return;
    }


    gSGH_MsgFnc[pGmInfo->modeID]();


    FontDrawEnd();
}












static void __sghMsg_PrintHeader(char *lpFormat, ...)
{
    FONT_COLOR clFont = {255, 255, 255, 128};
    FONT_COLOR clFontSdw = {0, 0, 0, 128};
    char *vlist;
    char tmp[512];

    va_start(vlist, lpFormat);

    if (lpFormat)
    {

#ifdef VERSION_JPN
        vsnprintf(tmp, 512, lpFormat, vlist);
#else
        FsFontReplaceText(tmp, lpFormat, vlist);
#endif
        tmp[511] = '\0';
#ifndef VERSION_JPN



        tmp[510] = '\0';
#endif
    }
    else
    {
        tmp[0] = '\0';
    }



#ifdef VERSION_JPN
    MGFontPrintXYSclColShadow(252.0f, 20.0f, 0.8f, 0.8f, clFont, clFontSdw, tmp);
#else
    MGFontPrintXYSclColShadow(48.0f, 20.0f, 0.8f, 0.8f, clFont, clFontSdw, tmp);
#endif







}











static void __sghMsg_PrintHelpWindow(char *lpFormat, ...)
{
    FONT_COLOR clFont = {255, 255, 255, 128};
    FONT_COLOR clFontSdw = {0, 0, 0, 128};
    char *vlist;
    char tmp[512];

    va_start(vlist, lpFormat);

    if (lpFormat)
    {

#ifdef VERSION_JPN
        vsnprintf(tmp, 512, lpFormat, vlist);
#else
        FsFontReplaceText(tmp, lpFormat, vlist);
#endif
        tmp[511] = '\0';
#ifndef VERSION_JPN



        tmp[510] = '\0';
#endif
    }
    else tmp[0] = '\0';


    MGFontPrintXYSclColShadow(48.0f, 390.0f, 0.8f, 0.8f, clFont, clFontSdw, tmp);







}












static void __sghMsg_Top(void)
{
    __sghMsg_PrintHelpWindow((char *)gsHelpKakunin);
}












static void __sghMsg_OrderPlayer(void)
{
    FONT_COLOR clFont = {255, 255, 255, 128};
    FONT_COLOR clFontSdw = {0, 0, 0, 128};
    SGHDICE aSpots = sghDice_GetDiceSpotsList();
    char *saI2Ntbl[6] = {
#ifdef VERSION_JPN
        "‚P", "‚Q", "‚R", "‚S", "‚T", "‚U",
#else
        (char *)KnMsgMng_GetMsgStr(300377), (char *)KnMsgMng_GetMsgStr(300378),
        (char *)KnMsgMng_GetMsgStr(300379), (char *)KnMsgMng_GetMsgStr(300380),
        (char *)KnMsgMng_GetMsgStr(300381), (char *)KnMsgMng_GetMsgStr(300382),
#endif
    };




    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
#ifdef VERSION_PAL
    float nameposXtbl[2][2];
    float Width;
    float Height;

    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[pMGProcsts->sgmodeID][0], 0);
    nameposXtbl[pMGProcsts->sgmodeID][0] = 74.0f - Width * 0.5f;
    FsFontSetScale(0.6f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsHdPlayerName[pMGProcsts->sgmodeID][1], 0);
    nameposXtbl[pMGProcsts->sgmodeID][1] = 426.0f - Width * 0.5f;
#elif defined(VERSION_JPN)
    float nameposXtbl[2][2] = {
        {46.0f, 408.0f},
        {64.0f, 416.0f},
    };
#elif defined(VERSION_KOR)
    float nameposXtbl[2][2] = {
        {56.0f, 408.0f},
        {64.0f, 416.0f},
    };
#else
    float nameposXtbl[2][2] = {
        {56.0f, 395.0f},
        {52.0f, 402.0f},
    };
#endif



    MGFontPrintXYSclColShadow(nameposXtbl[pMGProcsts->sgmodeID][0], 105.0f, 0.8f, 0.8f, clFont,
                              clFontSdw, (char *)gsHdPlayerName[pMGProcsts->sgmodeID][0]);







    MGFontPrintXYSclColShadow(62.0f, 140.0f, 1.0f, 1.0f, clFont, clFontSdw,
                              saI2Ntbl[aSpots.spots[0] - 1]);







#if defined(VERSION_JPN) || defined(VERSION_KOR)
    MGFontPrintXYSclColShadow(nameposXtbl[pMGProcsts->sgmodeID][1], 105.0f, 0.8f, 0.8f, clFont,
#else
    MGFontPrintXYSclColShadow(nameposXtbl[pMGProcsts->sgmodeID][1], 105.0f, 0.6f, 0.8f, clFont,
#endif
                              clFontSdw, (char *)gsHdPlayerName[pMGProcsts->sgmodeID][1]);











    MGFontPrintXYSclColShadow(414.0f, 140.0f, 1.0f, 1.0f, clFont, clFontSdw,
                              saI2Ntbl[aSpots.spots[1] - 1]);







}











static void __sghMsg_OrderPlayerCast(void)
{
    __sghMsg_OrderPlayer();

    __sghMsg_PrintHelpWindow((char *)gsHelpDiceCast);
}











static void __sghMsg_OrderPlayerEnd(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHDICE dice = sghDice_GetDiceSpotsList();

    __sghMsg_OrderPlayer();


    if (dice.spots[0] == SPOTS_NONE || dice.spots[1] == SPOTS_NONE)
    {
        __sghMsg_PrintHelpWindow((char *)gsHelpKakunin);
        return;
    }

    if (dice.spots[0] == dice.spots[1])
    {
        __sghMsg_PrintHeader((char *)gsOrderRetryMsg);
    }
    else
    {
        __sghMsg_PrintHeader((char *)gsOrderEndMsg[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID]);
    }



    __sghMsg_PrintHelpWindow((char *)gsHelpKakunin);
}











static void __sghMsg_DiceCast(void)
{
    __sghMsg_PrintHelpWindow((char *)gsHelpDiceCast);
}











static void __sghMsg_UserChoiceKoma(void)
{
    __sghMsg_PrintHelpWindow((char *)gsHelpChoiKoma);
}











static void __sghMsg_UserChoiceDice(void)
{
    __sghMsg_PrintHelpWindow((char *)gsHelpChoiDice);
}














static void __sghMsg_KomaMoveInit(void) {}












static void __sghMsg_TurnRest(void)
{
    __sghMsg_PrintHelpWindow((char *)gsHelpTurnRestMsg);
}











static void __sghMsg_GameEnd(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();
    SGHINFO *pGmInfo = sghGetGameInfo();
    FONT_COLOR clFont = {255, 255, 255, 128};
    FONT_COLOR clFontSdw = {0, 0, 0, 128};
    FONT_COLOR clAgain;
    FONT_COLOR clExit;
#ifndef VERSION_JPN
    char tmp[256];
#endif





    MGFontPrintXYSclColShadow(45.0f, 300.0f, 1.0f, 1.0f, clFont, clFontSdw,
                              (char *)gsScoreMsg[pMGProcsts->sgmodeID][0]);






#ifdef VERSION_JPN
    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, clFont, clFontSdw,
                              gsScoreMsg[pMGProcsts->sgmodeID][1], pGmInfo->anWin_num[0]);
#else
    FsFontReplaceText(tmp, gsScoreMsg[pMGProcsts->sgmodeID][1], (char *)pGmInfo->anWin_num[0]);
    MGFontPrintXYSclColShadow(45.0f, 328.0f, 1.0f, 1.0f, clFont, clFontSdw, tmp);
#endif







#ifdef VERSION_JPN
    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, clFont, clFontSdw,
                              gsScoreMsg[pMGProcsts->sgmodeID][2], pGmInfo->anWin_num[1]);
#else
    FsFontReplaceText(tmp, gsScoreMsg[pMGProcsts->sgmodeID][2], (char *)pGmInfo->anWin_num[1]);
    MGFontPrintXYSclColShadow(45.0f, 356.0f, 1.0f, 1.0f, clFont, clFontSdw, tmp);
#endif











    MGFontPrintXYSclColShadow(320.0f, 300.0f, 0.8f, 0.8f, clFont, clFontSdw,
                              (char *)gsReplayMsg[0]);







    if (pPadInfo->curposID == 0)
    {
        clAgain = CL_CHOICE;
        clExit = CL_UNCHOICE;
    }
    else
    {
        clAgain = CL_UNCHOICE;
        clExit = CL_CHOICE;
    }

    MGFontPrintXYSclColShadow(320.0f, 328.0f, 0.8f, 0.8f, clAgain, clFontSdw,
                              (char *)gsReplayMsg[1]);






    MGFontPrintXYSclColShadow(320.0f, 356.0f, 0.8f, 0.8f, clExit, clFontSdw,
                              (char *)gsReplayMsg[2]);






}

static void PrintPause(void) /* derived name */
{
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();
    SGHINFO *pGmInfo = sghGetGameInfo();
    FONT_COLOR clFont = {255, 255, 255, 128};
    FONT_COLOR clFontSdw = {0, 0, 0, 128};
    FONT_COLOR clAgain;
    FONT_COLOR clExit;
#ifdef VERSION_PAL
    float Width;
    float Height;
#endif

#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[0], 0);
    MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 175.0f, 0.8f, 0.8f, clFont, clFontSdw,
#elif defined(VERSION_JPN)
    MGFontPrintXYSclColShadow(116.0f, 175.0f, 0.8f, 0.8f, clFont, clFontSdw,
#elif defined(VERSION_KOR)
    MGFontPrintXYSclColShadow(146.0f, 175.0f, 0.8f, 0.8f, clFont, clFontSdw,
#else
    MGFontPrintXYSclColShadow(156.0f, 175.0f, 0.8f, 0.8f, clFont, clFontSdw,
#endif
                              (char *)gsGameEndMsg[0]);

    if (pPadInfo->curposID == 0)
    {
        clAgain = CL_CHOICE;
        clExit = CL_UNCHOICE;
    }
    else
    {
        clAgain = CL_UNCHOICE;
        clExit = CL_CHOICE;
    }

#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[1], 0);
    MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 220.0f, 0.8f, 0.8f, clAgain, clFontSdw,
#elif defined(VERSION_KOR)
    MGFontPrintXYSclColShadow(244.0f, 220.0f, 0.8f, 0.8f, clAgain, clFontSdw,
#else
    MGFontPrintXYSclColShadow(236.0f, 220.0f, 0.8f, 0.8f, clAgain, clFontSdw,
#endif
                              (char *)gsGameEndMsg[1]);
#ifdef VERSION_PAL
    FsFontSetScale(0.8f, 0.8f);
    FsFontGetSize(&Width, &Height, (unsigned short *)gsGameEndMsg[2], 0);
    MGFontPrintXYSclColShadow(240.0f - Width * 0.5f, 245.0f, 0.8f, 0.8f, clExit, clFontSdw,
#elif defined(VERSION_JPN) || defined(VERSION_KOR)
    MGFontPrintXYSclColShadow(229.0f, 245.0f, 0.8f, 0.8f, clExit, clFontSdw,
#else
    MGFontPrintXYSclColShadow(240.0f, 245.0f, 0.8f, 0.8f, clExit, clFontSdw,
#endif
                              (char *)gsGameEndMsg[2]);
}
