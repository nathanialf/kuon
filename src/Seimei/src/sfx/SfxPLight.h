/*
 * SfxPLight.h
 *
 * The point lights of the effects. The image does not name its headers: this one's name is
 * derived from the source it declares for (SfxPLight.c).
 */
#ifndef SEIMEI_SFXPLIGHT_H
#define SEIMEI_SFXPLIGHT_H

#include "sce/libvu0.h"

void SfxPLight_Initialize(void);
unsigned short SfxPLight_Create(float fade_time_);
int SfxPLight_Delete(unsigned short hSfxPLight_, float fade_time_);
void SfxPLight_DeleteAll(void);
void SfxPLight_ActionAll(float dt_);
int SfxPLight_SetPos(unsigned short hSfxPLight_, float *vPos_);
int SfxPLight_SetRadius(unsigned short hSfxPLight_, float radius_);
int SfxPLight_SetColor(unsigned short hSfxPLight_, float *color_);
int SfxPLight_EnableBlink(unsigned short hSfxPLight_, int bEnable_);
int SfxPLight_EnableWindEffect(unsigned short hSfxPLight_, int bEnable_);
int SfxPLight_EnableShadow(unsigned short hSfxPLight_, int bEnable_);
int SfxPLight_SetBlink(unsigned short hSfxPLight_, float freq_, float range_);
int SfxPLight_SetWindParam(unsigned short hSfxPLight_, float recover_, float response_);
int SfxPLight_Enable(unsigned short hSfxPLight_, int bEnable_);

/* PointLight.c, declared here until its header lands. */
int GetFreePointLightIndex(void);
void SetPointLightOn(int PLightNo, float *Col, float Radius);
int UpdatePointLightColor(int PLightNo, float *Col);
int UpdatePointLightRadius(int PLightNo, float Radius);
int EnablePointLightShadow(int PLightNo, int bEnable);

#endif /* SEIMEI_SFXPLIGHT_H */
