#include "MGAnime.h"
#include "../Anim.h"
#include "../Main.h"
#include "../Model.h"
#include "MGInit.h"
#include "MGPad.h"
#include "MiniGame.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/stdlib.h"

#define PI 3.14159265f                         /* derived name */
#define DEG2RAD(deg) (0.01745f * (float)(deg)) /* derived name */
#define DICE_MDLMNG_TOP 211                    /* the first MdlMng of the dice (derived name) */
#define PIECE_MDLMNG_TOP 161                   /* the first MdlMng of the pieces (derived name) */
#define PIECE_ANIME_NUM 30                     /* derived name */
#define GOAL_PIECE_NUM 15                      /* derived name */

/* An angle brought into -PI..PI. */
#define NORM_ANGLE(ang) /* derived name */                                                         \
    ((PI + (ang) >= 0.0f) ? (ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))                  \
                          : PI * 2.0f + ((ang) - PI * 2.0f * (int)((PI + (ang)) / (PI * 2.0f))))

typedef struct {
    void (*AnimeFunc)(struct _mdlmng *lpMdlMng, unsigned int AniID);
} MGANIMEFUNC; /* derived name */

static void MGDieAnimReady(struct _mdlmng *lpMdlMng, unsigned int AniID);
static void MGDieAnimeMain(struct _mdlmng *lpMdlMng, unsigned int AniID);
static void MGDieSelectAnim(struct _mdlmng *lpMdlMng, unsigned int AniID);
static void MGReviseAngle(float *pAng);
static unsigned char MGGetDieNum(struct _mdlmng *lpMdlMng);
static void MGSetDieOneNum(unsigned char DieID);
static void MGPieceSelectAnime(struct _mdlmng *lpMdlMng, unsigned int PieceID);
static void MGPieceMoveAnime(struct _mdlmng *lpMdlMng, unsigned int AniID);
static void CheckWarSituation(void);
static void CatchUpModeFunc(unsigned char DieID);

/* By IndexAnim. */
static MGANIMEFUNC g_MGDieAnimFuncTbl[6] = {
    {0}, {MGDieAnimReady}, {MGDieAnimeMain}, {0}, {MGDieSelectAnim}, {0},
};
static MGANIMEFUNC g_MGPieceAnimFuncTbl[3] = {
    {0},
    {MGPieceSelectAnime},
    {MGPieceMoveAnime},
};

static MGDIEANIME g_dice_anime[2];
static MGPIECEANIME g_piece_anime[32];
static unsigned char g_catch_up_mode;






















MGDIEANIME *GetDieAnimeInfo(void)
{
    return g_dice_anime;
}







void SetDieAnimeInfoNum(unsigned char DieID, unsigned char SetNum)
{
    g_dice_anime[DieID].num = SetNum;
}








MGPIECEANIME *GetPieceAnimeInfo(void)
{
    return g_piece_anime;
}







void InitCatchUpMode(void)
{
    g_catch_up_mode = 0;
}








