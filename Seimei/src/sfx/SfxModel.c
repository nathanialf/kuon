#include "SfxModel.h"
#include "../Model.h"
#include "SfxCommon.h"
#include "StaticList.h"
#include "sce/string.h"

#define SFXMODEL_NUM 128     /* derived name */
#define SFXMODEL_NONE 0xFFFF /* derived name */
#define SFX_MDLMNG_TOP 239   /* derived name: the first MdlMng of the effects' models */
#define SFX_MDLDATA_TOP 140  /* derived name: the first MdlData of the effects' models */

struct SFXMODEL_ST_ {
    float st[2]; /* 0 */
};

static char s_data_buff[1024];
static void *s_pObjList = 0;

static int GetMdlMngIdx(int hSfxMdl_) /* derived name */
{
    return SFX_MDLMNG_TOP + (unsigned short)hSfxMdl_;
}

static struct _mdlmng *GetMdlMng(int hSfxMdl_) /* derived name */
{
    return &MdlMng[GetMdlMngIdx(hSfxMdl_)];
}























void SfxMdl_InitMgr(void)
{

    s_pObjList = SList_Init(s_data_buff, sizeof(s_data_buff), sizeof(struct SFXMODEL_ST_));


    SList_SetLimitter(s_pObjList, SFXMODEL_NUM);























}










unsigned short SfxMdl_Alloc(unsigned short model_id_, int bEnableReflectDraw_)
{
    unsigned short hElem;
    int bOk;
    struct _mdlmng *pMdlMng;
    hElem = SList_PushFront(s_pObjList, 0);
    if (hElem == SFXMODEL_NONE) { return SFXMODEL_NONE; }




    SList_GetElemPtr(s_pObjList, hElem);
    pMdlMng = &MdlMng[GetMdlMngIdx(hElem)];

    bOk = SetMdlMng(pMdlMng, &MdlData[SFX_MDLDATA_TOP + model_id_]);
    if (!bOk)
    {
        SList_Delete(s_pObjList, hElem);
        return SFXMODEL_NONE;
    }


    pMdlMng->DrawRegs.TEST = 0x7100D;
    pMdlMng->DrawRegs.ZMSK = 1;

    pMdlMng->flags.inhibit_mirror_sfx = !bEnableReflectDraw_;


    return hElem;
}








int SfxMdl_Free(unsigned short hSfxMdl_)
{ struct SFXMODEL_ST_ *pObj;
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxMdl_);

    FreeMdlMng(GetMdlMng(hSfxMdl_));
    memset(pObj, 0, sizeof(struct SFXMODEL_ST_));
    return SList_Delete(s_pObjList, hSfxMdl_);

}























































int SfxMdl_SetMatrix(unsigned short hSfxMdl_, sceVu0FMATRIX mrx_)
{ struct _mdlmng *pMdlMng;
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);
    pMdlMng = &MdlMng[GetMdlMngIdx(hSfxMdl_)];











    SetModelWorldMatrix(pMdlMng, mrx_);
    sceVu0CopyVector(pMdlMng->Pos, mrx_[3]);


    return 1;
}



































int SfxMdl_SetColor(unsigned short hSfxMdl_, float red_, float green_, float blue_)
{ struct _mdlmng *pMdlMng; sceVu0FVECTOR amb_map;
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);
    pMdlMng = &MdlMng[GetMdlMngIdx(hSfxMdl_)];



    GetAmbientColor(&amb_map);


    pMdlMng->bUseMdlAmbient = 1;
    pMdlMng->AmbientCol[0] = red_ * amb_map[0];
    pMdlMng->AmbientCol[1] = green_ * amb_map[1];
    pMdlMng->AmbientCol[2] = blue_ * amb_map[2];

    return 1;
}









int SfxMdl_SetAlpha(unsigned short hSfxMdl_, float alpha_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->Alpha = alpha_;

    return 1;
}










int SfxMdl_SetTexScroll(unsigned short hSfxMdl_, float s_, float t_)
{ struct SFXMODEL_ST_ *pObj;
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    pObj = SList_GetElemPtr(s_pObjList, hSfxMdl_);
    pObj->st[0] = s_;
    pObj->st[1] = t_;


    return 1;
}

/* The link removed this function: SfxMdl_GetTexScroll_ByPtr expands it on one line, and its neighbours
 * leave room for it here. */
int SfxMdl_GetTexScroll(unsigned short hSfxMdl_, float *pS_, float *pT_) /* derived name */
{
    struct SFXMODEL_ST_ *pObj;

    if (hSfxMdl_ == SFXMODEL_NONE)
    {
        return 0;
    }

    pObj = SList_GetElemPtr(s_pObjList, hSfxMdl_);
    if (pS_ != 0)
    {
        *pS_ = pObj->st[0];
    }
    if (pT_ != 0)
    {
        *pT_ = pObj->st[1];
    }

    return 1;
}







int SfxMdl_SetZOffset(unsigned short hSfxMdl_, float z_offset_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->Z_Offset = z_offset_;


    return 1;
}











int SfxMdl_GetTexScroll_ByPtr(void *pMdlMgr_, float *pS_, float *pT_)
{
    unsigned int idx = ((unsigned int)pMdlMgr_ - (unsigned int)&MdlMng[SFX_MDLMNG_TOP]) / sizeof(struct _mdlmng);
    if (idx > SFXMODEL_NUM) { return 0; }

    return SfxMdl_GetTexScroll(idx, pS_, pT_);
}












int SfxMdl_SetMatrix_LEGACY(unsigned short hSfxMdl_, sceVu0FMATRIX mrx_)
{ struct _mdlmng *pMdlMng; float pitch; float yaw; float roll;
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);
    pMdlMng = &MdlMng[GetMdlMngIdx(hSfxMdl_)];



    SfxCalc_PYRfromRotMatrix_LEGACY(mrx_, &pitch, &yaw, &roll);

    sceVu0CopyVector(pMdlMng->Pos, mrx_[3]);
    pMdlMng->Ang[0] = pitch;
    pMdlMng->Ang[1] = yaw;
    pMdlMng->Ang[2] = roll;
    pMdlMng->Ang[3] = 0.0f;

    return 1;
}









int SfxMdl_SetScale_LEGACY(unsigned short hSfxMdl_, float *vScl_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    sceVu0CopyVector(GetMdlMng(hSfxMdl_)->Scl, vScl_);

    return 1;
}









int SfxMdl_SetTest(unsigned short hSfxMdl_, unsigned int test_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->DrawRegs.TEST = test_;

    return 1;
}









int SfxMdl_GetTest(unsigned short hSfxMdl_, unsigned int *pTest_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    *pTest_ = GetMdlMng(hSfxMdl_)->DrawRegs.TEST;

    return 1;
}









int SfxMdl_EnableZWrite(unsigned short hSfxMdl_, int bEnable_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->DrawRegs.ZMSK = !bEnable_;

    return 1;
}









int SfxMdl_SetDrawStage(unsigned short hSfxMdl_, unsigned char stage_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->Priority = stage_;

    return 1;

}









int SfxMdl_EnableDraw(unsigned short hSfxMdl_, int bEnable_)
{
    if (hSfxMdl_ == SFXMODEL_NONE) { return 0; }


    SList_GetElemPtr(s_pObjList, hSfxMdl_);


    GetMdlMng(hSfxMdl_)->bErase = !bEnable_;

    return 1;
}
