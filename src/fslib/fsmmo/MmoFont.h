/*
 * MmoFont.h (header name derived)
 *
 * The movie message library's use of its font library.
 */
#ifndef MMOFONT_H
#define MMOFONT_H

#include "MmoFsFont.h"

void Font_Initialize(void);
void Font_SetTexture(struct _FS_CCM_HEADER_ST *pCCM, void *pTex);
void Font_Begin(void);
void Font_End(void);
void Font_Print2Xy(int x, int y, unsigned short *str);
int Font_SetAlignment(int alignment);
int Font_SetMargin(float x, float y);
int Font_GetSize(float *pWidth, float *pHeight, unsigned short *str);
int Font_GetPos(float *pX, float *pY);

#endif