void MGDiceAnimeInit(unsigned int DieAniID, unsigned char DieState)
{
    MGDIEANIME *pAnimeInfo = &g_dice_anime[DieAniID];
    struct _mdlmng *lpMdlMng = &MdlMng[DICE_MDLMNG_TOP + DieAniID];

    pAnimeInfo->IndexAnim = DieState;

    switch (DieState)
    {
    case 1:

        pAnimeInfo->angle_speed = 1.25f;
        pAnimeInfo->move_speed = 0.015f;
        pAnimeInfo->frame_num = 0.7f + 0.05f * DieAniID;
        pAnimeInfo->height = -0.4f;
        pAnimeInfo->tilt = -1.0f;
        pAnimeInfo->offset = 0.6f + 0.005f * (rand() % 30 - 15);
        pAnimeInfo->count = 0;
        pAnimeInfo->num = 0;
        pAnimeInfo->local_ang[0] = DEG2RAD(1.0f + (rand() % 95) / 5.0f);
        pAnimeInfo->local_ang[1] = 0.0f;
        pAnimeInfo->local_ang[2] = DEG2RAD(20.0f + (rand() % 100) / 4.0f);

        lpMdlMng->bErase = 0;
        lpMdlMng->Pos[0] = 0.7f + 0.03f * DieAniID;
        lpMdlMng->Pos[1] = -0.4f;
        lpMdlMng->Pos[2] = 0.04f - 0.1f * DieAniID;

        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[1] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;

        lpMdlMng->Scl[0] = 1.2f;
        lpMdlMng->Scl[1] = 1.2f;
        lpMdlMng->Scl[2] = 1.2f;

        lpMdlMng->Alpha = 1.0f;
        break;

    case 2:
        if (pAnimeInfo->IndexAnim != 1)
        {

            pAnimeInfo->angle_speed = 2.5f;
            pAnimeInfo->move_speed = 0.015f;
            pAnimeInfo->frame_num = 0.7f + 0.05f * DieAniID;
            pAnimeInfo->height = -0.4f;
            pAnimeInfo->tilt = -1.0f;
            pAnimeInfo->offset = 0.6f + 0.005f * (rand() % 30 - 15);
            pAnimeInfo->count = 0;
            pAnimeInfo->num = 0;
            pAnimeInfo->local_ang[0] = DEG2RAD(1.0f + (rand() % 95) / 5.0f);
            pAnimeInfo->local_ang[1] = 0.0f;
            pAnimeInfo->local_ang[2] = DEG2RAD(20.0f + (rand() % 100) / 4.0f);

            lpMdlMng->bErase = 0;
            lpMdlMng->Pos[0] = 0.7f + 0.03f * DieAniID;
            lpMdlMng->Pos[1] = -0.4f;
            lpMdlMng->Pos[2] = 0.04f - 0.1f * DieAniID;

            lpMdlMng->Ang[0] = 0.0f;
            lpMdlMng->Ang[1] = 0.0f;
            lpMdlMng->Ang[2] = 0.0f;

            lpMdlMng->Scl[0] = 1.2f;
            lpMdlMng->Scl[1] = 1.2f;
            lpMdlMng->Scl[2] = 1.2f;

            lpMdlMng->Alpha = 1.0f;
        }


        CheckWarSituation();


        SND_Play2D(5003, 127, 0);
        break;
    }








    pAnimeInfo->IndexAnim = DieState;
}







void MGDieAnimMain(struct _mdlmng *lpMdlMng)
{
    MGDIEANIME *pAnimeInfo;

    if (lpMdlMng == &MdlMng[DICE_MDLMNG_TOP])
    {
        pAnimeInfo = &g_dice_anime[0];

        if (g_MGDieAnimFuncTbl[g_dice_anime[0].IndexAnim].AnimeFunc == 0)
        {
            return;
        }
        g_MGDieAnimFuncTbl[pAnimeInfo->IndexAnim].AnimeFunc(lpMdlMng, 0);
    }
    else if (lpMdlMng == &MdlMng[DICE_MDLMNG_TOP + 1])
    {
        pAnimeInfo = &g_dice_anime[1];

        if (g_MGDieAnimFuncTbl[pAnimeInfo->IndexAnim].AnimeFunc == 0)
        {
            return;
        }
        g_MGDieAnimFuncTbl[pAnimeInfo->IndexAnim].AnimeFunc(lpMdlMng, 1);
    }
    else
        return;
}







void MGDiceAnimeStart(unsigned char die_num, unsigned char DieState)
{
    unsigned char die_count;
    for (die_count = 0; die_count < die_num; die_count++)
    {
        MGDiceAnimeInit(die_count, DieState);
    }
}









static void MGDieAnimReady(struct _mdlmng *lpMdlMng, unsigned int AniID)
{
    MGDIEANIME *pAnimeInfo = &g_dice_anime[AniID];


    lpMdlMng->Ang[0] -= pAnimeInfo->local_ang[0] * pAnimeInfo->angle_speed;
    lpMdlMng->Ang[1] -= pAnimeInfo->local_ang[1] * pAnimeInfo->angle_speed;
    lpMdlMng->Ang[2] -= pAnimeInfo->local_ang[2] * pAnimeInfo->angle_speed;

    if (lpMdlMng->Ang[0] < 0.0f) lpMdlMng->Ang[0] += PI * 2.0f;
    if (lpMdlMng->Ang[1] < 0.0f) { lpMdlMng->Ang[1] += PI * 2.0f; }
    if (lpMdlMng->Ang[2] < 0.0f) { lpMdlMng->Ang[2] += PI * 2.0f; }

}







