#include "SfxTracer.h"
#include "DrawMng.h"
#include "MathUtil.h"
#include "SfxCommon.h"
#include "SfxDraw.h"
#include "StaticList.h"
#include "Tex.h"
#include "sce/libvu0.h"
#include "sce/math.h"
#include "sce/string.h"

#define SFXTRACER_NONE 0xFFFF /* derived name */
#define SFXTRACER_DRAW_MAX 80 /* derived name: the points one trail draws at most */
#define HERMITE_DIV 3         /* derived name: the belt's steps between two points */

enum { SFXTRACER_BELT, SFXTRACER_CROSS, SFXTRACER_SPRITE_LINE }; /* derived names */

struct TRACER_LOG_ST_ {
    sceVu0FVECTOR pos;    /* 0 */
    sceVu0FVECTOR qtn;    /* 16 */
    float life;           /* 32 */
    unsigned short next;  /* 36 */
    unsigned short prev;  /* 38 */
    unsigned char dmy[8]; /* 40 */
};

struct TRACER_OBJ_ST_ {
    unsigned short head;    /* 0 */
    unsigned short num_log; /* 2 */
    unsigned short type;    /* 4 */
    float life;             /* 8 */
    float size;             /* 12 */
    float log_life;         /* 16 */
    float split;            /* 20 */
    TEX_MNG *pTex;          /* 24 */
    unsigned short divH;    /* 28 */
    unsigned short divV;    /* 30 */
    unsigned short frame;   /* 32 */
    float cut;              /* 36 */
    float alpha;            /* 40 */
};

struct VERT_ST_ {
    float stq[3];      /* 0 */
    unsigned int rgba; /* 12 */
    sceVu0FVECTOR pos; /* 16 */
};

/* derived: the line table gives the pair one source line, vt is the caller's local */
#define SFX_ADD_SCALED(pos, dir, scale)                                                            \
    {                                                                                              \
        sceVu0FVECTOR vt;                                                                          \
        sceVu0ScaleVector(vt, dir, scale);                                                         \
        sceVu0AddVector(pos, vt, pos);                                                             \
    }

static int _DrawSpriteLine(unsigned short hTracer_);
static int _DrawCross(unsigned short hTracer_);
static int _DrawBelt(unsigned short hTracer_);
static void _DeleteTracer(unsigned short hTracer);

static char s_tracer_obj_buff[1024];
static char s_tracer_log_buff[10240];

static void *s_pObjList = 0;
static void *s_pLogList = 0;

























int SfxTracer_Initialize(void)
{

    s_pObjList =
        SList_Init(s_tracer_obj_buff, sizeof(s_tracer_obj_buff), sizeof(struct TRACER_OBJ_ST_));


    s_pLogList =
        SList_Init(s_tracer_log_buff, sizeof(s_tracer_log_buff), sizeof(struct TRACER_LOG_ST_));

    return 1;
}









int SfxTracer_Action(unsigned short hTracer_, float sec_)
{

    struct TRACER_OBJ_ST_ *pTracerObj = SList_GetElemPtr(s_pObjList, hTracer_); unsigned short hElem; struct TRACER_LOG_ST_ *pLogObj; unsigned short hNextElem;
    struct TRACER_LOG_ST_ *pPrevObj;
    struct TRACER_LOG_ST_ *pNextObj;
    if (pTracerObj->life < 0.0f)
    {
        if (pTracerObj->num_log < 2) { return 0; }
    }
    else
    {
        pTracerObj->life -= sec_;
        pTracerObj->frame++;
    }



    hElem = pTracerObj->head;
    while (hElem != SFXTRACER_NONE)
    {
        pLogObj = SList_GetElemPtr(s_pLogList, hElem);
        hNextElem = pLogObj->next;


        if (pLogObj->life < sec_)
        {
            pPrevObj = 0;
            pNextObj = 0;
            if (pLogObj->prev != SFXTRACER_NONE)
            {
                pPrevObj = SList_GetElemPtr(s_pLogList, pLogObj->prev);
            }
            if (pLogObj->next != SFXTRACER_NONE)
            {
                pNextObj = SList_GetElemPtr(s_pLogList, pLogObj->next);
            }

            if (pPrevObj) { pPrevObj->next = pLogObj->next; }
            if (pNextObj) { pNextObj->prev = pLogObj->prev; }
            if (hElem == pTracerObj->head) { pTracerObj->head = pLogObj->next; }
            SList_Delete(s_pLogList, hElem);

            pTracerObj->num_log--;
        }
        else
        {
            pLogObj->life -= sec_;
        }

        hElem = hNextElem;
    }


    return 1;
}







