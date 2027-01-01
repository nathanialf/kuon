#include "sghKoma.h"
#include "Anim.h"
#include "Model.h"
#include "sce/string.h"
#include "sgh.h"
#include "sghMap.h"

#define KOMA_NUM 32         /* derived name */
#define KOMA_MDLMNG_TOP 161 /* derived name: the first MdlMng of the pieces: the second player's */
#define KOMA_PLAYER_NUM 15  /* derived name */
#define MAP_NUM 25          /* derived name */
#define MOVE_FRAME 25       /* derived name */
#define KOMA_HIGH 0.027f    /* derived name: a piece on another piece */
#define KOMA_WIDTH 0.1f     /* derived name: a piece before another piece */
#define KOMA_STACK 4        /* derived name: the pieces side by side */

typedef struct {
    sceVu0FVECTOR s_pos;   /* 0 */
    sceVu0FVECTOR e_pos;   /* 16 */
    int frm_cnt;           /* 32 */
    unsigned char animeID; /* 36 */
} SGHKOMAINFO;             /* derived name */

static void __sghKoma_SetMoveAnimeStartPos(unsigned char komaID_, unsigned char mapID_,
                                           unsigned char playerID_);
static void __sghKoma_SetMoveAnimeTgtPos(unsigned char komaID_, unsigned char mapID_,
                                         unsigned char playerID_);
static void __sghKoma_AnimeSelect(struct _mdlmng *lpMdlMng);
static void __sghKoma_AnimeMove(struct _mdlmng *lpMdlMng);

/* By SGHKOMAINFO.animeID. */
static void (*gSGH_KomaAnimeFnc[3])(struct _mdlmng *) = {
    0,
    __sghKoma_AnimeSelect,
    __sghKoma_AnimeMove,
};

static SGHKOMAINFO gKomaInfo[KOMA_NUM] = {0};



























































void sghKoma_Init(void)
{
    memset(gKomaInfo, 0, sizeof(gKomaInfo));
}











void sghKoma_AnimeExecute(struct _mdlmng *lpMdlMng)
{
    int mdlID = lpMdlMng - &MdlMng[KOMA_MDLMNG_TOP];

    if (gSGH_KomaAnimeFnc[gKomaInfo[mdlID].animeID])
    {



        gSGH_KomaAnimeFnc[gKomaInfo[mdlID].animeID](lpMdlMng);
    } }












void sghKoma_SetMoveAnimeInit(unsigned char startID_, unsigned char endID_, unsigned char playerID_)
{


    int komaID = sghKoma_MapIDtoKomaID(startID_, playerID_);


    gKomaInfo[komaID].animeID = 2;


    __sghKoma_SetMoveAnimeStartPos(komaID, startID_, playerID_);


    __sghKoma_SetMoveAnimeTgtPos(komaID, endID_, playerID_);
}












void sghKoma_UpdatePos(void)
{
    SGHMAP *pMap = sghMap_GetMainTblMap();
    SGHKNUM *paMap_w = &pMap->knumlist.map[0];
    SGHKNUM *paMap_b = &pMap->knumlist.map[1];
    sceVu0FVECTOR *paPosList = pMap->kposlist;
    float *pPos = 0;
    unsigned int knum = 0;
    unsigned int knum_c = 0;
    unsigned int i = 0;
    struct _mdlmng *lpMdlMng;





    lpMdlMng = &MdlMng[KOMA_MDLMNG_TOP + KOMA_PLAYER_NUM];
    for (i = 1; i < MAP_NUM; i++)
    {

        knum = paMap_w->knum[i];
        pPos = paPosList[i];

        for (knum_c = 1; knum_c < knum + 1; knum_c++)
        {




            lpMdlMng->Pos[0] = pPos[0];
            lpMdlMng->Pos[1] = pPos[1] - KOMA_HIGH * (int)((knum_c - 1) / KOMA_STACK);
            lpMdlMng->Pos[2] = pPos[2] - KOMA_WIDTH * (int)((knum_c - 1) % KOMA_STACK);
            lpMdlMng->Pos[3] = pPos[3];
            lpMdlMng++;
        }
    }


    knum = paMap_w->knum[0];
    pPos = paPosList[0];
    for (knum_c = 0; knum_c < knum; knum_c++)
    {

        lpMdlMng->Pos[0] = pPos[0];
        lpMdlMng->Pos[1] = pPos[1] - KOMA_HIGH * knum_c;
        lpMdlMng->Pos[2] = pPos[2];
        lpMdlMng->Pos[3] = pPos[3];
        lpMdlMng++;
    }













    lpMdlMng = &MdlMng[KOMA_MDLMNG_TOP];
    for (i = 1; i < MAP_NUM; i++)
    {

        knum = paMap_b->knum[i];
        pPos = paPosList[MAP_NUM - i];

        for (knum_c = 1; knum_c < knum + 1; knum_c++)
        {




            lpMdlMng->Pos[0] = pPos[0];
            lpMdlMng->Pos[1] = pPos[1] - KOMA_HIGH * (int)((knum_c - 1) / KOMA_STACK);
            lpMdlMng->Pos[2] = pPos[2] - KOMA_WIDTH * (int)((knum_c - 1) % KOMA_STACK);
            lpMdlMng->Pos[3] = pPos[3];
            lpMdlMng++;
        }
    }


    knum = paMap_b->knum[0];
    pPos = paPosList[0];
    for (knum_c = 0; knum_c < knum; knum_c++)
    {

        lpMdlMng->Pos[0] = pPos[0];
        lpMdlMng->Pos[1] = pPos[1] - KOMA_HIGH * knum_c;
        lpMdlMng->Pos[2] = pPos[2] - KOMA_WIDTH;
        lpMdlMng->Pos[3] = pPos[3];
        lpMdlMng++;
    }












}














