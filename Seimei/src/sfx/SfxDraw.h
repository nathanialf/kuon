/*
 * SfxDraw.h
 *
 * Immediate drawing for the effects. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxDraw.c).
 */
#ifndef SEIMEI_SFXDRAW_H
#define SEIMEI_SFXDRAW_H

#include "sce/libpkt.h"
#include "sce/libvu0.h"
#include "../MiniGame/MGSprite.h"

enum { BLEND_ALPHA, BLEND_ADD, BLEND_SUB, BLEND_COPY }; /* derived names */

enum { FVF_COLOR = 1, FVF_TEX = 2, FVF_NORMAL = 4, FVF_POS = 8 }; /* derived names */

/* the GS's primitives (derived names) */
#define PRIM_TRISTRIP 4
#define PRIM_TRIFAN 5

/* a vertex of SfxDraw_DrawIndexedPrimitive3 with colour, texture and position */
struct VERT_ST_ {
    float stq[3];      /* 0 */
    unsigned int rgba; /* 12 */
    sceVu0FVECTOR pos; /* 16 */
};

#define IDX_INHIBIT 0x8000 /* derived name: the bit of an index that restarts the strip */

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
void SfxDraw_DrawSprite_Scr(float *pos_, sceVu0FVECTOR *scale_, float rot_, sceVu0FVECTOR *pRGBA_,
                            sceVu0FVECTOR *aTexPos_);
void SfxDraw_DrawSprite_Wld(float *pos_, sceVu0FVECTOR *scale_, float rot_, sceVu0FVECTOR *pRGBA_,
                            sceVu0FVECTOR *aTexPos_, float z_offset_);
void SfxDraw_DrawSprite_Wld2(float *pos_, float *scale_, float rot_, float *tex_rect_,
                             float z_offset_);
void SfxDraw_DrawSprite_Wld2Pt(float *pos0_, float *pos1_, float scale_, sceVu0FVECTOR *pRGBA_,
                               float z_offset_);
void SfxDraw_SetTexture(TEX_MNG *pTex_);
void SfxDraw_SetTexture_NoLoad(TEX_MNG *pTex_);
void SfxDraw_SetTexture_FrameBuff(unsigned short width_pow_, unsigned short height_pow_,
                                  sceVu0FVECTOR *pLURD_);
void SfxDraw_DrawIndexedPrimitive(sceVu0FVECTOR *aVert_, sceVu0FVECTOR *aTexPos_,
                                  unsigned short *aIdx_, unsigned short num_vert_);
void SfxDraw_DrawIndexedPrimitive2(sceVu0FVECTOR *aVert_, unsigned int *aColor_,
                                   sceVu0FVECTOR *aTexPos_, unsigned short *aIdx_,
                                   unsigned short num_vert_);
void SfxDraw_DrawIndexedPrimitive3(unsigned short fvf_, void *aVert_, unsigned short *aIdx_,
                                   unsigned short num_indices_);

#endif /* SEIMEI_SFXDRAW_H */
