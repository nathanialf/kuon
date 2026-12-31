#include "sghEneThk.h"
#include "sce/stdlib.h"
#include "sgh.h"
#include "sghDice.h"
#include "sghMap.h"

#define POS_END 255 /* derived name: ends a list of positions */
#define POS_GOAL 19 /* derived name: the first position of the goal */
#define POS_NUM 25  /* derived name: a side's positions, 0 is off the board */
#define SAFE_NUM 7  /* derived name: a wall this long cannot be passed */

/* Whose pieces a list is made of. */
typedef enum { SGH_ENETHK_TGT_ENE, SGH_ENETHK_TGT_SELF } ENETHK_TGT; /* derived name */

/* gaScoreList: derived names. */
enum {
    SCORE_HIT,          /* sends an opponent's lone piece back */
    SCORE_1,            /* not read */
    SCORE_2,            /* not read */
    SCORE_SINGLE_ORDER, /* times the lone piece's place in the list */
    SCORE_MAKE_PAIR,
    SCORE_LEAVE_SINGLE,
    SCORE_LEAVE_PAIR,
    SCORE_OTHER,
    SCORE_FROM_GOAL,
    SCORE_SAFE,
    SCORE_INTO_GOAL,
    SCORE_TO_EMPTY,
    SCORE_EMPTY_NUM,
    SCORE_13, /* not read */
    SCORE_TO_EMPTY_POS,
    SCORE_LAST_KOMA,
    SCORE_JUST_GOAL,
    SCORE_DIST,
    SCORE_NONE, /* the move is not possible */
    SCORE_19,   /* 19 to 26: not read */
    SCORE_20,
    SCORE_21,
    SCORE_22,
    SCORE_23,
    SCORE_24,
    SCORE_25,
    SCORE_26,
    SCORE_NUM
};

static struct {
    unsigned char selfID;
    unsigned char eneID;
    SGHKNUM map[2];
} gEnemyData = {0};

static int gaScoreList[SCORE_NUM] = {0};
static SGHACTLIST gActlist = {0};

static SGHPOSLIST gALLPOS = {
    {1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12,     13,
     14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, POS_END},
};

static SGHPOSLIST gINIT_POS_LIST = {
    {POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END,
     POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END,
     POS_END, POS_END, POS_END, POS_END, POS_END, POS_END, POS_END},
};

static SGHPOSLIST __sghEneThk_GetGoalByAddSai(SGHPOSLIST *pList_, unsigned int spots_,
                                              ENETHK_TGT tgt_);
static SGHPOSLIST __sghEneThk_GetGoalOrNonGoal(SGHPOSLIST *pList_, unsigned int state_,
                                               ENETHK_TGT tgt_);
static SGHPOSLIST __sghEneThk_GetSafePos(void);
static int __sghEneThk_MarkingBefore(unsigned char pos_);
static int __sghEneThk_MarkingAfter(unsigned char pos_, unsigned char spots_);
static int __sghEneThk_GetMostScoreInInside(unsigned char spots_);
static SGHACT __sghEneThk_GetActIsMostScoreInInside(unsigned char spots_);























































































































unsigned int sghEneThk_ScoreInit(void)
{
    gaScoreList[SCORE_HIT] = 7000;
    gaScoreList[SCORE_1] = 20;
    gaScoreList[SCORE_2] = 400;
    gaScoreList[SCORE_SINGLE_ORDER] = 200;
    gaScoreList[SCORE_MAKE_PAIR] = 500;

    gaScoreList[SCORE_LEAVE_SINGLE] = 100;
    gaScoreList[SCORE_LEAVE_PAIR] = -50;
    gaScoreList[SCORE_OTHER] = 50;
    gaScoreList[SCORE_FROM_GOAL] = -1500;

    gaScoreList[SCORE_SAFE] = 20;
    gaScoreList[SCORE_INTO_GOAL] = -1000;
    gaScoreList[SCORE_TO_EMPTY] = -500;
    gaScoreList[SCORE_EMPTY_NUM] = -500;
    gaScoreList[SCORE_13] = -100;
    gaScoreList[SCORE_TO_EMPTY_POS] = -10;

    gaScoreList[SCORE_LAST_KOMA] = 200;
    gaScoreList[SCORE_JUST_GOAL] = 1500;
    gaScoreList[SCORE_DIST] = 0;

    gaScoreList[SCORE_NONE] = -10000;

    gaScoreList[SCORE_19] = 1;
    gaScoreList[SCORE_20] = 2;
    gaScoreList[SCORE_21] = 1;
    gaScoreList[SCORE_22] = 3;
    gaScoreList[SCORE_23] = 0;
    gaScoreList[SCORE_24] = 0;
    gaScoreList[SCORE_25] = 1;
    gaScoreList[SCORE_26] = 1;

    return 1;
}




























