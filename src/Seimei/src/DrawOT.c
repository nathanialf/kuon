#include "DrawOT.h"
#include "Draw.h"
#include "DrawMng.h"
#include "Filter.h"
#include "MathUtil.h"
#include "Mirror.h"
#include "sfx/Sfx.h"
#include "sfx/SfxCommon.h"
#include "sfx/SfxTracer.h"
#include "Tex.h"
#include "Shadow.h"
#include "Vmd.h"
#include "sce/libvu0.h"
#include "sce/stddef.h"
#include "sce/string.h"

#define DRAWOT_MAX 1024 /* derived name */

#define SCREEN_NEAR 0.05f /* derived name */
#define SCREEN_FAR 100.0f /* derived name */

static struct DRAW_OT_ST_tag DrawOT[DRAWOT_MAX];
static struct DRAW_OT_ST_tag *lpDrawOTTop[DRAWOT_PRIORITY_NUM];

static int _SetDrawOT(unsigned char type_, void *pData_, float *world_pos_,
                      unsigned char priority_);
static void _AddDrawOT(struct DRAW_OT_ST_tag *lpNewOT, unsigned char Priority);
static struct DRAW_OT_ST_tag *GetFreeDrawOT(void);
static int CheckMirrorModel(struct DRAW_OT_ST_tag *lpOT) /* derived name */;
static void MakeOffsetZMatrix(sceVu0FMATRIX ScrMat, float *Pos, float Offset) /* derived name */;













































void ClearDrawOT(void)
{


    memset(DrawOT, 0, sizeof(DrawOT));

    lpDrawOTTop[0] = lpDrawOTTop[1] = lpDrawOTTop[2] = lpDrawOTTop[3] = lpDrawOTTop[4] =
        lpDrawOTTop[5] = lpDrawOTTop[6] = lpDrawOTTop[7] = NULL;
}











static int _SetDrawOT(unsigned char type_, void *pData_, float *world_pos_, unsigned char priority_)
{
    struct DRAW_OT_ST_tag *lpNewOT;


    lpNewOT = GetFreeDrawOT();
    if (lpNewOT == NULL) { return 0; }


    lpNewOT->Use = 1;
    lpNewOT->Type = type_;
    if (type_ == DRAWOT_TYPE_MODEL)
    {
        lpNewOT->lpMdlMng = pData_;
    }
    else
    {
        lpNewOT->lpSprite = pData_;
    }






    if (priority_ == DRAWOT_PRIORITY_FIRST) priority_ = 1;
    else if (0 < priority_) priority_++;












    lpNewOT->Dist2 = Math_GetDist2(world_pos_, lpDrawMng->camPos);
    _AddDrawOT(lpNewOT, priority_);



    return 1;
}






int SetDrawOTModel(struct _mdlmng *lpMdlMng, float *WorldPos, unsigned char Priority)
{ if (CheckDrawModel(lpMdlMng)) {
        return _SetDrawOT(DRAWOT_TYPE_MODEL, lpMdlMng, WorldPos, Priority);
    }
    return 0;
}











int SetDrawOTSprite(SPRITE *lpSprite, float *WorldPos, unsigned char Priority)
{
    return _SetDrawOT(DRAWOT_TYPE_PTCL, lpSprite, WorldPos, Priority);
}

/* Never emitted: expanded in _SetDrawOT.  Derived name. */
static struct DRAW_OT_ST_tag *GetFreeDrawOT(void)
{
    struct DRAW_OT_ST_tag *lpOT;

    for (lpOT = DrawOT; lpOT < &DrawOT[DRAWOT_MAX]; lpOT++)
    {
        if (!lpOT->Use)
        {
            return lpOT;
        }
    }
    return NULL;
}


















static void _AddDrawOT(struct DRAW_OT_ST_tag *lpNewOT, unsigned char Priority)
{
    if (lpDrawOTTop[Priority])
    {
        struct DRAW_OT_ST_tag *lpCurOT = lpDrawOTTop[Priority];
        struct DRAW_OT_ST_tag *lpPreOT = NULL;
        while (lpCurOT) {
            if (lpNewOT->Dist2 > lpCurOT->Dist2) break;
            lpPreOT = lpCurOT;
            lpCurOT = lpCurOT->lpNextOT;
        }

        if (lpCurOT)
            lpNewOT->lpNextOT = lpCurOT;
        if (lpPreOT) {
            lpPreOT->lpNextOT = lpNewOT; }
        else
        {
            lpDrawOTTop[Priority] = lpNewOT; } }
    else {
        lpDrawOTTop[Priority] = lpNewOT;
    }
}

/* Never emitted: the matrix to the screen with the depth moved by Offset at the place Pos. */
static void MakeOffsetZMatrix(sceVu0FMATRIX ScrMat, float *Pos, float Offset) /* derived name */
{
    sceVu0FVECTOR ViewPos;
    sceVu0FMATRIX LcMat;

    sceVu0CopyMatrix(LcMat, lpDrawMng->lcMat);
    sceVu0ApplyMatrix(ViewPos, lpDrawMng->wvMat, Pos);
    LcMat[2][2] *= 1.0f + (2.0f * SCREEN_FAR * SCREEN_NEAR * Offset) /
                              ((SCREEN_FAR + SCREEN_NEAR) * ViewPos[2] * (ViewPos[2] + Offset));
    SFX_MUL_MATRIX(ScrMat, LcMat, lpDrawMng->wvMat);
    SFX_MUL_MATRIX(ScrMat, lpDrawMng->csMat, ScrMat);
}