int SfxTracer_ActionAll(float sec_)
{
    unsigned short hElem = SList_GetFrontElem(s_pObjList); unsigned short hNextElem; int bLive;
    while (hElem != SFXTRACER_NONE)
    {
        hNextElem = SList_GetNextElem(s_pObjList, hElem);
        bLive = SfxTracer_Action(hElem, sec_);
        if (!bLive) { _DeleteTracer(hElem); }

        hElem = hNextElem;
    }

    return 1;
}






static int _DrawSpriteLine(unsigned short hTracer_)
{
    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer_);



    u_long128 sb = SfxDraw_GetRenderStateBlock();
    float rest;
    unsigned short hElem;
    SfxDraw_SetColor(0xFFFF);
    SfxDraw_SetBlendType(1);
    SfxDraw_SetTexture(pObj->pTex);



    rest = 0.0f;

    hElem = pObj->head; {
        sceVu0FVECTOR rgba = {255.0f, 255.0f, 255.0f, 128.0f};

        while (hElem != SFXTRACER_NONE)
        {
            struct TRACER_LOG_ST_ *pLogObj = SList_GetElemPtr(s_pLogList, hElem);
            unsigned short hNextElem = pLogObj->next;





            rgba[3] = pLogObj->life / pObj->log_life;



            if (hNextElem == SFXTRACER_NONE)
            {
                sceVu0FVECTOR scale;

                scale[0] = scale[1] = pObj->size;
                scale[2] = scale[3] = 0.0f;
                SfxDraw_DrawSprite_Wld(pLogObj->pos, &scale, 0.0f, &rgba, 0, 0.0f);
            }

            else
            {
                struct TRACER_LOG_ST_ *pNextLogObj = SList_GetElemPtr(s_pLogList, hNextElem);
                sceVu0FVECTOR dir;
                sceVu0FVECTOR step;
                sceVu0FVECTOR pos;
                float dist;
                sceVu0SubVector(dir, pNextLogObj->pos, pLogObj->pos);
                dist = sqrtf(sceVu0InnerProduct(dir, dir));
                sceVu0Normalize(dir, dir);
                sceVu0ScaleVector(step, dir, pObj->split);


                sceVu0CopyVector(pos, pLogObj->pos);
                SFX_ADD_SCALED(pos, dir, rest);
                dist -= rest;



                do {
                    sceVu0FVECTOR scale;
                    scale[0] = scale[1] = pObj->size;
                    scale[2] = scale[3] = 0.0f;

                    SfxDraw_DrawSprite_Wld(pos, &scale, 0.0f, &rgba, 0, 0.0f);

                    sceVu0AddVector(pos, pos, step);
                    dist -= pObj->split;
                } while (0.0f < dist);


                rest = -dist;
            }
            hElem = hNextElem;
        }
    }


    SfxDraw_SetRenderStateBlock(sb);

    return 1;
}






