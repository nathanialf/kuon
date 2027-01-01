/*
 * Sfx.h
 *
 * The effects' entry points for the rest of the game. The image does not name its headers: this
 * one's name is derived from the source it declares for (Sfx.c).
 */
#ifndef SEIMEI_SFX_H
#define SEIMEI_SFX_H

#include "../Model.h"

struct SFX_ADD_CREATE_DATA_ {
    struct _mdlmng *pCreater; /* 0 */
};

struct SFX_SETTINGS_ST_ {
    float sprite_far_clip;            /* 0 */
    float sprite_near_clip;           /* 4 */
    float sprite_power;               /* 8 */
    float sprite_LowAlpha_limit;      /* 12 */
    unsigned char abDrawMillor[1024]; /* 16 */
};

void SFX_SetSettingData(struct SFX_SETTINGS_ST_ *pData_);
struct SFX_SETTINGS_ST_ *SFX_GetSettingData(void);
int SFX_SetPos(int hSfx_, float *vPos_);
int SFX_BurnModel(struct _mdlmng *pMdl_);
void SFX_EnableMillorMode(int bEnable_);
int SFX_IsBloodPool(unsigned short sfx_idx_);
int SFX_Initialize(void);
int SFX_Initialize_LoadFinish_CallBack(void);
void SFX_Action(float sec_);
void SFX_Draw(void);
void SFX_DrawAfterOT(void);
void SFX_DrawSinglePtcl(void *pPtcl_);
void SFX_DrawSingleEmitter(void *pEmtr_);
int SFX_Create_OnDir(unsigned short sfx_id_, float *vPos_, float *vDir_);
int SFX_Create_OnDir_Dmg(unsigned short sfx_idx_, float *vPos_, float *vDir_, unsigned char dmg_id_,
                         unsigned char atk_no_);
int SFX_Create_OnDir_Dmg2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                          unsigned char dmg_id_, unsigned char atk_no_,
                          struct SFX_ADD_CREATE_DATA_ *pAddData_);
int SFX_Create_OnAng(unsigned short sfx_idx_, float *vPos_, float *vAng_);
int SFX_Create_OnDir_Attach(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
int SFX_Create_OnDir_Attach2(unsigned short sfx_idx_, float *vPos_, float *vDir_,
                             struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                             unsigned char dmg_id_, unsigned char atk_no_,
                             struct SFX_ADD_CREATE_DATA_ *pAddData_);
int SFX_Create_OnAng_Attach(unsigned short sfx_idx_, float *vPos_, float *vAng_,
                            struct _mdlmng *pMdlMng_, unsigned short parts_id_,
                            unsigned char dmg_id_, unsigned char atk_no_);
int SFX_Delete(int hSfx_, int bImmediately_); /* second parameter: unused, derived name */
void SFX_DeleteAll(int bImmediately_);
int SFX_AttachMdlMng(int hSfx_, struct _mdlmng *pMdlMng_, unsigned short parts_id_);
int SFX_EnableDraw(int hSfx_, int bEnable_, unsigned short ctrl_);
int SFX_EnableAction(int hSfx_, int bEnable_, unsigned short ctrl_);
int SFX_ConfirmReflect(unsigned short sfx_idx_, int unused_);
void SFX_Idle(unsigned short nLoop_);
void SFX_DeleteBySfxIdx(unsigned short sfx_idx_);
unsigned short ConvBloodPool_Nml_Reset(unsigned short sfx_idx_);

#endif /* SEIMEI_SFX_H */