static void MGDieAnimeMain(struct _mdlmng *lpMdlMng, unsigned int AniID)
{



    MGDIEANIME *pAnimeInfo = &g_dice_anime[AniID];
    float Die_Ang_X;

    if (pAnimeInfo->height > -(0.01f + 0.05f * AniID))
    {
        lpMdlMng->Pos[1] = -0.036000002f;
        pAnimeInfo->IndexAnim = 3;
        pAnimeInfo->count = 0;

        Die_Ang_X = lpMdlMng->Ang[0];
        MGReviseAngle(&lpMdlMng->Ang[2]);
        MGReviseAngle(&lpMdlMng->Ang[0]);

        pAnimeInfo->num = MGGetDieNum(lpMdlMng);
        lpMdlMng->Ang[1] = Die_Ang_X;


        CatchUpModeFunc(AniID);


        if (g_dice_anime[0].IndexAnim != 2 && g_dice_anime[1].IndexAnim != 2)
        {

            unsigned char *pDieNum = GetDiceNum();


            if (GameSt.sceneNo == 10)
            {
                pDieNum[0] = g_dice_anime[0].num;
                GameSt.sceneNo = 11;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 13)
            {
                pDieNum[1] = g_dice_anime[0].num;
                GameSt.sceneNo = 14;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 17)
            {
                unsigned char *pPiecePos;
                MGPIECETBL *pTable;
                unsigned int PieceNum;
                unsigned int PieceID; /* derived name */



                lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
                lpMdlMng[0].Alpha = 0.3f;
                lpMdlMng[1].Alpha = 0.3f;

                pDieNum[0] = g_dice_anime[0].num;
                pDieNum[1] = g_dice_anime[1].num;
                pPiecePos = GetChoisePiecePos();
                pTable = GetPieceTable();

                SetChoisePiecePosSearch(1);

                PieceNum = pTable[*pPiecePos].PieceNum - 1;
                PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                g_piece_anime[PieceID].IndexAnim = 1;
                g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];

                GameSt.sceneNo = 18;
                MGInitControl();

            }

            else if (GameSt.sceneNo == 22)
            {

                lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
                lpMdlMng[0].Alpha = 0.3f;
                lpMdlMng[1].Alpha = 0.3f;

                pDieNum[0] = g_dice_anime[0].num;
                pDieNum[1] = g_dice_anime[1].num;

                GameSt.sceneNo = 23;
                MGInitControl();

            }

            else if (GameSt.sceneNo == 36)
            {
                unsigned char *pPiecePos;
                MGPIECETBL *pTable;
                unsigned int PieceNum;
                unsigned int PieceID; /* derived name */



                lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
                lpMdlMng[0].Alpha = 0.3f;
                lpMdlMng[1].Alpha = 0.3f;

                pDieNum[0] = g_dice_anime[0].num;
                pDieNum[1] = g_dice_anime[1].num;
                GameSt.sceneNo = 37;
                MGInitControl();
                pPiecePos = GetChoisePiecePos();
                pTable = GetPieceTable();

                SetChoisePiecePosSearch(1);

                PieceNum = pTable[*pPiecePos].PieceNum - 1;
                PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                g_piece_anime[PieceID].IndexAnim = 1;
                g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];

                GameSt.sceneNo = 37;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 48)
            {
                pDieNum[0] = g_dice_anime[0].num;
                GameSt.sceneNo = 49;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 51)
            {
                pDieNum[1] = g_dice_anime[0].num;
                GameSt.sceneNo = 52;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 55)
            {
                unsigned char *pPiecePos;
                MGPIECETBL *pTable;
                unsigned int PieceNum;
                unsigned int PieceID; /* derived name */



                lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
                lpMdlMng[0].Alpha = 0.3f;
                lpMdlMng[1].Alpha = 0.3f;

                pDieNum[0] = g_dice_anime[0].num;
                pDieNum[1] = g_dice_anime[1].num;
                GameSt.sceneNo = 56;
                MGInitControl();
                pPiecePos = GetChoisePiecePos();
                pTable = GetPieceTable();

                SetChoisePiecePosSearch(1);

                PieceNum = pTable[*pPiecePos].PieceNum - 1;
                PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                g_piece_anime[PieceID].IndexAnim = 1;
                g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];

                GameSt.sceneNo = 56;
                MGInitControl();
            }

            else if (GameSt.sceneNo == 60)
            {
                unsigned char *pPiecePos;
                MGPIECETBL *pTable;
                unsigned int PieceNum;
                unsigned int PieceID; /* derived name */



                lpMdlMng = &MdlMng[DICE_MDLMNG_TOP];
                lpMdlMng[0].Alpha = 0.3f;
                lpMdlMng[1].Alpha = 0.3f;

                pDieNum[0] = g_dice_anime[0].num;
                pDieNum[1] = g_dice_anime[1].num;
                GameSt.sceneNo = 61;
                MGInitControl();
                pPiecePos = GetChoisePiecePos();
                pTable = GetPieceTable();

                SetChoisePiecePosSearch(0);

                PieceNum = pTable[*pPiecePos].PieceNum - 1;
                PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                g_piece_anime[PieceID].IndexAnim = 1;
                g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];

                GameSt.sceneNo = 61;
                MGInitControl();
            }
        }

        return;
    }


    if (lpMdlMng->Pos[1] >= -0.036000002f)
    {
        if (pAnimeInfo->count == 0)
        {

            SND_Play2D(5004, 127, 0);
        }
        else if (pAnimeInfo->count == 1)
        {

            SND_Play2D(5011, 127, 0);
        }
        else if (pAnimeInfo->count == 2)
        {

            SND_Play2D(5012, 127, 0);
        }


        pAnimeInfo->count++;
        lpMdlMng->Pos[1] = -0.036000002f;
        pAnimeInfo->height *= 1.0f - 0.25f * pAnimeInfo->count;
        pAnimeInfo->offset = lpMdlMng->Pos[0] - (1.0f - 0.25f * pAnimeInfo->count) * (pAnimeInfo->offset - lpMdlMng->Pos[0]);
        pAnimeInfo->angle_speed *= 0.4f;
    }


    pAnimeInfo->frame_num -= pAnimeInfo->move_speed;
    lpMdlMng->Pos[0] = pAnimeInfo->frame_num;
    lpMdlMng->Pos[1] = pAnimeInfo->height + 7.0f * (pAnimeInfo->frame_num - pAnimeInfo->offset) *
                                                (pAnimeInfo->frame_num - pAnimeInfo->offset);

    lpMdlMng->Ang[0] -= pAnimeInfo->local_ang[0] * pAnimeInfo->angle_speed;
    lpMdlMng->Ang[1] -= pAnimeInfo->local_ang[1] * pAnimeInfo->angle_speed;
    lpMdlMng->Ang[2] -= pAnimeInfo->local_ang[2] * pAnimeInfo->angle_speed;

    if (lpMdlMng->Ang[0] < 0.0f) { lpMdlMng->Ang[0] += PI * 2.0f; }
    if (lpMdlMng->Ang[1] < 0.0f) { lpMdlMng->Ang[1] += PI * 2.0f; }
    if (lpMdlMng->Ang[2] < 0.0f) { lpMdlMng->Ang[2] += PI * 2.0f; }

}