void sghEneThk_SetActList(SGHACTLIST *actlist_)
{
    gActlist = *actlist_;
}












SGHACTLIST sghEneThk_GetActList(void)
{
    return gActlist;
}











void sghEneThk_SetPlayerID(unsigned char playerID)
{
    gEnemyData.selfID = playerID;
    gEnemyData.eneID = (playerID == SGH_PLAYER_1) ? SGH_PLAYER_2 : SGH_PLAYER_1;

}
















void sghEneThk_SetMap(SGHKNUMLIST *maplist_)
{
    gEnemyData.map[0] = maplist_->map[0];
    gEnemyData.map[1] = maplist_->map[1];
}
/* The board after a move. */ static SGHKNUMLIST __sghEneThk_EvalMap(SGHACT act_, unsigned char player_) /* derived name */
{
    SGHKNUMLIST maplist = {0};
    maplist = sghMap_Eval(gEnemyData.map, act_.komaID, act_.spots, player_);
    return maplist;
} /* derived name: makes a move on the thinking player's board */
#define SGHENETHK_ACT(act)                                                                         \
    {                                                                                              \
        SGHKNUMLIST maplist = {0};                                                                 \
        maplist = __sghEneThk_EvalMap(act, gEnemyData.selfID);                                     \
        sghEneThk_SetMap(&maplist);                                                                \
    }
SGHACTLIST sghEneThk_ThinkNomal(SGHDICE *dice_) {
    SGHACTLIST actlist = {0};
    unsigned char sai0;
    unsigned char sai1;





    actlist.act[0].spots = 0;
    actlist.act[1].spots = 0;


    if (__sghEneThk_GetMostScoreInInside(dice_->spots[0]) < __sghEneThk_GetMostScoreInInside(dice_->spots[1]))
    {
        sai0 = dice_->spots[0];
        sai1 = dice_->spots[1];
    }
    else
    {
        sai0 = dice_->spots[1];
        sai1 = dice_->spots[0];
    }


    actlist.act[0] = __sghEneThk_GetActIsMostScoreInInside(sai0);


    SGHENETHK_ACT(actlist.act[0]);


    actlist.act[1] = __sghEneThk_GetActIsMostScoreInInside(sai1);

    return actlist;
}











SGHACTLIST sghEneThk_ThinkOutSideOnce(SGHDICE *dice_)
{
    int i;
    unsigned char diceOK_num = 0;
    int diceNG_num = 0; /* derived name */
    unsigned char spotsOK[2] = {0};
    unsigned char spotsNG[2] = {0};

    SGHACTLIST actlist = {0};
    SGHPOSLIST tmp = {0};
    SGHPOSLIST list = gINIT_POS_LIST;





    actlist.act[0].spots = 0;
    actlist.act[1].spots = 0;


    list.pos[0] = 0;




    for (i = 0; i < 2; i++)
    {
        tmp = sghEneThk_GetActIsPossible(&list, dice_->spots[i]);

        if (tmp.pos[0] != POS_END)
        {
            spotsOK[diceOK_num++] = dice_->spots[i];
        }
        else
        {
            spotsNG[diceNG_num++] = dice_->spots[i];
        }

    }




    switch (diceOK_num)
    {
    case 0:
        break;








    case 1:


        actlist.act[0].spots = spotsOK[0];


        SGHENETHK_ACT(actlist.act[0]);

        actlist.act[1] = __sghEneThk_GetActIsMostScoreInInside(spotsNG[0]);
        break;





    case 2:
    {
        unsigned char sai0;
        unsigned char sai1;


        if (__sghEneThk_GetMostScoreInInside(dice_->spots[0]) < __sghEneThk_GetMostScoreInInside(dice_->spots[1]))
        {
            sai0 = dice_->spots[0];
            sai1 = dice_->spots[1];
        }
        else
        {
            sai0 = dice_->spots[1];
            sai1 = dice_->spots[0];
        }


        actlist.act[0].spots = sai0;


        SGHENETHK_ACT(actlist.act[0]);

        actlist.act[1] = __sghEneThk_GetActIsMostScoreInInside(sai1);
        break;
    }
    }



    return actlist;
}