void DrawByOT(void)
{
    struct DRAW_OT_ST_tag *lpCurOT;
    int Priority;
    int TransMapTex = 0;
    sceVu0FMATRIX mOldWS;




    for (Priority = 0; Priority < DRAWOT_PRIORITY_NUM; Priority++)
    {

        switch (Priority)
        {
        case 3:



            if (CheckDarkFilter() == 0)
                DrawMirror();
            break;
        case 4:
            DrawShadow();
            break;
        case 6:
            DrawDarkFilter();
            if (CheckDarkFilter() != 0)
                DrawMirror();
            break;
        }



        lpCurOT = lpDrawOTTop[Priority];


        if (lpCurOT == NULL)
        {
            continue; }
        if (Priority == 0 || Priority == 1)
        {
            if (!TransMapTex)
            {
                lpMdlPacketMem = TransMapTexPacket(lpCurOT->lpMdlMng, lpMdlPacketMem, 0);
                TransMapTex = 1;
            }
        }









        while (lpCurOT)
        {

            switch (lpCurOT->Type)
            {
            case DRAWOT_TYPE_MODEL:
                if (lpCurOT->lpMdlMng->Z_Offset != 0.0f)
                {


                    sceVu0CopyMatrix(mOldWS, lpDrawMng->wsMat);
                    MakeOffsetZMatrix(lpDrawMng->wsMat, lpCurOT->lpMdlMng->Pos, lpCurOT->lpMdlMng->Z_Offset);
                    DrawModel(lpCurOT->lpMdlMng);
                    sceVu0CopyMatrix(lpDrawMng->wsMat, mOldWS);
                }

                else
                {
                    DrawModel(lpCurOT->lpMdlMng);
                }





                break;
            case DRAWOT_TYPE_PTCL:
                SFX_DrawSinglePtcl(lpCurOT->lpSprite);
                break;
            case DRAWOT_TYPE_EMITTER:
                SFX_DrawSingleEmitter(lpCurOT->lpSprite);
                break;
            }


            lpCurOT = lpCurOT->lpNextOT;
        }

    }
}






void DrawReverseByOT(void)
{
    struct DRAW_OT_ST_tag *lpCurOT;
    int Priority;
    sceVu0FMATRIX ReverseMat;
    sceVu0FMATRIX mOldWS;
    DrawSetViewRange16();
    DrawCalcView();
    lpDrawMng->DrawFlag = 3;

    sceVu0UnitMatrix(ReverseMat);
    ReverseMat[1][1] = -ReverseMat[1][1];
    ReverseMat[3][1] = 2.0f * lpDrawMng->WaterLevel;
    sceVu0MulMatrix(lpDrawMng->wcMat, lpDrawMng->wcMat, ReverseMat);
    sceVu0MulMatrix(lpDrawMng->wsMat, lpDrawMng->wsMat, ReverseMat);
    sceVu0MulMatrix(lpDrawMng->wvMat, lpDrawMng->wvMat, ReverseMat);

    SFX_EnableMillorMode(1);

    for (Priority = 0; Priority < DRAWOT_PRIORITY_NUM; Priority++) {
        lpCurOT = lpDrawOTTop[Priority];
        if (lpCurOT == NULL)
        {
            continue; }
        if (Priority == 0) {
            if (!CheckMirrorModel(lpCurOT)) continue;
            lpMdlPacketMem = TransMapTexPacket(lpCurOT->lpMdlMng, lpMdlPacketMem, 0);
        }

        while (lpCurOT) {
            switch (lpCurOT->Type)
            {
            case DRAWOT_TYPE_MODEL:
                if (lpCurOT->lpMdlMng->Z_Offset != 0.0f)
                {


                    sceVu0CopyMatrix(mOldWS, lpDrawMng->wsMat);
                    MakeOffsetZMatrix(lpDrawMng->wsMat, lpCurOT->lpMdlMng->Pos, lpCurOT->lpMdlMng->Z_Offset);
                    DrawModel(lpCurOT->lpMdlMng);
                    sceVu0CopyMatrix(lpDrawMng->wsMat, mOldWS);
                }

                else
                {
                    DrawModel(lpCurOT->lpMdlMng);
                }

                break;
            case DRAWOT_TYPE_PTCL:
                SFX_DrawSinglePtcl(lpCurOT->lpSprite);
                break;
            }
            lpCurOT = lpCurOT->lpNextOT;
        }
    }


    SfxTracer_DrawAll();

    SFX_EnableMillorMode(0);

    DrawSetViewRange();
    DrawCalcView();
    lpDrawMng->DrawFlag = 0;
}

/* Never emitted: whether a model of the list is a mirror's. */
static int CheckMirrorModel(struct DRAW_OT_ST_tag *lpOT) /* derived name */
{
    while (lpOT)
    {
        if (lpOT->Type == DRAWOT_TYPE_MODEL)
        {
            if (((VMDHEAD *)lpOT->lpMdlMng->lpMdlData->lpVmdHead)->lpHeadParam->Mirror)
            {
                return 1;
            }
        }
        lpOT = lpOT->lpNextOT;
    }
    return 0;
}
