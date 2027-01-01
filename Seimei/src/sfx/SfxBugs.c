#include "SfxBugs.h"
#include "MathUtil.h"
#include "Model.h"
#include "SfxCommon.h"
#include "SfxDraw.h"
#include "SfxFileIO.h"
#include "StaticList.h"
#include "Tex.h"
#include "sce/libvu0.h"
#include "sce/stdio.h"
#include "sce/string.h"

#define SFXBUGS_NONE 0xFFFF              /* derived name */
#define SFX_PI 3.1415927f                /* derived name */
#define MRX_POS(mrx) ((float *)(mrx)[3]) /* derived name */

struct MNG_OBJ_ST_ {
    sceVu0FMATRIX mrx;       /* 0 */
    float time;              /* 64 */
    float scale;             /* 68 */
    float speed;             /* 72 */
    float rnd_range;         /* 76 */
    unsigned int rgba;       /* 80 */
    float life;              /* 84 */
    TEX_MNG *pTex;           /* 88 */
    float wall_r;            /* 92 */
    float wall_l;            /* 96 */
    unsigned char bWallR;    /* 100 */
    unsigned char bWallL;    /* 101 */
    void *pBugLinkList;      /* 104 */
    int dmy[3];              /* 108 */
    char buglink_buff[3072]; /* 120 */
};

struct BUG_OBJ_ST_ {
    float pos_x;           /* 0 */
    float pos_y;           /* 4 */
    float pos_z;           /* 8 */
    unsigned int move_ptn; /* 12 */
    float life_curr;       /* 16 */
    float life_max;        /* 20 */
};

static void _InitMng(struct MNG_OBJ_ST_ *pMng_, struct SFXBUGS_CREATEPRM_ST_ *pParam_);

static char s_data_buff_mng[10240];
static char s_data_buff_bug[20480];

static void *s_pMngObjList = 0;
static void *s_pBugObjList = 0;

static float PtnToAngle(unsigned int ptn);
static void _DeleteMng(unsigned short hMng);
static float Rand01(void);
static float RandScale(float range);
static void MakeMatrixFromPYRPos(sceVu0FMATRIX mrx, float *pyr, float *pos);






































int SfxBugs_Initialize(void)
{



    s_pMngObjList = SList_Init(s_data_buff_mng, sizeof(s_data_buff_mng), sizeof(struct MNG_OBJ_ST_));
    if (!s_pMngObjList) { return 0; }


    s_pBugObjList = SList_Init(s_data_buff_bug, sizeof(s_data_buff_bug), sizeof(struct BUG_OBJ_ST_));
    return s_pBugObjList != 0;



}










int SfxBugs_Action(unsigned short hMng_, float dt_)
{
    struct MNG_OBJ_ST_ *pMng = SList_GetElemPtr(s_pMngObjList, hMng_);
    unsigned short hLink = SList_GetFrontElem(pMng->pBugLinkList);
    int shift = (int)(10.0f * pMng->time) % 32; unsigned short *phBug; struct BUG_OBJ_ST_ *pBug; unsigned short hNextLink; float spd; float move; float ang;
    float rnd;     /* derived name */
    float vDir[4]; /* derived name */
    pMng->time += dt_;


    while (hLink != SFXBUGS_NONE)
    {
        phBug = SList_GetElemPtr(pMng->pBugLinkList, hLink);
        pBug = SList_GetElemPtr(s_pBugObjList, *phBug);
        hNextLink = SList_GetNextElem(pMng->pBugLinkList, hLink);



        spd = pMng->speed + ((pBug->move_ptn & 0xFF) / 255.0f - 0.5f) * pMng->rnd_range;






        spd *= 0.25f * ((pBug->move_ptn >> shift) & 3);
        move = spd * dt_;




        rnd = PtnToAngle(pBug->move_ptn);
        ang =
            Math_VectorToAngle(pBug->pos_x - MdlMng[160].Pos[0], pBug->pos_z - MdlMng[160].Pos[2]);
        vDir[0] = SfxCalc_Sin(rnd + ang);

        vDir[2] = SfxCalc_Cos(rnd + ang);




        pBug->pos_x += vDir[0] * move;
        pBug->pos_z += vDir[2] * move;


        pBug->life_curr -= dt_;
        if (pBug->life_curr < 0.0f)
        {

            SList_Delete(s_pBugObjList, *phBug);
            SList_Delete(pMng->pBugLinkList, hLink);
        }


        hLink = hNextLink;
    }

    return 1;
}