SGHACTLIST sghEneThk_ThinkOutSide(SGHDICE *dice_)
{
    int i;
    SGHACTLIST actlist = {0};
    SGHPOSLIST tmp = {0};
    SGHPOSLIST list = gINIT_POS_LIST;





    actlist.act[0].spots = 0;
    actlist.act[1].spots = 0;


    list.pos[0] = 0;


    for (i = 0; i < 2; i++)
    {
        tmp = sghEneThk_GetActIsPossible(&list, dice_->spots[i]);

        actlist.act[i].spots = (tmp.pos[0] != POS_END) ? dice_->spots[i] : 0;

    }


    if (actlist.act[0].spots == 0 && actlist.act[1].spots != 0)
    {
        SGHACT tmp = {0};
        tmp = actlist.act[0];
        actlist.act[0] = actlist.act[1];
        actlist.act[1] = tmp;
    }

    return actlist;
}

unsigned int sghEneThk_GetOutSideKomaNum(void)
{
    SGHKNUM *pMapSelf = &gEnemyData.map[gEnemyData.selfID]; /* derived name */










    return pMapSelf->knum[0];
}













SGHDICE sghEneThk_DiceShake(unsigned char spots0_, unsigned char spots1_)
{
    SGHDICE dice;

    dice.spots[0] = (spots0_ == 0) ? rand() % 6 + 1 : spots0_;
    dice.spots[1] = (spots1_ == 0) ? rand() % 6 + 1 : spots1_;

    return dice;
}
















































SGHPOSLIST sghEneThk_IsKoma(int tgt_)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0;                                              /* derived name */
    int player = tgt_ ? gEnemyData.selfID : gEnemyData.eneID; /* derived name */

    SGHKNUM *pMap = &gEnemyData.map[player];



    for (i = 1; i < POS_NUM; i++)
    {

        if (pMap->knum[i] > 0)
        {
            poslist.pos[cnt] = tgt_ ? i : POS_NUM - i;
            cnt++;
        }

    }

    return poslist;
}

/* The positions of pList_ that hold one piece alone. */
static SGHPOSLIST __sghEneThk_IsSingleKoma(SGHPOSLIST *pList_, ENETHK_TGT tgt_) /* derived name */
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0;
    unsigned char pos;
    int player = tgt_ ? gEnemyData.selfID : gEnemyData.eneID; /* derived name */
    SGHKNUM *pMap = &gEnemyData.map[player];

    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        pos = pList_->pos[i];

        if (pMap->knum[pos] == 1)
        {
            poslist.pos[cnt] = tgt_ ? pos : POS_NUM - pos;
            cnt++;
        }
    }

    return poslist;
}



























static SGHPOSLIST __sghEneThk_GetGoalByAddSai(SGHPOSLIST *pList_, unsigned int spots_,
                                              ENETHK_TGT tgt_)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i = 0;
    int cnt = 0; /* derived name */
    unsigned char pos = 0;
    int player = tgt_ ? gEnemyData.selfID : gEnemyData.eneID; /* derived name */
    SGHKNUM *pMap = &gEnemyData.map[player];





    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        pos = pList_->pos[i];


        if (pMap->knum[pos] > 0 && pos + spots_ > POS_GOAL - 1 && pos + spots_ < POS_NUM)
        {
            poslist.pos[cnt] = tgt_ ? pos : POS_NUM - pos;
            cnt++;
        }
    }

    return poslist;
}













static SGHPOSLIST __sghEneThk_GetGoalOrNonGoal(SGHPOSLIST *pList_, unsigned int state_,
                                               ENETHK_TGT tgt_)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0; /* derived name */
    unsigned char pos;
    int player = tgt_ ? gEnemyData.selfID : gEnemyData.eneID; /* derived name */
    SGHKNUM *pMap = &gEnemyData.map[player];





    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        pos = pList_->pos[i];


        if (state_ && pos < POS_GOAL) { continue; }
        if (!state_ && pos >= POS_GOAL) { continue; }


        if (pMap->knum[pos] > 0)
        {
            poslist.pos[cnt] = tgt_ ? pos : POS_NUM - pos;
            cnt++;
        }
    }

    return poslist;
}


















































SGHPOSLIST sghEneThk_GetActIsPossible(SGHPOSLIST *pList_, unsigned int spots_)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0; /* derived name */
    unsigned char pos;
    unsigned int terminal;
    SGHKNUM *pMapSelf = &gEnemyData.map[gEnemyData.selfID];
    SGHKNUM *pMapEne = &gEnemyData.map[gEnemyData.eneID];





    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        pos = pList_->pos[i];
        terminal = pos + spots_;



        if (terminal < POS_NUM && pMapSelf->knum[pos] > 0 && pMapEne->knum[POS_NUM - terminal] < 2)
        {
            poslist.pos[cnt] = pos;
            cnt++;
        }
    }

    return poslist;
}

