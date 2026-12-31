#include "sghMode.h"
#include "../../Anim.h"
#include "../../Model.h"
#include "../MiniGame.h"
#include "sgh.h"
#include "sghDice.h"
#include "sghEne.h"
#include "sghEneThk.h"
#include "sghKoma.h"
#include "sghMap.h"
#include "sghMarker.h"
#include "sghPad.h"
#include "sghTime.h"

#define SPOTS_NONE 255      /* derived name */
#define POS_NONE 255        /* derived name */
#define DICE_MDLMNG_TOP 211 /* derived name: the first MdlMng of the dice */
#define KOMA_MDLMNG_TOP 161 /* derived name: the first MdlMng of the pieces */
#define KOMA_NUM 30         /* derived name */
#define DICE_ALPHA_OFF 0.3f /* derived name: a die that is not chosen */
#define WIN_NUM_MAX 99      /* derived name */

#define CLAMP(x, min, max) (((max) < (x)) ? (max) : ((x) < (min)) ? (min) : (x)) /* derived name */

static void __sghMode_Init(void);
static void __sghMode_SelectEnemy(void);
static void __sghMode_OrderPlayerInit(void);
static void __sghMode_OrderPlayerEnd(void);
static void __sghMode_MainInit(void);
static void __sghMode_DiceInit(void);
static void __sghMode_DiceEnd(void);
static void __sghMode_UserChoiceKomaInit(void);
static void __sghMode_UserChoiceDiceInit(void);
static void __sghMode_AIThink(void);
static void __sghMode_AIAct(void);
static void __sghMode_KomaMoveInit(void);
static void __sghMode_KomaMoveEnd(void);
static void __sghMode_JudgeGame(void);
static void __sghMode_GameResult(void);
static void __sghMode_GameScore(void);
static void __sghMode_TutorialInit(void);

/* The link removed this variable: its name and type are .debug's (docs/FINISHING.md, F19). */
enum { X, Y, Z, W } XYZ_ENUM;

/* By SGHINFO.modeID. */
static void (*gSGH_ModeFnc[28])(void) = {
    __sghMode_Init,
    0,
    __sghMode_SelectEnemy,
    __sghMode_OrderPlayerInit,
    0,
    0,
    __sghMode_OrderPlayerEnd,
    __sghMode_MainInit,
    __sghMode_DiceInit,
    0,
    0,
    __sghMode_DiceEnd,
    __sghMode_UserChoiceKomaInit,
    0,
    __sghMode_UserChoiceDiceInit,
    0,
    __sghMode_AIThink,
    __sghMode_AIAct,
    0,
    __sghMode_KomaMoveInit,
    0,
    __sghMode_KomaMoveEnd,
    __sghMode_JudgeGame,
    __sghMode_GameResult,
    __sghMode_GameScore,
    0,
    __sghMode_TutorialInit,
    0,
};








































































void sghMode_Execute(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    int time = sghTime_GetWait();



    if (time > 0)
    {

        if (pGmInfo->ctrlID != 1)
        {
            sghTime_SetWait(--time);
        }
        return;
    }



    if (gSGH_ModeFnc[pGmInfo->modeID])





        gSGH_ModeFnc[pGmInfo->modeID]();
}
















static void __sghMode_Init(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();
    struct _mdlmng *lpMdlMng;
    int i;



    sghMap_MainInit();


    sghKoma_UpdatePos();


    sghDice_Init();


    sghKoma_Init();


    for (i = 0, lpMdlMng = &MdlMng[KOMA_MDLMNG_TOP]; i < KOMA_NUM; i++)
    {
        lpMdlMng->bErase = 0;
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;
        ChangeAnimParam(lpMdlMng, 0, 0.0f);
        lpMdlMng++;
    }

    MdlMng[191].bErase = 1;
    MdlMng[192].bErase = 1;


    MdlMng[213].bErase = 1;
    MdlMng[214].bErase = 1;


    MdlMng[DICE_MDLMNG_TOP].bErase = 1;
    MdlMng[DICE_MDLMNG_TOP + 1].bErase = 1;




    switch (pMGProcsts->sgmodeID)
    {

    case 0:
        pGmInfo->aPlayerType[0] = 0;
        pGmInfo->aPlayerType[1] = 1;
        break;


    case 1:
        pGmInfo->aPlayerType[0] = 0;
        pGmInfo->aPlayerType[1] = 0;
        break;


    case 2:


        pGmInfo->modeID = 26;
        return;

    }


    pGmInfo->nowPlayerID = SGH_PLAYER_1;

    pGmInfo->modeID = 1;
}











static void __sghMode_SelectEnemy(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    sghMap_GetMainTblMap();







    sghEneThk_ScoreInit();


    pGmInfo->modeID = 3;

}











