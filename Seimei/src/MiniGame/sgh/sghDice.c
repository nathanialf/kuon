#include "sghDice.h"
#include "../../MathUtil.h"
#include "../../Model.h"
#include "sce/libvu0.h"
#include "sce/stdlib.h"
#include "sgh.h"
#include "sghMap.h"

#define DICE_NUM 2          /* derived name */
#define DICE_BOUND_NUM 3    /* derived name */
#define SPOTS_NONE 255      /* derived name */
#define DICE_MDLMNG_TOP 211 /* derived name: the first MdlMng of the dice */

typedef struct {
    sceVu0FVECTOR s_pos;                 /* 0 */
    sceVu0FVECTOR e_pos[DICE_BOUND_NUM]; /* 16 */
    sceVu0FVECTOR w;                     /* 64 */
    int frm_cnt;                         /* 80 */
    unsigned char bound_cnt;             /* 84 */
    unsigned char animeID;               /* 85 */
    unsigned char spots;                 /* 86 */
} SGHDICEMNG;                            /* derived name */

const sceVu0FVECTOR DICE_ANIME_INIT_POS[DICE_NUM] = {
    {0.7f, -0.4f, 0.04f, 1.0f},
    {0.75f, -0.4f, -0.06f, 1.0f},
};
const sceVu0FVECTOR DICE_ANIME_INIT_SCALE = {1.2f, 1.2f, 1.2f, 1.0f};

static void __sghDice_AnimeRot(struct _mdlmng *lpMdlMng);
static void __sghDice_AnimeCast(struct _mdlmng *lpMdlMng);

static SGHDICEMNG gDice[DICE_NUM] = {0};

static void (*gSGH_DiceAnimeFnc[3])(struct _mdlmng *) = {
    0,
    __sghDice_AnimeRot,
    __sghDice_AnimeCast,
};














































































void sghDice_Init(void)
{
    gDice[0].spots = SPOTS_NONE;
    gDice[1].spots = SPOTS_NONE;
}











void sghDice_SetDiceSpots(unsigned char id_, unsigned char spots_)
{
    gDice[id_].spots = spots_;
}











SGHDICE sghDice_GetDiceSpotsList(void)
{
    SGHDICE dice = {0};

    dice.spots[0] = gDice[0].spots;
    dice.spots[1] = gDice[1].spots;

    return dice;
}












unsigned char sghDice_IsUsed(void)
{
    if ((gDice[0].spots == 0 || gDice[0].spots == SPOTS_NONE) &&
        (gDice[1].spots == 0 || gDice[1].spots == SPOTS_NONE))
    {
        return 1;
    }
    return 0;
}

unsigned char sghDice_EraseSpots(unsigned char spots_)
{
    unsigned int i;











    for (i = 0; i < DICE_NUM; i++)
    {

        if (gDice[i].spots == spots_)
        {

            gDice[i].spots = SPOTS_NONE;


            MdlMng[DICE_MDLMNG_TOP + i].bErase = 1;
            return 1;

        }
    }

    return 0;
}

unsigned char sghDice_UseSpots(unsigned char spots_)
{
    unsigned int i;











    for (i = 0; i < DICE_NUM; i++)
    {
        if (gDice[i].spots == spots_)
        {
            MdlMng[DICE_MDLMNG_TOP + i].Alpha = 1.0f;
            return 1;
        }

    }

    return 0;
}











void sghDice_SetAnimeInit(unsigned char modeID_, unsigned char playerID_ /* derived name */)
{

    struct _mdlmng *lpMdlMng0 = &MdlMng[DICE_MDLMNG_TOP];
    struct _mdlmng *lpMdlMng1 = &MdlMng[DICE_MDLMNG_TOP + 1];
    int i;
    struct _mdlmng *lpMdlMng;



    for (i = 0; i < DICE_NUM; i++)
    {
        lpMdlMng = &MdlMng[DICE_MDLMNG_TOP + i];

        lpMdlMng->Ang[0] = 0.01745f * (rand() % 45 - 22);
        lpMdlMng->Ang[1] = 0.01745f * (rand() % 45 - 22);
        lpMdlMng->Ang[2] = 0.01745f * (rand() % 120 - 60);

        sceVu0CopyVector(lpMdlMng->Pos, (float *)DICE_ANIME_INIT_POS[i]);
        sceVu0CopyVector(gDice[i].s_pos, lpMdlMng->Pos);
        sceVu0CopyVector(lpMdlMng->Scl, (float *)DICE_ANIME_INIT_SCALE);
        lpMdlMng->Alpha = 1.0f;
    }


    switch (modeID_)
    {

    case 0:


        lpMdlMng0->bErase = 0;
        gDice[0].animeID = 1;
        break;





    case 1:
        lpMdlMng0->bErase = 0;
        lpMdlMng1->bErase = 0;
        gDice[0].animeID = 1;
        gDice[1].animeID = 1;



        break;
    }
}