int SfxBugs_ActionAll(float dt_)
{
    unsigned short hMng = SList_GetFrontElem(s_pMngObjList); unsigned short hNextMng; struct MNG_OBJ_ST_ *pMng;
    while (hMng != SFXBUGS_NONE)
    {
        hNextMng = SList_GetNextElem(s_pMngObjList, hMng);


        SfxBugs_Action(hMng, dt_);



        pMng = SList_GetElemPtr(s_pMngObjList, hMng);
        if (SList_GetExistElemNum(pMng->pBugLinkList) == 0)
        {
            _DeleteMng(hMng);
        }


        hMng = hNextMng;
    }

    return 1;
}







int SfxBugs_Draw(unsigned short hMng_)
{
    struct MNG_OBJ_ST_ *pMng = SList_GetElemPtr(s_pMngObjList, hMng_);
    u_long128 sb = SfxDraw_GetRenderStateBlock(); sceVu0FMATRIX mInv; unsigned short hLink; int bUseWall;
    unsigned short *phBug;
    struct BUG_OBJ_ST_ *pBug;
    float ratio; /* derived name */
    if (pMng->pTex)
    {
        SfxDraw_SetTexture(pMng->pTex);
        SfxDraw_UseTexture(1);
    }
    else
    {
        SfxDraw_UseTexture(0);
    }
    SfxDraw_EnableZTest(1);
    SfxDraw_EnableFog(0);
    SfxDraw_SetBlendType(0);





    hLink = SList_GetFrontElem(pMng->pBugLinkList);
    bUseWall = 0.0f != pMng->wall_r || 0.0f != pMng->wall_l;


    if (bUseWall)
    {
        sceVu0InversMatrix(mInv, pMng->mrx);
    }

    while (hLink != SFXBUGS_NONE)
    {
        phBug = SList_GetElemPtr(pMng->pBugLinkList, hLink);
        pBug = SList_GetElemPtr(s_pBugObjList, *phBug);



        ratio = pBug->life_curr / pBug->life_max;
        SfxDraw_SetColor((pMng->rgba & 0xFFFFFF00) + (unsigned int)(ratio * (pMng->rgba & 0xFF)));



        if (!bUseWall)
        {
            SfxDraw_DrawSprite_Wld2((float[4]){pBug->pos_x, pBug->pos_y, pBug->pos_z, 1.0f},
                                    (float[2]){pMng->scale, pMng->scale}, 0.0f, 0, 0.0f);



        }
        else
        {
            sceVu0FVECTOR temp = {pBug->pos_x, pBug->pos_y, pBug->pos_z, 1.0f};
            sceVu0ApplyMatrix(temp, mInv, temp);
            /* A bug past the wall's edge climbs it. */ if (pMng->wall_r < temp[0])
            {
                temp[1] = (pMng->bWallR ? -1 : 1) * (temp[0] - pMng->wall_r);
                temp[0] = pMng->wall_r;
            }
            if (temp[0] < -pMng->wall_l)
            {
                temp[1] = (pMng->bWallL ? 1 : -1) * (temp[0] - pMng->wall_l);
                temp[0] = pMng->wall_l;
            }
            sceVu0ApplyMatrix(temp, pMng->mrx, temp);
            SfxDraw_DrawSprite_Wld2(temp, (float[2]){pMng->scale, pMng->scale}, 0.0f, 0, 0.0f);




        }

        hLink = SList_GetNextElem(pMng->pBugLinkList, hLink);
    }



    SfxDraw_SetRenderStateBlock(sb);


    return 1;
}

static float Rand01(void) /* derived name */
{
    return 1.0f / 65535.0f * (SfxCalc_RandU32() & 0xFFFF);
}

int SfxBugs_DrawAll(void)
{
    unsigned short hElem = SList_GetFrontElem(s_pMngObjList); unsigned short hNextElem;
    while (hElem != SFXBUGS_NONE)
    {
        hNextElem = SList_GetNextElem(s_pMngObjList, hElem);

        SfxBugs_Draw(hElem);

        hElem = hNextElem;
    }

    return 1;
}

static void MakeMatrixFromPYRPos(sceVu0FMATRIX mrx, float *pyr, float *pos) /* derived name */
{
    SfxCalc_MakeMatrixFromPYR(mrx, pyr[0], pyr[1], pyr[2]);
    sceVu0CopyVector(mrx[3], pos);
}