static int _DrawCross(unsigned short hTracer_)
{

    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer_);
    sceVu0FVECTOR aPos[SFXTRACER_DRAW_MAX * 2];
    sceVu0FVECTOR aST[SFXTRACER_DRAW_MAX * 2];
    unsigned int aCol[SFXTRACER_DRAW_MAX * 2];
    unsigned short aIdx[SFXTRACER_DRAW_MAX * 2];


    float WIDTH = pObj->size;
    int i;
    sceVu0FVECTOR vZ;
    sceVu0FVECTOR vT;
    unsigned short hElem;

    hElem = pObj->head;
    for (i = 0; hElem != SFXTRACER_NONE; i++)
    {
        struct TRACER_LOG_ST_ *pLogObj = SList_GetElemPtr(s_pLogList, hElem);
        struct TRACER_LOG_ST_ *pNextLogObj = SList_GetElemPtr(s_pLogList, pLogObj->next);
        struct TRACER_LOG_ST_ *pPrevLogObj = SList_GetElemPtr(s_pLogList, pLogObj->prev); sceVu0FVECTOR vCross;
        int idx0 = i * 2; /* derived names */
        int idx1 = i * 2 + 1;
        sceVu0SubVector(vZ, lpDrawMng->camPos, pLogObj->pos);
        sceVu0Normalize(vZ, vZ);



        if (i == 0)
        {


            sceVu0SubVector(vT, pNextLogObj->pos, pLogObj->pos);
        }
        else if (pLogObj->next == SFXTRACER_NONE)
        {


            sceVu0SubVector(vT, pLogObj->pos, pPrevLogObj->pos);
        }


        else
        {
            sceVu0SubVector(vT, pNextLogObj->pos, pPrevLogObj->pos);
        }
        sceVu0Normalize(vT, vT);










        SFX_OuterProduct(vCross, vT, vZ);
        sceVu0ScaleVector(vCross, vCross, WIDTH);
        sceVu0SubVector(aPos[idx0], pLogObj->pos, vCross);
        sceVu0AddVector(aPos[idx1], pLogObj->pos, vCross);



        memcpy(aST[idx0], (sceVu0FVECTOR){1.0f / pObj->num_log * i, 0.0f, 1.0f, 0.0f}, sizeof(float[4]));
        memcpy(aST[idx1], (sceVu0FVECTOR){1.0f / pObj->num_log * i, 1.0f, 1.0f, 0.0f},
               sizeof(float[4]));



        aCol[idx0] = aCol[idx1] =
            0x80808000 + ((unsigned int)(128.0f * (pLogObj->life / pObj->life)) & 0xFF);


        aIdx[idx0] = idx0;
        aIdx[idx1] = idx1;




        hElem = pLogObj->next;
        if (i == SFXTRACER_DRAW_MAX) {
            break; } }


    SfxDraw_DrawIndexedPrimitive2(aPos, aCol, aST, aIdx, i * 2);


    return 1;






















































































































































}