static void MGDieSelectAnim(struct _mdlmng *lpMdlMng, unsigned int AniID)
{
    MGDIEANIME *pAnimeInfo = &g_dice_anime[AniID];

    if (pAnimeInfo->count <= 10)
    {
        lpMdlMng->Scl[0] = 1.0f + 0.03f * pAnimeInfo->count;
        lpMdlMng->Scl[1] = 1.0f + 0.03f * pAnimeInfo->count;
        lpMdlMng->Scl[2] = 1.0f + 0.03f * pAnimeInfo->count;
    }
    else
    {
        lpMdlMng->Scl[0] = 1.3f - 0.006f * (pAnimeInfo->count - 10);
        lpMdlMng->Scl[1] = 1.3f - 0.006f * (pAnimeInfo->count - 10);
        lpMdlMng->Scl[2] = 1.3f - 0.006f * (pAnimeInfo->count - 10);
    }

    pAnimeInfo->count++;

    if (pAnimeInfo->count == 60) pAnimeInfo->count = 0;
}








static void MGReviseAngle(float *pAng)
{
    while (*pAng >= PI * 2.0f)
    {
        *pAng -= PI * 2.0f;
    }
    if (*pAng < PI / 2.0f - PI / 4.0f || *pAng >= PI * 3.0f / 2.0f + PI / 4.0f)
        *pAng = PI * 2.0f;
    else if (*pAng >= PI / 2.0f - PI / 4.0f && *pAng < PI / 2.0f + PI / 4.0f)
        *pAng = PI / 2.0f;
    else if (*pAng >= PI / 2.0f + PI / 4.0f && *pAng < PI + PI / 4.0f)
        *pAng = PI;
    else if (*pAng >= PI + PI / 4.0f && *pAng < PI * 3.0f / 2.0f + PI / 4.0f)
        *pAng = PI * 3.0f / 2.0f;
}







