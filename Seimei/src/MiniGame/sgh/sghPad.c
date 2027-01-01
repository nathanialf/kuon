#include "sghPad.h"
#include "../../Model.h"
#include "../../Pad.h"
#include "../MiniGame.h"
#include "sgh.h"
#include "sghDice.h"
#include "sghKoma.h"
#include "sghMap.h"
#include "sghMarker.h"
#include "sghTime.h"

#define SPOTS_NONE 255      /* derived name */
#define DICE_MDLMNG_TOP 211 /* derived name: the first MdlMng of the dice */
#define DICE_ALPHA_OFF 0.3f /* derived name: a die that is not chosen */
#define TUTORIAL_LAST 6     /* derived name */

/* An index that goes round between min and max. */
#define LOOP_ID(id, min, max) /* derived name */                                                   \
    (((max) < (id)) ? (min) : ((id) < (min)) ? (max) : (id))

extern PADDATA *lpPadData[2]; /* Pad.c */

static void __sghPad_Top(void);
static void __sghPad_OrderPlayerCast(void);
static void __sghPad_OrderPlayerEnd(void);
static void __sghPad_DiceCast(void);
static void __sghPad_UserChoiceKoma(void);
static void __sghPad_UserChoiceDice(void);
static void __sghPad_TurnRest(void);
static void __sghPad_GameEnd(void);
static void __sghPad_GamePause(void);
static void __sghPad_Tutorial(void);

static SGH_PAD_INFO gsPadInfo = {0};
static SGHPADCUR gsPadCur = {0};

/* By SGHINFO.modeID. */
static void (*gSGH_PadFnc[28])(void) = {
    0,
    __sghPad_Top,
    0,
    0,
    __sghPad_OrderPlayerCast,
    0,
    __sghPad_OrderPlayerEnd,
    0,
    0,
    __sghPad_DiceCast,
    0,
    0,
    0,
    __sghPad_UserChoiceKoma,
    0,
    __sghPad_UserChoiceDice,
    0,
    0,
    __sghPad_TurnRest,
    0,
    0,
    0,
    0,
    0,
    0,
    __sghPad_GameEnd,
    0,
    __sghPad_Tutorial,
};

/* The start button stops the game and starts it again; the tutorial has no pause. */
static void PauseCheck(void) /* derived name */
{
    MGPRCSTATUS *pStatus = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad = lpPadData[0];

    if (pStatus->sgmodeID != 2 && pGmInfo->modeID < 23 && lpPad->edge.bit.start)
    {
        if (pGmInfo->ctrlID != 1)
        {
            pGmInfo->ctrlID = 1;
            gsPadInfo.curposID = 1;
        }
        else
        {
            pGmInfo->ctrlID = 0;
        }
    }
}

















































void sghPad_Execute(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    sghTime_GetWait();




    PadUpdate();














    PauseCheck();


    if (pGmInfo->ctrlID == 1)
    {

        __sghPad_GamePause();
        return;
    }





    if (gSGH_PadFnc[pGmInfo->modeID])





        gSGH_PadFnc[pGmInfo->modeID]();
}











void sghPad_Init(void)
{
    gsPadInfo.komaID = 0;
    gsPadInfo.spotsID = 0;
    gsPadInfo.curposID = 0;
    gsPadInfo.itemposID = 0;
}











SGH_PAD_INFO *sghPad_GetPadInfo(void)
{
    return &gsPadInfo;

}











SGHPADCUR *sghPad_GetCurInfo(void)
{
    return &gsPadCur;
}



















static void __sghPad_Top(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();





    if (lpPadData[0]->edge.bit.Rright)
    {

        switch (pGmInfo->aPlayerType[1])
        {
        case 0:




            pGmInfo->modeID = 3;
            break;




        case 1:

            pGmInfo->modeID = 2;



            break;
        }
    }
}













static void __sghPad_OrderPlayerCast(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad = lpPadData[pGmInfo->nowPlayerID];


    if (pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 1)
    {
        pGmInfo->modeID = 5;
        return;
    }




    if (lpPad->edge.bit.Rright)
    {

        sghDice_CastStart(0, pGmInfo->nowPlayerID);
        pGmInfo->modeID = 5;

    }
}











