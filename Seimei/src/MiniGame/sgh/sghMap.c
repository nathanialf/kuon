#include "sghMap.h"
#include "../../Sound/SndVoice.h"
#include "sgh.h"
static SGHMAP gMainTblMap = {0};

static void __sghMap_MainMapPosTblInit(void);
static void __sghMap_MainMapInit(void); /* derived name */













































SGHMAP *sghMap_GetMainTblMap(void)
{
    return &gMainTblMap;
}


























void sghMap_Update(unsigned char koma_, unsigned char spots_)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    SGHKNUMLIST tmp = {0};

    tmp = sghMap_Eval(gMainTblMap.knumlist.map, koma_, spots_, pGmInfo->nowPlayerID);





    gMainTblMap.knumlist = tmp;
}












void sghMap_MainInit(void)
{
    __sghMap_MainMapInit();
    __sghMap_MainMapPosTblInit();
}















SGHKNUMLIST sghMap_Eval(SGHKNUM *map_, unsigned char ktgt_, unsigned char spots_,
                        unsigned char player_)
{
    SGHKNUMLIST l_map = {0};
    SGHKNUM *pMap = l_map.map;
    SGHKNUM map0 = {0};
    SGHKNUM map1 = {0};
    int arrival;

    /* map0 is the player's own side, map1 the opponent's. */
    switch (player_)
    {
    case 0:
        map0 = map_[0];
        map1 = map_[1];
        break;
    case 1:
        map1 = map_[0];
        map0 = map_[1];
        break;
    }


    arrival = ktgt_ + spots_;

    if (spots_ == 0)
    {

        switch (player_)
        {
        case 0:
            pMap[0] = map0;
            pMap[1] = map1;
            break;
        case 1:
            pMap[0] = map1;
            pMap[1] = map0;
            break;
        }

        return l_map;
    }






    map0.knum[ktgt_]--;


    map0.knum[arrival]++;


    switch (map1.knum[MAP_NUM - arrival])
    {
    case 0:
        break;


    case 1:
        /* A lone piece is sent back off the board. */
        SND_Play2D(5010, 127, 0);
        map1.knum[MAP_NUM - arrival]--;
        map1.knum[0]++;
        break;
    }






    switch (player_)
    {
    case 0:
        pMap[0] = map0;
        pMap[1] = map1;
        break;
    case 1:
        pMap[0] = map1;
        pMap[1] = map0;
        break;
    }

    return l_map;
}

static void __sghMap_MainMapInit(void)
{
    SGHKNUM map0 = {
#include "sghMap/sghMap_MainInit.map0.inc"
    };
    SGHKNUM map1 = {
#include "sghMap/sghMap_MainInit.map1.inc"
    };

    gMainTblMap.knumlist.map[0] = map0;
    gMainTblMap.knumlist.map[1] = map1;
}






























static void __sghMap_MainMapPosTblInit(void)
{
    sceVu0FVECTOR *paPosList = gMainTblMap.kposlist;
    unsigned int i;
    float *pPos;






    for (i = 1; i < 13; i++)
    {
        pPos = paPosList[i];

        pPos[0] = -0.81f + 0.124f * i;
        pPos[1] = -0.015f;
        pPos[2] = 0.43f;
        pPos[3] = 1.0f;
    }


    for (i = 1; i < 13; i++)
    {
        pPos = paPosList[i + 12];

        pPos[0] = -0.81f + 0.124f * (13 - i);
        pPos[1] = -0.015f;
        pPos[2] = -0.17f;
        pPos[3] = 1.0f;
    }


    /* The squares off the board. */
    pPos = paPosList[0];
    pPos[0] = -0.686f;
    pPos[1] = -0.015f;
    pPos[2] = 0.05f;
    pPos[3] = 1.0f;
}