static unsigned char MGGetDieNum(struct _mdlmng *lpMdlMng)
{
    unsigned char Num;
    sceVu0FMATRIX IMat = {
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 1.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 1.0f},
    };
    sceVu0FMATRIX BlendLocalMat;
    sceVu0CopyMatrix(BlendLocalMat, IMat);
    sceVu0RotMatrixX(BlendLocalMat, BlendLocalMat, NORM_ANGLE(lpMdlMng->Ang[0]));
    sceVu0RotMatrixZ(BlendLocalMat, BlendLocalMat, NORM_ANGLE(lpMdlMng->Ang[2]));
    sceVu0RotMatrixY(BlendLocalMat, BlendLocalMat, NORM_ANGLE(lpMdlMng->Ang[1]));


    if (BlendLocalMat[2][1] == 1.0f)
    {
        Num = 4;
    }
    else if (BlendLocalMat[2][1] == -1.0f)
    {
        Num = 3;
    }
    else if (BlendLocalMat[0][1] == 1.0f)
    {
        Num = 2;
    }
    else if (BlendLocalMat[0][1] == -1.0f)
    {
        Num = 5;
    }
    else if (BlendLocalMat[1][1] == 1.0f)
    {
        Num = 1;
    }
    else if (BlendLocalMat[1][1] == -1.0f)
    {
        Num = 6;
    }

    return Num;
}






















































static void MGSetDieOneNum(unsigned char DieID)
{
    struct _mdlmng *lpMdlMng = &MdlMng[DICE_MDLMNG_TOP + DieID];
    unsigned char *pDieNum = GetDiceNum();
    g_dice_anime[DieID].num = pDieNum[DieID];

    switch (pDieNum[DieID])
    {
    case 6:
        lpMdlMng->Ang[0] = PI;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 5:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = -PI / 2.0f;
        break;
    case 4:
        lpMdlMng->Ang[0] = -PI / 2.0f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 3:
        lpMdlMng->Ang[0] = PI / 2.0f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    case 2:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = PI / 2.0f;
        break;
    case 1:
        lpMdlMng->Ang[0] = 0.0f;
        lpMdlMng->Ang[2] = 0.0f;
        break;
    }
}







void MGPieceAnimeMain(struct _mdlmng *lpMdlMng)
{
    unsigned int AniID = 0;


    do
    {
        if (lpMdlMng == &MdlMng[PIECE_MDLMNG_TOP + AniID])

        {
            /* The test reads the dice's table, the call the pieces'. */
            if (g_MGDieAnimFuncTbl[g_piece_anime[AniID].IndexAnim].AnimeFunc == 0)
            {
                return; }
            g_MGPieceAnimFuncTbl[g_piece_anime[AniID].IndexAnim].AnimeFunc(lpMdlMng, AniID);
        }

        AniID++;
    } while (AniID < PIECE_ANIME_NUM);
}










void MGPieceSelectAnimeInit(unsigned int PieceID)
{
    MGPIECEANIME *pPieceAnime = &g_piece_anime[PieceID];
    struct _mdlmng *pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + PieceID]; /* derived name */

    pPieceAnime->IndexAnim = 1;
    pPieceAnime->height = pMdlMngPiece->Pos[1];
}










void MGPieceSelectAnimeExit(unsigned int PieceID)
{
    MGPIECEANIME *pPieceAnime = &g_piece_anime[PieceID];
    struct _mdlmng *pMdlMngPiece = &MdlMng[PIECE_MDLMNG_TOP + PieceID];

    pPieceAnime->IndexAnim = 0;
    pMdlMngPiece->Pos[1] = pPieceAnime->height;
    pMdlMngPiece->Ang[0] = 0.0f;
    pMdlMngPiece->Ang[1] = 0.0f;
    pMdlMngPiece->Ang[2] = 0.0f;
    pPieceAnime->freq_ang = 180.0f;
    ChangeAnimParam(pMdlMngPiece, 0, 0.0f);
}








static void MGPieceSelectAnime(struct _mdlmng *lpMdlMng, unsigned int PieceID)
{


    MGPIECEANIME *pAnimeInfo = &g_piece_anime[PieceID];

    pAnimeInfo->freq_ang += 6.0f;
    if (pAnimeInfo->freq_ang >= 180.0f)
    {
        pAnimeInfo->freq_ang = -180.0f;
        pAnimeInfo->amp_rate = 0.02f * (rand() % 2 + 1);
    }

    lpMdlMng->Pos[1] = pAnimeInfo->height + pAnimeInfo->amp_rate * -cosf(DEG2RAD(pAnimeInfo->freq_ang)) - pAnimeInfo->amp_rate - 0.02f;
}