static void __sghPad_OrderPlayerEnd(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad2P = lpPadData[1];





    if (lpPadData[0]->edge.bit.Rright || lpPad2P->edge.bit.Rright)
    {
        SGHDICE dice = sghDice_GetDiceSpotsList();


        if (dice.spots[0] == SPOTS_NONE || dice.spots[1] == SPOTS_NONE)
        {
            pGmInfo->modeID = 3;
            pGmInfo->nowPlayerID = (pGmInfo->nowPlayerID == SGH_PLAYER_1) ? SGH_PLAYER_2 : SGH_PLAYER_1;
            sghTime_SetWait(0);
        }



        else if (dice.spots[0] == dice.spots[1])
        {
            sghTime_SetWait(0);
            pGmInfo->modeID = 3;
            pGmInfo->nowPlayerID = SGH_PLAYER_1;
            sghDice_Init();
        }


        else
        {
            sghTime_SetWait(0);


            pGmInfo->modeID = 8;
        }
    }
    else
    {
        sghTime_SetWait(255);
    }
}













static void __sghPad_DiceCast(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad = lpPadData[pGmInfo->nowPlayerID];


    if (pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 1)
    {
        pGmInfo->modeID = 10;
        return;
    }




    if (lpPad->edge.bit.Rright)
    {

        sghTime_SetWait(0);
        sghDice_CastStart(1, pGmInfo->nowPlayerID);
        pGmInfo->modeID = 10;
    }

}











static void __sghPad_UserChoiceKoma(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad = lpPadData[pGmInfo->nowPlayerID];
    SGHDICE aSpots = sghDice_GetDiceSpotsList(); int nextflg; int prevflg; int i;
    int itmID;
    nextflg = lpPad->edge.bit.Lup | lpPad->edge.bit.Lright | lpPad->edge.bit.R1;
    prevflg = lpPad->edge.bit.Ldown | lpPad->edge.bit.Lleft | lpPad->edge.bit.L1;





    if (nextflg || prevflg)
    {
        itmID = gsPadInfo.itemposID;


        SND_Play2D(5000, 127, 0);







        sghKoma_SetAnime(0, gsPadCur.klist.pos[itmID], pGmInfo->nowPlayerID);


        if (nextflg)
        {
            itmID += (pGmInfo->nowPlayerID == SGH_PLAYER_1) ? 1 : -1;
            itmID = LOOP_ID(itmID, 0, gsPadCur.knum - 1);
        }

        else if (prevflg)
        {
            itmID += (pGmInfo->nowPlayerID == SGH_PLAYER_1) ? -1 : 1;
            itmID = LOOP_ID(itmID, 0, gsPadCur.knum - 1);
        }


        sghKoma_SetAnime(2, gsPadCur.klist.pos[itmID], pGmInfo->nowPlayerID);






        sghMarker_MarkerClear();


        for (i = 0; i < 2; i++)
        {
            if (aSpots.spots[i] != SPOTS_NONE)
            {
                sghMarker_SetActPossible(i, gsPadCur.klist.pos[itmID], aSpots.spots[i],
                                         pGmInfo->nowPlayerID);
            }



        }

        gsPadInfo.itemposID = itmID;
        return;
    }




    if (lpPad->edge.bit.Rright)
    {

        if (sghMarker_GetTgtPosNum() > 0)
        {

            gsPadInfo.komaID = gsPadCur.klist.pos[gsPadInfo.itemposID];


            sghKoma_SetAnime(3, gsPadInfo.komaID, pGmInfo->nowPlayerID);


            pGmInfo->modeID = 14;
        }
    }
}











