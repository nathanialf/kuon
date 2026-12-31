#include "Sfx.h"
#include "Draw.h"
#include "Ene.h"
#include "Game.h"
#include "Main.h"
#include "MathUtil.h"
#include "Model.h"
#include "My.h"
#include "PtclMng.h"
#include "SfxBugs.h"
#include "SfxCommon.h"
#include "SfxDebug_TmrGraph.h"
#include "SfxDomanString.h"
#include "SfxDraw.h"
#include "SfxFileIO.h"
#include "SfxFlicker.h"
#include "SfxFog.h"
#include "SfxMng.h"
#include "SfxModel.h"
#include "SfxPLight.h"
#include "SfxScriptIF.h"
#include "SfxTracer.h"
#include "StaticList.h"
#include "sce/string.h"

#define SFX_NONE -1              /* derived name: no effect was created */
#define SLIST_NONE 0xFFFF        /* derived name: no element */
#define SFX_FRAME_SEC 0.0166666f /* derived name */
#define SFX_NUM_MAX 512          /* derived name */
#define PTCL_NUM_MAX 512         /* derived name */

union SfxControlStates_ {
    unsigned int ui32;

    struct {
        unsigned int initialized : 1;
        unsigned int play : 1;
        unsigned int step : 1;
        unsigned int draw : 1;
        unsigned int dmy : 28;
    } b;
};

/* An effect that lives as long as the model it is attached to. */
struct SFX_MDLLINK_ {
    int hSfx;                /* 0 */
    struct _mdlmng *pMdlMng; /* 4 */
    unsigned short parts_id; /* 8 */
};

static struct SFX_SETTINGS_ST_ s_setting;
static char s_add_data_buff[1024];
static union SfxControlStates_ s_states;
static void *s_pAddDataList = NULL;
static unsigned int s_act_time = 0;
static unsigned int s_draw_time = 0;








































void SFX_SetSettingData(struct SFX_SETTINGS_ST_ *pData_)
{ s_setting = *pData_; }
struct SFX_SETTINGS_ST_ *SFX_GetSettingData(void) { return &s_setting; }


















int SFX_SetPos(int hSfx_, float *vPos_)
{
    return SfxMng_SetPos(hSfx_, vPos_);
}



int SFX_BurnModel(struct _mdlmng *pMdl_)
{
    return SfxMng_BurnModel(pMdl_); }
void SFX_EnableMillorMode(int bEnable_) {
    PtclMng_EnableMillorMode(bEnable_); }
int SFX_IsBloodPool(unsigned short sfx_idx_) { return sfx_idx_ == 712 || sfx_idx_ == 713 || sfx_idx_ == 716; }









int SFX_Initialize(void)
{














    s_states.b.play = 1;
    s_states.b.step = 0;
    s_states.b.draw = 1;





    SfxDraw_Initialize();


    SfxFog_Initialize();



    SfxFIO_StartLoadSfxBindFile("sfx_data.bnd");


    SfxBugs_Initialize();


    SfxScriptIF_Initialize();









    return 1;
}





int SFX_Initialize_LoadFinish_CallBack(void)
{

    SfxMng_InitSystem(SfxFIO_GetSfxDataFile_Data(), SFX_NUM_MAX, 1, SfxFIO_GetSfxDataNum());
    PtclMng_InitDebug(SfxFIO_GetPtclDataFile_Data(), PTCL_NUM_MAX, PTCL_NUM_MAX, 1,
                      SfxFIO_GetPtclDataNum());



    s_pAddDataList =
        SList_Init(s_add_data_buff, sizeof(s_add_data_buff), sizeof(struct SFX_MDLLINK_));




    SfxCalc_RandInit();
    SfxCalc_CosSinTableInit();




    SfxMdl_InitMgr();




    SfxPLight_Initialize();




    SfxFlicker_Initialize();




    SfxTracer_Initialize();




    SfxDomanString_Init();




    s_states.b.initialized = 1;

    return 1;
}

/* An effect attached to a model is drawn while the model is. */
static int IsVisible(struct _mdlmng *pMdlMng) /* derived name */
{
    return !(pMdlMng->bErase || 0.0f == pMdlMng->Alpha || pMdlMng->bEraseByMapDraw ||
             (GameSt.GameMode == 1 && !CheckDramaDrawModel(pMdlMng)));
}









