void MGPieceMoveAnimeFirstInit(unsigned char DieID, unsigned int PieceID)
{
    MGPIECEANIME *pAnimeInfo = &g_piece_anime[PieceID];
    MGDIEANIME *pDieAnime = &g_dice_anime[DieID]; /* derived name */

    pAnimeInfo->IndexAnim = 0;
    pAnimeInfo->num = pDieAnime->num;
    pAnimeInfo->direction = 1;
}







void MGPieceMoveAnimeInit(unsigned int AniID)
{
    MGPIECEANIME *pAnimeInfo = &g_piece_anime[AniID];
    struct _mdlmng *lpMdlMng = &MdlMng[PIECE_MDLMNG_TOP + AniID];
    unsigned char *pChoisePiecePos;
    MGPIECETBL *pTable;
    unsigned int PieceNum;




    SND_Play2D(5002, 127, 100);

    pAnimeInfo->IndexAnim = 2;
    pAnimeInfo->start_pos[0] = lpMdlMng->Pos[0];
    pAnimeInfo->start_pos[1] = lpMdlMng->Pos[1];
    pAnimeInfo->start_pos[2] = lpMdlMng->Pos[2];

    pChoisePiecePos = GetChoisePiecePos();
    pTable = GetPieceTable();


    pTable[*pChoisePiecePos].PieceNum--;

    if (*pChoisePiecePos == 11 || *pChoisePiecePos == 23)
    {
        pAnimeInfo->direction = -1;
    }

    SetPieceAnimeMovePos(AniID);

    pTable[*pChoisePiecePos].PieceNum++;
    PieceNum = pTable[*pChoisePiecePos].PieceNum - 1;
    pTable[*pChoisePiecePos].PieceID[PieceNum] = AniID;

    pAnimeInfo->end_pos[0] = pTable[*pChoisePiecePos].PiecePos[PieceNum][0];
    pAnimeInfo->end_pos[1] = pTable[*pChoisePiecePos].PiecePos[PieceNum][1];
    pAnimeInfo->end_pos[2] = pTable[*pChoisePiecePos].PiecePos[PieceNum][2];

    pAnimeInfo->key_count = 20;
    pAnimeInfo->move_speed = (pAnimeInfo->end_pos[0] - pAnimeInfo->start_pos[0]) / pAnimeInfo->key_count;
    pAnimeInfo->frame_num = lpMdlMng->Pos[0];
    pAnimeInfo->tilt = (pAnimeInfo->end_pos[1] - pAnimeInfo->start_pos[1]) / (pAnimeInfo->end_pos[0] - pAnimeInfo->start_pos[0]);
    pAnimeInfo->tilt_z = (pAnimeInfo->end_pos[2] - pAnimeInfo->start_pos[2]) / (pAnimeInfo->end_pos[0] - pAnimeInfo->start_pos[0]);
}