static int _DrawBelt(unsigned short hTracer_)
{


    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer_);
    float CUT_WIDTH = 1.0f / pObj->divH;
    float CUT_HEIGHT = 1.0f / pObj->divV;
    struct VERT_ST_ *pVert;
    unsigned char vert_buff[7680];
    unsigned char vert_idx[480];
    unsigned short *pIdx;
    unsigned short hElem;
    int i;















    pVert = (struct VERT_ST_ *)vert_buff;
    pIdx = (unsigned short *)vert_idx;






    hElem = pObj->head;
    i = 0;
    while (hElem != SFXTRACER_NONE)
    {
        struct TRACER_LOG_ST_ *pLogObj = SList_GetElemPtr(s_pLogList, hElem);
        struct TRACER_LOG_ST_ *pPrevLogObj = pLogObj->prev != SFXTRACER_NONE ? SList_GetElemPtr(s_pLogList, pLogObj->prev) : 0;
        struct TRACER_LOG_ST_ *pNextLogObj = pLogObj->next != SFXTRACER_NONE ? SList_GetElemPtr(s_pLogList, pLogObj->next) : 0;
        struct TRACER_LOG_ST_ *pNextNextLogObj = (pNextLogObj && pNextLogObj->next != SFXTRACER_NONE) ? SList_GetElemPtr(s_pLogList, pNextLogObj->next) : 0;
        unsigned short hNextElem = pLogObj->next;

        sceVu0FVECTOR *pPos0 = pPrevLogObj != 0 ? &pPrevLogObj->pos : 0;
        sceVu0FVECTOR *pPos1 = pLogObj != 0 ? &pLogObj->pos : 0;
        sceVu0FVECTOR *pPos2 = pNextLogObj != 0 ? &pNextLogObj->pos : 0;
        sceVu0FVECTOR *pPos3 = pNextNextLogObj != 0 ? &pNextNextLogObj->pos : 0;

        int j;
        int k;


        for (k = 0; k < HERMITE_DIV; k++)
        {
            int idx = i * HERMITE_DIV * 2 + k * 2;
            sceVu0FVECTOR pos;
            sceVu0FVECTOR qtn;


            if (!pNextLogObj && 0 < k) { break; }


            if (k == 0) { sceVu0CopyVector(pos, *pPos1); }
            else { SfxCalc_VecHermite(pos, *pPos0, *pPos1, *pPos2, *pPos3, 1.0f / HERMITE_DIV * k); }


            if (k == 0) { sceVu0CopyVector(qtn, pLogObj->qtn); }
            else { SfxCalc_QtnSLerp(qtn, pLogObj->qtn, pNextLogObj->qtn, 1.0f / HERMITE_DIV * k); }


            for (j = 0; j < 2; j++)
            {
                if (j == 0)
                {

                    sceVu0CopyVector(pVert[idx + j].pos, pos);
                }
                else
                {
                    sceVu0FVECTOR offset;

                    SfxCalc_VecTransformByQtn(offset, qtn, VY);
                    sceVu0ScaleVector(offset, offset, pObj->size);
                    sceVu0AddVector(pVert[idx + j].pos, pos, offset);
                }

                sceVu0ApplyMatrix(pVert[idx + j].pos, lpDrawMng->wsMat, pVert[idx + j].pos);
                sceVu0ScaleVector(pVert[idx + j].pos, pVert[idx + j].pos,
                                  1.0f / pVert[idx + j].pos[3]);


                memcpy(pVert[idx + j].stq, (sceVu0FVECTOR){1.0f / pObj->num_log * i, j, 1.0f, 0.0f},
                       sizeof(float[4]));

                {
                    sceVu0FVECTOR st;
                    SfxUtil_CalcCutAnimST(pObj->divH, pObj->divV, pObj->cut * pObj->frame, &st);



                    pVert[idx + j].stq[0] = st[0] + CUT_WIDTH / (pObj->num_log * HERMITE_DIV) * (i * HERMITE_DIV + k);
                    pVert[idx + j].stq[1] = st[1] + CUT_HEIGHT * j;
                    pVert[idx + j].stq[2] = 1.0f;







                    pVert[idx + j].rgba =
                        ((unsigned int)(128.0f * pObj->alpha) & 0xFF) + 0x80808000;













                    pIdx[idx + j] = idx + j; }
            }

        }

        hElem = hNextElem;


        i++;
        if (i == SFXTRACER_DRAW_MAX) {
            break; } }


    {
        u_long128 sb = SfxDraw_GetRenderStateBlock();
        SfxDraw_SetTexture(pObj->pTex);
        SfxDraw_DrawIndexedPrimitive3(11, pVert, pIdx, (i - 1) * HERMITE_DIV * 2);


        SfxDraw_SetRenderStateBlock(sb);
    }









    return 1;
}