void SFX_Action(float sec_)
{ unsigned int start_time; unsigned short hElem; struct SFX_MDLLINK_ *pElem; unsigned short hNextElem; int bEnable; /* derived name: an expanded function gives its value */
    start_time = GetTime();







    SfxDebug_TmrGraph_Clear();
    SfxDebug_TmrGraph_Start(0);

    if (s_states.b.play || s_states.b.step)

    {
        /* The effects attached to a model go with it. */
        hElem = SList_GetFrontElem(s_pAddDataList);
        while (hElem != SLIST_NONE)
        {
            pElem = SList_GetElemPtr(s_pAddDataList, hElem);
            hNextElem = SList_GetNextElem(s_pAddDataList, hElem);
            if (!pElem->pMdlMng->bUse)
            {
                SfxMng_Kill(pElem->hSfx);
                SList_Delete(s_pAddDataList, hElem);
            } else { bEnable = IsVisible(pElem->pMdlMng);






                SfxMng_EnableDraw(pElem->hSfx, bEnable, 0, 0);







                if (pElem->pMdlMng->lpMdlData->MdlType != 2)
                {
                    SfxMng_EnableAction(pElem->hSfx, bEnable, 0, 0);
                }



                if (SfxMng_GetSfxState(pElem->hSfx) == 0)
                {
                    SList_Delete(s_pAddDataList, hElem);
                }
            }

            hElem = hNextElem;
        }




        SfxMng_Action(sec_);
        PtclMng_Action(sec_);


        SfxPLight_ActionAll(sec_);


        SfxTracer_ActionAll(sec_);


        SfxFog_Action(sec_);


        s_states.b.step = 0;
    }





    if (SfxDbg_GetDebugFlag() & 1)
    {
        MY_CTRL *pCtrl = MdlMng[160].lpCtrlSt;
        MdlMng[160].Hp = 100;
        pCtrl->HeartBeat = 0;
    }



    if (GameSt.GameMode == 0)
    {
        static unsigned int count = 1;
        /* Every four seconds, on the models that carry something to find. */
        if (count % 240 == 0) {
            int i;
            for (i = 0; i < 112; i++)
            {

                struct _mdlmng *pMdlMng = &MdlMng[48 + i];

                if (pMdlMng->Flags & 2)
                {

                    if (pMdlMng->bUse && !pMdlMng->bErase && 0.0f != pMdlMng->Alpha &&
                        !pMdlMng->FadeType && !pMdlMng->bEraseByMapDraw)
                    {



                        SfxMng_SfxCreate(31, pMdlMng->Pos, V0, 0, 0, 0, 0, 0);
                    }
                }







            }


            for (i = 0; i < 50; i++)
            {
                struct _mdlmng *pMdlMng = &MdlMng[161 + i];
                ENECTRL *pEneCtrl = pMdlMng->lpCtrlSt;
                if (pMdlMng->bUse && !pMdlMng->bEraseByMapDraw && pEneCtrl->ItemId > 0)
                {
                    SfxMng_SfxCreate(31, pMdlMng->Pos, V0, 0, 0, 0, 0, 0);
                }







            }
        }

        count++;
    }


    SfxBugs_ActionAll(sec_);


    SfxDebug_TmrGraph_End(0);



    {
        unsigned int curr_time = GetTime();
        s_act_time = curr_time - start_time;
    }
}





void SFX_Draw(void)
{ unsigned int start_time; struct PTCL_PB_ST_ *pPtcl; unsigned int curr_time;
    start_time = GetTime();
    SfxDebug_TmrGraph_Start(1);

    if (s_states.b.draw)
    {

        pPtcl = PtclMng_SfxSeekFirst();
        while (pPtcl)
        {
            PtclMng_Draw(pPtcl);
            pPtcl = PtclMng_SfxSeekNext();
        }
    }
    SfxDebug_TmrGraph_End(1);



    curr_time = GetTime();
    s_draw_time = curr_time - start_time;

}





void SFX_DrawAfterOT(void)
{ unsigned int start_time;
    start_time = GetTime();
    SfxDebug_TmrGraph_Start(1);


    SfxTracer_DrawAll();



    SfxDomanString_Act(SFX_FRAME_SEC);
    SfxDomanString_Draw();



    SfxBugs_DrawAll();

    SfxDebug_TmrGraph_End(1);


    s_draw_time += GetTime() - start_time;
}






void SFX_DrawSinglePtcl(void *pPtcl_)
{ unsigned int start_time;
    start_time = GetTime();
    SfxDebug_TmrGraph_Start(1);

    PtclMng_DrawSinglePtcl(pPtcl_);
    SfxDebug_TmrGraph_End(1);


    s_draw_time += GetTime() - start_time;
}






void SFX_DrawSingleEmitter(void *pEmtr_)
{ unsigned int start_time;
    start_time = GetTime();
    SfxDebug_TmrGraph_Start(1);

    PtclMng_DrawSingleEmitter(pEmtr_);
    SfxDebug_TmrGraph_End(1);


    s_draw_time += GetTime() - start_time;
}











int SFX_Create_OnDir(unsigned short sfx_id_, float *vPos_, float *vDir_)
{
    return SFX_Create_OnDir_Dmg(sfx_id_, vPos_, vDir_, 0, 0);
}












int SFX_Create_OnDir_Dmg(unsigned short sfx_idx_, float *vPos_, float *vDir_, unsigned char dmg_id_,
                         unsigned char atk_no_)
{
    return SFX_Create_OnDir_Dmg2(sfx_idx_, vPos_, vDir_, dmg_id_, atk_no_, 0);
}