static void __sghPad_UserChoiceDice(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad = lpPadData[pGmInfo->nowPlayerID];


    SGHDICE aSpots = sghDice_GetDiceSpotsList();




    if (lpPad->edge.bit.Ldown || lpPad->edge.bit.Lup || lpPad->edge.bit.Lright ||
        lpPad->edge.bit.Lleft || lpPad->edge.bit.R1 || lpPad->edge.bit.L1)
    {


        SND_Play2D(5000, 127, 0);

        MdlMng[DICE_MDLMNG_TOP + gsPadCur.dlist.pos[gsPadInfo.itemposID]].Alpha = DICE_ALPHA_OFF;

        gsPadInfo.itemposID++;
        gsPadInfo.itemposID = LOOP_ID(gsPadInfo.itemposID, 0, gsPadCur.dnum - 1);

        MdlMng[DICE_MDLMNG_TOP + gsPadCur.dlist.pos[gsPadInfo.itemposID]].Alpha = 1.0f;





        sghMarker_MarkerClear();

        sghMarker_SetActPossible(gsPadInfo.itemposID, gsPadInfo.komaID,
                                 aSpots.spots[gsPadCur.dlist.pos[gsPadInfo.itemposID]],
                                 pGmInfo->nowPlayerID);


        return;
    }





    if (lpPad->edge.bit.Rright)
    {


        sghKoma_SetAnime(0, gsPadInfo.komaID, pGmInfo->nowPlayerID);

        gsPadInfo.spotsID = aSpots.spots[gsPadCur.dlist.pos[gsPadInfo.itemposID]];



        pGmInfo->modeID = 19;
    }






    if (lpPad->edge.bit.Rdown)
    {
        int i;
        SND_Play2D(5001, 127, 0);


        sghKoma_SetAnime(2, gsPadInfo.komaID, pGmInfo->nowPlayerID);

        {
            int i;

            for (i = 0; gsPadCur.klist.pos[i] != gsPadInfo.komaID; i++) { }
            gsPadInfo.itemposID = i;
        }


        for (i = 0; i < 2; i++)
        {
            if (aSpots.spots[i] != SPOTS_NONE)
            {
                sghMarker_SetActPossible(i, gsPadCur.klist.pos[gsPadInfo.itemposID],
                                         aSpots.spots[i], pGmInfo->nowPlayerID);
            }



        }


        MdlMng[DICE_MDLMNG_TOP].Alpha = DICE_ALPHA_OFF;
        MdlMng[DICE_MDLMNG_TOP + 1].Alpha = DICE_ALPHA_OFF;


        pGmInfo->modeID = 13;
    }


}












static void __sghPad_TurnRest(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();








    if ((pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 0 ? lpPadData[pGmInfo->nowPlayerID] : lpPadData[0])
        ->edge.bit.Rright)
    {
        sghTime_SetWait(0);

        pGmInfo->nowPlayerID = (pGmInfo->nowPlayerID == SGH_PLAYER_1) ? SGH_PLAYER_2 : SGH_PLAYER_1;


        pGmInfo->modeID = 8;
    }

}












static void __sghPad_GameEnd(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();





    if (lpPadData[0]->edge.bit.Ldown)
    {
        gsPadInfo.curposID--;
        gsPadInfo.curposID = (unsigned char)LOOP_ID(gsPadInfo.curposID, 0, 1);
        return;

    }




    if (lpPadData[0]->edge.bit.Lup)
    {
        gsPadInfo.curposID++;
        gsPadInfo.curposID = (unsigned char)LOOP_ID(gsPadInfo.curposID, 0, 1);
        return;

    }




    if (lpPadData[0]->edge.bit.Rright)
    {

        MdlMng[213].bErase = 1;
        MdlMng[214].bErase = 1;

        switch (gsPadInfo.curposID)
        {
        case 0:
            pGmInfo->modeID = 0;

            break;


        case 1:
            pGmInfo->ctrlID = 2;

            break;
        }
    }
}























































static void __sghPad_GamePause(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    PADDATA *lpPad1P = lpPadData[0];


    if (pGmInfo->ctrlID != 1)
    {
        return;
    }


    if (lpPad1P->edge.bit.Ldown)
    {

        SND_Play2D(5005, 127, 0);
        gsPadInfo.curposID--;
        gsPadInfo.curposID = (unsigned char)LOOP_ID(gsPadInfo.curposID, 0, 1);
        return;
    }




    if (lpPad1P->edge.bit.Lup)
    {

        SND_Play2D(5005, 127, 0);
        gsPadInfo.curposID++;
        gsPadInfo.curposID = (unsigned char)LOOP_ID(gsPadInfo.curposID, 0, 1);
        return;
    }




    if (lpPad1P->edge.bit.Rright)
    {
        switch (gsPadInfo.curposID)
        {
        case 0:

            SND_Play2D(5009, 127, 0);
            pGmInfo->ctrlID = 2;
            break;
        case 1:
            pGmInfo->ctrlID = 0;
            break;
        }
    }
}


















static void __sghPad_Tutorial(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();






    if (lpPadData[0]->edge.bit.Rright)
    {

        if (gsPadInfo.tutorialID != TUTORIAL_LAST)
        {
            gsPadInfo.tutorialID++;
        }

        else
        {
            SND_Play2D(5009, 127, 0);
            pGmInfo->ctrlID = 2;
        }


        return;
    }




    if (lpPadData[0]->edge.bit.Rup)
    {

        if (gsPadInfo.tutorialID != 0)
        {
            gsPadInfo.tutorialID--;
        }


        return;
    }




    if (lpPadData[0]->edge.bit.Rdown)
    {
        SND_Play2D(5009, 127, 0);
        pGmInfo->ctrlID = 2;
        return;
    }
}