int sghKoma_MapIDtoKomaID(unsigned char mapID_, unsigned char playerID_)
{
    SGHMAP *pMap = sghMap_GetMainTblMap();
    SGHKNUM *paKnum = &pMap->knumlist.map[playerID_];
    unsigned char koma_cnt = 0;
    int i;
    int tgtKomaID;


    if (mapID_ == 0)
    {
        if (playerID_ == 0)
            return 29;
        else return 14; }


    for (i = 1; i < mapID_ + 1; i++)
    {
        koma_cnt += paKnum->knum[i];
    }

    tgtKomaID = koma_cnt - 1;
    tgtKomaID += (playerID_ == 0) ? KOMA_PLAYER_NUM : 0;

    return tgtKomaID;
}


















static void __sghKoma_SetMoveAnimeStartPos(unsigned char komaID_, unsigned char mapID_,
                                           unsigned char playerID_)
{
    SGHMAP *pMap = sghMap_GetMainTblMap();
    sceVu0FVECTOR *paPosList = pMap->kposlist;
    float *pPos;
    unsigned int knum;
    int h;
    int d = 0;


    knum = pMap->knumlist.map[playerID_].knum[mapID_];









    if (mapID_ != 0)
    {

        h = (knum - 1) / KOMA_STACK;
        d = (knum - 1) % KOMA_STACK;

        pPos = paPosList[(playerID_ == 0) ? mapID_ : MAP_NUM - mapID_];
    }
    else
    {
        h = knum - 1;
        pPos = paPosList[0];
    }


    gKomaInfo[komaID_].s_pos[0] = pPos[0];
    gKomaInfo[komaID_].s_pos[1] = pPos[1] - KOMA_HIGH * h;
    gKomaInfo[komaID_].s_pos[2] = pPos[2] - KOMA_WIDTH * d;
    gKomaInfo[komaID_].s_pos[3] = pPos[3];



    gKomaInfo[komaID_].frm_cnt = 0;
}










static void __sghKoma_SetMoveAnimeTgtPos(unsigned char komaID_, unsigned char mapID_,
                                         unsigned char playerID_)
{
    SGHMAP *pMap = sghMap_GetMainTblMap();
    sceVu0FVECTOR *paPosList = pMap->kposlist;
    float *pPos;
    SGHKNUM *paKnum = &pMap->knumlist.map[playerID_];




    unsigned int knum = paKnum->knum[mapID_]; int posID;
    int h = knum / KOMA_STACK;
    int d = knum % KOMA_STACK;
    if (playerID_ == 0) {
        posID = mapID_; }
    else
    {
        posID = MAP_NUM - mapID_; }
    pPos = paPosList[posID];


    gKomaInfo[komaID_].e_pos[0] = pPos[0];
    gKomaInfo[komaID_].e_pos[1] = pPos[1] - KOMA_HIGH * h;
    gKomaInfo[komaID_].e_pos[2] = pPos[2] - KOMA_WIDTH * d;
    gKomaInfo[komaID_].e_pos[3] = pPos[3];
}


















static void __sghKoma_AnimeSelect(struct _mdlmng *lpMdlMng) {}











static void __sghKoma_AnimeMove(struct _mdlmng *lpMdlMng)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    int mdlID = lpMdlMng - &MdlMng[KOMA_MDLMNG_TOP];
    int frm; /* derived name */
    float *p_bpos;
    float *p_epos;

    if (gKomaInfo[mdlID].frm_cnt == MOVE_FRAME)
    {

        SND_Play2D(5002, 127, 0);


        gKomaInfo[mdlID].animeID = 0;


        pGmInfo->modeID = 21;
        return;
    }






    p_bpos = gKomaInfo[mdlID].s_pos;
    p_epos = p_bpos + 4;
    frm = gKomaInfo[mdlID].frm_cnt;



    lpMdlMng->Pos[0] = p_bpos[0] + (p_epos[0] - p_bpos[0]) * 0.04f * frm;
    lpMdlMng->Pos[1] = p_bpos[1] + (p_epos[1] - p_bpos[1]) * 0.04f * frm;
    lpMdlMng->Pos[2] = p_bpos[2] + (p_epos[2] - p_bpos[2]) * 0.04f * frm;
    lpMdlMng->Pos[3] = p_epos[3];

    /* The piece jumps: up and down again in the 25 frames. */
    lpMdlMng->Pos[1] += (float)(0.002 * frm * (frm - MOVE_FRAME));


    gKomaInfo[mdlID].frm_cnt++;
}











void sghKoma_SetAnime(unsigned char animeID_, unsigned char mapID_, unsigned char playerID_)
{
    int mdlID;
    struct _mdlmng *lpMdlMng;
    SGHMAP *pMap = sghMap_GetMainTblMap();
    unsigned int knum;
    int h;


    mdlID = sghKoma_MapIDtoKomaID(mapID_, playerID_);
    lpMdlMng = &MdlMng[KOMA_MDLMNG_TOP + mdlID];


    knum = pMap->knumlist.map[playerID_].knum[mapID_];

    if (mapID_ != 0)
    {
        h = (knum - 1) / KOMA_STACK;
    }
    else
    {
        h = knum - 1;
    }



    lpMdlMng->Ang[0] = 0.0f;
    lpMdlMng->Ang[1] = 0.0f;
    lpMdlMng->Ang[2] = 0.0f;
    lpMdlMng->Pos[1] = -0.015f - h * KOMA_HIGH;


    ChangeAnimParam(lpMdlMng, animeID_, 0.0f);
}