/* The positions from which spots_ reaches the goal's first position. */
static SGHPOSLIST __sghEneThk_GetJustGoal(SGHPOSLIST *pList_, /* derived name */
                                          unsigned char spots_)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0;

    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        if (spots_ + pList_->pos[i] == POS_GOAL)
        {
            poslist.pos[cnt] = 0;
            cnt++;
        }
    }

    return poslist;
}
































































































































static SGHPOSLIST __sghEneThk_GetSafePos(void)
{
    SGHPOSLIST poslist = gINIT_POS_LIST;
    int i;
    int cnt = 0; /* derived name */
    unsigned char safeFlg;
    unsigned int safeCnt = 0;

    SGHKNUM *pMapEne = &gEnemyData.map[gEnemyData.eneID];



    safeFlg = pMapEne->knum[0] == 0;

    for (i = 1; i < POS_NUM; i++)
    {
        if (pMapEne->knum[i] == 0) { safeCnt++; }
        else
        {
            safeCnt = 0;
            safeFlg = 0;
        }

        if (safeCnt >= SAFE_NUM || safeFlg)
        {
            poslist.pos[cnt] = 0;
            cnt++;
        }
    }

    return poslist;
}

/* No piece of the player stands behind pos_. */
static int __sghEneThk_IsLastKoma(SGHPOSLIST *pList_, unsigned int pos_) /* derived name */
{
    int i;
    SGHKNUM *pMapSelf = &gEnemyData.map[gEnemyData.selfID];

    for (i = 0; pList_->pos[i] != POS_END; i++)
    {
        if (pList_->pos[i] >= pos_)
        {
            return 1;
        }
        if (pMapSelf->knum[pList_->pos[i]] > 0)
        {
            return 0;
        }
    }

    return 1;
}



















static int __sghEneThk_MarkingBefore(unsigned char pos_)
{
    int score = 0;
    SGHKNUM *pMapSelf = &gEnemyData.map[gEnemyData.selfID]; /* derived name */




    switch (pMapSelf->knum[pos_])
    {
    case 1:



        score += gaScoreList[SCORE_LEAVE_SINGLE];
        break;




    case 2:
        score += gaScoreList[SCORE_LEAVE_PAIR];
        break;




    default:
        score += gaScoreList[SCORE_OTHER];

        break;
    }




    {
        SGHPOSLIST list = gINIT_POS_LIST;
        SGHPOSLIST poslist = gINIT_POS_LIST;

        poslist.pos[0] = pos_;


        list = __sghEneThk_GetGoalOrNonGoal(&poslist, 1, SGH_ENETHK_TGT_SELF);

        score += (list.pos[0] != POS_END) ? gaScoreList[SCORE_FROM_GOAL] : 0;
    }






    {
        SGHPOSLIST poslist = sghEneThk_IsKoma(SGH_ENETHK_TGT_SELF);
        score += __sghEneThk_IsLastKoma(&poslist, pos_) ? gaScoreList[SCORE_LAST_KOMA] : 0;
    }

    return score;
}