static void __sghMode_OrderPlayerInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHDICE aSots = sghDice_GetDiceSpotsList();
    unsigned char spots0 = aSots.spots[0]; /* derived name */
    unsigned char spots1 = aSots.spots[1];


    if (spots0 == SPOTS_NONE)
    {


        sghDice_SetAnimeInit(0, 0);


        if (pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 1)
        {
            pGmInfo->modeID = 5;
            sghDice_CastStart(0, 0);
            return;
        }

    } else if (spots1 == SPOTS_NONE)
    {

        sghDice_SetAnimeInit(0, 1);


        if (pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 1)
        {
            pGmInfo->modeID = 5;
            sghDice_CastStart(0, 1);
            return;
        }
    }
    pGmInfo->modeID = 4;
}












static void __sghMode_OrderPlayerEnd(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHDICE dice;
    SGHDICE aSots = sghDice_GetDiceSpotsList();
    unsigned char spots0 = aSots.spots[0]; /* derived name */
    unsigned char spots1 = aSots.spots[1];



    if (spots0 == SPOTS_NONE)
    {
        dice = sghEneThk_DiceShake(0, 0);
        sghDice_SetDiceSpots(0, dice.spots[0]);
        sghDice_SetMdlSpots(0, dice.spots[0]);
    }
    else if (spots1 == SPOTS_NONE)
    {

        dice = sghEneThk_DiceShake(0, 0);
        sghDice_SetDiceSpots(1, dice.spots[1]);
        sghDice_SetMdlSpots(0, dice.spots[1]);
        pGmInfo->nowPlayerID = (spots0 > dice.spots[1]) ? SGH_PLAYER_1 : SGH_PLAYER_2;
    }
    else
    {
        aSots = sghDice_GetDiceSpotsList();
        spots0 = aSots.spots[0];
        spots1 = aSots.spots[1];





        if (spots0 == SPOTS_NONE || spots1 == SPOTS_NONE)
        {
            return;
        }


        /*
         * Derived: a switch that does nothing stood here, with both dice read on the way to it and one
         * value read twice in a case. The image does not say which switch (docs/SGHMODE_PROOF.md).
         */
        switch (spots0 - spots1)
        {
        case 0:
            if (pGmInfo->nowPlayerID == SGH_PLAYER_1 || pGmInfo->nowPlayerID == SGH_PLAYER_2)
            {
                break;
            }
        }
    }
}












static void __sghMode_MainInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();

    pGmInfo->modeID = 8;
}












static void __sghMode_DiceInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();


    sghDice_SetAnimeInit(1, pGmInfo->nowPlayerID);

    if (pGmInfo->aPlayerType[pGmInfo->nowPlayerID] == 1)
    {
        pGmInfo->modeID = 10;
        sghDice_CastStart(1, pGmInfo->nowPlayerID);
    }
    else {
        pGmInfo->modeID = 9;
    }
}












static void __sghMode_DiceEnd(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHDICE dice;





    dice = sghEneThk_DiceShake(0, 0);
    sghDice_SetDiceSpots(0, dice.spots[0]);
    sghDice_SetDiceSpots(1, dice.spots[1]);
    sghDice_SetMdlSpots(0, dice.spots[0]);
    sghDice_SetMdlSpots(1, dice.spots[1]);


    MdlMng[DICE_MDLMNG_TOP].Alpha = DICE_ALPHA_OFF;
    MdlMng[DICE_MDLMNG_TOP + 1].Alpha = DICE_ALPHA_OFF;




    switch (pGmInfo->aPlayerType[pGmInfo->nowPlayerID])
    {



    case 0:

        pGmInfo->modeID = 12;
        sghPad_Init();
        break;




    case 1:

        pGmInfo->modeID = 16;

        break;
    }
}











