/*
 * TexEffect.h
 *
 * Textures made or moved at run time: the cracked wall, the blood stains, the circle and the
 * scrolling textures. The image does not name its headers: this one's name is derived from the
 * source's.
 */
#ifndef SEIMEI_TEXEFFECT_H
#define SEIMEI_TEXEFFECT_H

#include "Model.h"

typedef struct {
    float st[2];
    float phase[2];
    float SinPhase[2];
    float SinAmplitude[2];
    float SinWavelength[2];
} TEX_SCROLL_MNG; /* derived name */

TEX_SCROLL_MNG *GetTextureScroll(unsigned int Index);
void SetBloodDripScroll(int Mode, int Index);
unsigned int *MakeCircleTexture(unsigned int *lpCurDMA, unsigned char *FileName, float Scale);
void InitTextureScroll(void);
void UpdateTextureScroll(void);
void InitBloodStain(void);
int CheckBloodStain(void);
void SetBloodPoolScale(float Scale);
unsigned int *MakeBloodStain(unsigned int *lpCurDMA);
void SetCrackWall(void *lpTexList);
int CheckCrackWall(struct _mdlmng *lpMdlMng);
unsigned int *MakeCrackWall(unsigned int *lpCurDMA);

#endif /* SEIMEI_TEXEFFECT_H */