static void _InitMng(struct MNG_OBJ_ST_ *pMng_, struct SFXBUGS_CREATEPRM_ST_ *pParam_)
{ int i;
    unsigned char buff[16];
    memset(pMng_, 0, sizeof(struct MNG_OBJ_ST_));


    pMng_->pBugLinkList =
        SList_Init(pMng_->buglink_buff, sizeof(pMng_->buglink_buff), sizeof(unsigned short));



    MakeMatrixFromPYRPos(pMng_->mrx, (float[4]){0.0f, pParam_->azim, 0.0f, 0.0f}, pParam_->pos);

    pMng_->speed = pParam_->speed;
    pMng_->rnd_range = pParam_->rnd_range;
    pMng_->scale = pParam_->scale;
    pMng_->rgba = pParam_->rgba;
    pMng_->wall_r = pParam_->wall_r;
    pMng_->wall_l = pParam_->wall_l;
    pMng_->bWallR = pParam_->bWallR;
    pMng_->bWallL = pParam_->bWallL;




    sprintf((char *)buff, "sfxt%03d.tm2", pParam_->tex_no);
    pMng_->pTex = GetTexMngByName(SfxFIO_GetTextureFile_Data(), (char *)buff);




    for (i = 0; i < pParam_->num_bugs; i++)
    {

        unsigned short hElem = SList_PushFront(s_pBugObjList, 0);
        if (hElem != SFXBUGS_NONE)
        {
            struct BUG_OBJ_ST_ *pBug = SList_GetElemPtr(s_pBugObjList, hElem);



            float azim = RandScale(2.0f * SFX_PI); /* derived names */
            float elev = RandScale(2.0f * SFX_PI);
            float ratio = Rand01();


            switch (pParam_->form) {
            case 0:

                pBug->pos_x = MRX_POS(pMng_->mrx)[0] + ratio * (pParam_->radius * SfxCalc_Cos(azim));
                pBug->pos_y = MRX_POS(pMng_->mrx)[1];
                pBug->pos_z =
                    MRX_POS(pMng_->mrx)[2] + ratio * (pParam_->radius * SfxCalc_Sin(azim));
                break;
            case 1:

                pBug->pos_x = MRX_POS(pMng_->mrx)[0] + ratio * (pParam_->radius * SfxCalc_Cos(azim));
                pBug->pos_y = MRX_POS(pMng_->mrx)[1] + ratio * (pParam_->radius * SfxCalc_Cos(elev));
                pBug->pos_z =
                    MRX_POS(pMng_->mrx)[2] + ratio * (pParam_->radius * SfxCalc_Sin(azim));
                break;
            }


            pBug->move_ptn = SfxCalc_RandU32();


            pBug->life_curr = pBug->life_max = pParam_->life - RandScale(pMng_->rnd_range);



            SList_PushFront(pMng_->pBugLinkList, &hElem);
        }
    }
}









unsigned short SfxBugs_Create(struct SFXBUGS_CREATEPRM_ST_ *pParam_)
{
    unsigned short hElem = SList_PushFront(s_pMngObjList, 0); struct MNG_OBJ_ST_ *pObj;
    if (hElem == SFXBUGS_NONE) { return SFXBUGS_NONE; }



    pObj = SList_GetElemPtr(s_pMngObjList, hElem);
    _InitMng(pObj, pParam_);


    return hElem;
}

/* The pattern as an angle: an eighth of a turn to either side. */
static float PtnToAngle(unsigned int ptn) /* derived name */
{
    return SFX_PI / 2.0f * (ptn / 4294967296.0f) - SFX_PI / 4.0f;
}

static void _DeleteMng(unsigned short hMng) /* derived name */
{
    struct MNG_OBJ_ST_ *pMng = SList_GetElemPtr(s_pMngObjList, hMng);
    unsigned short hLink = SList_GetFrontElem(pMng->pBugLinkList);
    unsigned short *phBug;

    while (hLink != SFXBUGS_NONE)
    {
        phBug = SList_GetElemPtr(pMng->pBugLinkList, hLink);
        SList_Delete(s_pBugObjList, *phBug);
        hLink = SList_GetNextElem(pMng->pBugLinkList, hLink);
    }

    SList_Delete(s_pMngObjList, hMng);
}

static float RandScale(float range) /* derived name */
{
    return range * Rand01();
}