static void MGPieceMoveAnime(struct _mdlmng *lpMdlMng, unsigned int AniID)
{
    MGPIECEANIME *pAnimeInfo = &g_piece_anime[AniID];

    lpMdlMng->Pos[0] = pAnimeInfo->frame_num;
    lpMdlMng->Pos[1] = pAnimeInfo->start_pos[1] + (50.0f * (pAnimeInfo->frame_num - pAnimeInfo->start_pos[0]) * (pAnimeInfo->frame_num - pAnimeInfo->end_pos[0]) +
                                                   pAnimeInfo->tilt * (pAnimeInfo->frame_num - pAnimeInfo->start_pos[0]));
    lpMdlMng->Pos[2] = pAnimeInfo->start_pos[2] +
                       pAnimeInfo->tilt_z * (pAnimeInfo->frame_num - pAnimeInfo->start_pos[0]);
    pAnimeInfo->frame_num += pAnimeInfo->move_speed;

    if (pAnimeInfo->key_count > 0)
    {
        pAnimeInfo->key_count--;
    }
    else
    {
        unsigned char *pChoisePiecePos;
        MGPIECETBL *pTable;
        unsigned int PieceNum;

        pChoisePiecePos = GetChoisePiecePos();
        pTable = GetPieceTable();
        PieceNum = pTable[*pChoisePiecePos].PieceNum - 1;
        pTable[*pChoisePiecePos].PieceID[PieceNum] = AniID;

        lpMdlMng->Pos[0] = pTable[*pChoisePiecePos].PiecePos[PieceNum][0];
        lpMdlMng->Pos[1] = pTable[*pChoisePiecePos].PiecePos[PieceNum][1];
        lpMdlMng->Pos[2] = pTable[*pChoisePiecePos].PiecePos[PieceNum][2];

        if (pAnimeInfo->num > 1)
        {
            pAnimeInfo->num--;
            MGPieceMoveAnimeInit(AniID);
        }
        else
        {
            unsigned char *pChoiseDie = GetChoiseDiePos();
            unsigned char *pChoisePiece = GetChoisePiecePos();
            struct _mdlmng *pMdlMngDie = &MdlMng[DICE_MDLMNG_TOP + *pChoiseDie];
            MGPIECETBL *pTable = GetPieceTable();
            struct _mdlmng *pMdlMngPieceMove0 = &MdlMng[191];
            struct _mdlmng *pMdlMngPieceMove1 = &MdlMng[192];


            if (*pChoisePiece == 11 || *pChoisePiece == 23)
            {

                SND_Play2D(5010, 127, 0);
            }

            else
            {
                SND_Play2D(5000, 127, 0);
            }


            if (pTable[11].PieceNum == GOAL_PIECE_NUM || pTable[23].PieceNum == GOAL_PIECE_NUM)
            {

                if (GameSt.sceneNo == 20 || GameSt.sceneNo == 25)
                {
                    if (pTable[11].PieceNum == GOAL_PIECE_NUM)
                    {

                        SND_Play2D(5007, 127, 0);


                        SetWinNumAdd(1);


                        SetWinFlag(1);
                    }

                    else
                    {
                        SND_Play2D(5006, 127, 0);


                        SetWinNumAdd(0);


                        SetWinFlag(0);
                    }

                    GameSt.sceneNo = 26;
                    MGInitControl();
                }

                else if (GameSt.sceneNo == 58 || GameSt.sceneNo == 63)
                {


                    SND_Play2D(5006, 127, 0);

                    if (pTable[11].PieceNum == GOAL_PIECE_NUM)
                    {

                        SetWinNumAdd(1);


                        SetWinFlag(1);
                    }

                    else
                    {
                        SetWinNumAdd(0);


                        SetWinFlag(0);
                    }

                    GameSt.sceneNo = 64;
                    MGInitControl();
                }
            }


            g_dice_anime[*pChoiseDie].IndexAnim = 0;
            pMdlMngDie->Alpha = 1.0f;
            pMdlMngDie->bErase = 1;


            pMdlMngPieceMove0->bErase = 1;
            pMdlMngPieceMove1->bErase = 1;


            pAnimeInfo->IndexAnim = 0;
            if (GameSt.sceneNo == 20)
            {
                if (g_dice_anime[0].num == 0 && g_dice_anime[1].num == 0)
                {
                    GameSt.sceneNo = 21;
                    MGInitControl();
                }
                else
                {
                    unsigned char *pDieNum;
                    unsigned char *pPiecePos;
                    MGPIECETBL *pTable;
                    unsigned int PieceNum;
                    unsigned int PieceID; /* derived name */


                    pDieNum = GetDiceNum();
                    pDieNum[0] = g_dice_anime[0].num;
                    pDieNum[1] = g_dice_anime[1].num;
                    pPiecePos = GetChoisePiecePos();
                    pTable = GetPieceTable();

                    SetChoisePiecePosSearch(1);

                    PieceNum = pTable[*pPiecePos].PieceNum - 1;
                    PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                    g_piece_anime[PieceID].IndexAnim = 1;
                    g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];
                    GameSt.sceneNo = 18;
                    MGInitControl();
                }
            }
            if (GameSt.sceneNo == 25)
            {
                if (g_dice_anime[0].num == 0 && g_dice_anime[1].num == 0)
                {
                    GameSt.sceneNo = 16;
                    MGInitControl();
                }
                else
                {
                    GameSt.sceneNo = 23;
                    MGInitControl();
                }
            }
            if (GameSt.sceneNo == 39)
            {
                GameSt.sceneNo = 40;
                MGInitControl();
            }

            if (GameSt.sceneNo == 58)
            {
                if (g_dice_anime[0].num == 0 && g_dice_anime[1].num == 0)
                {
                    GameSt.sceneNo = 59;
                    MGInitControl();
                }
                else
                {
                    unsigned char *pDieNum;
                    unsigned char *pPiecePos;
                    MGPIECETBL *pTable;
                    unsigned int PieceNum;
                    unsigned int PieceID; /* derived name */


                    pDieNum = GetDiceNum();
                    pDieNum[0] = g_dice_anime[0].num;
                    pDieNum[1] = g_dice_anime[1].num;
                    pPiecePos = GetChoisePiecePos();
                    pTable = GetPieceTable();

                    SetChoisePiecePosSearch(1);

                    PieceNum = pTable[*pPiecePos].PieceNum - 1;
                    PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                    g_piece_anime[PieceID].IndexAnim = 1;
                    g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];
                    GameSt.sceneNo = 56;
                    MGInitControl();
                }
            }

            if (GameSt.sceneNo == 63)
            {
                if (g_dice_anime[0].num == 0 && g_dice_anime[1].num == 0)
                {
                    GameSt.sceneNo = 54;
                    MGInitControl();
                }
                else
                {
                    unsigned char *pDieNum;
                    unsigned char *pPiecePos;
                    MGPIECETBL *pTable;
                    unsigned int PieceNum;
                    unsigned int PieceID; /* derived name */


                    pDieNum = GetDiceNum();
                    pDieNum[0] = g_dice_anime[0].num;
                    pDieNum[1] = g_dice_anime[1].num;
                    pPiecePos = GetChoisePiecePos();
                    pTable = GetPieceTable();

                    SetChoisePiecePosSearch(0);

                    PieceNum = pTable[*pPiecePos].PieceNum - 1;
                    PieceID = pTable[*pPiecePos].PieceID[PieceNum];


                    g_piece_anime[PieceID].IndexAnim = 1;
                    g_piece_anime[PieceID].height = pTable[*pPiecePos].PiecePos[PieceNum][1];
                    GameSt.sceneNo = 61;
                    MGInitControl();
                }
            }
        }

    }
}