static int __sghEneThk_MarkingAfter(unsigned char pos_, unsigned char spots_)
{
    int score = 0;
    SGHKNUM *pMapSelf = &gEnemyData.map[gEnemyData.selfID]; /* derived name */
    SGHKNUM *pMapEne = &gEnemyData.map[gEnemyData.eneID];


    switch (pMapSelf->knum[pos_])
    {



    case 0:



        score += gaScoreList[SCORE_TO_EMPTY] + gaScoreList[SCORE_TO_EMPTY_POS] * pos_;




        if (pMapEne->knum[POS_NUM - pos_] == 1) { SGHPOSLIST list; int list_num;
            int i;
            score += gaScoreList[SCORE_HIT];








            list = __sghEneThk_IsSingleKoma(&gALLPOS, SGH_ENETHK_TGT_ENE);


            for (i = 0, list_num = 0; list.pos[i] != POS_END; list_num++) { }


            for (i = 0; list.pos[i] != POS_END; i++)
            {
                if (list.pos[i] == pos_)
                    break;
            }

            score += gaScoreList[SCORE_SINGLE_ORDER] * (list_num - i);

        }




        {
            SGHPOSLIST list = gINIT_POS_LIST;
            int i; /* derived name */

            list = __sghEneThk_GetSafePos();

            for (i = 0; list.pos[i] != POS_END; i++)
            {
                if (list.pos[i] == pos_)
                {
                    score += gaScoreList[SCORE_SAFE];
                    break;
                }


            }
        }



        if (pMapSelf->knum[pos_] > 1) { score += gaScoreList[SCORE_EMPTY_NUM]; }

        break;




    case 1:
    {
        SGHPOSLIST list;
        int i;




        list = __sghEneThk_IsSingleKoma(&gALLPOS, SGH_ENETHK_TGT_SELF);

        for (i = 0; list.pos[i] != POS_END; i++)
        {
            if (list.pos[i] == pos_)
                break;
        }

        score += i * gaScoreList[SCORE_SINGLE_ORDER];





        if (pMapSelf->knum[pos_] == 1) score += gaScoreList[SCORE_MAKE_PAIR];
        break;
    }



    default:
        score += gaScoreList[SCORE_OTHER];




        if (pMapSelf->knum[pos_] == 1) { score += gaScoreList[SCORE_MAKE_PAIR]; }

        break;
    }





    {
        SGHPOSLIST poslist = gINIT_POS_LIST;
        SGHPOSLIST list;

        poslist.pos[0] = pos_;

        list = __sghEneThk_GetJustGoal(&poslist, spots_);
        score += (list.pos[0] != POS_END) ? gaScoreList[SCORE_JUST_GOAL] : 0;
    }




    {
        SGHPOSLIST poslist = gINIT_POS_LIST;
        SGHPOSLIST list = gINIT_POS_LIST;

        poslist.pos[0] = pos_;

        list = __sghEneThk_GetGoalByAddSai(&poslist, spots_, SGH_ENETHK_TGT_SELF);
        score += (list.pos[0] != POS_END) ? gaScoreList[SCORE_INTO_GOAL] : 0;
    }




    {
        int dist = POS_GOAL - pos_;

        score += (dist < 0) ? 0 : dist * gaScoreList[SCORE_DIST];
    }
    return score;
}

/* The value of moving the piece at pos_ by spots_. */
static int __sghEneThk_Marking(unsigned char pos_, unsigned char spots_) /* derived name */
{
    int score = 0;

    if (gEnemyData.map[gEnemyData.selfID].knum[pos_] <= 0)
    {
        return gaScoreList[SCORE_NONE];
    }

    {
        SGHPOSLIST poslist = gINIT_POS_LIST;
        SGHPOSLIST list = gINIT_POS_LIST;

        poslist.pos[0] = pos_;

        list = sghEneThk_GetActIsPossible(&poslist, spots_);
        if (list.pos[0] == POS_END)
        {
            return gaScoreList[SCORE_NONE];
        }
    }

    score += __sghEneThk_MarkingBefore(pos_);
    score += __sghEneThk_MarkingAfter(pos_, spots_);

    return score;
}





















static int __sghEneThk_GetMostScoreInInside(unsigned char spots_)
{
    int aScore[POS_NUM] = {0};
    int iMaxScore = gaScoreList[SCORE_NONE];
    int i;
    unsigned char pos;
    unsigned int score_cnt = 0;
    SGHPOSLIST list;



    list = sghEneThk_IsKoma(SGH_ENETHK_TGT_SELF);

    for (i = 0; list.pos[i] != POS_END; i++)
    {
        pos = list.pos[i];
        aScore[score_cnt++] = __sghEneThk_Marking(pos, spots_);

    }


    for (i = 0; i < score_cnt; i++)
    {
        if (iMaxScore < aScore[i])
        {
            iMaxScore = aScore[i];
        }

    }

    return iMaxScore;
}











static SGHACT __sghEneThk_GetActIsMostScoreInInside(unsigned char spots_)
{
    SGHACT act = {0};
    SGHPOSLIST list;
    int aScore[POS_NUM] = {0};
    int iMaxScore = gaScoreList[SCORE_NONE];
    int iMS_index = 0;
    int i;
    unsigned char pos;
    unsigned int score_cnt = 0;




    list = sghEneThk_IsKoma(SGH_ENETHK_TGT_SELF);

    for (i = 0; list.pos[i] != POS_END; i++)
    {
        pos = list.pos[i];
        aScore[score_cnt++] = __sghEneThk_Marking(pos, spots_);

    }



    for (i = 0; i < score_cnt; i++)
    {
        if (aScore[i] >= iMaxScore)
        {
            iMaxScore = aScore[i];
            iMS_index = i;
        }

    }


    if (iMaxScore != gaScoreList[SCORE_NONE])
    {
        act.komaID = list.pos[iMS_index];
        act.spots = spots_;
    }

    else
    {
        act.komaID = 0;
        act.spots = 0;
    }


    return act;
}
