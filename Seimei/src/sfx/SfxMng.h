/*
 * SfxMng.h
 *
 * The running effects: their creation from the effect data, their steps and their end. The image
 * does not name its headers: this one's name is derived from the source it declares for (SfxMng.c).
 */
#ifndef SEIMEI_SFXMNG_H
#define SEIMEI_SFXMNG_H

#include "sce/libvu0.h"

struct _mdlmng;

void SfxMng_InitSystem(void *p_sfx_data, int num_max_, int allocate, int num_file_);
int SfxMng_SfxCreate(short sfx_id, float *loc, float *ang, float *scale, sceVu0FMATRIX *p_matrix,
                     void *argp, unsigned char dmg_char_id_, unsigned char atk_no_);
int SfxMng_SetPos(int hSfx_, float *vPos_);
void SfxMng_Action(float sec_);
int SfxMng_Kill(int handle);
void SfxMng_DeleteAll(int bImmediately_);
int SfxMng_AttachMatrix(int hSfx_, sceVu0FMATRIX mrx_);
int SfxMng_EnableDraw(int hSfx_, int bEnable_, int bApplySibling_, unsigned short ctrl_);
int SfxMng_EnableAction(int hSfx_, int bEnable_, int bApplySibling_, unsigned short ctrl_);
unsigned char SfxMng_GetSfxState(int hSfx_);
void SfxMng_DeleteBySfxIdx(unsigned short sfx_idx_);
int SfxMng_BurnModel(struct _mdlmng *pMdl_);

#endif /* SEIMEI_SFXMNG_H */