static void CheckWarSituation(void)
{
    MGPIECETBL *pTable = GetPieceTable();
    if (pTable[11].PieceNum >= pTable[23].PieceNum + 5 && g_catch_up_mode == 0)
    {

        g_catch_up_mode = 1;
    }
    else if (pTable[23].PieceNum >= pTable[11].PieceNum + 5 && g_catch_up_mode == 0)
    {

        g_catch_up_mode = 2;
    }
    else if (pTable[23].PieceNum >= pTable[11].PieceNum && g_catch_up_mode == 1)
    {

        g_catch_up_mode = 0;
    }
    else if (pTable[11].PieceNum >= pTable[23].PieceNum && g_catch_up_mode == 2)
    {

        g_catch_up_mode = 0;
    }
}







static void CatchUpModeFunc(unsigned char DieID)
{
    int ModeRnd;
    unsigned char PiecePos;
    MGPIECETBL *pTable = GetPieceTable();
    unsigned char *pDieNum = GetDiceNum();

    if (g_catch_up_mode == 0) return;
    if (g_catch_up_mode == 1)
    {
        if (GameSt.sceneNo == 22 || GameSt.sceneNo == 60) {
            return; }
    }
    else if (g_catch_up_mode == 2)
    {
        if (GameSt.sceneNo == 17 || GameSt.sceneNo == 55) {
            return;
        }
    }
    ModeRnd = rand() % 10;

    if (ModeRnd < 4)
    {
        switch (g_catch_up_mode)
        {
        case 1:
            PiecePos = 17;
            while (pTable[PiecePos].PieceNum < DieID)
            {
                PiecePos++;
                if (PiecePos >= 23)
                {



                    return;
                }
            }
            g_dice_anime[DieID].num = 23 - PiecePos;
            pDieNum[DieID] = g_dice_anime[DieID].num;
            MGSetDieOneNum(DieID);
            break;

        case 2:
            PiecePos = 5;
            while (pTable[PiecePos].PieceNum == 0)
            {
                PiecePos++;
                if (PiecePos >= 11)
                {



                    return;
                }
            }
            g_dice_anime[DieID].num = 11 - PiecePos;
            pDieNum[DieID] = g_dice_anime[DieID].num;
            MGSetDieOneNum(DieID);


            break;
        }
    }
}