static void __sghMode_UserChoiceKomaInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();
    SGHPADCUR *pPadCurInfo = sghPad_GetCurInfo();
    SGHMAP *pMainMap = sghMap_GetMainTblMap();
    SGHDICE aSpots = sghDice_GetDiceSpotsList();
    SGHPOSLIST poslist = {0};
    SGHPOSLIST tmplist = {0};
    int i;

    pPadInfo->itemposID = 0;





    sghEneThk_SetMap(&pMainMap->knumlist);
    sghEneThk_SetPlayerID(pGmInfo->nowPlayerID);





    if (sghEneThk_GetOutSideKomaNum())
    {
        int ok_num;
        pPadCurInfo->klist.pos[0] = 0;
        pPadCurInfo->klist.pos[1] = POS_NONE;
        pPadCurInfo->knum = 1;






        ok_num = 0;
        tmplist = sghEneThk_GetActIsPossible(&pPadCurInfo->klist, aSpots.spots[0]);
        if (tmplist.pos[0] != POS_NONE) ok_num++;
        tmplist = sghEneThk_GetActIsPossible(&pPadCurInfo->klist, aSpots.spots[1]);
        if (tmplist.pos[0] != POS_NONE) { ok_num++; }


        if (ok_num <= 0)
        {
            pGmInfo->modeID = 18;



            return;
        }




        sghKoma_SetAnime(2, 0, pGmInfo->nowPlayerID);




        for (i = 0; i < 2; i++)
        {
            if (aSpots.spots[i] != SPOTS_NONE)
            {

                sghMarker_SetActPossible(i, 0, aSpots.spots[i], pGmInfo->nowPlayerID);
            }




        }


        pGmInfo->modeID = 13;
        return;
    }
    else
    {
        int ok_num;

        poslist = sghEneThk_IsKoma(1);


        ok_num = 0;
        tmplist = sghEneThk_GetActIsPossible(&poslist, aSpots.spots[0]);
        if (tmplist.pos[0] != POS_NONE) { ok_num++; }
        tmplist = sghEneThk_GetActIsPossible(&poslist, aSpots.spots[1]);
        if (tmplist.pos[0] != POS_NONE) { ok_num++; }

        if (ok_num <= 0)
        {
            pGmInfo->modeID = 18;


            return;
        }






        pPadCurInfo->klist = poslist;


        for (i = 0; poslist.pos[i] != POS_NONE; i++) { }
        pPadCurInfo->knum = i;







        pGmInfo->modeID = 13;


        sghKoma_SetAnime(2, pPadCurInfo->klist.pos[0], pGmInfo->nowPlayerID);




        for (i = 0; i < 2; i++)
        {
            if (aSpots.spots[i] != SPOTS_NONE) {
                sghMarker_SetActPossible(i, pPadCurInfo->klist.pos[0], aSpots.spots[i],
                                         pGmInfo->nowPlayerID);
            }



        }
    }


}











static void __sghMode_UserChoiceDiceInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();
    SGHPADCUR *pPadCurInfo = sghPad_GetCurInfo();
    int komaID = pPadInfo->komaID;
    SGHDICE aSpots = sghDice_GetDiceSpotsList();
    int dice_num = 0;

    SGHPOSLIST tmplist = {0};
    SGHPOSLIST poslist = {0};
    int i;
    struct _mdlmng *lpMdlMng; /* derived name */





    for (i = 0; i < 2; i++)
    {

        if (aSpots.spots[i] == SPOTS_NONE)
        {
            lpMdlMng = &MdlMng[DICE_MDLMNG_TOP + i];
            lpMdlMng->bErase = 1;
            continue;

        }
        {

            tmplist.pos[0] = komaID;
            tmplist.pos[1] = POS_NONE;
            tmplist = sghEneThk_GetActIsPossible(&tmplist, aSpots.spots[i]);
            if (tmplist.pos[0] != POS_NONE)
            {
                poslist.pos[dice_num] = i;
                dice_num++;
            }
        }

    }


    poslist.pos[dice_num] = POS_NONE;
    pPadCurInfo->dnum = dice_num;
    pPadCurInfo->dlist = poslist;





    sghMarker_MarkerClear();
    sghMarker_SetActPossible(0, komaID, aSpots.spots[poslist.pos[0]], pGmInfo->nowPlayerID);



    MdlMng[DICE_MDLMNG_TOP + poslist.pos[0]].Alpha = 1.0f;


    pPadInfo->itemposID = 0;


    pGmInfo->modeID = 15;
}











static void __sghMode_AIThink(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHDICE aSots = sghDice_GetDiceSpotsList();
    SGHMAP *pMainmap = sghMap_GetMainTblMap();
    SGHACTLIST actlist = {0};





    sghEneThk_SetMap(&pMainmap->knumlist);
    sghEneThk_SetPlayerID(pGmInfo->nowPlayerID);


    actlist = sghEneThinking(&aSots);










    sghEneThk_SetActList(&actlist);


    sghDice_SetDiceSpots(0, actlist.act[0].spots);
    sghDice_SetDiceSpots(1, actlist.act[1].spots);


    pGmInfo->modeID = 17;
}












static void __sghMode_AIAct(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHACTLIST aActlist = sghEneThk_GetActList();
    unsigned char act_komaID = aActlist.act[0].komaID;
    unsigned char act_spots = aActlist.act[0].spots; /* derived name */




    if (act_spots == 0 || act_spots == SPOTS_NONE)
    {

        aActlist.act[0] = aActlist.act[1];
        aActlist.act[1].spots = SPOTS_NONE;

        sghEneThk_SetActList(&aActlist);


        pGmInfo->modeID = 18;
    }




    else
    {
        sghMarker_SetTgtPos(0, act_komaID + act_spots, pGmInfo->nowPlayerID);







        sghKoma_SetMoveAnimeInit(act_komaID, act_komaID + act_spots, pGmInfo->nowPlayerID);





        sghMap_Update(aActlist.act[0].komaID, aActlist.act[0].spots);


        sghDice_UseSpots(act_spots);


        pGmInfo->modeID = 20;



    }
}