int SfxTracer_Draw(unsigned short hTracer_)
{
    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer_);
    u_long128 sb = SfxDraw_GetRenderStateBlock();


    if (pObj->num_log < 2)
    {
        return 1;
    }



    SfxDraw_SetBlendType(1);
    SfxDraw_SetPrimitiveType(4);
    SfxDraw_SetTexture(pObj->pTex);
    SfxDraw_UseTexture(1);



    switch (pObj->type) {
    case SFXTRACER_CROSS:
        _DrawCross(hTracer_);
        break;
    case SFXTRACER_SPRITE_LINE:
        _DrawSpriteLine(hTracer_);
        break;
    case SFXTRACER_BELT:
        _DrawBelt(hTracer_);
        break;
    }


    SfxDraw_SetRenderStateBlock(sb);

    return 1;
}






int SfxTracer_DrawAll(void)
{


    unsigned short hElem = SList_GetFrontElem(s_pObjList); unsigned short hNextElem;
    while (hElem != SFXTRACER_NONE)
    {
        hNextElem = SList_GetNextElem(s_pObjList, hElem);

        SfxTracer_Draw(hElem);

        hElem = hNextElem;
    }


    return 1;
}









unsigned short SfxTracer_Create(struct SFXTRACER_CREATE_PARAMS_ST_ *pParams_)
{
    unsigned short hTracerElem = SList_PushFront(s_pObjList, 0); struct TRACER_OBJ_ST_ *pObj;
    if (hTracerElem == SFXTRACER_NONE) { return SFXTRACER_NONE; }



    pObj = SList_GetElemPtr(s_pObjList, hTracerElem);
    memset(pObj, 0, sizeof(struct TRACER_OBJ_ST_));

    pObj->head = SFXTRACER_NONE;
    pObj->life = pParams_->life;
    pObj->num_log = 0;
    pObj->type = pParams_->type;
    pObj->pTex = pParams_->pTex;
    pObj->size = pParams_->size;
    pObj->log_life = pParams_->length;
    pObj->split = pParams_->split;
    pObj->divH = pParams_->divH;
    pObj->divV = pParams_->divV;
    pObj->cut = pParams_->cut;
    pObj->alpha = pParams_->alpha;


    return hTracerElem;
}









int SfxTracer_Kill(unsigned short hTracer_)
{
    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer_);
    if (!pObj) { return 0; }

    pObj->life = 0.0f;
    return 1;
}

/* The trail and every point of it. */
static void _DeleteTracer(unsigned short hTracer) /* derived names */
{
    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hTracer);
    unsigned short hElem = pObj->head;

    while (hElem != SFXTRACER_NONE)
    {
        struct TRACER_LOG_ST_ *pLogObj = SList_GetElemPtr(s_pLogList, hElem);
        unsigned short hNextElem = pLogObj->next;

        SList_Delete(s_pLogList, hElem);
        hElem = hNextElem;
    }

    SList_Delete(s_pObjList, hTracer);
}







































int SfxTracer_AddLog(unsigned short hObj_, float *pos_, float *qtn_)
{

    struct TRACER_OBJ_ST_ *pObj = SList_GetElemPtr(s_pObjList, hObj_); unsigned short hNewLogObj; struct TRACER_LOG_ST_ *pNewLogObj; struct TRACER_LOG_ST_ *pOldHeadObj;
    if (!pObj) { return 0; }



    hNewLogObj = SList_PushFront(s_pLogList, 0);
    if (hNewLogObj == SFXTRACER_NONE) { return 0; }

    pObj->num_log++;



    pNewLogObj = SList_GetElemPtr(s_pLogList, hNewLogObj);
    sceVu0CopyVector(pNewLogObj->pos, pos_);
    if (qtn_) { sceVu0CopyVector(pNewLogObj->qtn, qtn_); }
    pNewLogObj->life = pObj->log_life;

    pNewLogObj->prev = SFXTRACER_NONE;
    pNewLogObj->next = pObj->head;



    if (pObj->head != SFXTRACER_NONE)
    {
        pOldHeadObj = SList_GetElemPtr(s_pLogList, pObj->head);
        pOldHeadObj->prev = hNewLogObj;
    }

    pObj->head = hNewLogObj;


    return 1;
}