void sghDice_AnimeExecute(struct _mdlmng *lpMdlMng)
{
    int id = lpMdlMng - &MdlMng[DICE_MDLMNG_TOP]; /* derived name */


    if (gSGH_DiceAnimeFnc[gDice[id].animeID] == 0)
    {
        return;
    }

    gSGH_DiceAnimeFnc[gDice[id].animeID](lpMdlMng);
}











void sghDice_CastStart(unsigned char modeID_, unsigned char playerID_ /* derived name */)
{
    sceVu0FVECTOR e_pos;
    float dx;
    int i;

    int dice_num = modeID_ == 0 ? 1 : 2;



    SND_Play2D(5003, 127, 0);


    for (i = 0; i < dice_num; i++)
    {
        SGHDICEMNG *pDice = &gDice[i]; /* derived name */



        sceVu0CopyVector(e_pos, (float *)DICE_ANIME_INIT_POS[i]);
        e_pos[0] = 0.1f + 0.001f * -(rand() % 500);
        e_pos[1] = -0.036000002f;


        sceVu0CopyVector(pDice->e_pos[0], e_pos);
        sceVu0CopyVector(pDice->e_pos[1], e_pos);
        sceVu0CopyVector(pDice->e_pos[2], e_pos);


        dx = e_pos[0] - pDice->s_pos[0];

        pDice->e_pos[0][0] = 0.667f * dx + pDice->s_pos[0];
        pDice->e_pos[1][0] = 0.917f * dx + pDice->s_pos[0];


        pDice->frm_cnt = 0;
        pDice->bound_cnt = 0;
        pDice->animeID = 2;

    }

}












void sghDice_SetMdlSpots(unsigned char komaID_, unsigned char spots_)
{
    struct _mdlmng *lpMdlMng = &MdlMng[DICE_MDLMNG_TOP + komaID_];

    switch (spots_)
    {
    case 6:
        lpMdlMng->Ang[0] = 3.1415927f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 5:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = -1.5707964f;
        break;
    case 4:
        lpMdlMng->Ang[0] = -1.5707964f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 3:
        lpMdlMng->Ang[0] = 1.5707964f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 2:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = 1.5707964f;
        break;
    case 1:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    }
}











static void __sghDice_AnimeRot(struct _mdlmng *lpMdlMng)
{
    lpMdlMng->Ang[0] = Math_GetAngle360(lpMdlMng->Ang[0]);
    lpMdlMng->Ang[1] = Math_GetAngle360(lpMdlMng->Ang[1]);
    lpMdlMng->Ang[2] = Math_GetAngle360(-0.40135f + lpMdlMng->Ang[2]);
}











static void __sghDice_AnimeCast(struct _mdlmng *lpMdlMng)
{
    SGHINFO *pGmInfo = sghGetGameInfo();
    int aSteptbl[DICE_BOUND_NUM] = {20, 24, 28};
    float aSlanttbl[DICE_BOUND_NUM] = {0.002f, 0.001f, 0.0002f};
    int aBoundSndtbl[DICE_BOUND_NUM] = {5004, 5011, 5012};
    float inv_step;
    float difx; /* derived name */
    float dify;
    unsigned char bound_cnt; /* derived name */



    SGHDICEMNG *pDice = &gDice[lpMdlMng - &MdlMng[DICE_MDLMNG_TOP]];


    if (pDice->frm_cnt == aSteptbl[pDice->bound_cnt])
    {

        sceVu0CopyVector(pDice->s_pos, pDice->e_pos[pDice->bound_cnt]);


        SND_Play2D(aBoundSndtbl[pDice->bound_cnt], 127, 0);

        pDice->bound_cnt++;
        pDice->frm_cnt = 0;


        if (pDice->bound_cnt >= DICE_BOUND_NUM)
        {
            pDice->animeID = 0;

            pDice[1].animeID = 0;

            switch (pGmInfo->modeID)
            {

            case 5:
                pGmInfo->modeID = 6;
                break;

            case 10:
                pGmInfo->modeID = 11;
                break;
            }

            return;
        }
    }




    bound_cnt = pDice->bound_cnt;
    lpMdlMng->Ang[0] = Math_GetAngle360(0.01f + lpMdlMng->Ang[0]);
    lpMdlMng->Ang[1] = Math_GetAngle360(0.01f + lpMdlMng->Ang[1]);
    lpMdlMng->Ang[2] =
        Math_GetAngle360(lpMdlMng->Ang[2] + -0.40135f * (0.55f * (DICE_BOUND_NUM - bound_cnt)));

    inv_step = 1.0f / aSteptbl[pDice->bound_cnt];
    difx = inv_step * (pDice->e_pos[pDice->bound_cnt][0] - pDice->s_pos[0]);
    dify = inv_step * (pDice->e_pos[pDice->bound_cnt][1] - pDice->s_pos[1]);

    lpMdlMng->Pos[0] = pDice->s_pos[0] + difx * pDice->frm_cnt;
    lpMdlMng->Pos[1] = pDice->s_pos[1] + dify * pDice->frm_cnt;


    lpMdlMng->Pos[1] += pDice->frm_cnt * aSlanttbl[pDice->bound_cnt] *
                        (pDice->frm_cnt - aSteptbl[pDice->bound_cnt]);
    pDice->frm_cnt++;

}