static void __sghMode_KomaMoveInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo(); SGHACTLIST aActlist;
    sghDice_GetDiceSpotsList();



    aActlist.act[0].komaID = pPadInfo->komaID;
    aActlist.act[0].spots = pPadInfo->spotsID;




    sghMarker_SetTgtPos(0, pPadInfo->komaID + pPadInfo->spotsID, pGmInfo->nowPlayerID);







    sghKoma_SetMoveAnimeInit(pPadInfo->komaID, pPadInfo->komaID + pPadInfo->spotsID,
                             pGmInfo->nowPlayerID);




    sghMap_Update(pPadInfo->komaID, pPadInfo->spotsID);


    sghDice_UseSpots(pPadInfo->spotsID);


    sghEneThk_SetActList(&aActlist);



    sghPad_Init();


    pGmInfo->modeID = 20;
}












static void __sghMode_KomaMoveEnd(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHACTLIST aActlist = sghEneThk_GetActList();

    unsigned char act_spots = aActlist.act[0].spots;




    aActlist.act[0] = aActlist.act[1];
    aActlist.act[1].spots = SPOTS_NONE;


    sghEneThk_SetActList(&aActlist);


    sghDice_EraseSpots(act_spots);







    sghMarker_MarkerClear();


    sghKoma_UpdatePos();


    pGmInfo->modeID = 22;
}
/* All fifteen pieces are in the player's last six squares. */ static unsigned char IsGoalAll(unsigned char playerID) /* derived name */
{
    SGHMAP *pMap = sghMap_GetMainTblMap();
    int num = 0;
    int i;
    for (i = 19; i < 25; i++)
    {
        num += pMap->knumlist.map[playerID].knum[i];
    }
    return num == 15;
}
static void __sghMode_JudgeGame(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();




    if (IsGoalAll(pGmInfo->nowPlayerID))
    {
        pGmInfo->modeID = 23;



        return;
    }










    if (!sghDice_IsUsed())
    {

        switch (pGmInfo->aPlayerType[pGmInfo->nowPlayerID])
        {
        case 0:




            pGmInfo->modeID = 12;
            break;




        case 1:

            pGmInfo->modeID = 17;
            break;
        }

        return;
    }






    pGmInfo->nowPlayerID = (pGmInfo->nowPlayerID == SGH_PLAYER_1) ? SGH_PLAYER_2 : SGH_PLAYER_1;


    pGmInfo->modeID = 8;


}












static void __sghMode_GameResult(void)
{
    MGPRCSTATUS *pMGProcsts = GetMGPrcStatus();
    SGHINFO *pGmInfo = sghGetGameInfo();
    struct _mdlmng *lpMdlMng;
    int SEtbl[2][2] = {
        {5006, 5007},
        {5006, 5006},
    };




    pGmInfo->anWin_num[pGmInfo->nowPlayerID] =
        CLAMP((unsigned char)(pGmInfo->anWin_num[pGmInfo->nowPlayerID] + 1), 0, WIN_NUM_MAX);



    SND_Play2D(SEtbl[pMGProcsts->sgmodeID][pGmInfo->nowPlayerID], 127, 0);




    if (pMGProcsts->sgmodeID == 0)
    {
        lpMdlMng = &MdlMng[213 + pGmInfo->nowPlayerID];
    }
    else
    {
        lpMdlMng = &MdlMng[213];
    }
    lpMdlMng->bErase = 0;
    sghTime_SetWait(80);
    ChangeAnimParam(lpMdlMng, 3, 0.0f);

    {
        struct _mdlmng *lpMdlMng;
        int i;





        for (i = 0, lpMdlMng = &MdlMng[KOMA_MDLMNG_TOP]; i < 32; i++)
        {
            lpMdlMng->bErase = 1;
            lpMdlMng++; }
    }
    MdlMng[DICE_MDLMNG_TOP].bErase = 1;
    MdlMng[DICE_MDLMNG_TOP + 1].bErase = 1;



    pGmInfo->modeID = 24;

}











static void __sghMode_GameScore(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();



    ChangeAnimParam(&MdlMng[213 + pGmInfo->nowPlayerID], 0, 0.0f);

    sghTime_SetWait(128);
    sghPad_Init();


    pGmInfo->modeID = 25;
}



















static void __sghMode_TutorialInit(void)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGH_PAD_INFO *pPadInfo = sghPad_GetPadInfo();

    pPadInfo->tutorialID = 0;
    pGmInfo->modeID = 27;
}
