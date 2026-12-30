/*
 * SfxDraw.h
 *
 * Immediate drawing for the effects. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxDraw.c).
 */
#ifndef SEIMEI_SFXDRAW_H
#define SEIMEI_SFXDRAW_H

#include "sce/libpkt.h"
#include "../MiniGame/MGSprite.h"

void SfxDraw_SetBlendType(unsigned short type_);
void SfxDraw_SetTexWrapMode(unsigned short mode_);
void SfxDraw_SetColor(unsigned int rgba_);
void SfxDraw_EnableZTest(int bEnable_);
void SfxDraw_EnableFog(int bEnable_);
void SfxDraw_SetRenderStateBlock(u_long128 state_);
u_long128 SfxDraw_GetRenderStateBlock(void);
void SfxDraw_UseTexture(int bUse_);
void SfxDraw_SetPrimitiveType(unsigned short type_);
void SfxDraw_UseST(int bUse_);
void SfxDraw_Initialize(void);
void SfxDraw_DrawSprite_Scr(float *pos_, float (*scale_)[4], float rot_, float (*pRGBA_)[4],
                            float (*aTexPos_)[4]);
void SfxDraw_DrawSprite_Wld(float *pos_, float (*scale_)[4], float rot_, float (*pRGBA_)[4],
                            float (*aTexPos_)[4], float z_offset_);
void SfxDraw_DrawSprite_Wld2(float *pos_, float *scale_, float rot_, float *tex_rect_,
                             float z_offset_);
void SfxDraw_DrawSprite_Wld2Pt(float *pos0_, float *pos1_, float scale_, float (*pRGBA_)[4],
                               float z_offset_);
void SfxDraw_SetTexture(TEX_MNG *pTex_);
void SfxDraw_SetTexture_NoLoad(TEX_MNG *pTex_);
void SfxDraw_SetTexture_FrameBuff(unsigned short width_pow_, unsigned short height_pow_,
                                  float (*pLURD_)[4]);
void SfxDraw_DrawIndexedPrimitive(float (*aVert_)[4], float (*aTexPos_)[4], unsigned short *aIdx_,
                                  unsigned short num_vert_);
void SfxDraw_DrawIndexedPrimitive2(float (*aVert_)[4], unsigned int *aColor_, float (*aTexPos_)[4],
                                   unsigned short *aIdx_, unsigned short num_vert_);
void SfxDraw_DrawIndexedPrimitive3(unsigned short fvf_, void *aVert_, unsigned short *aIdx_,
                                   unsigned short num_indices_);

#endif /* SEIMEI_SFXDRAW_H */