int SFX_Create_OnDir_Dmg2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                          unsigned char dmg_id_, unsigned char atk_no_,
                          struct SFX_ADD_CREATE_DATA_ *pAddData_)
{
    sceVu0FVECTOR ang;

    SfxCalc_Vec2Ang(vDir_, &ang[0], &ang[1]);
    ang[2] = 0.0f;
    ang[3] = 1.0f;

    return SfxMng_SfxCreate(sfx_idx_, vPos_, ang, 0, 0, pAddData_, dmg_id_, atk_no_);







}











int SFX_Create_OnAng(unsigned short sfx_idx_, float *vPos_, float *vAng_)
{
    return SfxMng_SfxCreate(sfx_idx_, vPos_, vAng_, 0, 0, 0, 0, 0);
}

/* derived name */
static int CreateAttach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                        struct _mdlmng *pMdlMng_, unsigned short parts_id_, unsigned char dmg_id_,
                        unsigned char atk_no_, struct SFX_ADD_CREATE_DATA_ *pAddData_)
{
    int hSfx;

    hSfx = SfxMng_SfxCreate(sfx_idx_, vPos_, vAng_, 0, &pMdlMng_->lpObjMat[parts_id_], pAddData_,
                            dmg_id_, atk_no_);
    if (hSfx == SFX_NONE)
    {
        return SFX_NONE;
    }

    SFX_AttachMdlMng(hSfx, pMdlMng_, parts_id_);

    return hSfx;
}

int SFX_Create_OnDir_Attach(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_)
{
    return SFX_Create_OnDir_Attach2(sfx_idx_, vPos_, vDir_, pMdlMng_, parts_id_, dmg_id_, atk_no_, 0);
}













int SFX_Create_OnDir_Attach2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                             struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                             unsigned char dmg_id_, unsigned char atk_no_,
                             struct SFX_ADD_CREATE_DATA_ *pAddData_)
{
    sceVu0FVECTOR ang;

    SfxCalc_Vec2Ang(vDir_, &ang[0], &ang[1]);
    ang[2] = 0.0f;
    ang[3] = 1.0f;

    return CreateAttach(sfx_idx_, vPos_, ang, pMdlMng_, parts_id_, dmg_id_, atk_no_, pAddData_);
}













int SFX_Create_OnAng_Attach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_)
{
    return CreateAttach(sfx_idx_, vPos_, vAng_, pMdlMng_, parts_id_, dmg_id_, atk_no_, 0);
}

/*
 * The link removed this function: nothing calls it and the image has no code of it. .debug keeps an
 * array of 64 chars that no function left owns. The place is one of 78 free lines; the name and the
 * use of the array are derived.
 */
void SFX_SetMsg(char *szMsg_) /* derived name */
{
    char szMsg[64];

    strcpy(szMsg, szMsg_);
}
































































int SFX_Delete(int hSfx_, int bImmediately_)
{
    return SfxMng_Kill(hSfx_);
}



















void SFX_DeleteAll(int bImmediately_)
{
    SfxMng_DeleteAll(bImmediately_);
    SList_DeleteAll(s_pAddDataList);


    SfxPLight_DeleteAll();
}





























































int SFX_AttachMdlMng(int hSfx_, struct _mdlmng *pMdlMng_, unsigned short parts_id_)
{
    unsigned short hElem;
    struct SFX_MDLLINK_ *pData;
    hElem = SList_PushFront(s_pAddDataList, 0);
    if (hElem == SLIST_NONE) { return 0; }


    pData = SList_GetElemPtr(s_pAddDataList, hElem);
    pData->hSfx = hSfx_;
    pData->pMdlMng = pMdlMng_;
    pData->parts_id = parts_id_;



    SfxMng_AttachMatrix(hSfx_, pMdlMng_->lpObjMat[parts_id_]);




    return 1;
}










int SFX_EnableDraw(int hSfx_, int bEnable_, unsigned short ctrl_)
{
    return SfxMng_EnableDraw(hSfx_, bEnable_, 0, ctrl_);
}
























int SFX_EnableAction(int hSfx_, int bEnable_, unsigned short ctrl_)
{
    return SfxMng_EnableAction(hSfx_, bEnable_, 0, ctrl_);
}












































int SFX_ConfirmReflect(unsigned short sfx_idx_, int unused_) /* second parameter: derived name */
{
    return s_setting.abDrawMillor[sfx_idx_];
}






void SFX_Idle(unsigned short nLoop_)
{
    int i;
    for (i = 0; i < nLoop_; i++)
    {
        SFX_Action(SFX_FRAME_SEC);
    }
}






void SFX_DeleteBySfxIdx(unsigned short sfx_idx_)
{
    SfxMng_DeleteBySfxIdx(sfx_idx_);
}









unsigned short ConvBloodPool_Nml_Reset(unsigned short sfx_idx_)
{
    switch (sfx_idx_) {
    case 712: return 718;
    case 713: return 719;
    case 716: return 720;
    default: return sfx_idx_;
    }
}
