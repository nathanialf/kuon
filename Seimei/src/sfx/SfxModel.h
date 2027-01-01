/*
 * SfxModel.h
 *
 * The models the effects draw. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxModel.c).
 */
#ifndef SEIMEI_SFXMODEL_H
#define SEIMEI_SFXMODEL_H

#include "sce/libvu0.h"

#define SFXMDL_NONE 0xFFFF  /* derived name: no model */
#define SFX_MDLDATA_TOP 140 /* derived name: the first MdlData of the effects' models */

void SfxMdl_InitMgr(void);
unsigned short SfxMdl_Alloc(unsigned short model_id_, int bEnableReflectDraw_);
int SfxMdl_Free(unsigned short hSfxMdl_);
int SfxMdl_SetMatrix(unsigned short hSfxMdl_, sceVu0FMATRIX mrx_);
int SfxMdl_SetColor(unsigned short hSfxMdl_, float red_, float green_, float blue_);
int SfxMdl_SetAlpha(unsigned short hSfxMdl_, float alpha_);
int SfxMdl_SetTexScroll(unsigned short hSfxMdl_, float s_, float t_);
int SfxMdl_GetTexScroll(unsigned short hSfxMdl_, float *pS_, float *pT_); /* derived name */
int SfxMdl_SetZOffset(unsigned short hSfxMdl_, float z_offset_);
int SfxMdl_GetTexScroll_ByPtr(void *pMdlMgr_, float *pS_, float *pT_);
int SfxMdl_SetMatrix_LEGACY(unsigned short hSfxMdl_, sceVu0FMATRIX mrx_);
int SfxMdl_SetScale_LEGACY(unsigned short hSfxMdl_, float *vScl_);
int SfxMdl_SetTest(unsigned short hSfxMdl_, unsigned int test_);
int SfxMdl_GetTest(unsigned short hSfxMdl_, unsigned int *pTest_);
int SfxMdl_EnableZWrite(unsigned short hSfxMdl_, int bEnable_);
int SfxMdl_SetDrawStage(unsigned short hSfxMdl_, unsigned char stage_);
int SfxMdl_EnableDraw(unsigned short hSfxMdl_, int bEnable_);

#endif /* SEIMEI_SFXMODEL_H */
